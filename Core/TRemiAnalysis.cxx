//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		This is the main analysis class were the individual steps are defined
//----------------------------------------------------------------
#include "TRemiAnalysis.h"

#include "HistExport/TRemiHistExport.h"
#include "Rolling/TRemiRollingRatio.h"
#include "Rolling/TRemiRollingValue.h"
#include "../EventElement/TRemiCalcEvent.h"
#include "../EventElement/TRemiFinishEvent.h"
#include "../EventElement/TRemiUnpackEvent.h"
#include "../EventElement/TSQSRemiRawEvent.h"
#include "Extern/ConfigFile.h"

#include "TGo4AnalysisStep.h"
#include "TGo4StepFactory.h"
#include "Go4EventServer.h"
#include "TGo4ShapedCond.h"

#include "TH1D.h"
#include "TString.h"
#include "Riostream.h"


//***********************************************************
TRemiAnalysis::TRemiAnalysis() :
	TGo4Analysis(),
	TRemiIncludeFunctions(),
	fUserFile(0),
	fRawEvent(0),
	fUnpackEvent(0),
	fCalcEvent(0),
	fFinishEvent(0)
{
	cout << "Wrong constructor TRemiAnalysis()!" << endl;
}
//***********************************************************
// this constructor is used
TRemiAnalysis::TRemiAnalysis(int argc, char** argv) :
	TGo4Analysis(argc, argv),
	TRemiIncludeFunctions(),
	fUserFile(0),
	fRawEvent(0),
	fUnpackEvent(0),
	fCalcEvent(0),
	fFinishEvent(0),
	fSize(0),
	fEvents(0),
	fLastEvent(0)
{
	cout << "**** TRemiAnalysis: Create" << endl;

	// Build Histogram Export Object;
	fExport = new TRemiHistExport("Par Auto HistExport");

	// Create Rolling Ratio and Value
	fRollingRatio = new TRemiRollingRatio();
	fRollingValue = new TRemiRollingValue();

	// Add an unbound circular FreeShapeCondition for drawing circles onto arbitrary histograms
	fCircleCond = MakeCircleCond("CircleCondition", 24, 300, 200, 100, "");

	// Read from config file which Extract step is used
	fConfigFile = new ConfigFile(MAINCONFIG);
	// ----------------------------------------------------------------------------------------
	// Unpack step
	// ----------------------------------------------------------------------------------------
	TGo4StepFactory*	factory1 = new TGo4StepFactory("UnpackFactory");

	factory1->DefUserEventSource("TRemiUnpackEventSourceSQS");
	factory1->DefInputEvent("ExtractEvent","TSQSRemiRawEvent");
	factory1->DefEventProcessor("UnpackProc","TRemiUnpackProc");
	factory1->DefOutputEvent("UnpackEvent","TRemiUnpackEvent");

	TGo4AnalysisStep* step1 = new TGo4AnalysisStep("Unpack",factory1,0,0,0);

	step1->SetSourceEnabled(kTRUE);
	step1->SetStoreEnabled(kFALSE);
	step1->SetProcessEnabled(kTRUE);
	step1->SetErrorStopEnabled(kTRUE);
	AddAnalysisStep(step1);

	// ----------------------------------------------------------------------------------------
// Calc step - gets input from Unpack step
// ----------------------------------------------------------------------------------------
	TGo4StepFactory* factory2 = new TGo4StepFactory("CalcFactory");

	factory2->DefInputEvent("UnpackEvent","TRemiUnpackEvent");
	factory2->DefEventProcessor("CalcProc","TRemiCalcProc");
	factory2->DefOutputEvent("CalcEvent","TRemiCalcEvent");

	TGo4AnalysisStep* step2 = new TGo4AnalysisStep("Calc",factory2,0,0,0);

	step2->SetSourceEnabled(kFALSE);
	step2->SetStoreEnabled(kFALSE);
	step2->SetProcessEnabled(kTRUE);
	step2->SetErrorStopEnabled(kTRUE);
	AddAnalysisStep(step2);


// ----------------------------------------------------------------------------------------
// Finish step - gets input from Calc step
// ----------------------------------------------------------------------------------------
	TGo4StepFactory* factory3 = new TGo4StepFactory("FinishFactory");

	factory3->DefInputEvent("CalcEvent","TRemiCalcEvent");
	factory3->DefEventProcessor("FinishProc","TRemiFinishProc");
	factory3->DefOutputEvent("FinishEvent","TRemiFinishEvent");

	TGo4AnalysisStep* step3 = new TGo4AnalysisStep("Finish",factory3,0,0,0);

	step3->SetSourceEnabled(kFALSE);
	step3->SetStoreEnabled(kFALSE);
	step3->SetProcessEnabled(kFALSE);
	step3->SetErrorStopEnabled(kTRUE);
	AddAnalysisStep(step3);

}

