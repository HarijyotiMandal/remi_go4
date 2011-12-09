#include "ConPar.Ch"

Bool_t conpar_online()
{
	// #ifndef __GO4ANAMACRO__
	// cout << "Macro can execute only in analysis" << endl;
	// return kFALSE;
	// #endif

	Double_t x[200], y[200];

	// Set Conditions

	SetWindowCondition("c_tstart",0,2.09715e+06,0,0);
	SetWindowCondition("c_Tof_e1",49.6183,164.122,1,0);

	x[0] = -40.6088;	y[0] = 39.8982;
	x[1] = 40.2176;	y[1] = 40.6667;
	x[2] = 40.2176;	y[2] = -39.3333;
	x[3] = -40.687;	y[3] = -39.6667;
	x[4] = -40.374;	y[4] = 38;
	x[5] = -40.6088;	y[5] = 39.8982;
	SetPolyCondition("Poly_e1",6,x,y,0,0);

	SetWindowCondition("c_Rad_e1",0,41,0,0);
	SetWindowCondition("c_Tof_e2",0,1000,1,0);

	x[0] = 41;	y[0] = 41;
	x[1] = 41;	y[1] = 41;
	x[2] = 41;	y[2] = 41;
	x[3] = 41;	y[3] = 41;
	x[4] = 41;	y[4] = 41;
	SetPolyCondition("Poly_e2",5,x,y,1,0);

	SetWindowCondition("c_Rad_e2",0,41,1,0);
	SetWindowCondition("c_Tsum_xe",2998.93,3172.24,0,0);
	SetWindowCondition("c_Tsum_ye",3107.16,3266.53,0,0);
	SetWindowCondition("c_Tof_i1",24929.6,25128.5,1,0);

	x[0] = -2.85124;	y[0] = -11.662;
	x[1] = 0.31479;	y[1] = -11.3591;
	x[2] = 0.390172;	y[2] = -17.2284;
	x[3] = -2.79094;	y[3] = -17.1905;
	x[4] = -2.86632;	y[4] = -12.1164;
	x[5] = -2.85124;	y[5] = -11.662;
	SetPolyCondition("Poly_i1",6,x,y,1,0);

	SetWindowCondition("c_Tof_i2",0,50000,1,0);

	x[0] = 41;	y[0] = 41;
	x[1] = 41;	y[1] = 41;
	x[2] = 41;	y[2] = 41;
	x[3] = 41;	y[3] = 41;
	x[4] = 41;	y[4] = 41;
	SetPolyCondition("Poly_i2",5,x,y,1,0);

	SetWindowCondition("c_Tsum_xi",3030.68,3234.68,0,0);
	SetWindowCondition("c_Tsum_yi",3183.53,3306.18,0,0);

	x[0] = 0;	y[0] = 0;
	x[1] = 0;	y[1] = 15000;
	x[2] = 15000;	y[2] = 15000;
	x[3] = 15000;	y[3] = 0;
	x[4] = 0;	y[4] = 0;
	SetPolyCondition("Poly_ToFi1_ToFi2",5,x,y,0,0);

	SetWindowCondition("c_Plongsum",-2,2,0,0);
	SetWindowCondition("c_PxSum",-15,15,0,0);
	SetWindowCondition("c_PySum",-2.37595,2.14695,0,0);
	SetWindowCondition("c_PzSum",-0.0566794,0.0908015,0,0);
	SetWindowCondition("c_Ene1",0,35,0,0);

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


	SetWindowConditionInArray("c_AdcEner_e",0,0,4095,0,0);
	SetWindowConditionInArray("c_AdcEner_e",1,0,4095,0,0);
	SetWindowConditionInArray("c_AdcEner_e",2,0,4095,0,0);
	SetWindowConditionInArray("c_AdcEner_e",3,0,4095,0,0);
	SetWindowConditionInArray("c_AdcEner_e",4,0,4095,0,0);
	SetWindowConditionInArray("c_AdcEner_e",5,0,4095,0,0);


	SetWindowConditionInArray("c_Plong_e",0,-10,10,0,0);
	SetWindowConditionInArray("c_Plong_e",1,-10,10,0,0);

	SetWindowCondition("c_Px_e1",-0.306298,0.260496,0,0);
	SetWindowCondition("c_Py_e1",-0.323473,0.294847,0,0);
	SetWindowCondition("c_Plong_e1",-0.820611,0.820611,0,0);
	SetWindowCondition("c_en_e1",0,35,0,0);

	SetWindowConditionInArray("c_DelayEn_e1",0,0,4095,0,0);
	SetWindowConditionInArray("c_DelayEn_e1",1,0,4095,0,0);
	SetWindowConditionInArray("c_DelayEn_e1",2,0,4095,0,0);
	SetWindowConditionInArray("c_DelayEn_e1",3,0,4095,0,0);
	SetWindowConditionInArray("c_DelayEn_e1",4,0,4095,0,0);
	SetWindowConditionInArray("c_DelayEn_e1",5,0,4095,0,0);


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
		Par1->to = 9.000000;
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
		Par4->scaleX = 1.129700;
		Par4->scaleY = 1.093800;
		Par4->xo[0] = -0.011000;
		Par4->xo[1] = 0.000000;
		Par4->xo[2] = 0.000000;
		Par4->yo[0] = -0.776900;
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
		Par6->tof_center[0] = 0.000000;
		Par6->tof_center[1] = 0.000000;
		Par6->tof_center[2] = 0.000000;
	}
	TRemiDelaylineParameter* Par7 = GetParameter<TRemiDelaylineParameter> ("Par i delayline","TRemiDelaylineParameter");
	if (Par7)
	{
		Par7->scaleX = 1.129600;
		Par7->scaleY = 1.076900;
		Par7->xo[0] = 0.100800;
		Par7->xo[1] = 0.000000;
		Par7->xo[2] = 0.000000;
		Par7->yo[0] = -0.254500;
		Par7->yo[1] = 0.000000;
		Par7->yo[2] = 0.000000;
		Par7->phi = 0.000000;
		Par7->size_raw = 6600.000000;
		Par7->size_mm = 80.000000;
	}
	TRemiCalcParameter* Par8 = GetParameter<TRemiCalcParameter> ("Par analysis global","TRemiCalcParameter");
	if (Par8)
	{
		Par8->P_Proj = 0.000000;
	}
	TRemiCalcParameterElecCal* Par9 = GetParameter<TRemiCalcParameterElecCal> ("Par e Energy calibration","TRemiCalcParameterElecCal");
	if (Par9)
	{
		Par9->energy_offset = 0.100000;
		Par9->energy_dist = 1.550000;
		Par9->height1 = 400000.000000;
		Par9->height2 = 0.000000;
	}
	TRemiMomentumParameter* Par10 = GetParameter<TRemiMomentumParameter> ("Par e momentum","TRemiMomentumParameter");
	if (Par10)
	{
		Par10->scaleX = 1.000000;
		Par10->scaleY = 1.000000;
		Par10->scaleT = 1.000000;
		Par10->shiftX = -2.230000;
		Par10->shiftY = 5.040000;
		Par10->shiftT = 0.000000;
		Par10->scalePx = 1.000000;
		Par10->scalePy = 1.000000;
		Par10->scalePz = 1.150000;
		Par10->shiftV_x = 0.000000;
		Par10->shiftV_y = -0.000250;
		Par10->scaleEn = 1.000000;
		Par10->MagneticField = 5.340000;
		Par10->u = -29.400023;
		Par10->accel = 0.158460;
		Par10->drift = 0.000000;
		Par10->ACCEL_DIRECTION = 1;
		Par10->MASS = 1;
		Par10->CHARGE = -1;
		Par10->MinRadius = 0.000000;
		Par10->NewtonPo = 2.000000;
		Par10->NewtonEpsilon = 0.000100;
		Par10->NewtonMaxI = 20;
	}
	TRemiMomentumParameter* Par11 = GetParameter<TRemiMomentumParameter> ("Par i momentum","TRemiMomentumParameter");
	if (Par11)
	{
		Par11->scaleX = 1.000000;
		Par11->scaleY = 1.000000;
		Par11->scaleT = 1.000000;
		Par11->shiftX = -1.220000;
		Par11->shiftY = 0.000000;
		Par11->shiftT = 0.000000;
		Par11->scalePx = 1.000000;
		Par11->scalePy = 1.000000;
		Par11->scalePz = 1.000000;
		Par11->shiftV_x = 0.000000;
		Par11->shiftV_y = -0.000255;
		Par11->scaleEn = 1.000000;
		Par11->MagneticField = 5.330000;
		Par11->u = 33.105003;
		Par11->accel = 0.157530;
		Par11->drift = 0.000000;
		Par11->ACCEL_DIRECTION = -1;
		Par11->MASS = 73438;
		Par11->CHARGE = 1;
		Par11->MinRadius = 0.000000;
		Par11->NewtonPo = 2.000000;
		Par11->NewtonEpsilon = 0.000100;
		Par11->NewtonMaxI = 20;
	}
	TRemiFinishParameter* Par12 = GetParameter<TRemiFinishParameter> ("Par finish","TRemiFinishParameter");
	if (Par12)
	{
		Par12->P_Proj = 0.000000;
	}
}
