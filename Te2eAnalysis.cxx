//---------------------------------------------------------------
//        Go4 Release Package v2.8-0 (build 20800) 
//                      23-Sep-2004
//---------------------------------------------------------------
//	 The GSI Online Offline Object Oriented (Go4) Project
//	 Experiment Data Processing at DVEE department, GSI
//---------------------------------------------------------------
//
//Copyright (C) 2000- Gesellschaft f. Schwerionenforschung, GSI
//                    Planckstr. 1, 64291 Darmstadt, Germany
//Contact:            http://go4.gsi.de
//----------------------------------------------------------------
//This software can be used under the license agreements as stated
//in Go4License.txt file which is part of the distribution.
//----------------------------------------------------------------
#include "Te2eAnalysis.h"

#include "Riostream.h"
#include <time.h>

#include "TH1.h"
#include "TFile.h"

#include "s_filhe_swap.h"
#include "s_bufhe_swap.h"
#include "TGo4Fitter.h"
#include "TGo4FitterEnvelope.h"
#include "TGo4AnalysisStep.h"
#include "Te2eUnpackFact.h"
#include "Te2eAnlFact.h"
#include "Te2eFdcsFact.h"
#include "Te2eParameter.h"
#include "Te2eUnpackEvent.h"
#include "Te2eAnlEvent.h"
#include "Te2eFdcsEvent.h"

#include "Go4EventServer.h"

#include "UserFunction.h"
#include "Te2eHistExport.h"

//#include "THStack.h"

//***********************************************************
Te2eAnalysis::Te2eAnalysis()
: fUserFile(0),fMbsEvent(0),fRawEvent(0),fAnlEvent(0),fFdcsEvent(0)
{
  cout << "Wrong constructor Te2eAnalysis()!" << endl;
}
//***********************************************************
// this constructor is used
Te2eAnalysis::Te2eAnalysis(Text_t * input, Int_t type, Int_t port, Text_t * out1, Text_t * out2, Text_t * out3, Bool_t enable1, Bool_t enable2, Bool_t enable3)
  : fUserFile(0),
    fMbsEvent(0),
    fRawEvent(0),
    fAnlEvent(0),
    fFdcsEvent(0),
    fSize(0),
    fEvents(0),
    fLastEvent(0)
{
// input: input file name (*.lmd)
// out1:  output file name of first analysis step  (*.root)
// out2:  output file name of second analysis step (*.root)
  cout << "**** Te2eAnalysis: Create" << endl;

// Build Histogram Export Object;
  fExport = new Te2eHistExport("Par Auto HistExport");

// the step definitions can be changed in the GUI
// first step definitions:
// the name of the step can be used later to get event objects
// all these parameter objects will be used for the different MBS inputs
  TGo4MbsFileParameter*        mbsfile;
  TGo4MbsTransportParameter*   mbstrans;
  TGo4MbsStreamParameter*      mbsstream;
  TGo4RevServParameter*        mbsrev;
  TGo4MbsEventServerParameter* mbsevent;
  TGo4FileStoreParameter*      store1;
  Te2eUnpackFact*              factory1;
  TGo4AnalysisStep*            step1;
  TGo4FileSourceParameter*     source2;
  TGo4FileStoreParameter*      store2;
  Te2eAnlFact*                 factory2;
  TGo4AnalysisStep*            step2;
  TGo4FileSourceParameter*     source3;
  TGo4FileStoreParameter*      store3;
  Te2eFdcsFact*                 factory3;
  TGo4AnalysisStep*            step3;

  factory1 = new Te2eUnpackFact("UnpackFactory");
  store1   = new TGo4FileStoreParameter(out1);
  switch (type){
  case GO4EV_MBS_FILE:
       mbsfile   = new TGo4MbsFileParameter(input);
       step1     = new TGo4AnalysisStep("Unpack",factory1,mbsfile,store1,0);
       cout << "**** Unpack: Create file input " << input << endl;
       break;
  case GO4EV_MBS_STREAM:
       mbsstream = new TGo4MbsStreamParameter(input);
       step1     = new TGo4AnalysisStep("Unpack",factory1,mbsstream,store1,0);
       cout << "**** Unpack: Create stream input "  << input << endl;
       break;
  case GO4EV_MBS_TRANSPORT:
       mbstrans  = new TGo4MbsTransportParameter(input);
       step1     = new TGo4AnalysisStep("Unpack",factory1,mbstrans,store1,0);
       cout << "**** Unpack: Create transport input " << input  << endl;
       break;
  case GO4EV_MBS_REVSERV:
       mbsrev    = new TGo4RevServParameter(input);
       mbsrev->SetPort(port);
       step1     = new TGo4AnalysisStep("Unpack",factory1,mbsrev,store1,0);
       cout << "**** Unpack: Create remote event server input " << input << " port " << port <<endl;
       break;
  case GO4EV_MBS_EVENTSERVER:
       mbsevent  = new TGo4MbsEventServerParameter(input);
       step1     = new TGo4AnalysisStep("Unpack",factory1,mbsevent,store1,0);
       cout << "**** Unpack: Create mbs event server input "  << input << endl;
       break;
  default:break;
  }
  AddAnalysisStep(step1);

  store1->SetOverwriteMode(kTRUE); // overwrite file
  step1->SetSourceEnabled(kTRUE);
  step1->SetStoreEnabled(enable1);
  step1->SetProcessEnabled(kTRUE);
  step1->SetErrorStopEnabled(kTRUE);

// second step definitions:
// If source is enabled, take output file from step 1 as input.
// otherwise we use output event from step 1 (set in factory)
  factory2 = new Te2eAnlFact("AnalysisFactory");
  source2  = new TGo4FileSourceParameter(out1);
  store2   = new TGo4FileStoreParameter(out2);
  step2    = new TGo4AnalysisStep("Analysis",factory2,source2,store2,0);
  store2->SetOverwriteMode(kTRUE);
  step2->SetSourceEnabled(kFALSE);  // disable file input (output file of step 1)
  step2->SetStoreEnabled(enable2);
  step2->SetProcessEnabled(kTRUE);
  step2->SetErrorStopEnabled(kTRUE);
  AddAnalysisStep(step2);

// third step definitions:
// If source is enabled, take output file from step 2 as input.
// otherwise we use output event from step 2 (set in factory)
  factory3 = new Te2eFdcsFact("FdcsFactory");
  source3  = new TGo4FileSourceParameter(out2);
  store3   = new TGo4FileStoreParameter(out3);
  step3    = new TGo4AnalysisStep("Fdcs",factory3,source3,store3,0);
  store3->SetOverwriteMode(kTRUE);
  step3->SetSourceEnabled(kFALSE);  // disable file input (output file of step 1)
  step3->SetStoreEnabled(enable3);
  step3->SetProcessEnabled(kTRUE);
  step3->SetErrorStopEnabled(kTRUE);
  AddAnalysisStep(step3);



}