//***********************************************************
TRemiAnalysis::~TRemiAnalysis()
{
	cout << "**** TRemiAnalysis: Delete" << endl;

	delete fExport;
	delete fRollingRatio;
	delete fRollingValue;
	delete fConfigFile;
}
//***********************************************************

//-----------------------------------------------------------
Int_t TRemiAnalysis::UserPreLoop()
{
	cout << "**** TRemiAnalysis: PreLoop" << endl;
	fRawEvent = dynamic_cast<TSQSRemiRawEvent*> (GetInputEvent("Unpack"));
	fUnpackEvent = dynamic_cast<TRemiUnpackEvent*> (GetInputEvent("Calc"));
	fCalcEvent = dynamic_cast<TRemiCalcEvent*>    (GetInputEvent("Finish"));
	fFinishEvent = dynamic_cast<TRemiFinishEvent*>   (GetOutputEvent("Finish"));
	
	// Check for Parameter macros when reading Root files
	if (fUnpackEvent)
		fUnpackEvent->CheckForParameterMacro();
	if (fCalcEvent)
		fCalcEvent->CheckForParameterMacro();
	
	fEvents=0;
	fLastEvent=0;

	// create histogram for UserEventFunc
	fSize = MakeH1<TH1D> ("Eventsize", "Event size [b]",160,1,160);

	// Load Root Macros
	gROOT->ProcessLine(".L Core/Macros/ExportSettings.C");
	gROOT->ProcessLine(".L Core/Macros/ExportHist.C");
	gROOT->ProcessLine(".L Core/Macros/GenericMacros.C");
	gROOT->ProcessLine(".L Core/Macros/PrintCondition.C");

	// To enable or disable the execution of conpar_online.C
	// use the corresponding switch in the cMain.conf
	if (fConfigFile->read("use_conpar_online", false))
	{
		gROOT->ProcessLine(".x conpar_online.C()");
		std::cout << "**** TRemiAnalysis: conpar_online macro read!" << std::endl;
	}

	return 0;
}
//-----------------------------------------------------------
Int_t TRemiAnalysis::UserPostLoop()
{
	cout << "**** TRemiAnalysis: PostLoop" << endl;
	cout << "Last event: " << fLastEvent << " Total events: " << fEvents << endl;

	// Export Histograms
	fExport->AutoExport();

	// Automatically export conditions and parameters to a script file
	gROOT->ProcessLine(".x Core/Macros/ExportSettings.C(\"conpar_online_auto\", \"conpar_backups\", kFALSE)");

	fRawEvent = 0;
	fUnpackEvent = 0;
	fCalcEvent = 0;
	fFinishEvent = 0;
	fEvents=0;
	return 0;
}

//-----------------------------------------------------------
Int_t TRemiAnalysis::UserEventFunc()
{
//// This function is called once for each event.
	Int_t value = 0;
	Int_t count = 0;

	fSize->Fill(value); // fill histogram
	fEvents++;
	if(fEvents == 1 || IsNewInputFile())
	{
		SetNewInputFile(kFALSE); // we have to reset the newfile flag
	}

	fRollingRatio->Update();
	fRollingValue->Update();

	fLastEvent = count;
	return 0;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------


