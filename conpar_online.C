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
	SetWindowCondition("c_Tof_e1",22.0238,267.945,0,0);

	x[0] = -40;	y[0] = -40;
	x[1] = -40;	y[1] = 40;
	x[2] = 40;	y[2] = 40;
	x[3] = 40;	y[3] = -40;
	x[4] = -40;	y[4] = -40;
	SetPolyCondition("Poly_e1",5,x,y,0,0);

	SetWindowCondition("c_Rad_e1",-0.0480257,40.705,0,0);
	SetWindowCondition("c_Tsum_xe",3097.17,3155.21,0,0);
	SetWindowCondition("c_Tsum_ye",3145.86,3203.34,0,0);
	SetWindowCondition("c_Tof_i1",3800,4100,0,0);

	x[0] = -4;	y[0] = -15;
	x[1] = -4;	y[1] = 1;
	x[2] = 3;	y[2] = 1;
	x[3] = 3;	y[3] = -15;
	x[4] = -4;	y[4] = -15;
	SetPolyCondition("Poly_i1",5,x,y,0,0);

	SetWindowCondition("c_Tof_i2",0,50000,1,0);

	x[0] = 41;	y[0] = 41;
	x[1] = 41;	y[1] = 41;
	x[2] = 41;	y[2] = 41;
	x[3] = 41;	y[3] = 41;
	x[4] = 41;	y[4] = 41;
	SetPolyCondition("Poly_i2",5,x,y,1,0);

	SetWindowCondition("c_Tsum_xi",3105.62,3229.32,0,0);
	SetWindowCondition("c_Tsum_yi",3545.8,3615.76,0,0);
	SetWindowCondition("c_plongsum",-0.0151104,0.0201305,0,0);
	SetWindowCondition("c_PxSum",-0.828313,0.62751,0,0);
	SetWindowCondition("c_PySum",-0.778112,0.828313,0,0);
	SetWindowCondition("c_PzSum",-0.0763722,0.080656,0,0);
	SetWindowCondition("c_ene1",-0.0409976,24.9088,0,0);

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
	SetWindowConditionInArray("c_AdcEner_e",1,0,4095,1,0);
	SetWindowConditionInArray("c_AdcEner_e",2,0,4095,1,0);
	SetWindowConditionInArray("c_AdcEner_e",3,0,4095,1,0);
	SetWindowConditionInArray("c_AdcEner_e",4,0,4095,1,0);
	SetWindowConditionInArray("c_AdcEner_e",5,0,4095,1,0);


	SetWindowConditionInArray("c_Plong_e",0,-5,5,1,0);
	SetWindowConditionInArray("c_Plong_e",1,-5,5,1,0);

	SetWindowCondition("c_Px_e1",-1.5,1.5,0,0);
	SetWindowCondition("c_Py_e1",-1.5,1.5,0,0);
	SetWindowCondition("c_Plong_e1",-1.99732,1.97721,0,0);
	SetWindowCondition("c_en_e1",-0.0409976,35.1581,0,0);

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
		Par1->to = 12.400000;
		Par1->delay_shift = 0.000000;
	}
	TRemiTofRelatedParameter* Par2 = GetParameter<TRemiTofRelatedParameter> ("Par e tof related","TRemiTofRelatedParameter");
	if (Par2)
	{
		Par2->tof_center[0] = 48.000000;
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
		Par4->tof_center[0] = 3958.000000;
		Par4->tof_center[1] = 3958.500000;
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
		Par7->energy_offset = 2.600000;
		Par7->energy_dist = 3.200000;
		Par7->height1 = 5000.000000;
		Par7->height2 = 2500.000000;
	}
	TRemiMomentumParameter* Par8 = GetParameter<TRemiMomentumParameter> ("Par e momentum","TRemiMomentumParameter");
	if (Par8)
	{
		Par8->scaleX = 1.000000;
		Par8->scaleY = 1.000000;
		Par8->scaleT = 0.839200;
		Par8->shiftX = 0.060000;
		Par8->shiftY = 1.660000;
		Par8->shiftT = 0.000000;
		Par8->scalePx = 1.000000;
		Par8->scalePy = 1.000000;
		Par8->scalePz = 1.140000;
		Par8->shiftV_x = 0.000038;
		Par8->shiftV_y = -0.000845;
		Par8->scaleEn = 0.900000;
		Par8->MagneticField = 7.740000;
		Par8->u = -136.000000;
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
		Par9->scaleT = 0.839680;
		Par9->shiftX = -0.450000;
		Par9->shiftY = 2.450000;
		Par9->shiftT = 0.000000;
		Par9->scalePx = 1.000000;
		Par9->scalePy = 1.000000;
		Par9->scalePz = 1.000000;
		Par9->shiftV_x = 0.000038;
		Par9->shiftV_y = -0.000845;
		Par9->scaleEn = 1.000000;
		Par9->MagneticField = 7.760000;
		Par9->u = 136.000000;
		Par9->accel = 0.134600;
		Par9->drift = 0.000000;
		Par9->ACCEL_DIRECTION = -1;
		Par9->MASS = 7292;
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
