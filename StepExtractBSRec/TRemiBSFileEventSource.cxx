#include "TRemiBSFileEventSource.h"

#include "TRemiExtractBSProc.h"
#include "../Core/TRemiIncludeFunctions.h"
#include "../EventElement/TRemiExtractEvent.h"

#include "TGo4EventSource.h"
#include "TGo4UserSourceParameter.h"

#include "TH1.h"
#include "TH2.h"
#include "TClass.h"
#include "TROOT.h"
#include "Riostream.h"
#include "Rtypes.h"

#include <algorithm>
#include <vector>

#include "hdf5.h"


TRemiBSFileEventSource::TRemiBSFileEventSource()
: TGo4EventSource("no event source"), TRemiIncludeFunctions(BSCONFIG)
{
	InitGeneral();
}

TRemiBSFileEventSource::TRemiBSFileEventSource(const char* name, const char* args, Int_t port)
: TGo4EventSource(name), TRemiIncludeFunctions(BSCONFIG)
{
	std::cout << "**** TRemiBSFileEventSource constructor: " << name << " " << args << std::endl;
	InitGeneral();
}

TRemiBSFileEventSource::TRemiBSFileEventSource(TGo4UserSourceParameter* ParUserSource)
: TGo4EventSource(ParUserSource->GetName()), TRemiIncludeFunctions(BSCONFIG)
{
	std::cout << "**** TRemiBSFileEventSource constructor: " << ParUserSource->GetName() << std::endl;

	//TODO: add error handling
	auto file = H5Fopen(ParUserSource->GetName(), H5F_ACC_RDONLY, H5P_DEFAULT);
	auto dset = H5Dopen2(file, "SATES21-GES1:PR1_SPIKES/data", H5P_DEFAULT);
	auto space = H5Dget_space(dset);

	hsize_t dims[2];
	H5Sget_simple_extent_dims(space, dims, NULL);
	std::cout << "**** TRemiBSFileEventSource: read data of shape: " << dims[0] << "x" << dims[1] << std::endl;
	h5data = std::make_unique<float[]>(dims[0] * dims[1]);
	H5Dread(dset, H5T_NATIVE_FLOAT, H5S_ALL, H5S_ALL, H5P_DEFAULT, h5data.get());

	H5Sclose(space);
	H5Dclose(dset);
	H5Fclose(file);

	i_pulse = 0;
	n_pulses  = dims[0];
	data_size = dims[1];

	InitGeneral();
}

TRemiBSFileEventSource::~TRemiBSFileEventSource()
{
}

void TRemiBSFileEventSource::InitGeneral()
{
	std::cout << "**** TRemiBSFileEventSource::InitGeneral" << std::endl;

	mNumAdcChan = fConfigFile->read("num_adc_chan",  8);
	mNumTdcChan = fConfigFile->read("num_tdc_chan",  8);
	mNumTdcHits = fConfigFile->read("num_tdc_hits", 50);

	//-------------------//
	// Create histograms //
	//-------------------//

	TString basefolder = "BS";
	TString folder, hname, htitle;

	Double_t hist_tdc_min = fConfigFile->read("bs_hist_tdc_min", 0.);
	Double_t hist_tdc_max = fConfigFile->read("bs_hist_tdc_max", 100000.);
	Int_t hist_tdc_bins = fConfigFile->read("bs_hist_tdc_bins", 1000);

	fHistTdcAll = std::vector<TH1I*> (mNumTdcChan);
	fHistTdcAllVsHeight = std::vector<TH2I*> (mNumTdcChan);
	fHistTdcHits = std::vector< std::vector<TH1I*> > (mNumTdcChan);

	folder = basefolder + "/TDC";
	hname = "TdcChanHitCount";
	htitle = "Hit Counter for TDC Channels";
	fHistTdcChanHitCount = MakeH1<TH1I> (hname, htitle, mNumTdcChan, -.5, mNumTdcChan - .5, folder);

	unsigned int i, j;

	for (i=0; i<mNumTdcChan; i++) {
		folder.Form(basefolder + "/TDC/AcqChan%02i", i);

		hname = "TdcChan"; hname += i;
		htitle = "All hits of TDC Channel "; htitle += i;
		fHistTdcAll[i] = MakeH1<TH1I> (hname, htitle, hist_tdc_bins, hist_tdc_min, hist_tdc_max, folder);

		hname = "TdcChanHeight"; hname += i;
		htitle = "All hits vs. their height of TDC Channel "; htitle += i;
		fHistTdcAllVsHeight[i] = MakeH2<TH2I> (
			hname, htitle,
			hist_tdc_bins, hist_tdc_min, hist_tdc_max,
			hist_tdc_bins, hist_tdc_min, hist_tdc_max,
			folder + "/Height"
		);

		fHistTdcHits[i] = std::vector<TH1I*> (mNumTdcHits);

		for (j=0; j<mNumTdcHits; j++) {
			hname.Form("Tdc_%i_%i", i, j+1);
			htitle.Form("Tdc channel %i hit %i", i, j+1);
			fHistTdcHits[i][j] = MakeH1<TH1I> (hname, htitle, hist_tdc_bins, hist_tdc_min, hist_tdc_max, folder + "/Hits");
		}
	}

	// To enable or disable the execution of conpar_online.C
	// use the corresponding switch in the cAcqiris.conf
	if (fConfigFile->read("use_conpar_online", false))
	{
		gROOT->ProcessLine(".x conpar_online.C()");
		std::cout << "**** TRemiBSFileEventSource: conpar_online macro read!" << std::endl;
	}
}


