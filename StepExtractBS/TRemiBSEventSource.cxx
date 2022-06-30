#include "TRemiBSEventSource.h"

#include "TRemiExtractBSProc.h"
#include "../Core/TRemiIncludeFunctions.h"
#include "../EventElement/TRemiExtractEvent.h"

#include "TGo4EventSource.h"
#include "TGo4UserSourceParameter.h"
#include "TGo4Picture.h"

#include "TF1.h"
#include "TH1.h"
#include "TH2.h"
#include "TGraph.h"
#include "TClass.h"
#include "TROOT.h"
#include "Riostream.h"
#include "Rtypes.h"

#include <algorithm>
#include <vector>

#include "hitfinder.h"
#include "Parameters/TRemiHitFinderExtremaParameter.h"


TRemiBSEventSource::TRemiBSEventSource()
: TGo4EventSource("no event source"), TRemiIncludeFunctions(BSCONFIG)
{
	std::cout << "**** TRemiBSEventSource constructor" << std::endl;
	InitGeneral();
}

TRemiBSEventSource::TRemiBSEventSource(const char* name, const char* args, Int_t port)
: TGo4EventSource(name), TRemiIncludeFunctions(BSCONFIG)
{
	std::cout << "**** TRemiBSEventSource constructor: " << name << " " << args << std::endl;
	InitGeneral();
}

TRemiBSEventSource::TRemiBSEventSource(TGo4UserSourceParameter* ParUserSource)
: TGo4EventSource(ParUserSource->GetName()), TRemiIncludeFunctions(BSCONFIG)
{
	std::cout << "**** TRemiBSEventSource constructor: " << ParUserSource->GetName() << std::endl;
	InitGeneral();
}

TRemiBSEventSource::~TRemiBSEventSource()
{
}