//***********************************************************
Te2eAnalysis::~Te2eAnalysis()
{
  cout << "**** Te2eAnalysis: Delete" << endl;
}
//***********************************************************

//-----------------------------------------------------------
Int_t Te2eAnalysis::UserPreLoop()
{
  cout << "**** Te2eAnalysis: PreLoop" << endl;
   // we update the pointers to the current event structures here:
   fMbsEvent = dynamic_cast<TGo4MbsEvent*>    (GetInputEvent("Unpack"));   // of step "Unpack"
   fRawEvent = dynamic_cast<Te2eUnpackEvent*> (GetOutputEvent("Unpack"));
   fAnlEvent = dynamic_cast<Te2eAnlEvent*>    (GetOutputEvent("Analysis"));
   fFdcsEvent = dynamic_cast<Te2eFdcsEvent*>   (GetOutputEvent("Fdcs"));
   fEvents=0;
   fLastEvent=0;

   
   // create histogram for UserEventFunc
   // At this point, the histogram has been restored from autosave file if any.
  fSize=(TH1D*)GetHistogram("Eventsize");
  if(fSize==0)
    { // no autosave read, create new and register
      fSize = new TH1D ("Eventsize", "Event size [b]",160,1,160);
      AddHistogram(fSize);
    }
  // we use a fitter envelope parameters to exchange fit results:

   return 0;
}
//-----------------------------------------------------------
Int_t Te2eAnalysis::UserPostLoop()
{
  cout << "**** Te2eAnalysis: PostLoop" << endl;
  cout << "Last event: " << fLastEvent << " Total events: " << fEvents << endl;
  if(fMbsEvent)
    {
      // we can check some properties of last event here:
      //fMbsEvent->PrintEvent(); // header and data content

      // fileheader structure:
      s_filhe* fileheader=fMbsEvent->GetMbsSourceHeader();
      if(fileheader)
         {
           cout <<"\nInput file was: "<<fileheader->filhe_file << endl;
           cout <<"Tapelabel:\t" << fileheader->filhe_label<<endl;
           cout <<"UserName:\t" << fileheader->filhe_user<<endl;
           cout <<"RunID:\t" << fileheader->filhe_run<<endl;
           cout <<"\tExplanation: "<<fileheader->filhe_exp <<endl;
           cout <<"\tComments: "<<endl;
           Int_t numlines=fileheader->filhe_lines;
           for(Int_t i=0; i<numlines;++i)
            {
               cout<<"\t\t"<<fileheader->s_strings[i].string << endl;
            }
         }

      // mbs buffer header structure:
      s_bufhe* bufheader=fMbsEvent->GetMbsBufferHeader();
      if(bufheader)
         {
            cout <<"Last Buffer:"<<endl;
            cout <<"\tNumber: "<<bufheader->l_buf << endl;
            cout <<"\tTime: "<<ctime((const time_t*) &(bufheader->l_time[0]));
            cout << "\t\t\t + "<<bufheader->l_time[1] << " �s"<<endl;
         }


    }

// Export Histograms
    fExport->AutoExport();
//	fExport->SingleExportAscii(fTr, "hist/");
//	fExport->SingleExportGnuplot(fTr, "hist/Tr.dat", "hist/");

////////////////////////////////////////////////
// Uncomment this if you want to perform a fit
// each time analysis stops:
////////// first fitter:
//  if(fFitEnvSize)
//     {
//         cout <<"Fitting event size..." << endl;
//         TGo4Fitter* fitter=fFitEnvSize->GetFitter();
//         if(fitter)
//         {
//            //cout <<"Fitter setting histogram and fitting..." << endl;
//            fitter->SetObject("data1", fSize, kFALSE);
//            fitter->DoActions();
//            fitter->PrintLines();
//         }
//     }
////////////////////////////////////////////////
// second fitter:
//   if(fFitEnvSpectrum)
//     {
//         cout <<"Fitting sum spectrum..." << endl;
//         TGo4Fitter* fitter=fFitEnvSpectrum->GetFitter();
//         if(fitter)
//         {
//            //cout <<"Fitter setting histogram and fitting..." << endl;
//            TH1* his=GetHistogram("Sum2");
//            fitter->SetObject("spectrum", his, kFALSE);
//            fitter->DoActions();
//            fitter->PrintLines();
//         }
//     }
//////////////////////////////////////////////


//////////////////////////////////////////////////////
//////// This section is example how to store objects together with events tree:
//   cout <<"Storing parameter fPar to Unpack:" << endl;
//   StoreParameter("Unpack",fPar);
//   cout <<"Storing parameter fPar to Analysis:" << endl;
//   StoreParameter("Analysis",fPar);
//   if(fFitEnvSpectrum)
//     {
//         cout <<"Storing fitter"<<fFitEnvSpectrum->GetName() <<" to analysis" << endl;
//         TGo4Fitter* fitter=fFitEnvSpectrum->GetFitter();
//         StoreFitter("Analysis",fitter);
//     }
//
//   TGo4Condition* winar=GetAnalysisCondition("winconar");
//   if(winar)
//      {
//         cout <<"Storing condition"<< winar->GetName()<<"to analysis" << endl;
//         StoreCondition("Analysis",winar);
//      }
//   cout <<"Storing all conditions to unpack." << endl;
//   StoreFolder("Unpack","Conditions");
//////////////////////////////////////////////////////////////////////

   fMbsEvent = 0; // reset to avoid invalid pointer if analysis is changed in between
   fRawEvent = 0;
   fAnlEvent = 0;
   fFdcsEvent = 0;
   fEvents=0;
   return 0;
}

