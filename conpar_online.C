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
	SetWindowCondition("c_Tof_e1",0,500);

	x[0] = 50;	y[0] = 50;
	x[1] = 50;	y[1] = 50;
	x[2] = 50;	y[2] = 50;
	x[3] = 50;	y[3] = 50;
	x[4] = 50;	y[4] = 50;
	SetPolyCondition("Poly_e1",5,x,y);

	SetWindowCondition("c_Tof_e2",0,500);

	x[0] = 50;	y[0] = 50;
	x[1] = 50;	y[1] = 50;
	x[2] = 50;	y[2] = 50;
	x[3] = 50;	y[3] = 50;
	x[4] = 50;	y[4] = 50;
	SetPolyCondition("Poly_e2",5,x,y);

	SetWindowCondition("c_Tof_e3",0,500);

	x[0] = 50;	y[0] = 50;
	x[1] = 50;	y[1] = 50;
	x[2] = 50;	y[2] = 50;
	x[3] = 50;	y[3] = 50;
	x[4] = 50;	y[4] = 50;
	SetPolyCondition("Poly_e3",5,x,y);

	SetWindowCondition("c_Tsum_u",0,20000);
	SetWindowCondition("c_Tsum_v",0,20000);
	SetWindowCondition("c_Tsum_w",0,20000);
	SetWindowCondition("c_Tof_i1",0,55000);

	x[0] = 50;	y[0] = 50;
	x[1] = 50;	y[1] = 50;
	x[2] = 50;	y[2] = 50;
	x[3] = 50;	y[3] = 50;
	x[4] = 50;	y[4] = 50;
	SetPolyCondition("Poly_i1",5,x,y);

	SetWindowCondition("c_Tof_i2",0,55000);

	x[0] = 50;	y[0] = 50;
	x[1] = 50;	y[1] = 50;
	x[2] = 50;	y[2] = 50;
	x[3] = 50;	y[3] = 50;
	x[4] = 50;	y[4] = 50;
	SetPolyCondition("Poly_i2",5,x,y);

	SetWindowCondition("c_Tsum_x",0,20000);
	SetWindowCondition("c_Tsum_y",0,20000);
	SetWindowCondition("c_PxSum",-10,10);
	SetWindowCondition("c_PySum",-10,10);
	SetWindowCondition("c_PzSum",-50,50);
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
	TRemiAcqirisCfdParameter* Par1 = GetParameter<TRemiAcqirisCfdParameter> ("Par Chan 3 Acq CFD","TRemiAcqirisCfdParameter");
	if (Par1)
	{
		Par1->Threshold = 30.000000;
		Par1->Delay = 4.000000;
		Par1->Fraction = 0.500000;
		Par1->Walk = 0.000000;
	}
	TRemiUnpackParameter* Par2 = GetParameter<TRemiUnpackParameter> ("Par unpack global","TRemiUnpackParameter");
	if (Par2)
	{
		Par2->to = 0.000000;
	}
	TRemiHexAnodeParameter* Par3 = GetParameter<TRemiHexAnodeParameter> ("Par e hexanode","TRemiHexAnodeParameter");
	if (Par3)
	{
		Par3->scaleU = 1.000000;
		Par3->scaleV = 0.970000;
		Par3->scaleW = 0.950000;
		Par3->shiftW = -2.000000;
		Par3->distancemax = 1.000000;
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
	TRemiReconstructParameter* Par4 = GetParameter<TRemiReconstructParameter> ("Par e reconstruct","TRemiReconstructParameter");
	if (Par4)
	{
		Par4->useTsumCheckHits = 0;
		Par4->TsumCheckLastHit = 1;
		Par4->useRecoDelayline = 0;
		Par4->useRecoMCP = 0;
		Par4->TsumCenter1 = 0.000000;
		Par4->TsumCenter2 = 0.000000;
		Par4->TsumCenter3 = 0.000000;
	}
	TRemiDelaylineParameter* Par5 = GetParameter<TRemiDelaylineParameter> ("Par i delayline","TRemiDelaylineParameter");
	if (Par5)
	{
		Par5->scaleX = 1.000000;
		Par5->scaleY = 0.970000;
		Par5->xo[0] = 0.000000;
		Par5->xo[1] = 0.000000;
		Par5->xo[2] = 0.000000;
		Par5->yo[0] = 0.000000;
		Par5->yo[1] = 0.000000;
		Par5->yo[2] = 0.000000;
		Par5->phi = 0.000000;
		Par5->size_raw = 9850.000000;
		Par5->size_mm = 80.000000;
	}
	TRemiCalcParameter* Par6 = GetParameter<TRemiCalcParameter> ("Par analysis global","TRemiCalcParameter");
	if (Par6)
	{
		Par6->P_Proj = 1.000000;
	}
	TRemiMomentumParameter* Par7 = GetParameter<TRemiMomentumParameter> ("Par e momentum","TRemiMomentumParameter");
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
	TRemiMomentumParameter* Par8 = GetParameter<TRemiMomentumParameter> ("Par i momentum","TRemiMomentumParameter");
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