void TRemiBSEventSource::InitGeneral()
{
	std::cout << "**** TRemiBSEventSource::InitGeneral" << std::endl;

	//-------------//
	// Read config //
	//-------------//

	mDebug = fConfigFile->read("debug", false);
	mHitFinderWatch = fConfigFile->read("hitfinder_watchmode", false);

	mNumAdcChan = fConfigFile->read("num_adc_chan",  8);
	mNumTdcChan = fConfigFile->read("num_tdc_chan",  8);
	mNumTdcHits = fConfigFile->read("num_tdc_hits", 50);

	mChNameHits = fConfigFile->read<TString>("ch_name_hits", "SATES21-GES1:PR1_SPIKES");

	mChNamesTraces = std::vector<std::string>(mNumTdcChan);
	for (UInt_t i=0; i<mNumTdcChan; i++) {
		TString key = Form("ch_name_trace_%i", i);
		TString def = Form("SATES21-GES1:%c%i_VALUES", 'A'+(i/4), 1+(i%4));
		mChNamesTraces[i] = fConfigFile->read<std::string>(key.Data(), def.Data());
	}

	TString basefolder = "BS";
	TString folder;

	unsigned int i, j;

	//-------------------//
	// Create parameters //
	//-------------------//

	TString paraname;
	fParaHitFinder_Extrema.resize(mNumTdcChan);

	for (i=0; i<mNumTdcChan; i++) {
		paraname.Form("Par Chan %i HitFinder Extrema", i+1);
		fParaHitFinder_Extrema[i] = MakeParam<TRemiHitFinderExtremaParameter>(paraname, basefolder);
	}

	//-------------------//
	// Create histograms //
	//-------------------//

	TString hname, htitle;

	Double_t hist_tdc_min = fConfigFile->read("bs_hist_tdc_min",       0.);
	Double_t hist_tdc_max = fConfigFile->read("bs_hist_tdc_max",  100000.);
	Int_t hist_tdc_bins   = fConfigFile->read("bs_hist_tdc_bins",   1000);

	fHistTdcAll = std::vector<TH1I*> (mNumTdcChan);
	fHistTdcAllVsHeight = std::vector<TH2I*> (mNumTdcChan);
	fHistTdcHits = std::vector< std::vector<TH1I*> > (mNumTdcChan);

	folder = basefolder + "/TDC";
	hname = "TdcChanHitCount";
	htitle = "Hit Counter for TDC Channels";
	fHistTdcChanHitCount = MakeH1<TH1I> (hname, htitle, mNumTdcChan, -.5, mNumTdcChan - .5, folder);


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

	//-----------------//
	// Create pictures //
	//-----------------//

	if (mHitFinderWatch) {
		TString name, title;
		folder = basefolder + "/HitFinderWatch";

		fPicsHitFinder.reserve(mNumTdcChan);
		fGraphsTrace.reserve(mNumTdcChan);
		fGraphsHits.reserve(mNumTdcChan);
		fGraphsBaseline.reserve(mNumTdcChan);
		fGraphsThreshold.reserve(mNumTdcChan);

		TGo4Picture* pic;
		TGraph* graph;

		for (i=0; i<mNumTdcChan; i++) {
			name.Form("HitFinderTdcChan%i", i);
			title.Form("Watching hit finder performance for channel %i", i);
			pic = MakePicture(name, title, folder);
			pic->SetSuperimpose(kTRUE);
			pic->SetAutoScale(kTRUE);

			fPicsHitFinder.push_back(pic);

			name.Form("TraceTdcChan%i", i);
			title.Form("Trace in channel %i", i);
			graph = MakeGraph(name, title, folder);
			fGraphsTrace.push_back(graph);

			AddGraphToPicture(graph, pic, 0, 0);
			pic->Pic(0, 0)->SetDrawOption("AL"); // Draw axes and lines
			pic->Pic(0, 0)->SetLegendDraw(kFALSE);

			name.Form("HitsTdcChan%i", i);
			title.Form("Hits found in Channel %i", i);
			graph = MakeGraph(name, title, folder);
			fGraphsHits.push_back(graph);

			AddGraphToPicture(graph, pic, 0, 0);
			pic->Pic(0, 0)->SetDrawOption("P"); // Draw points (markers)
			pic->Pic(0, 0)->SetMarkerAtt(2, 2, 33);

			name.Form("BaselineChan%i", i);
			title.Form("Baseline for Channel %i", i);
			graph = MakeGraph(name, title, folder);
			fGraphsBaseline.push_back(graph);

			AddGraphToPicture(graph, pic, 0, 0);
			pic->Pic(0, 0)->SetDrawOption("L"); // Draw lines

			name.Form("ThresholdChan%i", i);
			title.Form("Threshold for Channel %i", i);
			graph = MakeGraph(name, title, folder);
			fGraphsThreshold.push_back(graph);

			AddGraphToPicture(graph, pic, 0, 0);
			pic->Pic(0, 0)->SetDrawOption("L"); // Draw lines
		}
	}


	// To enable or disable the execution of conpar_online.C
	// use the corresponding switch in the cAcqiris.conf
	if (fConfigFile->read("use_conpar_online", false)) {
		gROOT->ProcessLine(".x conpar_online.C()");
		std::cout << "**** TRemiBSEventSource: conpar_online macro read!" << std::endl;
	}
}


Bool_t TRemiBSEventSource::CheckEventClass(TClass* cl)
{
	return cl->InheritsFrom(TRemiExtractEvent::Class());
}


