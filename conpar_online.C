#include "ConPar.Ch"

Bool_t conpar_online()
{
	// #ifndef __GO4ANAMACRO__
	// cout << "Macro can execute only in analysis" << endl;
	// return kFALSE;
	// #endif

	Double_t x[200], y[200];

	// Set Conditions

	SetWindowCondition("Tdc_veto",0,500000,0,0);

	// Set Parameter

	TRemiHistExportParameter* Par0 = GetParameter<TRemiHistExportParameter> ("Par Auto HistExport","TRemiHistExportParameter");
	if (Par0)
	{
		Par0->useAutoExport = 0;
		Par0->SearchString = "*";
		Par0->AsciiFolder = "hist/";
		Par0->useGnuplot = 0;
		Par0->EpsFolder = "hist/";
	}
	TRemiAcqirisCfdParameter* Par1 = GetParameter<TRemiAcqirisCfdParameter> ("Par Chan 1 Acq TdcCFD","TRemiAcqirisCfdParameter");
	if (Par1)
	{
		Par1->Threshold = 30.000000;
		Par1->Delay = 4.000000;
		Par1->Fraction = 0.500000;
		Par1->Walk = 0.000000;
	}
	TRemiAcqirisCfdParameter* Par2 = GetParameter<TRemiAcqirisCfdParameter> ("Par Chan 2 Acq TdcCFD","TRemiAcqirisCfdParameter");
	if (Par2)
	{
		Par2->Threshold = 30.000000;
		Par2->Delay = 4.000000;
		Par2->Fraction = 0.500000;
		Par2->Walk = 0.000000;
	}
	TRemiAcqirisCfdParameter* Par3 = GetParameter<TRemiAcqirisCfdParameter> ("Par Chan 3 Acq TdcCFD","TRemiAcqirisCfdParameter");
	if (Par3)
	{
		Par3->Threshold = 30.000000;
		Par3->Delay = 4.000000;
		Par3->Fraction = 0.500000;
		Par3->Walk = 0.000000;
	}
	TRemiAcqirisCfdParameter* Par4 = GetParameter<TRemiAcqirisCfdParameter> ("Par Chan 4 Acq TdcCFD","TRemiAcqirisCfdParameter");
	if (Par4)
	{
		Par4->Threshold = 30.000000;
		Par4->Delay = 4.000000;
		Par4->Fraction = 0.500000;
		Par4->Walk = 0.000000;
	}
	TRemiAcqirisCfdParameter* Par5 = GetParameter<TRemiAcqirisCfdParameter> ("Par Chan 9 Acq TdcCFD","TRemiAcqirisCfdParameter");
	if (Par5)
	{
		Par5->Threshold = 30.000000;
		Par5->Delay = 4.000000;
		Par5->Fraction = 0.500000;
		Par5->Walk = 0.000000;
	}
	TRemiAcqirisSingleShotParameter* Par6 = GetParameter<TRemiAcqirisSingleShotParameter> ("Par SingleShot","TRemiAcqirisSingleShotParameter");
	if (Par6)
	{
		Par6->NumMinibunches = 30;
		Par6->MinibunchDistance = 5014.000000;
		Par6->Offset = 0.000000;
		Par6->Overlap = 0.000000;
	}
}
