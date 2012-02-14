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
	SetWindowCondition("c_Tof_e1",15,1000,0,0);

	x[0] = -41;	y[0] = -41;
	x[1] = -41;	y[1] = 41;
	x[2] = 41;	y[2] = 41;
	x[3] = 41;	y[3] = -41;
	x[4] = -41;	y[4] = -41;
	SetPolyCondition("Poly_e1",5,x,y,0,0);

	SetWindowCondition("c_Rad_e1",0,38.5,0,0);
	SetWindowCondition("c_Tsum_xe",2950,3250,0,0);
	SetWindowCondition("c_Tsum_ye",3000,3300,0,0);
	SetWindowCondition("c_Tof_i1",0,12800,0,0);

	x[0] = -41;	y[0] = -41;
	x[1] = -41;	y[1] = 41;
	x[2] = 41;	y[2] = 41;
	x[3] = 41;	y[3] = -41;
	x[4] = -41;	y[4] = -41;
	SetPolyCondition("Poly_i1",5,x,y,0,0);

	SetWindowCondition("c_Tsum_xi",3100,3260,0,0);
	SetWindowCondition("c_Tsum_yi",3700,3980,0,0);
	SetWindowCondition("c_Plongsum",-2,2,1,0);
	SetWindowCondition("c_PxSum",-10,10,1,0);
	SetWindowCondition("c_PySum",-10,10,1,0);
	SetWindowCondition("c_PzSum",-4,4,1,0);
	SetWindowCondition("c_Ene1",0,35,1,0);

	SetWindowConditionInArray("c_Ener_e",0,0,35,0,0);
	SetWindowConditionInArray("c_Ener_e",1,0,35,0,0);
	SetWindowConditionInArray("c_Ener_e",2,0,35,0,0);
	SetWindowConditionInArray("c_Ener_e",3,0,35,0,0);
	SetWindowConditionInArray("c_Ener_e",4,0,35,0,0);
	SetWindowConditionInArray("c_Ener_e",5,0,35,0,0);
	SetWindowConditionInArray("c_Ener_e",6,0,35,0,0);
	SetWindowConditionInArray("c_Ener_e",7,0,35,0,0);
	SetWindowConditionInArray("c_Ener_e",8,0,35,0,0);
	SetWindowConditionInArray("c_Ener_e",9,0,35,0,0);
	SetWindowConditionInArray("c_Ener_e",10,0,35,0,0);
	SetWindowConditionInArray("c_Ener_e",11,0,35,0,0);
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


	SetWindowConditionInArray("c_AdcEner_e",0,0,4095,0,0);
	SetWindowConditionInArray("c_AdcEner_e",1,2500,4000,0,0);
	SetWindowConditionInArray("c_AdcEner_e",2,2500,4000,0,0);
	SetWindowConditionInArray("c_AdcEner_e",3,2500,4000,0,0);
	SetWindowConditionInArray("c_AdcEner_e",4,2500,4000,0,0);
	SetWindowConditionInArray("c_AdcEner_e",5,2500,4000,0,0);


	SetWindowConditionInArray("c_Plong_e",0,-10,10,1,0);
	SetWindowConditionInArray("c_Plong_e",1,-10,10,1,0);

	SetWindowCondition("c_Eni1",0,5,1,0);
	SetWindowCondition("c_En_tot",0,35,1,0);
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
	TRemiTofRelatedParameter* Par1 = GetParameter<TRemiTofRelatedParameter> ("Par e tof-delay related","TRemiTofRelatedParameter");
	if (Par1)
	{
		Par1->tof_center[0] = 0.000000;
		Par1->tof_center[1] = 0.000000;
		Par1->tof_center[2] = 0.000000;
	}
	TRemiTofRelatedParameter* Par2 = GetParameter<TRemiTofRelatedParameter> ("Par e tof related","TRemiTofRelatedParameter");
	if (Par2)
	{
		Par2->tof_center[0] = 0.000000;
		Par2->tof_center[1] = 0.000000;
		Par2->tof_center[2] = 0.000000;
	}
	TRemiDelaylineParameter* Par3 = GetParameter<TRemiDelaylineParameter> ("Par e delayline","TRemiDelaylineParameter");
	if (Par3)
	{
		Par3->scaleX = 1.153000;
		Par3->scaleY = 1.111111;
		Par3->xo[0] = -1.150000;
		Par3->xo[1] = 0.000000;
		Par3->xo[2] = 0.000000;
		Par3->yo[0] = -1.000000;
		Par3->yo[1] = 0.000000;
		Par3->yo[2] = 0.000000;
		Par3->phi = 0.000000;
		Par3->size_raw = 6600.000000;
		Par3->size_mm = 80.000000;
	}
	TRemiTofRelatedParameter* Par4 = GetParameter<TRemiTofRelatedParameter> ("Par i tof-delay related","TRemiTofRelatedParameter");
	if (Par4)
	{
		Par4->tof_center[0] = 0.000000;
		Par4->tof_center[1] = 0.000000;
		Par4->tof_center[2] = 0.000000;
	}
	TRemiTofRelatedParameter* Par5 = GetParameter<TRemiTofRelatedParameter> ("Par i tof related","TRemiTofRelatedParameter");
	if (Par5)
	{
		Par5->tof_center[0] = 3500.000000;
		Par5->tof_center[1] = 0.000000;
		Par5->tof_center[2] = 0.000000;
	}
	TRemiDelaylineParameter* Par6 = GetParameter<TRemiDelaylineParameter> ("Par i delayline","TRemiDelaylineParameter");
	if (Par6)
	{
		Par6->scaleX = 1.265200;
		Par6->scaleY = 1.113000;
		Par6->xo[0] = -0.805000;
		Par6->xo[1] = 0.000000;
		Par6->xo[2] = 0.000000;
		Par6->yo[0] = -3.760000;
		Par6->yo[1] = 0.000000;
		Par6->yo[2] = 0.000000;
		Par6->phi = -0.370000;
		Par6->size_raw = 6600.000000;
		Par6->size_mm = 80.000000;
	}
	TRemiReconstructParameter* Par7 = GetParameter<TRemiReconstructParameter> ("Par i reconstruct","TRemiReconstructParameter");
	if (Par7)
	{
		Par7->useTsumCheckHits = 1;
		Par7->TsumCheckFirstHit = 1;
		Par7->TsumCheckLastHit = 10;
		Par7->useTsumCheckHitsDoubleMCP = 0;
		Par7->useRecoDelayline = 0;
		Par7->useRecoMCP = 0;
		Par7->TsumCenter1 = 0.000000;
		Par7->TsumCenter2 = 0.000000;
		Par7->TsumCenter3 = 0.000000;
	}
	TRemiUnpackParameter* Par8 = GetParameter<TRemiUnpackParameter> ("Par unpack global","TRemiUnpackParameter");
	if (Par8)
	{
		Par8->to = 27.600000;
		Par8->delay_shift = 0.000000;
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
		Par11->shiftX = 0.470000;
		Par11->shiftY = 1.300000;
		Par11->shiftT = 0.000000;
		Par11->scalePx = 1.000000;
		Par11->scalePy = 1.000000;
		Par11->scalePz = 1.080000;
		Par11->shiftV_x = 0.000000;
		Par11->shiftV_y = 0.000000;
		Par11->scaleEn = 0.917500;
		Par11->MagneticField = 7.890000;
		Par11->u = -44.000000;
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
		Par12->shiftX = 1.123000;
		Par12->shiftY = 0.500000;
		Par12->shiftT = 0.000000;
		Par12->scalePx = 1.000000;
		Par12->scalePy = 1.000000;
		Par12->scalePz = 1.000000;
		Par12->shiftV_x = 0.000120;
		Par12->shiftV_y = -0.001252;
		Par12->scaleEn = 1.000000;
		Par12->MagneticField = 7.760000;
		Par12->u = 44.000000;
		Par12->accel = 0.134600;
		Par12->drift = 0.000000;
		Par12->ACCEL_DIRECTION = -1;
		Par12->MASS = 3646;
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
