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
	SetWindowCondition("c_psum",-50,50);
	SetWindowCondition("c_esum",0,150);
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
		Par5->scalePx = 1.000000;
		Par5->scalePy = 1.000000;
		Par5->scalePz = 1.000000;
		Par5->scaleT = 1.000000;
		Par5->shiftT = 0.000000;
		Par5->shiftX = 0.000000;
		Par5->shiftY = 0.000000;
		Par5->shiftV_x = 0.000000;
		Par5->shiftV_y = 0.000000;
		Par5->MinRadius = 0.000000;
		Par5->MagneticField = 0.000000;
		Par5->NewtonPo = 2.000000;
		Par5->NewtonEpsilon = 0.000100;
		Par5->NewtonMaxI = 20;
		Par5->ACCEL_DIRECTION = 1;
		Par5->u = 20.000000;
		Par5->accel = 0.110000;
		Par5->drift = 0.220000;
		Par5->MASS = 1;
		Par5->CHARGE = -1;
	}
	TRemiMomentumParameter* Par6 = GetParameter<TRemiMomentumParameter> ("Par r momentum","TRemiMomentumParameter");
	if (Par6)
	{
		Par6->scalePx = 1.000000;
		Par6->scalePy = 1.000000;
		Par6->scalePz = 1.000000;
		Par6->scaleT = 1.000000;
		Par6->shiftT = 0.000000;
		Par6->shiftX = 0.000000;
		Par6->shiftY = 0.000000;
		Par6->shiftV_x = 0.000000;
		Par6->shiftV_y = 0.000000;
		Par6->MinRadius = 0.000000;
		Par6->MagneticField = 0.000000;
		Par6->NewtonPo = 2.000000;
		Par6->NewtonEpsilon = 0.000100;
		Par6->NewtonMaxI = 20;
		Par6->ACCEL_DIRECTION = 1;
		Par6->u = 20.000000;
		Par6->accel = 0.110000;
		Par6->drift = 0.220000;
		Par6->MASS = 1;
		Par6->CHARGE = -1;
	}
	TRemiDissociationParameter* Par7 = GetParameter<TRemiDissociationParameter> ("Par r dissociation","TRemiDissociationParameter");
	if (Par7)
	{
		Par7->MOL_MASS = 2;
		Par7->SmallDissMom = 0.000000;
	}
	TRemiFinishParameter* Par8 = GetParameter<TRemiFinishParameter> ("Par finish","TRemiFinishParameter");
	if (Par8)
	{
		Par8->polycon[0] = 0;
		Par8->polycon[1] = 0;
		Par8->polycon[2] = 0;
		Par8->polycon[3] = 0;
		Par8->scale_1 = 1.000000;
		Par8->scale_2 = 1.000000;
		Par8->scale_3 = 1.000000;
		Par8->scale_12 = 1.000000;
		Par8->scale_13 = 1.000000;
		Par8->scale_23 = 1.000000;
		Par8->scale_123 = 1.000000;
		Par8->scale_default = 1.000000;
		Par8->RadialEfficiencyCorrection = 0.000000;
		Par8->P_Proj = 2.600000;
		Par8->OutOfPlane = 10.000000;
		Par8->AlignedAxisTol = 10.000000;
		Par8->OrientedAxisTol = 10.000000;
		Par8->SmallTransMomentum = 0.500000;
	}
}
