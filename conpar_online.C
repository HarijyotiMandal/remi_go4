#include "ConPar.Ch"

Bool_t conpar_online()
{
	// #ifndef __GO4ANAMACRO__
	// cout << "Macro can execute only in analysis" << endl;
	// return kFALSE;
	// #endif

	Double_t x[200], y[200];

	// Set Conditions

	SetWindowCondition("c_plongsum",-0.25,0.3);
	SetWindowCondition("c_PxSum",-5,5);
	SetWindowCondition("c_PySum",-5,5);
	SetWindowCondition("c_PzSum",-2,2);
	SetWindowCondition("c_ene1",0,35);

	SetWindowConditionInArray("c_Ener_e",0,0,35);
	SetWindowConditionInArray("c_Ener_e",1,0,35);
	SetWindowConditionInArray("c_Ener_e",2,0,35);
	SetWindowConditionInArray("c_Ener_e",3,0,35);
	SetWindowConditionInArray("c_Ener_e",4,0,35);


	SetWindowConditionInArray("c_AdcEner_e",0,0,4095);
	SetWindowConditionInArray("c_AdcEner_e",1,0,4095);
	SetWindowConditionInArray("c_AdcEner_e",2,0,4095);
	SetWindowConditionInArray("c_AdcEner_e",3,0,4095);
	SetWindowConditionInArray("c_AdcEner_e",4,0,4095);
	SetWindowConditionInArray("c_AdcEner_e",5,0,4095);


	SetWindowConditionInArray("c_Plong_e",0,-0.86,0.74);
	SetWindowConditionInArray("c_Plong_e",1,0.78,1.5);

	SetWindowCondition("c_Px_e1",-1.5,1.5);
	SetWindowCondition("c_Py_e1",-1.5,1.5);
	SetWindowCondition("c_Plong_e1",-1.99732,1.97721);
	SetWindowCondition("c_en_e1",0,35);
	SetWindowCondition("c_tstart",0,2.2e+06);
	SetWindowCondition("c_Tof_e1",40,80);

	x[0] = -40;	y[0] = -40;
	x[1] = -40;	y[1] = 40;
	x[2] = 40;	y[2] = 40;
	x[3] = 40;	y[3] = -40;
	x[4] = -40;	y[4] = -40;
	SetPolyCondition("Poly_e1",5,x,y);

	SetWindowCondition("c_Rad_e1",0,40);
	SetWindowCondition("c_Tsum_xe",3028.89,3213.02);
	SetWindowCondition("c_Tsum_ye",3078.5,3253.29);
	SetWindowCondition("c_Tof_i1",17000,17400);

	x[0] = -15;	y[0] = -25;
	x[1] = -15;	y[1] = 10;
	x[2] = 15;	y[2] = 10;
	x[3] = 15;	y[3] = -25;
	x[4] = -15;	y[4] = -25;
	SetPolyCondition("Poly_i1",5,x,y);

	SetWindowCondition("c_Tsum_xi",3097.9,3272.04);
	SetWindowCondition("c_Tsum_yi",3500.53,3597.31);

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
	TRemiCalcParameter* Par1 = GetParameter<TRemiCalcParameter> ("Par analysis global","TRemiCalcParameter");
	if (Par1)
	{
		Par1->P_Proj = 0.000000;
	}
	TRemiCalcParameterElecCal* Par2 = GetParameter<TRemiCalcParameterElecCal> ("Par e Energy calibration","TRemiCalcParameterElecCal");
	if (Par2)
	{
		Par2->energy_offset = 1.800000;
		Par2->energy_dist = 3.200000;
		Par2->height1 = 5000.000000;
		Par2->height2 = 2500.000000;
	}
	TRemiMomentumParameter* Par3 = GetParameter<TRemiMomentumParameter> ("Par e momentum","TRemiMomentumParameter");
	if (Par3)
	{
		Par3->scaleT = 0.836000;
		Par3->shiftX = -0.500000;
		Par3->shiftY = -0.400000;
		Par3->shiftT = 0.000000;
		Par3->scalePx = 1.000000;
		Par3->scalePy = 1.000000;
		Par3->scalePz = 1.023000;
		Par3->shiftV_x = 0.000000;
		Par3->shiftV_y = 0.000000;
		Par3->scaleEn = 0.960000;
		Par3->MagneticField = 7.760000;
		Par3->u = -73.000000;
		Par3->accel = 0.134600;
		Par3->drift = 0.000000;
		Par3->ACCEL_DIRECTION = 1;
		Par3->MASS = 1;
		Par3->CHARGE = -1;
		Par3->MinRadius = 0.000000;
		Par3->NewtonPo = -20.000000;
		Par3->NewtonEpsilon = 0.000100;
		Par3->NewtonMaxI = 20;
	}
	TRemiMomentumParameter* Par4 = GetParameter<TRemiMomentumParameter> ("Par i momentum","TRemiMomentumParameter");
	if (Par4)
	{
		Par4->scaleT = 0.835250;
		Par4->shiftX = -0.387000;
		Par4->shiftY = -7.894000;
		Par4->shiftT = 0.000000;
		Par4->scalePx = 1.000000;
		Par4->scalePy = 1.000000;
		Par4->scalePz = 1.000000;
		Par4->shiftV_x = 0.000000;
		Par4->shiftV_y = 0.000000;
		Par4->scaleEn = 1.000000;
		Par4->MagneticField = 7.760000;
		Par4->u = 73.000000;
		Par4->accel = 0.134600;
		Par4->drift = 0.000000;
		Par4->ACCEL_DIRECTION = -1;
		Par4->MASS = 72920;
		Par4->CHARGE = 1;
		Par4->MinRadius = 0.000000;
		Par4->NewtonPo = -20.000000;
		Par4->NewtonEpsilon = 0.000100;
		Par4->NewtonMaxI = 20;
	}
	TRemiFinishParameter* Par5 = GetParameter<TRemiFinishParameter> ("Par finish","TRemiFinishParameter");
	if (Par5)
	{
		Par5->P_Proj = 0.000000;
	}
	TRemiUnpackParameter* Par6 = GetParameter<TRemiUnpackParameter> ("Par unpack global","TRemiUnpackParameter");
	if (Par6)
	{
		Par6->to = 12.470000;
		Par6->delay_shift = -54.000000;
	}
	TRemiDelaylineParameter* Par7 = GetParameter<TRemiDelaylineParameter> ("Par e delayline","TRemiDelaylineParameter");
	if (Par7)
	{
		Par7->scaleX = 1.135000;
		Par7->scaleY = 1.100000;
		Par7->xo[0] = 0.500000;
		Par7->xo[1] = 0.000000;
		Par7->xo[2] = 0.000000;
		Par7->yo[0] = -1.000000;
		Par7->yo[1] = 0.000000;
		Par7->yo[2] = 0.000000;
		Par7->phi = 0.000000;
		Par7->size_raw = 6600.000000;
		Par7->size_mm = 80.000000;
	}
	TRemiDelaylineParameter* Par8 = GetParameter<TRemiDelaylineParameter> ("Par i delayline","TRemiDelaylineParameter");
	if (Par8)
	{
		Par8->scaleX = 1.230000;
		Par8->scaleY = 1.080000;
		Par8->xo[0] = -0.120000;
		Par8->xo[1] = 0.000000;
		Par8->xo[2] = 0.000000;
		Par8->yo[0] = -0.700000;
		Par8->yo[1] = 0.000000;
		Par8->yo[2] = 0.000000;
		Par8->phi = 0.370000;
		Par8->size_raw = 6600.000000;
		Par8->size_mm = 80.000000;
	}
}
