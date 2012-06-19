//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.0
//
//		This is the main analysis class were the individual steps are defined
//----------------------------------------------------------------
#include "TRemiAnalysis.h"

#include "HistExport/TRemiHistExport.h"
#include "../EventElement/TRemiOneEvent.h"
#include "Extern/ConfigFile.h"

#include "TGo4AnalysisStep.h"
#include "TGo4StepFactory.h"
#include "Go4EventServer.h"

#include "TH1D.h"
#include "TString.h"
#include "TMath.h"
#include "Riostream.h"


//***********************************************************
TRemiAnalysis::TRemiAnalysis() :
	TGo4Analysis(),
	fInputEvent(0),
	fOutputEvent(0)
{
	cout << "Wrong constructor TRemiAnalysis()!" << endl;
}
//***********************************************************
// this constructor is used
TRemiAnalysis::TRemiAnalysis(int argc, char** argv) :
		TGo4Analysis(argc, argv),
		fInputEvent(0),
		fOutputEvent(0)
{
	// input: input file name (*.lmd)
	// out1:  output file name of first analysis step  (*.root)
	// out2:  output file name of second analysis step (*.root)
	cout << "**** TRemiAnalysis: Create" << endl;

	// Build Histogram Export Object;
	fExport = new TRemiHistExport("Par Auto HistExport");

	// ----------------------------------------------------------------------------------------
	// Step One
	// ----------------------------------------------------------------------------------------
	TGo4StepFactory*	factory1 = new TGo4StepFactory("StepOneFactory");

	factory1->DefEventProcessor("OneProc","TRemiOneProc");
	factory1->DefOutputEvent("OutputEvent","TRemiOneEvent");

	TGo4MbsRandomParameter* source1 = new TGo4MbsRandomParameter();
	TGo4AnalysisStep* step1 = new TGo4AnalysisStep("Step One",factory1,source1,0,0);

	step1->SetSourceEnabled(kTRUE);
	step1->SetStoreEnabled(kFALSE);
	step1->SetProcessEnabled(kTRUE);
	step1->SetErrorStopEnabled(kTRUE);
	AddAnalysisStep(step1);


}

//***********************************************************
TRemiAnalysis::~TRemiAnalysis()
{
cout << "**** TRemiAnalysis: Delete" << endl;
}
//***********************************************************

//-----------------------------------------------------------
Int_t TRemiAnalysis::UserPreLoop()
{
	cout << "**** TRemiAnalysis: PreLoop" << endl;
	// we update the pointers to the current event structures here:
	fInputEvent = dynamic_cast<TRemiOneEvent*> (GetInputEvent("One"));
	fOutputEvent = dynamic_cast<TRemiOneEvent*> (GetOutputEvent("Unpack"));
	fEvents=0;
	fLastEvent=0;

	// Load Root Macros
	gROOT->ProcessLine(".L Core/Macros/ExportSettings.C");
	gROOT->ProcessLine(".L Core/Macros/ExportHist.C");
	gROOT->ProcessLine(".L Core/Macros/GenericMacros.C");

	// Init asymmetry plots
	InitAsymPlots();

	return 0;
}
//-----------------------------------------------------------
Int_t TRemiAnalysis::UserPostLoop()
{
	cout << "**** TRemiAnalysis: PostLoop" << endl;
	cout << "Last event: " << fLastEvent << " Total events: " << fEvents << endl;

	// Export Histograms
	fExport->AutoExport();

	// Renormalize Asymmetrie plots
	RenormalizeAsymPlots();

	fInputEvent = 0; // reset to avoid invalid pointer if analysis is changed in between
	fOutputEvent = 0;
	fEvents=0;
	return 0;
}

//-----------------------------------------------------------
Int_t TRemiAnalysis::UserEventFunc()
{
//// This function is called once for each event.

	return 0;
}


/**
* \brief Initialize asymmetry plots
*
* Activates the saving of square sum of weights for all hisrtograms containing the string "Asym" in their name. This is necessary to correctly renormalize those plots to relative asymmetries.
* Additionally, the asymmetry plots are cleared.
*/
void TRemiAnalysis::InitAsymPlots()
{
	TObject *obj = 0;
	TH1 *hist = 0;
	Bool_t reset=kTRUE;
	while ((obj = TGo4Analysis::Instance()->NextMatchingObject("*Asym*", "Histograms", reset)))
	{
		reset = kFALSE;
		hist = dynamic_cast<TH1*>(obj);
		if (hist)
		{
			std::cout << "**** " << __FILE__ << ": Found asymmetry histogram " << hist->GetName() << std::endl;
			hist->Sumw2();
			hist->Reset("M");
		}
	}
}


/**
* \brief Renormalizes assymmetry plots
*
* Renormalizes each bin in all existing asymmetry (those that contain the string "Asym" in their name) plots by dividing it by the saved sum of squared weights. Then each bin will contain a relative asymmetry defined as A- - A+ / (A- + A+) if it was filled with weights -1 and +1 for negative and positive incidents, respectively.
*/
void TRemiAnalysis::RenormalizeAsymPlots()
{
	TObject *obj = 0;
	TH1  *hist =0;
	Bool_t reset=kTRUE;
	while ((obj = TGo4Analysis::Instance()->NextMatchingObject("*Asym*", "Histograms", reset)))
	{
		reset = kFALSE;
		hist = dynamic_cast<TH1*>(obj);
		if (hist)
		{
			UInt_t NTotalBins = dynamic_cast<TArray*>(obj)->GetSize();
			Double_t scalefactor;
			for (UInt_t i=0; i<NTotalBins; i++)
			{
				scalefactor = TMath::Power(hist->GetBinError(i),2);
				if (scalefactor != 0) // avoid division by zero. If bin error is zero (means also bin content is zero) it will be unchanged
				{
					hist->SetBinContent(i, hist->GetBinContent(i) / scalefactor);
					hist->SetBinError(i, hist->GetBinError(i) / scalefactor);
				}
			}
			std::cout << "**** " << __FILE__ << ": Renormalized asymmetry histogram " << hist->GetName() << std::endl;
		}
	}
}


//----------------------------END OF GO4 SOURCE FILE ---------------------



