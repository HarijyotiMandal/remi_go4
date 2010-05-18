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
#include "TRemiAnalysis.h"

#include "Riostream.h"
#include <time.h>

#include "TH1.h"
#include "TFile.h"

#include "s_filhe_swap.h"
#include "s_bufhe_swap.h"
#include "TGo4Fitter.h"
#include "TGo4FitterEnvelope.h"
#include "TGo4AnalysisStep.h"
#include "Go4EventServer.h"

#include "TRemiUnpackFact.h"
#include "TRemiUnpackEvent.h"

//#include "THStack.h"

//***********************************************************
TRemiAnalysis::TRemiAnalysis()
: fUserFile(0),fMbsEvent(0),fUnpackEvent(0)
{
  cout << "Wrong constructor TRemiAnalysis()!" << endl;
}
//***********************************************************
// this constructor is used
TRemiAnalysis::TRemiAnalysis(Text_t * input, Int_t type, Int_t port, Text_t * out1, Text_t * out2, Text_t * out3, Bool_t enable1, Bool_t enable2, Bool_t enable3)
  : fUserFile(0),
    fMbsEvent(0),
    fUnpackEvent(0),
    fSize(0),
    fEvents(0),
    fLastEvent(0)
{
	// input: input file name (*.lmd)
	// out1:  output file name of first analysis step  (*.root)
	// out2:  output file name of second analysis step (*.root)
	cout << "**** TRemiAnalysis: Create" << endl;
	
	
	// Build Histogram Export Object;
	fExport = new TRemiHistExport("Par Auto HistExport");
	
	// the step definitions can be changed in the GUI
	// first step definitions:
	// the name of the step can be used later to get event objects
	// all these parameter objects will be used for the different MBS inputs
	TGo4MbsFileParameter*        mbsfile;
	TGo4MbsTransportParameter*   mbstrans;
	TGo4MbsStreamParameter*      mbsstream;
	TGo4RevServParameter*        mbsrev;
	TGo4MbsRandomParameter*			 mbsrnd;
	TGo4MbsEventServerParameter* mbsevent;
	TGo4FileStoreParameter*      store1;
	TRemiUnpackFact*              factory1;
	TGo4AnalysisStep*            step1;
	
	factory1 = new TRemiUnpackFact("UnpackFactory");
	store1   = new TGo4FileStoreParameter(out1);
	switch (type)
	{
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
		case GO4EV_MBS_RANDOM:
			mbsrnd  = new TGo4MbsRandomParameter(input);
			step1     = new TGo4AnalysisStep("Unpack",factory1,mbsrnd,store1,0);
			cout << "**** Unpack: Create mbs random input "  << input << endl;
			break;
		default:break;
	}
	AddAnalysisStep(step1);
	
	store1->SetOverwriteMode(kTRUE); // overwrite file
	step1->SetSourceEnabled(kTRUE);
	step1->SetStoreEnabled(enable1);
	step1->SetProcessEnabled(kTRUE);
	step1->SetErrorStopEnabled(kTRUE);
	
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
	fMbsEvent = dynamic_cast<TGo4MbsEvent*>    (GetInputEvent("Unpack"));   // of step "Unpack"
	fUnpackEvent = dynamic_cast<TRemiUnpackEvent*> (GetOutputEvent("Unpack"));
	fEvents=0;
	fLastEvent=0;
	
	// create histogram for UserEventFunc
	fSize = MakeH1<TH1D> ("Eventsize", "Event size [b]",160,1,160);
	
	return 0;
}
//-----------------------------------------------------------
Int_t TRemiAnalysis::UserPostLoop()
{
	cout << "**** TRemiAnalysis: PostLoop" << endl;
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
				cout<<"\t\t"<<fileheader->s_strings[i].string << endl;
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


   fMbsEvent = 0; // reset to avoid invalid pointer if analysis is changed in between
   fUnpackEvent = 0;
   fEvents=0;
   return 0;
}

//-----------------------------------------------------------
Int_t TRemiAnalysis::UserEventFunc()
{
//// This function is called once for each event.
	Int_t value = 0;
	Int_t count = 0;
	
	if(fMbsEvent) value = fMbsEvent->GetDlen()/2+2; // total longwords
	fSize->Fill(value); // fill histogram
	fEvents++;
	if(fEvents == 1 || IsNewInputFile()) 
	{
		if(fMbsEvent) 
		{
			count=fMbsEvent->GetCount();
			cout << "\nFirst event #: " << count  << endl;
			s_bufhe* bufheader=fMbsEvent->GetMbsBufferHeader();
			if(bufheader) 
			{
				cout <<"First Buffer:"<<endl;
				cout <<"\tNumber: "<<bufheader->l_buf << endl;
				cout <<"\tTime: "<<ctime((const time_t*) &(bufheader->l_time[0]));
				cout << "\t\t\t + "<<bufheader->l_time[1] << " �s"<<endl;
			}
	// Search for Makros to be executed before the reading Datafile
			s_filhe* fileheader=fMbsEvent->GetMbsSourceHeader();
			if(fileheader)
			{
				TString filename = (TString)fileheader->filhe_file;
				cout <<"\nInput file is: "<< filename << endl;
				Int_t a=-1,b;
				do
				{
					b = a; // b gets last value of a
					a = filename.Index(".", b + 1); // start searching for next dot starting from last occurence
				}
				while (a != -1);
				filename.Resize(b); // truncate filename up to the last dot
				filename += ".C";
				cout << "Looking for makro " << filename  << endl;
				ifstream fFile(filename);
				if(fFile) 
				{
					fFile.close();
					cout << "*** TRemiUnpackEvent: Found macro " << filename << endl;
					TString command = ".x " + filename;
					gROOT->ProcessLine(command);
				}
			}
		}
		SetNewInputFile(kFALSE); // we have to reset the newfile flag
	}
	fLastEvent = count;
	return 0;
}
//----------------------------END OF GO4 SOURCE FILE ---------------------


//----------------------------END OF GO4 SOURCE FILE ---------------------