Bool_t TRemiBSFileEventSource::CheckEventClass(TClass* cl)
{
	return cl->InheritsFrom(TRemiExtractEvent::Class());
}


Bool_t TRemiBSFileEventSource::BuildEvent(TGo4EventElement* dest)
{
	std::cout << "**** TRemiBSFileEventSource::BuildEvent" << std::endl;

	mValidOutputEvent = kTRUE;

	fOutput = dynamic_cast<TRemiExtractEvent*> (dest);
	if (fOutput==0) {
		std::cout << "XXX: output is 0" << std::endl;
		return kFALSE;
	}

	fOutput->CheckSizes(mNumAdcChan, mNumTdcChan);
	fOutput->Clear();


	unsigned int n_recvd;
	unsigned int n_found;
	unsigned int arr_size;

	unsigned int offset = 0;
	unsigned int header_length = 3;
	unsigned int entry_length = 2;


	if (i_pulse >= n_pulses) {
		ThrowEOF(1, 1, Form("read all data (#pulses: %i)", n_pulses));
	}

	unsigned int index = i_pulse * data_size;
	float* data = &h5data[index];
	i_pulse++;


	for (UInt_t i=0; i<mNumTdcChan; i++) {

		n_recvd  = (int) data[offset + 0];
		n_found  = (int) data[offset + 1];
		arr_size = (int) data[offset + 2];

		std::cout << i << " " << offset << " " << arr_size << " " << n_recvd << std::endl;

		if (n_found * entry_length > arr_size - header_length) {
			std::cout << "warning: number of found hits (" << n_found << ") exceeded array size on the IOC(" << arr_size - header_length << ")" << std::endl;
		}

		if (n_recvd > mNumTdcHits) {
			std::cout << "warning: number of received hits (" << n_recvd << ") exceedes array size for the output event(" << mNumTdcHits << ")" << std::endl;
		}

		fHistTdcChanHitCount->Fill(i, n_found); // or n_recvd ?

		n_recvd = std::min(n_recvd, mNumTdcHits);

		for (UInt_t j=0; j<n_recvd; j++) {
			int index = offset + header_length + j * entry_length;
			double x = data[index + 0];
			double y = data[index + 1];
			fOutput->AddTdcHit(i, x);

			fHistTdcAll[i]->Fill(x);
			fHistTdcAllVsHeight[i]->Fill(x, y);
			fHistTdcHits[i][j]->Fill(x);
		}

		offset += 100; //arr_size; //TODO: this is a workaround: empty channels from the generated test data have array_size = 0;
	}


	for (UInt_t i=0; i<mNumAdcChan; i++) {
		fOutput->fiADC[i] = 0;
	}

//	for (UInt_t i=0; i<mNumTdcChan; i++) {
//		for (UInt_t j=0; j<mNumTdcHits; j++) {
//			fOutput->AddTdcHit(i, 0);
//		}
//	}

	fOutput->fiDelay          = 0;
	fOutput->fiIntensity      = 0;
	fOutput->fiMinibunchIndex = 0;
	fOutput->fiPulseID        = 0;
	fOutput->fiPulseIDdirect  = 0;
	fOutput->fiPhotonEnergy   = 0;


	// following both must be kTRUE to save output event
	fOutput->SetValid(kTRUE);
	return kTRUE;
}


ClassImp(TRemiBSFileEventSource);

