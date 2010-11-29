#include "ConPar.Ch"

Bool_t conpar_online()
{
	// #ifndef __GO4ANAMACRO__
	// cout << "Macro can execute only in analysis" << endl;
	// return kFALSE;
	// #endif

	Double_t x[200], y[200];

	// Set Conditions

	SetWindowCondition("c_tstart",0,2.09715e+06);
	SetWindowCondition("c_Tof_e1",22,96);

	x[0] = -40;	y[0] = -40;
	x[1] = -40;	y[1] = 40;
	x[2] = 40;	y[2] = 40;
	x[3] = 40;	y[3] = -40;
	x[4] = -40;	y[4] = -40;
	SetPolyCondition("Poly_e1",5,x,y);

	SetWindowCondition("c_Rad_e1",0,39);
	SetWindowCondition("c_Tsum_xe",3016.18,3230.77);
	SetWindowCondition("c_Tsum_ye",3078.71,3260.92);
	SetWindowCondition("c_Tof_i1",16000,18000);

	x[0] = -30;	y[0] = -30;
	x[1] = -30;	y[1] = 30;
	x[2] = 30;	y[2] = 30;
	x[3] = 30;	y[3] = -30;
	x[4] = -30;	y[4] = -30;
	SetPolyCondition("Poly_i1",5,x,y);

	SetWindowCondition("c_Tsum_xi",3095.75,3328.72);
	SetWindowCondition("c_Tsum_yi",3491.05,3619.58);
	SetWindowCondition("c_plongsum",-0.25,0.3);
	SetWindowCondition("c_PxSum",-5,5);
	SetWindowCondition("c_PySum",-5,5);
	SetWindowCondition("c_PzSum",-2,2);
	SetWindowCondition("c_ene1",0,35);

	SetWindowConditionInArray("c_Plong_e",0,-10,10);
	SetWindowConditionInArray("c_Plong_e",1,-10,10);

	SetWindowCondition("c_Px_e1",-0.05,0.05);
	SetWindowCondition("c_Py_e1",-1.5,1.5);
	SetWindowCondition("c_Plong_e1",-1.99732,1.97721);
	SetWindowCondition("c_en_e1",0,35);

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
		Par1->delay_shift = 145.000000;
	}
	TRemiDelaylineParameter* Par2 = GetParameter<TRemiDelaylineParameter> ("Par e delayline","TRemiDelaylineParameter");
	if (Par2)
	{
		Par2->scaleX = 1.130000;
		Par2->scaleY = 1.100000;
		Par2->xo[0] = 1.460000;
		Par2->xo[1] = 0.000000;
		Par2->xo[2] = 0.000000;
		Par2->yo[0] = 0.530000;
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
		Par5->energy_offset = 1.800000;
		Par5->energy_dist = 3.200000;
		Par5->height1 = 5000.000000;
		Par5->height2 = 2500.000000;
	}
	TRemiMomentumParameter* Par6 = GetParameter<TRemiMomentumParameter> ("Par e momentum","TRemiMomentumParameter");
	if (Par6)
	{
		Par6->scaleT = 0.836000;
		Par6->shiftX = -0.500000;
		Par6->shiftY = -0.400000;
		Par6->shiftT = 0.000000;
		Par6->scalePx = 1.000000;
		Par6->scalePy = 1.000000;
		Par6->scalePz = 1.023000;
		Par6->shiftV_x = 0.000000;
		Par6->shiftV_y = 0.000000;
		Par6->scaleEn = 0.960000;
		Par6->MagneticField = 7.760000;
		Par6->u = -73.000000;
		Par6->accel = 0.134600;
		Par6->drift = 0.000000;
		Par6->ACCEL_DIRECTION = 1;
		Par6->MASS = 1;
		Par6->CHARGE = -1;
		Par6->MinRadius = 0.000000;
		Par6->NewtonPo = 2.000000;
		Par6->NewtonEpsilon = 0.000100;
		Par6->NewtonMaxI = 20;
	}
	TRemiMomentumParameter* Par7 = GetParameter<TRemiMomentumParameter> ("Par i momentum","TRemiMomentumParameter");
	if (Par7)
	{
		Par7->scaleT = 0.835250;
		Par7->shiftX = -0.387000;
		Par7->shiftY = -7.894000;
		Par7->shiftT = 0.000000;
		Par7->scalePx = 1.000000;
		Par7->scalePy = 1.000000;
		Par7->scalePz = 1.000000;
		Par7->shiftV_x = 0.000000;
		Par7->shiftV_y = 0.000000;
		Par7->scaleEn = 1.000000;
		Par7->MagneticField = 7.760000;
		Par7->u = 73.000000;
		Par7->accel = 0.134600;
		Par7->drift = 0.000000;
		Par7->ACCEL_DIRECTION = -1;
		Par7->MASS = 72920;
		Par7->CHARGE = 1;
		Par7->MinRadius = 0.000000;
		Par7->NewtonPo = 2.000000;
		Par7->NewtonEpsilon = 0.000100;
		Par7->NewtonMaxI = 20;
	}
	TRemiFinishParameter* Par8 = GetParameter<TRemiFinishParameter> ("Par finish","TRemiFinishParameter");
	if (Par8)
	{
		Par8->P_Proj = 0.000000;
	}
}
