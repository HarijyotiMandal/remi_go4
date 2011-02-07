#include "ConPar.Ch"

Bool_t conpar_online()
{
	// #ifndef __GO4ANAMACRO__
	// cout << "Macro can execute only in analysis" << endl;
	// return kFALSE;
	// #endif

	Double_t x[200], y[200];

	// Set Conditions

	SetWindowCondition("c_tstart",0,2.2e+06);
	SetWindowCondition("c_Tof_e1",37,301);

	x[0] = -40;	y[0] = 40;
	x[1] = 40;	y[1] = 40;
	x[2] = 40;	y[2] = -40;
	x[3] = -40;	y[3] = -40;
	x[4] = -40;	y[4] = 40;
	SetPolyCondition("Poly_e1",5,x,y);

	SetWindowCondition("c_Rad_e1",-0.0275541,40.9587);
	SetWindowCondition("c_Tsum_xe",3030.65,3188.7);
	SetWindowCondition("c_Tsum_ye",3079.17,3241.45);
	SetWindowCondition("c_Tof_i1",17137.7,17209.8);

	x[0] = -50;	y[0] = -50;
	x[1] = -50;	y[1] = 50;
	x[2] = 50;	y[2] = 50;
	x[3] = 50;	y[3] = -50;
	x[4] = -50;	y[4] = -50;
	SetPolyCondition("Poly_i1",5,x,y);

	SetWindowCondition("c_Tsum_xi",3097.9,3272.04);
	SetWindowCondition("c_Tsum_yi",3533.5,3567.67);
	SetWindowCondition("c_plongsum",-0.0134409,0.174731);
	SetWindowCondition("c_PxSum",-6.04132,5.16486);
	SetWindowCondition("c_PySum",-5.19153,5.89718);
	SetWindowCondition("c_PzSum",-5.59,5.15);
	SetWindowCondition("c_ene1",0,35);

	SetWindowConditionInArray("c_Ener_e",0,2.68145,3.85753);
	SetWindowConditionInArray("c_Ener_e",1,5.85685,7.15054);
	SetWindowConditionInArray("c_Ener_e",2,9.14987,10.3259);
	SetWindowConditionInArray("c_Ener_e",3,12.2077,13.5601);
	SetWindowConditionInArray("c_Ener_e",4,15.4419,16.7356);
	SetWindowConditionInArray("c_Ener_e",5,0,35);
	SetWindowConditionInArray("c_Ener_e",6,0,35);
	SetWindowConditionInArray("c_Ener_e",7,0,35);
	SetWindowConditionInArray("c_Ener_e",8,0,35);
	SetWindowConditionInArray("c_Ener_e",9,0,35);
	SetWindowConditionInArray("c_Ener_e",10,0,35);
	SetWindowConditionInArray("c_Ener_e",11,0,35);


	SetWindowConditionInArray("c_AdcEner_e",0,986.296,1164.65);
	SetWindowConditionInArray("c_AdcEner_e",1,0,4095);
	SetWindowConditionInArray("c_AdcEner_e",2,1387.59,1574.86);
	SetWindowConditionInArray("c_AdcEner_e",3,1922.65,2136.68);
	SetWindowConditionInArray("c_AdcEner_e",4,2386.37,2644.98);
	SetWindowConditionInArray("c_AdcEner_e",5,2867.93,3064.12);


	SetWindowConditionInArray("c_Plong_e",0,-10,10);
	SetWindowConditionInArray("c_Plong_e",1,-10,10);

	SetWindowCondition("c_Px_e1",-0.2,0.2);
	SetWindowCondition("c_Py_e1",-1.5,1.5);
	SetWindowCondition("c_Plong_e1",-0.2,0.2);
	SetWindowCondition("c_en_e1",0,35);

	SetWindowConditionInArray("c_DelayEn_e1",0,2400,2600);
	SetWindowConditionInArray("c_DelayEn_e1",1,900,1100);
	SetWindowConditionInArray("c_DelayEn_e1",2,1400,1600);
	SetWindowConditionInArray("c_DelayEn_e1",3,1890,2100);
	SetWindowConditionInArray("c_DelayEn_e1",4,2900,3100);
	SetWindowConditionInArray("c_DelayEn_e1",5,3400,3600);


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
		Par1->to = 12.230000;
		Par1->delay_shift = -14.000000;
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
		Par3->scaleX = 1.135000;
		Par3->scaleY = 1.100000;
		Par3->xo[0] = 0.500000;
		Par3->xo[1] = 0.000000;
		Par3->xo[2] = 0.000000;
		Par3->yo[0] = -1.000000;
		Par3->yo[1] = 0.000000;
		Par3->yo[2] = 0.000000;
		Par3->phi = 0.000000;
		Par3->size_raw = 6600.000000;
		Par3->size_mm = 80.000000;
	}
	TRemiTofRelatedParameter* Par4 = GetParameter<TRemiTofRelatedParameter> ("Par i tof related","TRemiTofRelatedParameter");
	if (Par4)
	{
		Par4->tof_center[0] = 0.000000;
		Par4->tof_center[1] = 0.000000;
		Par4->tof_center[2] = 0.000000;
	}
	TRemiDelaylineParameter* Par5 = GetParameter<TRemiDelaylineParameter> ("Par i delayline","TRemiDelaylineParameter");
	if (Par5)
	{
		Par5->scaleX = 1.230000;
		Par5->scaleY = 1.080000;
		Par5->xo[0] = -0.120000;
		Par5->xo[1] = 0.000000;
		Par5->xo[2] = 0.000000;
		Par5->yo[0] = -0.700000;
		Par5->yo[1] = 0.000000;
		Par5->yo[2] = 0.000000;
		Par5->phi = 0.370000;
		Par5->size_raw = 6600.000000;
		Par5->size_mm = 80.000000;
	}
	TRemiCalcParameter* Par6 = GetParameter<TRemiCalcParameter> ("Par analysis global","TRemiCalcParameter");
	if (Par6)
	{
		Par6->P_Proj = 0.000000;
	}
	TRemiCalcParameterElecCal* Par7 = GetParameter<TRemiCalcParameterElecCal> ("Par e Energy calibration","TRemiCalcParameterElecCal");
	if (Par7)
	{
		Par7->energy_offset = 5.000000;
		Par7->energy_dist = 3.200000;
		Par7->height1 = 5000.000000;
		Par7->height2 = 2500.000000;
	}
	TRemiMomentumParameter* Par8 = GetParameter<TRemiMomentumParameter> ("Par e momentum","TRemiMomentumParameter");
	if (Par8)
	{
		Par8->scaleX = 1.120000;
		Par8->scaleY = 1.000000;
		Par8->scaleT = 0.835000;
		Par8->shiftX = 0.000000;
		Par8->shiftY = 1.213000;
		Par8->shiftT = 0.000000;
		Par8->scalePx = 1.000000;
		Par8->scalePy = 0.950000;
		Par8->scalePz = 1.050000;
		Par8->shiftV_x = 0.000000;
		Par8->shiftV_y = -0.000270;
		Par8->scaleEn = 0.928650;
		Par8->MagneticField = 7.760000;
		Par8->u = -73.000000;
		Par8->accel = 0.134600;
		Par8->drift = 0.000000;
		Par8->ACCEL_DIRECTION = 1;
		Par8->MASS = 1;
		Par8->CHARGE = -1;
		Par8->MinRadius = 0.000000;
		Par8->NewtonPo = -20.000000;
		Par8->NewtonEpsilon = 0.000100;
		Par8->NewtonMaxI = 20;
	}
	TRemiMomentumParameter* Par9 = GetParameter<TRemiMomentumParameter> ("Par i momentum","TRemiMomentumParameter");
	if (Par9)
	{
		Par9->scaleX = 1.000000;
		Par9->scaleY = 1.000000;
		Par9->scaleT = 0.835280;
		Par9->shiftX = -0.350000;
		Par9->shiftY = 2.250000;
		Par9->shiftT = 0.000000;
		Par9->scalePx = 0.500000;
		Par9->scalePy = 1.000000;
		Par9->scalePz = 1.000000;
		Par9->shiftV_x = 0.000000;
		Par9->shiftV_y = -0.000270;
		Par9->scaleEn = 1.000000;
		Par9->MagneticField = 7.760000;
		Par9->u = 73.000000;
		Par9->accel = 0.134600;
		Par9->drift = 0.000000;
		Par9->ACCEL_DIRECTION = -1;
		Par9->MASS = 72920;
		Par9->CHARGE = 1;
		Par9->MinRadius = 0.000000;
		Par9->NewtonPo = -20.000000;
		Par9->NewtonEpsilon = 0.000100;
		Par9->NewtonMaxI = 20;
	}
	TRemiFinishParameter* Par10 = GetParameter<TRemiFinishParameter> ("Par finish","TRemiFinishParameter");
	if (Par10)
	{
		Par10->P_Proj = 0.000000;
	}
}