Bool_t TRemiBSEventSource::BuildEvent(TGo4EventElement* dest)
{
	std::cout << "**** TRemiBSEventSource::BuildEvent" << std::endl;

	mValidOutputEvent = kTRUE;

	fOutput = dynamic_cast<TRemiExtractEvent*> (dest);
	if (fOutput==0) {
		std::cout << "**** TRemiBSEventSource: output is 0" << std::endl;
		return kFALSE;
	}

	fOutput->CheckSizes(mNumAdcChan, mNumTdcChan);
	fOutput->Clear();


	for (UInt_t i=0; i<mNumAdcChan; i++) {
		fOutput->fiADC[i] = 0;
	}

	for (UInt_t i=0; i<mNumTdcChan; i++) {
		for (UInt_t j=0; j<mNumTdcHits; j++) {
			fOutput->AddTdcHit(i, 0);
		}
	}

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


void TRemiBSEventSource::ExtractHits(double* data)
{
	unsigned int n_recvd;
	unsigned int n_found;
	unsigned int arr_size;

	unsigned int offset = 0;
	const unsigned int header_length = 3;
	const unsigned int entry_length = 2;

	unsigned int index;
	double x;
	double y;

	for (UInt_t i=0; i<mNumTdcChan; i++) {

		n_recvd  = (int) data[offset + 0];
		n_found  = (int) data[offset + 1];
		arr_size = 100; //(int) data[offset + 2]; //TODO: this is a workaround: empty channels from the generated test data have array_size = 0;

		if (mDebug) {
			std::cout << i << " " << offset << " " << arr_size << " " << n_recvd << std::endl;
		}

		if (n_found * entry_length > arr_size - header_length) {
			std::cout << "warning: number of found hits (" << n_found << ") exceeded array size on the IOC (" << arr_size - header_length << " / " << entry_length << ")" << std::endl;
		}

		if (n_recvd > mNumTdcHits) {
			std::cout << "warning: number of received hits (" << n_recvd << ") exceedes array size for the output event(" << mNumTdcHits << ")" << std::endl;
		}

		fHistTdcChanHitCount->Fill(i, n_found); // or n_recvd ?

		n_recvd = std::min(n_recvd, mNumTdcHits);

		for (UInt_t j=0; j<n_recvd; j++) {
			index = offset + header_length + j * entry_length;
			x = data[index + 0];
			y = data[index + 1];
			fOutput->AddTdcHit(i, x);

			fHistTdcAll[i]->Fill(x);
			fHistTdcAllVsHeight[i]->Fill(x, y);
			fHistTdcHits[i][j]->Fill(x);
		}

		offset += arr_size;
	}
}


void TRemiBSEventSource::ExtractTraces(std::vector<std::vector<short>> data)
{
	std::vector<short> ch_data;
	unsigned int arr_size;
	unsigned int n_found;
	short x;

	TGraph* graph;

	for (UInt_t i=0; i<mNumTdcChan; i++) {
		ch_data = data[i];
		arr_size = ch_data.size();

		Double_t baseline  = fParaHitFinder_Extrema[i]->Baseline;
		Double_t threshold = fParaHitFinder_Extrema[i]->Threshold;

		std::vector<Double_t> hits = HitFinder_Extrema(&ch_data[0], arr_size, baseline, threshold);
		n_found = hits.size();

		if (mDebug) {
			std::cout << i << " " << arr_size << " " << n_found << std::endl;
		}

		fHistTdcChanHitCount->Fill(i, n_found);

		n_found = std::min(n_found, mNumTdcHits);

		for (UInt_t j=0; j<n_found; j++) {
			x = hits[j];
			fOutput->AddTdcHit(i, x);

			fHistTdcAll[i]->Fill(x);
			fHistTdcHits[i][j]->Fill(x);
		}


		if (mHitFinderWatch) {
			fPicsHitFinder[i]->SetRangeX(0, arr_size);

			fGraphsTrace[i]->Set(arr_size);
			for (UInt_t j=0; j<arr_size; j++) {
				fGraphsTrace[i]->SetPoint(j, j, ch_data[j]);
			}

			fGraphsHits[i]->Set(n_found);
			for (UInt_t j=0; j<n_found; j++) {
				fGraphsHits[i]->SetPoint(j, hits[j], baseline);
			}

			graph = fGraphsBaseline[i];
			graph->Set(2);
			graph->SetPoint(0, 0, baseline);
			graph->SetPoint(1, arr_size, baseline);

			graph = fGraphsThreshold[i];
			graph->Set(4);
			graph->SetPoint(0, arr_size, baseline + threshold);
			graph->SetPoint(1,        0, baseline + threshold);
			graph->SetPoint(2,        0, baseline - threshold);
			graph->SetPoint(3, arr_size, baseline - threshold);
		}
	}
}


ClassImp(TRemiBSEventSource);

