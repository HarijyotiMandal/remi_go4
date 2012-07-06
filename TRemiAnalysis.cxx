//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This is the main analysis class were the individual steps are defined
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
#include "TGo4StepFactory.h"
#include "Go4EventServer.h"

//#include "THStack.h"

//***********************************************************
TRemiAnalysis::TRemiAnalysis() :
		TGo4Analysis(),
		fUserFile(0),
		fMbsEvent(0),
		fUnpackEvent(0),
		fCalcEvent(0),
		fFdcsEvent(0)
{
  cout << "Wrong constructor TRemiAnalysis()!" << endl;
}
//***********************************************************
// this constructor is used
TRemiAnalysis::TRemiAnalysis(int argc, char** argv) :
		TGo4Analysis(argc, argv),
		fUserFile(0),
    fMbsEvent(0),
    fUnpackEvent(0),
    fCalcEvent(0),
    fFdcsEvent(0),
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

// ----------------------------------------------------------------------------------------
// Unpack step
// ----------------------------------------------------------------------------------------
	TGo4StepFactory*	factory0 = new TGo4StepFactory("UnpackFactory");
	
	//factory0->DefInputEvent("ExtractEvent","TRemiExtractEvent");
	factory0->DefEventProcessor("UnpackProc","TRemiUnpackProc");
	factory0->DefOutputEvent("UnpackEvent","TRemiUnpackEvent");
	
	TGo4MbsFileParameter* source0 = new TGo4MbsFileParameter();
	TGo4AnalysisStep* step0 = new TGo4AnalysisStep("Unpack",factory0,source0,0,0);
	
	step0->SetSourceEnabled(kTRUE);
	step0->SetStoreEnabled(kFALSE);
	step0->SetProcessEnabled(kTRUE);
	step0->SetErrorStopEnabled(kTRUE);
	AddAnalysisStep(step0);
	
// ----------------------------------------------------------------------------------------
// Calc step - gets input from Unpack step
// ----------------------------------------------------------------------------------------
	TGo4StepFactory* factory1 = new TGo4StepFactory("CalcFactory");
	
	factory1->DefInputEvent("UnpackEvent","TRemiUnpackEvent");
	factory1->DefEventProcessor("CalcProc","TRemiCalcProc");
	factory1->DefOutputEvent("CalcEvent","TRemiCalcEvent");
	
	TGo4AnalysisStep* step1 = new TGo4AnalysisStep("Calc",factory1,0,0,0);
	
	step1->SetSourceEnabled(kFALSE);
	step1->SetStoreEnabled(kFALSE);
	step1->SetProcessEnabled(kTRUE);
	step1->SetErrorStopEnabled(kTRUE);
	AddAnalysisStep(step1);
	
// ----------------------------------------------------------------------------------------
// Fdcs step - gets input from Calc step
// ----------------------------------------------------------------------------------------
	TGo4StepFactory* factory2 = new TGo4StepFactory("FdcsFactory");
	
	factory2->DefInputEvent("CalcEvent","TRemiCalcEvent");
	factory2->DefEventProcessor("FdcsProc","TRemiFdcsProc");
	factory2->DefOutputEvent("FdcsEvent","TRemiFdcsEvent");
	
	TGo4AnalysisStep* step2 = new TGo4AnalysisStep("Fdcs",factory2,0,0,0);
	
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
	fMbsEvent = dynamic_cast<TGo4MbsEvent*> (GetInputEvent("Unpack"));   // of step "Unpack"
	fUnpackEvent = dynamic_cast<TRemiUnpackEvent*> (GetInputEvent("Calc"));
	fCalcEvent = dynamic_cast<TRemiCalcEvent*> (GetInputEvent("Fdcs"));
	fFdcsEvent = dynamic_cast<TRemiFdcsEvent*> (GetOutputEvent("Fdcs"));
	// check for event source and run pre-existing macros
	if(fUnpackEvent)
		fUnpackEvent->CheckMacro();
	if(fCalcEvent)
		fCalcEvent->CheckMacro();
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
			cout << "\t\t\t + "<<bufheader->l_time[1] << " µs"<<endl;
		}
	
	}
	
	// Export Histograms
	fExport->AutoExport();

	fMbsEvent = 0; // reset to avoid invalid pointer if analysis is changed in between
	fUnpackEvent = 0;
	fCalcEvent = 0;
	fFdcsEvent = 0;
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
				cout << "\t\t\t + "<<bufheader->l_time[1] << " µs"<<endl;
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

