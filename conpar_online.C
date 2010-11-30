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
	SetWindowCondition("c_Tof_e1",27.1586,72.5008);

	x[0] = -50;	y[0] = -50;
	x[1] = -50;	y[1] = 50;
	x[2] = 50;	y[2] = 50;
	x[3] = 50;	y[3] = -50;
	x[4] = -50;	y[4] = -50;
	SetPolyCondition("Poly_e1",5,x,y);

	SetWindowCondition("c_Rad_e1",-0.0148124,29.9798);
	SetWindowCondition("c_Tsum_xe",3030.65,3188.7);
	SetWindowCondition("c_Tsum_ye",3079.17,3241.45);
	SetWindowCondition("c_Tof_i1",12273.6,12366.8);

	x[0] = -50;	y[0] = -50;
	x[1] = -50;	y[1] = 50;
	x[2] = 50;	y[2] = 50;
	x[3] = 50;	y[3] = -50;
	x[4] = -50;	y[4] = -50;
	SetPolyCondition("Poly_i1",5,x,y);

	SetWindowCondition("c_Tsum_xi",3097.9,3272.04);
	SetWindowCondition("c_Tsum_yi",3535.09,3693.28);
	SetWindowCondition("c_plongsum",-0.0857909,0.104839);
	SetWindowCondition("c_PxSum",-6.04132,5.16486);
	SetWindowCondition("c_PySum",-1.59641,0.469533);
	SetWindowCondition("c_PzSum",-5,5);
	SetWindowCondition("c_ene1",0,35);

	SetWindowConditionInArray("c_Ener_e",0,2.68145,3.85753);
	SetWindowConditionInArray("c_Ener_e",1,5.85685,7.15054);
	SetWindowConditionInArray("c_Ener_e",2,9.14987,10.3259);
	SetWindowConditionInArray("c_Ener_e",3,12.2077,13.5601);
	SetWindowConditionInArray("c_Ener_e",4,15.4419,16.7356);


	SetWindowConditionInArray("c_AdcEner_e",0,986.296,1164.65);
	SetWindowConditionInArray("c_AdcEner_e",1,0,4095);
	SetWindowConditionInArray("c_AdcEner_e",2,1387.59,1574.86);
	SetWindowConditionInArray("c_AdcEner_e",3,1922.65,2136.68);
	SetWindowConditionInArray("c_AdcEner_e",4,2386.37,2644.98);
	SetWindowConditionInArray("c_AdcEner_e",5,2867.93,3064.12);


	SetWindowConditionInArray("c_Plong_e",0,-10,10);
	SetWindowConditionInArray("c_Plong_e",1,-10,10);

	SetWindowCondition("c_Px_e1",-0.201613,0.196573);
	SetWindowCondition("c_Py_e1",-1.5,1.5);
	SetWindowCondition("c_Plong_e1",-1.99732,1.97721);
	SetWindowCondition("c_en_e1",5.85433,7.08594);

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
		Par1->to = 12.500000;
		Par1->delay_shift = 64.000000;
	}
	TRemiDelaylineParameter* Par2 = GetParameter<TRemiDelaylineParameter> ("Par e delayline","TRemiDelaylineParameter");
	if (Par2)
	{
		Par2->scaleX = 1.135000;
		Par2->scaleY = 1.100000;
		Par2->xo[0] = 0.500000;
		Par2->xo[1] = 0.000000;
		Par2->xo[2] = 0.000000;
		Par2->yo[0] = -1.000000;
		Par2->yo[1] = 0.000000;
		Par2->yo[2] = 0.000000;
		Par2->phi = 0.000000;
		Par2->size_raw = 6600.000000;
		Par2->size_mm = 80.000000;
	}
	TRemiDelaylineParameter* Par3 = GetParameter<TRemiDelaylineParameter> ("Par i delayline","TRemiDelaylineParameter");
	if (Par3)
	{
		Par3->scaleX = 1.230000;
		Par3->scaleY = 1.080000;
		Par3->xo[0] = -0.120000;
		Par3->xo[1] = 0.000000;
		Par3->xo[2] = 0.000000;
		Par3->yo[0] = -0.700000;
		Par3->yo[1] = 0.000000;
		Par3->yo[2] = 0.000000;
		Par3->phi = 0.370000;
		Par3->size_raw = 6600.000000;
		Par3->size_mm = 80.000000;
	}
	TRemiCalcParameter* Par4 = GetParameter<TRemiCalcParameter> ("Par analysis global","TRemiCalcParameter");
	if (Par4)
	{
		Par4->P_Proj = 0.000000;
	}
	TRemiCalcParameterElecCal* Par5 = GetParameter<TRemiCalcParameterElecCal> ("Par e Energy calibration","TRemiCalcParameterElecCal");
	if (Par5)
	{
		Par5->energy_offset = 5.000000;
		Par5->energy_dist = 3.200000;
		Par5->height1 = 5000.000000;
		Par5->height2 = 2500.000000;
	}
	TRemiMomentumParameter* Par6 = GetParameter<TRemiMomentumParameter> ("Par e momentum","TRemiMomentumParameter");
	if (Par6)
	{
		Par6->scaleT = 0.829100;
		Par6->shiftX = 0.500000;
		Par6->shiftY = 1.513000;
		Par6->shiftT = 0.000000;
		Par6->scalePx = 1.000000;
		Par6->scalePy = 1.000000;
		Par6->scalePz = 1.080000;
		Par6->shiftV_x = 0.000000;
		Par6->shiftV_y = -0.000270;
		Par6->scaleEn = 0.926000;
		Par6->MagneticField = 7.760000;
		Par6->u = -144.000000;
		Par6->accel = 0.134600;
		Par6->drift = 0.000000;
		Par6->ACCEL_DIRECTION = 1;
		Par6->MASS = 1;
		Par6->CHARGE = -1;
		Par6->MinRadius = 0.000000;
		Par6->NewtonPo = -20.000000;
		Par6->NewtonEpsilon = 0.000100;
		Par6->NewtonMaxI = 20;
	}
	TRemiMomentumParameter* Par7 = GetParameter<TRemiMomentumParameter> ("Par i momentum","TRemiMomentumParameter");
	if (Par7)
	{
		Par7->scaleT = 0.829100;
		Par7->shiftX = -0.350000;
		Par7->shiftY = 2.250000;
		Par7->shiftT = 0.000000;
		Par7->scalePx = 1.000000;
		Par7->scalePy = 1.000000;
		Par7->scalePz = 1.000000;
		Par7->shiftV_x = 0.000000;
		Par7->shiftV_y = -0.000270;
		Par7->scaleEn = 1.000000;
		Par7->MagneticField = 7.760000;
		Par7->u = 144.000000;
		Par7->accel = 0.134600;
		Par7->drift = 0.000000;
		Par7->ACCEL_DIRECTION = -1;
		Par7->MASS = 72920;
		Par7->CHARGE = 1;
		Par7->MinRadius = 0.000000;
		Par7->NewtonPo = -20.000000;
		Par7->NewtonEpsilon = 0.000100;
		Par7->NewtonMaxI = 20;
	}
	TRemiFinishParameter* Par8 = GetParameter<TRemiFinishParameter> ("Par finish","TRemiFinishParameter");
	if (Par8)
	{
		Par8->P_Proj = 0.000000;
	}
}
