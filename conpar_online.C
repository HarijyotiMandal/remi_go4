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
	SetWindowCondition("c_Tof_e1",0,200);

	x[0] = -50;	y[0] = -50;
	x[1] = -50;	y[1] = 50;
	x[2] = 50;	y[2] = 50;
	x[3] = 50;	y[3] = -50;
	x[4] = -50;	y[4] = -50;
	SetPolyCondition("Poly_e1",5,x,y);

	SetWindowCondition("c_Tof_e2",0,200);

	x[0] = -50;	y[0] = -50;
	x[1] = -50;	y[1] = 50;
	x[2] = 50;	y[2] = 50;
	x[3] = 50;	y[3] = -50;
	x[4] = -50;	y[4] = -50;
	SetPolyCondition("Poly_e2",5,x,y);

	SetWindowCondition("c_Tof_e3",0,200);

	x[0] = -50;	y[0] = -50;
	x[1] = -50;	y[1] = 50;
	x[2] = 50;	y[2] = 50;
	x[3] = 50;	y[3] = -50;
	x[4] = -50;	y[4] = -50;
	SetPolyCondition("Poly_e3",5,x,y);

	SetWindowCondition("c_Tsum_xe",0,20000);
	SetWindowCondition("c_Tsum_ye",0,20000);
	SetWindowCondition("c_Tof_i1",0,200);

	x[0] = -50;	y[0] = -50;
	x[1] = -50;	y[1] = 50;
	x[2] = 50;	y[2] = 50;
	x[3] = 50;	y[3] = -50;
	x[4] = -50;	y[4] = -50;
	SetPolyCondition("Poly_i1",5,x,y);

	SetWindowCondition("c_Tof_i2",0,200);

	x[0] = -50;	y[0] = -50;
	x[1] = -50;	y[1] = 50;
	x[2] = 50;	y[2] = 50;
	x[3] = 50;	y[3] = -50;
	x[4] = -50;	y[4] = -50;
	SetPolyCondition("Poly_i2",5,x,y);

	SetWindowCondition("c_Tof_i3",0,200);

	x[0] = -50;	y[0] = -50;
	x[1] = -50;	y[1] = 50;
	x[2] = 50;	y[2] = 50;
	x[3] = 50;	y[3] = -50;
	x[4] = -50;	y[4] = -50;
	SetPolyCondition("Poly_i3",5,x,y);

	SetWindowCondition("c_Tsum_xi",0,20000);
	SetWindowCondition("c_Tsum_yi",0,20000);
	SetWindowCondition("c_PxSum",-1,1);
	SetWindowCondition("c_PySum",-1,1);
	SetWindowCondition("c_PzSum",-1,1);
	SetWindowCondition("c_esum",0,250);
	SetWindowCondition("c_ene1",0,200);
	SetWindowCondition("c_ene2",0,200);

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
		Par1->to = 0.000000;
	}
	TRemiDelaylineParameter* Par2 = GetParameter<TRemiDelaylineParameter> ("Par e delayline","TRemiDelaylineParameter");
	if (Par2)
	{
		Par2->scaleX = 1.000000;
		Par2->scaleY = 0.970000;
		Par2->xo[0] = 0.000000;
		Par2->xo[1] = 0.000000;
		Par2->xo[2] = 0.000000;
		Par2->yo[0] = 0.000000;
		Par2->yo[1] = 0.000000;
		Par2->yo[2] = 0.000000;
		Par2->phi = 0.000000;
		Par2->size_raw = 9850.000000;
		Par2->size_mm = 80.000000;
	}
	TRemiDelaylineParameter* Par3 = GetParameter<TRemiDelaylineParameter> ("Par i delayline","TRemiDelaylineParameter");
	if (Par3)
	{
		Par3->scaleX = 1.000000;
		Par3->scaleY = 0.970000;
		Par3->xo[0] = 0.000000;
		Par3->xo[1] = 0.000000;
		Par3->xo[2] = 0.000000;
		Par3->yo[0] = 0.000000;
		Par3->yo[1] = 0.000000;
		Par3->yo[2] = 0.000000;
		Par3->phi = 0.000000;
		Par3->size_raw = 9850.000000;
		Par3->size_mm = 80.000000;
	}
	TRemiCalcParameter* Par4 = GetParameter<TRemiCalcParameter> ("Par analysis global","TRemiCalcParameter");
	if (Par4)
	{
		Par4->P_Proj = 1.000000;
	}
	TRemiMomentumParameter* Par5 = GetParameter<TRemiMomentumParameter> ("Par e momentum","TRemiMomentumParameter");
	if (Par5)
	{
		Par5->scaleT = 1.000000;
		Par5->shiftX = 0.000000;
		Par5->shiftY = 0.000000;
		Par5->shiftT = 0.000000;
		Par5->scalePx = 1.000000;
		Par5->scalePy = 1.000000;
		Par5->scalePz = 1.000000;
		Par5->shiftV_x = 0.000000;
		Par5->shiftV_y = 0.000000;
		Par5->scaleEn = 1.000000;
		Par5->MagneticField = 0.000000;
		Par5->u = 20.000000;
		Par5->accel = 0.110000;
		Par5->drift = 0.220000;
		Par5->ACCEL_DIRECTION = 1;
		Par5->MASS = 1;
		Par5->CHARGE = -1;
		Par5->MinRadius = 0.000000;
		Par5->NewtonPo = 2.000000;
		Par5->NewtonEpsilon = 0.000100;
		Par5->NewtonMaxI = 20;
	}
	TRemiMomentumParameter* Par6 = GetParameter<TRemiMomentumParameter> ("Par r momentum","TRemiMomentumParameter");
	if (Par6)
	{
		Par6->scaleT = 1.000000;
		Par6->shiftX = 0.000000;
		Par6->shiftY = 0.000000;
		Par6->shiftT = 0.000000;
		Par6->scalePx = 1.000000;
		Par6->scalePy = 1.000000;
		Par6->scalePz = 1.000000;
		Par6->shiftV_x = 0.000000;
		Par6->shiftV_y = 0.000000;
		Par6->scaleEn = 1.000000;
		Par6->MagneticField = 0.000000;
		Par6->u = 20.000000;
		Par6->accel = 0.110000;
		Par6->drift = 0.220000;
		Par6->ACCEL_DIRECTION = 1;
		Par6->MASS = 1;
		Par6->CHARGE = -1;
		Par6->MinRadius = 0.000000;
		Par6->NewtonPo = 2.000000;
		Par6->NewtonEpsilon = 0.000100;
		Par6->NewtonMaxI = 20;
	}
	TRemiMomentumParameter* Par7 = GetParameter<TRemiMomentumParameter> ("Par ele momentum","TRemiMomentumParameter");
	if (Par7)
	{
		Par7->scaleT = 1.000000;
		Par7->shiftX = 0.000000;
		Par7->shiftY = 0.000000;
		Par7->shiftT = 0.000000;
		Par7->scalePx = 1.000000;
		Par7->scalePy = 1.000000;
		Par7->scalePz = 1.000000;
		Par7->shiftV_x = 0.000000;
		Par7->shiftV_y = 0.000000;
		Par7->scaleEn = 1.000000;
		Par7->MagneticField = 0.000000;
		Par7->u = 20.000000;
		Par7->accel = 0.110000;
		Par7->drift = 0.220000;
		Par7->ACCEL_DIRECTION = 1;
		Par7->MASS = 1;
		Par7->CHARGE = -1;
		Par7->MinRadius = 0.000000;
		Par7->NewtonPo = 2.000000;
		Par7->NewtonEpsilon = 0.000100;
		Par7->NewtonMaxI = 20;
	}
	TRemiMomentumParameter* Par8 = GetParameter<TRemiMomentumParameter> ("Par ion momentum","TRemiMomentumParameter");
	if (Par8)
	{
		Par8->scaleT = 1.000000;
		Par8->shiftX = 0.000000;
		Par8->shiftY = 0.000000;
		Par8->shiftT = 0.000000;
		Par8->scalePx = 1.000000;
		Par8->scalePy = 1.000000;
		Par8->scalePz = 1.000000;
		Par8->shiftV_x = 0.000000;
		Par8->shiftV_y = 0.000000;
		Par8->scaleEn = 1.000000;
		Par8->MagneticField = 0.000000;
		Par8->u = 20.000000;
		Par8->accel = 0.110000;
		Par8->drift = 0.220000;
		Par8->ACCEL_DIRECTION = 1;
		Par8->MASS = 1;
		Par8->CHARGE = -1;
		Par8->MinRadius = 0.000000;
		Par8->NewtonPo = 2.000000;
		Par8->NewtonEpsilon = 0.000100;
		Par8->NewtonMaxI = 20;
	}
	TRemiFinishParameter* Par9 = GetParameter<TRemiFinishParameter> ("Par finish","TRemiFinishParameter");
	if (Par9)
	{
		Par9->P_Proj = 0.000000;
	}
}
