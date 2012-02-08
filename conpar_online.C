#include "ConPar.Ch"

Bool_t conpar_online()
{
	// #ifndef __GO4ANAMACRO__
	// cout << "Macro can execute only in analysis" << endl;
	// return kFALSE;
	// #endif

	Double_t x[200], y[200];

	// Set Conditions

	SetWindowCondition("c_tstart",0,2.2e+06,0,0);
	SetWindowCondition("c_Tof_e1",0,1000,0,0);

	x[0] = -41;	y[0] = -41;
	x[1] = -41;	y[1] = 41;
	x[2] = 41;	y[2] = 41;
	x[3] = 41;	y[3] = -41;
	x[4] = -41;	y[4] = -41;
	SetPolyCondition("Poly_e1",5,x,y,0,0);

	SetWindowCondition("c_Rad_e1",0,40,0,0);
	SetWindowCondition("c_Tsum_xe",0,10000,0,0);
	SetWindowCondition("c_Tsum_ye",0,10000,0,0);
	SetWindowCondition("c_Tof_i1",0,50000,0,0);

	x[0] = -41;	y[0] = -41;
	x[1] = -41;	y[1] = 41;
	x[2] = 41;	y[2] = 41;
	x[3] = 41;	y[3] = -41;
	x[4] = -41;	y[4] = -41;
	SetPolyCondition("Poly_i1",5,x,y,0,0);

	SetWindowCondition("c_Tof_i2",0,10000,0,0);

	x[0] = -41;	y[0] = -41;
	x[1] = -41;	y[1] = 41;
	x[2] = 41;	y[2] = 41;
	x[3] = 41;	y[3] = -41;
	x[4] = -41;	y[4] = -41;
	SetPolyCondition("Poly_i2",5,x,y,0,0);

	SetWindowCondition("c_Tsum_xi",0,10000,0,0);
	SetWindowCondition("c_Tsum_yi",0,10000,0,0);
	SetWindowCondition("c_ADC_Delay",0,4095,0,0);

	x[0] = 0;	y[0] = 0;
	x[1] = 0;	y[1] = 7200;
	x[2] = 7200;	y[2] = 7200;
	x[3] = 7200;	y[3] = 0;
	x[4] = 0;	y[4] = 0;
	SetPolyCondition("Poly_ToFi1_ToFi2",5,x,y,0,0);

	SetWindowCondition("c_Plongsum",-2,2,0,0);
	SetWindowCondition("c_PxSum",-15,15,0,0);
	SetWindowCondition("c_PySum",-15,15,0,0);
	SetWindowCondition("c_PzSum",-5,5,0,0);
	SetWindowCondition("c_Ene1",0,35,0,0);
	SetWindowCondition("c_Eni1",0,3,0,0);
	SetWindowCondition("c_Eni2",0,3,0,0);
	SetWindowCondition("c_En_tot",0,35,0,0);

	SetWindowConditionInArray("c_Ener_e",0,0,35,1,0);
	SetWindowConditionInArray("c_Ener_e",1,0,35,1,0);
	SetWindowConditionInArray("c_Ener_e",2,0,35,1,0);
	SetWindowConditionInArray("c_Ener_e",3,0,35,1,0);
	SetWindowConditionInArray("c_Ener_e",4,0,35,1,0);
	SetWindowConditionInArray("c_Ener_e",5,0,35,1,0);
	SetWindowConditionInArray("c_Ener_e",6,0,35,1,0);
	SetWindowConditionInArray("c_Ener_e",7,0,35,1,0);
	SetWindowConditionInArray("c_Ener_e",8,0,35,1,0);
	SetWindowConditionInArray("c_Ener_e",9,0,35,1,0);
	SetWindowConditionInArray("c_Ener_e",10,0,35,1,0);
	SetWindowConditionInArray("c_Ener_e",11,0,35,1,0);


	SetWindowConditionInArray("c_AdcEner_e",0,0,4095,1,0);


	SetWindowConditionInArray("c_Plong_e",0,-10,10,1,0);
	SetWindowConditionInArray("c_Plong_e",1,-10,10,1,0);

	SetWindowCondition("c_Px_e1",-1.5,1.5,1,0);
	SetWindowCondition("c_Py_e1",-1.5,1.5,1,0);
	SetWindowCondition("c_Plong_e1",-1.5,1.5,1,0);
	SetWindowCondition("c_en_e1",0,35,1,0);

	SetWindowConditionInArray("c_DelayEn_e1",0,0,4095,1,0);
	SetWindowConditionInArray("c_DelayEn_e1",1,0,4095,1,0);
	SetWindowConditionInArray("c_DelayEn_e1",2,0,4095,1,0);
	SetWindowConditionInArray("c_DelayEn_e1",3,0,4095,1,0);
	SetWindowConditionInArray("c_DelayEn_e1",4,0,4095,1,0);
	SetWindowConditionInArray("c_DelayEn_e1",5,0,4095,1,0);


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
	TRemiUnpackParameter* Par1 = GetParameter<TRemiUnpackParameter> ("Par unpack global","TRemiUnpackParameter");
	if (Par1)
	{
		Par1->to = 26.700000;
		Par1->delay_shift = 0.000000;
	}
	TRemiTofRelatedParameter* Par2 = GetParameter<TRemiTofRelatedParameter> ("Par e tof-delay related","TRemiTofRelatedParameter");
	if (Par2)
	{
		Par2->tof_center[0] = 0.000000;
		Par2->tof_center[1] = 0.000000;
		Par2->tof_center[2] = 0.000000;
	}
	TRemiTofRelatedParameter* Par3 = GetParameter<TRemiTofRelatedParameter> ("Par e tof related","TRemiTofRelatedParameter");
	if (Par3)
	{
		Par3->tof_center[0] = 0.000000;
		Par3->tof_center[1] = 0.000000;
		Par3->tof_center[2] = 0.000000;
	}
	TRemiDelaylineParameter* Par4 = GetParameter<TRemiDelaylineParameter> ("Par e delayline","TRemiDelaylineParameter");
	if (Par4)
	{
		Par4->scaleX = 1.149400;
		Par4->scaleY = 1.111111;
		Par4->xo[0] = -0.900000;
		Par4->xo[1] = 0.000000;
		Par4->xo[2] = 0.000000;
		Par4->yo[0] = -1.000000;
		Par4->yo[1] = 0.000000;
		Par4->yo[2] = 0.000000;
		Par4->phi = 0.000000;
		Par4->size_raw = 6600.000000;
		Par4->size_mm = 80.000000;
	}
	TRemiTofRelatedParameter* Par5 = GetParameter<TRemiTofRelatedParameter> ("Par i tof-delay related","TRemiTofRelatedParameter");
	if (Par5)
	{
		Par5->tof_center[0] = 0.000000;
		Par5->tof_center[1] = 0.000000;
		Par5->tof_center[2] = 0.000000;
	}
	TRemiTofRelatedParameter* Par6 = GetParameter<TRemiTofRelatedParameter> ("Par i tof related","TRemiTofRelatedParameter");
	if (Par6)
	{
		Par6->tof_center[0] = 3500.000000;
		Par6->tof_center[1] = 0.000000;
		Par6->tof_center[2] = 0.000000;
	}
	TRemiDelaylineParameter* Par7 = GetParameter<TRemiDelaylineParameter> ("Par i delayline","TRemiDelaylineParameter");
	if (Par7)
	{
		Par7->scaleX = 1.265200;
		Par7->scaleY = 1.122800;
		Par7->xo[0] = -0.805000;
		Par7->xo[1] = 0.000000;
		Par7->xo[2] = 0.000000;
		Par7->yo[0] = -3.595000;
		Par7->yo[1] = 0.000000;
		Par7->yo[2] = 0.000000;
		Par7->phi = -0.370000;
		Par7->size_raw = 6600.000000;
		Par7->size_mm = 80.000000;
	}
	TRemiReconstructParameter* Par8 = GetParameter<TRemiReconstructParameter> ("Par i reconstruct","TRemiReconstructParameter");
	if (Par8)
	{
		Par8->useTsumCheckHits = 1;
		Par8->TsumCheckFirstHit = 1;
		Par8->TsumCheckLastHit = 10;
		Par8->useTsumCheckHitsDoubleMCP = 0;
		Par8->useRecoDelayline = 0;
		Par8->useRecoMCP = 0;
		Par8->TsumCenter1 = 0.000000;
		Par8->TsumCenter2 = 0.000000;
		Par8->TsumCenter3 = 0.000000;
	}
	TRemiCalcParameter* Par9 = GetParameter<TRemiCalcParameter> ("Par analysis global","TRemiCalcParameter");
	if (Par9)
	{
		Par9->P_Proj = 0.000000;
	}
	TRemiCalcParameterElecCal* Par10 = GetParameter<TRemiCalcParameterElecCal> ("Par e Energy calibration","TRemiCalcParameterElecCal");
	if (Par10)
	{
		Par10->energy_offset = 2.650000;
		Par10->energy_dist = 3.200000;
		Par10->height1 = 5000.000000;
		Par10->height2 = 2500.000000;
	}
	TRemiMomentumParameter* Par11 = GetParameter<TRemiMomentumParameter> ("Par e momentum","TRemiMomentumParameter");
	if (Par11)
	{
		Par11->scaleX = 1.000000;
		Par11->scaleY = 1.000000;
		Par11->scaleT = 0.826000;
		Par11->shiftX = 0.270000;
		Par11->shiftY = 0.290000;
		Par11->shiftT = 0.000000;
		Par11->scalePx = 1.000000;
		Par11->scalePy = 1.000000;
		Par11->scalePz = 1.080000;
		Par11->shiftV_x = 0.000000;
		Par11->shiftV_y = 0.000000;
		Par11->scaleEn = 0.917500;
		Par11->MagneticField = 7.850000;
		Par11->u = -400.000000;
		Par11->accel = 0.134600;
		Par11->drift = 0.000000;
		Par11->ACCEL_DIRECTION = 1;
		Par11->MASS = 1;
		Par11->CHARGE = -1;
		Par11->MinRadius = 0.000000;
		Par11->NewtonPo = -20.000000;
		Par11->NewtonEpsilon = 0.000100;
		Par11->NewtonMaxI = 20;
	}
	TRemiMomentumParameter* Par12 = GetParameter<TRemiMomentumParameter> ("Par i momentum","TRemiMomentumParameter");
	if (Par12)
	{
		Par12->scaleX = 1.000000;
		Par12->scaleY = 1.000000;
		Par12->scaleT = 0.838000;
		Par12->shiftX = 2.083000;
		Par12->shiftY = -1.850000;
		Par12->shiftT = 0.000000;
		Par12->scalePx = 1.000000;
		Par12->scalePy = 1.000000;
		Par12->scalePz = 1.000000;
		Par12->shiftV_x = 0.000120;
		Par12->shiftV_y = -0.001252;
		Par12->scaleEn = 1.000000;
		Par12->MagneticField = 7.760000;
		Par12->u = 400.000000;
		Par12->accel = 0.134600;
		Par12->drift = 0.000000;
		Par12->ACCEL_DIRECTION = -1;
		Par12->MASS = 40000;
		Par12->CHARGE = 1;
		Par12->MinRadius = 0.000000;
		Par12->NewtonPo = -20.000000;
		Par12->NewtonEpsilon = 0.000100;
		Par12->NewtonMaxI = 20;
	}
	TRemiFinishParameter* Par13 = GetParameter<TRemiFinishParameter> ("Par finish","TRemiFinishParameter");
	if (Par13)
	{
		Par13->P_Proj = 0.000000;
	}
}
