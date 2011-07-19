#include "ConPar.Ch"

Bool_t conpar_online()
{
	// #ifndef __GO4ANAMACRO__
	// cout << "Macro can execute only in analysis" << endl;
	// return kFALSE;
	// #endif

	Double_t x[200], y[200];

	// Set Conditions

	SetWindowCondition("Tdc_veto",5815.38,20899,0,0);
	SetWindowCondition("c_tstart",0,2.2e+06,0,0);
	SetWindowCondition("c_Tof_i_all",0,5000,0,0);
	SetWindowCondition("c_Tsum_xi",13193.2,14958.3,0,0);
	SetWindowCondition("c_Tsum_yi",13129,14027.6,0,0);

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
		Par1->Threshold = 26.000000;
		Par1->Delay = 4.000000;
		Par1->Fraction = 0.500000;
		Par1->Walk = 0.000000;
	}
	TRemiAcqirisCfdParameter* Par2 = GetParameter<TRemiAcqirisCfdParameter> ("Par Chan 2 Acq TdcCFD","TRemiAcqirisCfdParameter");
	if (Par2)
	{
		Par2->Threshold = 26.000000;
		Par2->Delay = 4.000000;
		Par2->Fraction = 0.500000;
		Par2->Walk = 0.000000;
	}
	TRemiAcqirisCfdParameter* Par3 = GetParameter<TRemiAcqirisCfdParameter> ("Par Chan 3 Acq TdcCFD","TRemiAcqirisCfdParameter");
	if (Par3)
	{
		Par3->Threshold = 26.000000;
		Par3->Delay = 4.000000;
		Par3->Fraction = 0.500000;
		Par3->Walk = 0.000000;
	}
	TRemiAcqirisCfdParameter* Par4 = GetParameter<TRemiAcqirisCfdParameter> ("Par Chan 4 Acq TdcCFD","TRemiAcqirisCfdParameter");
	if (Par4)
	{
		Par4->Threshold = 26.000000;
		Par4->Delay = 4.000000;
		Par4->Fraction = 0.500000;
		Par4->Walk = 0.000000;
	}
	TRemiAcqirisCfdParameter* Par5 = GetParameter<TRemiAcqirisCfdParameter> ("Par Chan 9 Acq TdcCFD","TRemiAcqirisCfdParameter");
	if (Par5)
	{
		Par5->Threshold = 40.000000;
		Par5->Delay = 4.000000;
		Par5->Fraction = 0.500000;
		Par5->Walk = 4.000000;
	}
	TRemiAcqirisSingleShotParameter* Par6 = GetParameter<TRemiAcqirisSingleShotParameter> ("Par SingleShot","TRemiAcqirisSingleShotParameter");
	if (Par6)
	{
		Par6->NumMinibunches = 30;
		Par6->MinibunchDistance = 4984.600098;
		Par6->Offset = 16000.000000;
		Par6->Overlap = 0.000000;
	}
	TRemiUnpackParameter* Par7 = GetParameter<TRemiUnpackParameter> ("Par unpack global","TRemiUnpackParameter");
	if (Par7)
	{
		Par7->to = 0.000000;
	}
	TRemiDelaylineParameter* Par8 = GetParameter<TRemiDelaylineParameter> ("Par i delayline","TRemiDelaylineParameter");
	if (Par8)
	{
		Par8->scaleX = 1.000000;
		Par8->scaleY = 1.000000;
		Par8->xo = 0.000000;
		Par8->yo = 0.000000;
		Par8->phi = 0.000000;
		Par8->size_raw = 5600.000000;
		Par8->size_mm = 80.000000;
	}
	TRemiDelaylineSortParameter* Par9 = GetParameter<TRemiDelaylineSortParameter> ("Par i sort xi","TRemiDelaylineSortParameter");
	if (Par9)
	{
		Par9->Time1BeforeMcp = 0;
		Par9->Time1AfterMcp = 9000;
		Par9->Time2BeforeMcp = 0;
		Par9->Time2AfterMcp = 9000;
	}
	TRemiDelaylineSortParameter* Par10 = GetParameter<TRemiDelaylineSortParameter> ("Pari sort yi","TRemiDelaylineSortParameter");
	if (Par10)
	{
		Par10->Time1BeforeMcp = 0;
		Par10->Time1AfterMcp = 9000;
		Par10->Time2BeforeMcp = 0;
		Par10->Time2AfterMcp = 9000;
	}
	TRemiDelayParameter* Par11 = GetParameter<TRemiDelayParameter> ("Par Delay","TRemiDelayParameter");
	if (Par11)
	{
		Par11->Fullrange_raw = 1000.000000;
		Par11->Fullrange_fs = 1000.000000;
		Par11->Offset = 0.000000;
	}
}
