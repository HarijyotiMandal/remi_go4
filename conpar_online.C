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
	SetWindowCondition("c_Tof_e1",12669.5,15127.1);

	x[0] = -50;	y[0] = -50;
	x[1] = -50;	y[1] = 50;
	x[2] = 50;	y[2] = 50;
	x[3] = 50;	y[3] = -50;
	x[4] = -50;	y[4] = -50;
	SetPolyCondition("Poly_e1",5,x,y);

	SetWindowCondition("c_Rad_e1",10,20);
	SetWindowCondition("c_Tof_e2",12245.8,17669.5);

	x[0] = -50;	y[0] = -50;
	x[1] = -50;	y[1] = 50;
	x[2] = 50;	y[2] = 50;
	x[3] = 50;	y[3] = -50;
	x[4] = -50;	y[4] = -50;
	SetPolyCondition("Poly_e2",5,x,y);

	SetWindowCondition("c_Rad_e2",10,20);
	SetWindowCondition("c_Tof_e3",0,200);

	x[0] = -50;	y[0] = -50;
	x[1] = -50;	y[1] = 50;
	x[2] = 50;	y[2] = 50;
	x[3] = 50;	y[3] = -50;
	x[4] = -50;	y[4] = -50;
	SetPolyCondition("Poly_e3",5,x,y);

	SetWindowCondition("c_Rad_e3",10,20);
	SetWindowCondition("c_Tsum_u",9788.14,12245.8);
	SetWindowCondition("c_Tsum_v",10042.4,12076.3);
	SetWindowCondition("c_Tsum_w",10211.9,13093.2);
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

	SetWindowCondition("c_Tsum_x",0,20000);
	SetWindowCondition("c_Tsum_y",0,20000);
	SetWindowCondition("c_psum",-50,50);
	SetWindowCondition("c_esum",0,150);
	SetWindowCondition("c_ene1",0,200);
	SetWindowCondition("c_ene2",0,200);
	SetWindowCondition("c_ene3",0,200);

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
	TRemiHexAnodeParameter* Par2 = GetParameter<TRemiHexAnodeParameter> ("Par e hexanode","TRemiHexAnodeParameter");
	if (Par2)
	{
		Par2->scaleU = 1.020000;
		Par2->scaleV = 1.020000;
		Par2->scaleW = 0.960000;
		Par2->shiftW = -0.300000;
		Par2->distancemax = 1.000000;
		Par2->xo[0] = 0.000000;
		Par2->xo[1] = 0.000000;
		Par2->xo[2] = 0.000000;
		Par2->yo[0] = 0.000000;
		Par2->yo[1] = 0.000000;
		Par2->yo[2] = 0.000000;
		Par2->phi = 51.000000;
		Par2->size_raw = 9850.000000;
		Par2->size_mm = 80.000000;
	}
	TRemiReconstructParameter* Par3 = GetParameter<TRemiReconstructParameter> ("Par e reconstruct","TRemiReconstructParameter");
	if (Par3)
	{
		Par3->useTsumCheckHits = 0;
		Par3->TsumCheckLastHit = 1;
		Par3->useRecoDelayline = 0;
		Par3->useRecoMCP = 0;
		Par3->TsumCenter1 = 0.000000;
		Par3->TsumCenter2 = 0.000000;
		Par3->TsumCenter3 = 0.000000;
	}
	TRemiDelaylineParameter* Par4 = GetParameter<TRemiDelaylineParameter> ("Par i delayline","TRemiDelaylineParameter");
	if (Par4)
	{
		Par4->scaleX = 1.000000;
		Par4->scaleY = 0.970000;
		Par4->xo[0] = 0.000000;
		Par4->xo[1] = 0.000000;
		Par4->xo[2] = 0.000000;
		Par4->yo[0] = 0.000000;
		Par4->yo[1] = 0.000000;
		Par4->yo[2] = 0.000000;
		Par4->phi = 0.000000;
<<<<<<< .mine
		Par4->size_raw = 9850.000000;
		Par4->size_mm = 80.000000;
=======
		Par4->size_raw = 5500.000000;
		Par4->size_mm = 80.000000;
>>>>>>> .r643
	}
<<<<<<< .mine
	TRemiCalcParameter* Par5 = GetParameter<TRemiCalcParameter> ("Par analysis global","TRemiCalcParameter");
	if (Par5)
	{
		Par5->P_Proj = 1.000000;
	}
=======
>>>>>>> .r643
	TRemiMomentumParameter* Par6 = GetParameter<TRemiMomentumParameter> ("Par e momentum","TRemiMomentumParameter");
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
	TRemiMomentumParameter* Par7 = GetParameter<TRemiMomentumParameter> ("Par i momentum","TRemiMomentumParameter");
	if (Par7)
	{
		Par7->scalePx = 1.000000;
		Par7->scalePy = 1.000000;
		Par7->scalePz = 1.000000;
		Par7->scaleT = 1.000000;
		Par7->shiftT = 0.000000;
		Par7->shiftX = 0.000000;
		Par7->shiftY = 0.000000;
		Par7->shiftV_x = 0.000000;
		Par7->shiftV_y = 0.000000;
		Par7->MinRadius = 0.000000;
		Par7->MagneticField = 0.000000;
		Par7->NewtonPo = 2.000000;
		Par7->NewtonEpsilon = 0.000100;
		Par7->NewtonMaxI = 20;
		Par7->ACCEL_DIRECTION = 1;
		Par7->u = 20.000000;
		Par7->accel = 0.110000;
		Par7->drift = 0.220000;
		Par7->MASS = 1;
		Par7->CHARGE = -1;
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
