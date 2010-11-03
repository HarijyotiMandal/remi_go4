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
	SetWindowCondition("c_Tof_e1",22.3577,230.691);

	x[0] = -50;	y[0] = -50;
	x[1] = -50;	y[1] = 50;
	x[2] = 50;	y[2] = 50;
	x[3] = 50;	y[3] = -50;
	x[4] = -50;	y[4] = -50;
	SetPolyCondition("Poly_e1",5,x,y);

	SetWindowCondition("c_Rad_e1",-3.79404,28.811);
	SetWindowCondition("c_Tof_e2",-8.22369,345.395);

	x[0] = -50;	y[0] = -50;
	x[1] = -50;	y[1] = 50;
	x[2] = 50;	y[2] = 50;
	x[3] = 50;	y[3] = -50;
	x[4] = -50;	y[4] = -50;
	SetPolyCondition("Poly_e2",5,x,y);

	SetWindowCondition("c_Rad_e2",-1.48026,19.9836);
	SetWindowCondition("c_Tof_e3",0,200);

	x[0] = -50;	y[0] = -50;
	x[1] = -50;	y[1] = 50;
	x[2] = 50;	y[2] = 50;
	x[3] = 50;	y[3] = -50;
	x[4] = -50;	y[4] = -50;
	SetPolyCondition("Poly_e3",5,x,y);

	SetWindowCondition("c_Rad_e3",10,20);
	SetWindowCondition("c_Tsum_xe",3030.65,3188.7);
	SetWindowCondition("c_Tsum_ye",3079.17,3241.45);
	SetWindowCondition("c_Tof_i1",12198.1,12393.3);

	x[0] = -50;	y[0] = -50;
	x[1] = -50;	y[1] = 50;
	x[2] = 50;	y[2] = 50;
	x[3] = 50;	y[3] = -50;
	x[4] = -50;	y[4] = -50;
	SetPolyCondition("Poly_i1",5,x,y);

	SetWindowCondition("c_Tof_i2",12243.1,12387);

	x[0] = -50;	y[0] = -50;
	x[1] = -50;	y[1] = 50;
	x[2] = 50;	y[2] = 50;
	x[3] = 50;	y[3] = -50;
	x[4] = -50;	y[4] = -50;
	SetPolyCondition("Poly_i2",5,x,y);

	SetWindowCondition("c_Tsum_xi",3097.9,3272.04);
	SetWindowCondition("c_Tsum_yi",3535.09,3693.28);
	SetWindowCondition("c_psum",-50,50);
	SetWindowCondition("c_ene1",-0.246711,131.25);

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
		Par1->to = 16.900000;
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
	TRemiMomentumParameter* Par5 = GetParameter<TRemiMomentumParameter> ("Par e momentum","TRemiMomentumParameter");
	if (Par5)
	{
		Par5->scalePx = 1.000000;
		Par5->scalePy = 1.000000;
		Par5->scalePz = 1.000000;
		Par5->scaleT = 0.947000;
		Par5->shiftT = 0.000000;
		Par5->shiftX = 0.925000;
		Par5->shiftY = 1.613000;
		Par5->shiftV_x = 0.000000;
		Par5->shiftV_y = -0.000275;
		Par5->MinRadius = 0.000000;
		Par5->MagneticField = 8.600000;
		Par5->NewtonPo = -20.000000;
		Par5->NewtonEpsilon = 0.000100;
		Par5->NewtonMaxI = 20;
		Par5->ACCEL_DIRECTION = 1;
		Par5->u = -126.400002;
		Par5->accel = 0.124600;
		Par5->drift = 0.010000;
		Par5->MASS = 1;
		Par5->CHARGE = -1;
	}
	TRemiMomentumParameter* Par6 = GetParameter<TRemiMomentumParameter> ("Par i momentum","TRemiMomentumParameter");
	if (Par6)
	{
		Par6->scalePx = 1.000000;
		Par6->scalePy = 1.000000;
		Par6->scalePz = 1.000000;
		Par6->scaleT = 0.853510;
		Par6->shiftT = 0.000000;
		Par6->shiftX = -0.350000;
		Par6->shiftY = 2.250000;
		Par6->shiftV_x = 0.000000;
		Par6->shiftV_y = -0.000275;
		Par6->MinRadius = 0.000000;
		Par6->MagneticField = 8.600000;
		Par6->NewtonPo = -20.000000;
		Par6->NewtonEpsilon = 0.000100;
		Par6->NewtonMaxI = 20;
		Par6->ACCEL_DIRECTION = -1;
		Par6->u = 126.400002;
		Par6->accel = 0.124600;
		Par6->drift = 0.010000;
		Par6->MASS = 72920;
		Par6->CHARGE = 1;
	}
	TRemiFinishParameter* Par7 = GetParameter<TRemiFinishParameter> ("Par finish","TRemiFinishParameter");
	if (Par7)
	{
		Par7->polycon[0] = 0;
		Par7->polycon[1] = 0;
		Par7->polycon[2] = 0;
		Par7->polycon[3] = 0;
		Par7->scale_1 = 1.000000;
		Par7->scale_2 = 1.000000;
		Par7->scale_3 = 1.000000;
		Par7->scale_12 = 1.000000;
		Par7->scale_13 = 1.000000;
		Par7->scale_23 = 1.000000;
		Par7->scale_123 = 1.000000;
		Par7->scale_default = 1.000000;
		Par7->RadialEfficiencyCorrection = 0.000000;
		Par7->P_Proj = 2.600000;
		Par7->OutOfPlane = 10.000000;
		Par7->AlignedAxisTol = 10.000000;
		Par7->OrientedAxisTol = 10.000000;
		Par7->SmallTransMomentum = 0.500000;
	}
}
