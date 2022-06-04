#include "TRemiBSRecEventSource.h"

#include "TRemiExtractBSRecProc.h"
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


#include "bsread_receiver/receiver.hpp"

bsrec::message receive_with_catch(bsrec::receiver& rec)
{
	try {
		return rec.receive();
	}
	catch(std::runtime_error& e) {
		std::cout << ">>>>> " << e.what() << std::endl;
		return bsrec::empty_message();
	}
}

template<typename T>
T to_value(const uint8_t* array)
{
	return *(T*) array;
}

template<typename T>
T* to_array(uint8_t* array)
{
	return (T*) array;
}



TRemiBSRecEventSource::TRemiBSRecEventSource()
: TGo4EventSource("no event source"), TRemiIncludeFunctions(BSRECCONFIG)
{
	InitGeneral();
}

TRemiBSRecEventSource::TRemiBSRecEventSource(const char* name, const char* args, Int_t port)
: TGo4EventSource(name), TRemiIncludeFunctions(BSRECCONFIG)
{
	std::cout << "**** TRemiBSRecEventSource constructor: " << name << " " << args << std::endl;
	InitGeneral();
}

TRemiBSRecEventSource::TRemiBSRecEventSource(TGo4UserSourceParameter* ParUserSource)
: TGo4EventSource(ParUserSource->GetName()), TRemiIncludeFunctions(BSRECCONFIG)
{
	std::cout << "**** TRemiBSRecEventSource constructor: " << ParUserSource->GetName() << std::endl;
	rec = new bsrec::receiver(ParUserSource->GetName());
	InitGeneral();
}

TRemiBSRecEventSource::~TRemiBSRecEventSource()
{
	delete rec;
}

void TRemiBSRecEventSource::InitGeneral()
{
	std::cout << "**** TRemiBSRecEventSource::InitGeneral" << std::endl;

	mNumAdcChan = fConfigFile->read("num_adc_chan",  8);
	mNumTdcChan = fConfigFile->read("num_tdc_chan",  8);
	mNumTdcHits = fConfigFile->read("num_tdc_hits", 50);

	//-------------------//
	// Create histograms //
	//-------------------//

	TString basefolder = "BSRec";
	TString folder, hname, htitle;

	Double_t hist_tdc_min = fConfigFile->read("bsrec_hist_tdc_min", 0.);
	Double_t hist_tdc_max = fConfigFile->read("bsrec_hist_tdc_max", 100000.);
	Int_t hist_tdc_bins = fConfigFile->read("bsrec_hist_tdc_bins", 1000);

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
		std::cout << "**** TRemiBSRecEventSource: conpar_online macro read!" << std::endl;
	}
}


Bool_t TRemiBSRecEventSource::CheckEventClass(TClass* cl)
{
	return cl->InheritsFrom(TRemiExtractEvent::Class());
}


Bool_t TRemiBSRecEventSource::BuildEvent(TGo4EventElement* dest)
{
	std::cout << "**** TRemiBSRecEventSource::BuildEvent" << std::endl;

	mValidOutputEvent = kTRUE;

	fOutput = dynamic_cast<TRemiExtractEvent*> (dest);
	if (fOutput==0) {
		std::cout << "XXX: output is 0" << std::endl;
		return kFALSE;
	}

	fOutput->CheckSizes(mNumAdcChan, mNumTdcChan);
	fOutput->Clear();


	auto msg = receive_with_catch(*rec);

	if (msg == bsrec::empty_message()) {
		std::cout << "XXX: message is empty" << std::endl;
		return kFALSE;
	}

	std::cout << msg.pulse_id << "\t" << msg.channels->size() << std::endl;

	unsigned int n_recvd;
	unsigned int n_found;
	unsigned int arr_size;

	unsigned int offset = 0;
	unsigned int header_length = 3;
	unsigned int entry_length = 2;

	bool saw_channel = false;
	for (const auto& ch : *msg.channels) {
		std::cout << ch.name << " " << ch.type << " " << ch.buffer_size << std::endl;
		if (ch.name == "SATES21-GES1:PR1_SPIKES") {
			saw_channel = true;
			auto* data = to_array<double>(ch.buffer.get());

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
		}
	}

	if (! saw_channel) {
		std::cout << "XXX: did not see the spikes channel" << std::endl;
		return kFALSE;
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


ClassImp(TRemiBSRecEventSource);