//-----------------------------------------------------------
Int_t Te2eAnalysis::UserEventFunc()
{
//// This function is called once for each event.
   Int_t value = 0;
   Int_t count = 0;

   if(fMbsEvent) value = fMbsEvent->GetDlen()/2+2; // total longwords
   fSize->Fill(value); // fill histogram
   fEvents++;
   if(fEvents == 1 || IsNewInputFile()) {
      if(fMbsEvent) {
         count=fMbsEvent->GetCount();
         cout << "\nFirst event #: " << count  << endl;
         s_bufhe* bufheader=fMbsEvent->GetMbsBufferHeader();
         if(bufheader) {
            cout <<"First Buffer:"<<endl;
            cout <<"\tNumber: "<<bufheader->l_buf << endl;
            cout <<"\tTime: "<<ctime((const time_t*) &(bufheader->l_time[0]));
            cout << "\t\t\t + "<<bufheader->l_time[1] << " �s"<<endl;
         }
   // Search for Makros to be executed before the reading Datafile
      s_filhe* fileheader=fMbsEvent->GetMbsSourceHeader();
      if(fileheader)
         {

           string filename;
           cout <<"\nInput file is: "<< fileheader->filhe_file << endl;
	   fFunction = new UserFunction();
	   filename = "par/"+fFunction->Stripper((string)fileheader->filhe_file);
	   cout << "Looking for makro " << filename  << endl;
	   
	   if(fFunction->CheckMakro(filename))
	   {   
		   cout << "outname\t\t" << filename << endl;
		   cout << "Makro " << filename << "found" << endl;
		   filename=".x "+filename;
		   const char *command=filename.c_str();
		   gROOT->ProcessLine(command);
	    }
	 }

      }
      SetNewInputFile(kFALSE); // we have to reset the newfile flag
   }
   fLastEvent = count;
   return 0;
}

// Wrapper method for Export Histogram object
Te2eHistExport* Te2eAnalysis::ExportHistograms()
{
	return fExport;
}

void Te2eAnalysis::Test()
{
	cout << "Test\n";
}

//----------------------------END OF GO4 SOURCE FILE ---------------------


//----------------------------END OF GO4 SOURCE FILE ---------------------

