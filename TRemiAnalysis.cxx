//---------------------------------------------------------------
//        Go4 Release Package v4.00-02 (build 40002)
//                      13-May-2008
//---------------------------------------------------------------
//   The GSI Online Offline Object Oriented (Go4) Project
//   Experiment Data Processing at EE department, GSI
//---------------------------------------------------------------
//
//Copyright (C) 2000- Gesellschaft f. Schwerionenforschung, GSI
//                    Planckstr. 1, 64291 Darmstadt, Germany
//Contact:            http://go4.gsi.de
//----------------------------------------------------------------
//This software can be used under the license agreements as stated
//in Go4License.txt file which is part of the distribution.
//----------------------------------------------------------------
#include "TRemiAnalysis.h"

#include "Riostream.h"

#include "TCanvas.h"
#include "TH1.h"
#include "TFile.h"

#include "Go4EventServer.h"
#include "TGo4AnalysisStep.h"

#include "TRemiFdcsEvent.h"
#include "TRemiAnlEvent.h"
#include "TRemiRawEvent.h"
#include "TGo4StepFactory.h"

//***********************************************************
TRemiAnalysis::TRemiAnalysis() :
	TGo4Analysis(),
	fUserFile(0),
	fRawEvent(0),
	fAnlEvent(0),
	fFdcsEvent(0)
{
  cout << "Wrong constructor TRemiAnalysis()!" << endl;
}
//***********************************************************
// this constructor is used
TRemiAnalysis::TRemiAnalysis(int argc, char** argv) :
	TGo4Analysis(argc, argv),
	fUserFile(0),
    fRawEvent(0),
    fAnlEvent(0),
	fFdcsEvent(0),
    fSize(0),
    fEvents(0),
    fLastEvent(0)
{

  cout << "**** TRemiAnalysis: Create" << endl;
  
//***********************************************************
// the step definitions can be changed in the GUI


  // ----------------------------------------------------------------------------------------
  // Input step for custom ASCII source
  // ----------------------------------------------------------------------------------------
  TGo4StepFactory*	factory1 = new TGo4StepFactory("Anl-factory");
  
  factory1->DefUserEventSource("TRemiEventSource");
  factory1->DefInputEvent("RawEvent","TRemiRawEvent");
  factory1->DefEventProcessor("AnlProc","TRemiAnlProc");
  factory1->DefOutputEvent("AnlEvent","TRemiAnlEvent");
  
  TGo4UserSourceParameter*	source1  = new TGo4UserSourceParameter("datafile.dat");
  TGo4FileStoreParameter* 	store1   = new TGo4FileStoreParameter(Form("%sOutput", argv[0]));
  TGo4AnalysisStep*			step1    = new TGo4AnalysisStep("Anl",factory1,source1,store1,0);
  
  step1->SetSourceEnabled(kTRUE);
  step1->SetStoreEnabled(kFALSE);
  step1->SetProcessEnabled(kTRUE);
  step1->SetErrorStopEnabled(kTRUE);
  AddAnalysisStep(step1);
  
  // ----------------------------------------------------------------------------------------
  // Fdcs step - gets input from previous step
  // ----------------------------------------------------------------------------------------
  TGo4StepFactory* 	factory2 = new TGo4StepFactory("Fdcs-Factory");
  
  factory2->DefInputEvent("AnlEvent","TRemiAnlEvent");
  factory2->DefEventProcessor("FdcsProc","TRemiFdcsProc");
  factory2->DefOutputEvent("FdcsEvent","TRemiFdcsEvent");
  
  TGo4AnalysisStep*	step2 = new TGo4AnalysisStep("Fdcs",factory2,0,0,0);
  
  step2->SetSourceEnabled(kFALSE);
  step2->SetStoreEnabled(kFALSE);
  step2->SetProcessEnabled(kTRUE);
  step2->SetErrorStopEnabled(kTRUE);
  AddAnalysisStep(step2);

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
   fRawEvent = dynamic_cast<TRemiRawEvent*>	(GetInputEvent("Anl"));   // of step "Anl"
   fAnlEvent = dynamic_cast<TRemiAnlEvent*>	(GetOutputEvent("Anl"));
   fFdcsEvent = dynamic_cast<TRemiFdcsEvent*> (GetOutputEvent("Fdcs"));
   fEvents=0;
   fLastEvent=0;

   // create histogram for UserEventFunc
   // At this point, the histogram has been restored from autosave file if any.
  fSize=(TH1D*)GetHistogram("Eventsize");
  if(fSize==0)
    { // no autosave read, create new and register
      fSize = new TH1D ("Eventsize", "Read columns",160,1,160);
      AddHistogram(fSize);
    }
  //ClearObjects("Histograms"); // reset all histograms to 0 before run
                              // name specifies folder to clear
   return 0;
}
//-----------------------------------------------------------
Int_t TRemiAnalysis::UserPostLoop()
{
  cout << "**** TRemiAnalysis: PostLoop" << endl;
  cout << " Total events: " << fEvents << endl;
  TCanvas* can=GetCanvas("TestCanvas");
  TH1* hx=GetHistogram("Xfinal");
  TH1* hy=GetHistogram("Yfinal");
  TH1* hvx=GetHistogram("Vxfinal");
  TH1* hvy=GetHistogram("Vyfinal");
  if(can)
    {
      can->cd(1);
      if(hx) hx->Draw();
      can->cd(2);
      if(hy) hy->Draw();
      can->cd(3);
      if(hvx) hvx->Draw();
      can->cd(4);
      if(hvy) hvy->Draw();
    }


   fAnlEvent = 0; // reset to avoid invalid pointer if analysis is changed in between
   fRawEvent = 0;
   fFdcsEvent = 0;
   fEvents=0;
   return 0;
}

//-----------------------------------------------------------
Int_t TRemiAnalysis::UserEventFunc()
{
//// This function is called once for each event.
   Int_t value=0;
   if(fRawEvent) value = fRawEvent->GetColumns();
   fSize->Fill(value); // fill histogram
   fEvents++;
   return 0;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------
