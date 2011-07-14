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
	SetWindowCondition("c_Tof_i1",0,5000,0,0);

	x[0] = 65;	y[0] = 65;
	x[1] = 65;	y[1] = 65;
	x[2] = 65;	y[2] = 65;
	x[3] = 65;	y[3] = 65;
	x[4] = 65;	y[4] = 65;
	SetPolyCondition("Poly_i1",5,x,y,0,0);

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
	TRemiAcqirisCfdParameter* Par5 = GetParameter<TRemiAcqirisCfdParameter> ("Par Chan 5 Acq TdcCFD","TRemiAcqirisCfdParameter");
	if (Par5)
	{
		Par5->Threshold = 30.000000;
		Par5->Delay = 4.000000;
		Par5->Fraction = 0.500000;
		Par5->Walk = 0.000000;
	}
	TRemiAcqirisCfdParameter* Par6 = GetParameter<TRemiAcqirisCfdParameter> ("Par Chan 6 Acq TdcCFD","TRemiAcqirisCfdParameter");
	if (Par6)
	{
		Par6->Threshold = 30.000000;
		Par6->Delay = 4.000000;
		Par6->Fraction = 0.500000;
		Par6->Walk = 0.000000;
	}
	TRemiAcqirisCfdParameter* Par7 = GetParameter<TRemiAcqirisCfdParameter> ("Par Chan 7 Acq TdcCFD","TRemiAcqirisCfdParameter");
	if (Par7)
	{
		Par7->Threshold = 30.000000;
		Par7->Delay = 4.000000;
		Par7->Fraction = 0.500000;
		Par7->Walk = 0.000000;
	}
	TRemiAcqirisCfdParameter* Par8 = GetParameter<TRemiAcqirisCfdParameter> ("Par Chan 8 Acq TdcCFD","TRemiAcqirisCfdParameter");
	if (Par8)
	{
		Par8->Threshold = 30.000000;
		Par8->Delay = 4.000000;
		Par8->Fraction = 0.500000;
		Par8->Walk = 0.000000;
	}
	TRemiAcqirisCfdParameter* Par9 = GetParameter<TRemiAcqirisCfdParameter> ("Par Chan 9 Acq TdcCFD","TRemiAcqirisCfdParameter");
	if (Par9)
	{
		Par9->Threshold = 40.000000;
		Par9->Delay = 4.000000;
		Par9->Fraction = 0.500000;
		Par9->Walk = 4.000000;
	}
	TRemiAcqirisCfdParameter* Par10 = GetParameter<TRemiAcqirisCfdParameter> ("Par Chan 10 Acq TdcCFD","TRemiAcqirisCfdParameter");
	if (Par10)
	{
		Par10->Threshold = 30.000000;
		Par10->Delay = 4.000000;
		Par10->Fraction = 0.500000;
		Par10->Walk = 0.000000;
	}
	TRemiAcqirisCfdParameter* Par11 = GetParameter<TRemiAcqirisCfdParameter> ("Par Chan 11 Acq TdcCFD","TRemiAcqirisCfdParameter");
	if (Par11)
	{
		Par11->Threshold = 30.000000;
		Par11->Delay = 4.000000;
		Par11->Fraction = 0.500000;
		Par11->Walk = 0.000000;
	}
	TRemiAcqirisCfdParameter* Par12 = GetParameter<TRemiAcqirisCfdParameter> ("Par Chan 12 Acq TdcCFD","TRemiAcqirisCfdParameter");
	if (Par12)
	{
		Par12->Threshold = 30.000000;
		Par12->Delay = 4.000000;
		Par12->Fraction = 0.500000;
		Par12->Walk = 0.000000;
	}
	TRemiAcqirisCfdParameter* Par13 = GetParameter<TRemiAcqirisCfdParameter> ("Par Chan 13 Acq TdcCFD","TRemiAcqirisCfdParameter");
	if (Par13)
	{
		Par13->Threshold = 30.000000;
		Par13->Delay = 4.000000;
		Par13->Fraction = 0.500000;
		Par13->Walk = 0.000000;
	}
	TRemiAcqirisCfdParameter* Par14 = GetParameter<TRemiAcqirisCfdParameter> ("Par Chan 14 Acq TdcCFD","TRemiAcqirisCfdParameter");
	if (Par14)
	{
		Par14->Threshold = 30.000000;
		Par14->Delay = 4.000000;
		Par14->Fraction = 0.500000;
		Par14->Walk = 0.000000;
	}
	TRemiAcqirisCfdParameter* Par15 = GetParameter<TRemiAcqirisCfdParameter> ("Par Chan 15 Acq TdcCFD","TRemiAcqirisCfdParameter");
	if (Par15)
	{
		Par15->Threshold = 30.000000;
		Par15->Delay = 4.000000;
		Par15->Fraction = 0.500000;
		Par15->Walk = 0.000000;
	}
	TRemiAcqirisCfdParameter* Par16 = GetParameter<TRemiAcqirisCfdParameter> ("Par Chan 16 Acq TdcCFD","TRemiAcqirisCfdParameter");
	if (Par16)
	{
		Par16->Threshold = 30.000000;
		Par16->Delay = 4.000000;
		Par16->Fraction = 0.500000;
		Par16->Walk = 0.000000;
	}
	TRemiAcqirisSingleShotParameter* Par17 = GetParameter<TRemiAcqirisSingleShotParameter> ("Par SingleShot","TRemiAcqirisSingleShotParameter");
	if (Par17)
	{
		Par17->NumMinibunches = 30;
		Par17->MinibunchDistance = 4984.600098;
		Par17->Offset = 16000.000000;
		Par17->Overlap = 0.000000;
	}
	TRemiUnpackParameter* Par18 = GetParameter<TRemiUnpackParameter> ("Par unpack global","TRemiUnpackParameter");
	if (Par18)
	{
		Par18->to = 0.000000;
	}
	TRemiDelaylineParameter* Par19 = GetParameter<TRemiDelaylineParameter> ("Par i delayline","TRemiDelaylineParameter");
	if (Par19)
	{
		Par19->scaleX = 1.000000;
		Par19->scaleY = 1.000000;
		Par19->xo = 0.000000;
		Par19->yo = 0.000000;
		Par19->phi = 0.000000;
		Par19->size_raw = 5600.000000;
		Par19->size_mm = 80.000000;
	}
	TRemiDelaylineSortParameter* Par20 = GetParameter<TRemiDelaylineSortParameter> ("Par i sort xi","TRemiDelaylineSortParameter");
	if (Par20)
	{
		Par20->Time1BeforeMcp = 0;
		Par20->Time1AfterMcp = 1000;
		Par20->Time2BeforeMcp = 0;
		Par20->Time2AfterMcp = 1000;
	}
	TRemiDelaylineSortParameter* Par21 = GetParameter<TRemiDelaylineSortParameter> ("Pari sort yi","TRemiDelaylineSortParameter");
	if (Par21)
	{
		Par21->Time1BeforeMcp = 0;
		Par21->Time1AfterMcp = 1000;
		Par21->Time2BeforeMcp = 0;
		Par21->Time2AfterMcp = 1000;
	}
	TRemiDelayParameter* Par22 = GetParameter<TRemiDelayParameter> ("Par Delay","TRemiDelayParameter");
	if (Par22)
	{
		Par22->Fullrange_raw = 1000.000000;
		Par22->Fullrange_fs = 1000.000000;
		Par22->Offset = 0.000000;
	}
}
