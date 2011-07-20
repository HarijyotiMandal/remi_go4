#include "ConPar.Ch"

Bool_t conpar_online()
{
	// #ifndef __GO4ANAMACRO__
	// cout << "Macro can execute only in analysis" << endl;
	// return kFALSE;
	// #endif

	Double_t x[200], y[200];

	// Set Conditions

	SetWindowCondition("c_PxSum",-10,10,0,0);
	SetWindowCondition("c_PySum",-10,10,0,0);
	SetWindowCondition("c_PzSum",-50,50,0,0);
	SetWindowCondition("c_esum",0,150,0,0);

	x[0] = 1805;	y[0] = 7765;
	x[1] = 4547.04;	y[1] = 6902.76;
	x[2] = 4867.84;	y[2] = 6384.2;
	x[3] = 5051.15;	y[3] = 6100.81;
	x[4] = 5242.1;	y[4] = 5853.59;
	x[5] = 5486.51;	y[5] = 5527.99;
	x[6] = 5585.81;	y[6] = 5606.37;
	x[7] = 5249.74;	y[7] = 6034.48;
	x[8] = 5066.42;	y[8] = 6275.67;
	x[9] = 4692.16;	y[9] = 6987.17;
	x[10] = 1805;	y[10] = 7765;
	SetPolyCondition("c_TofCoin_i",11,x,y,0,0);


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
	TRemiMomentumParameter* Par2 = GetParameter<TRemiMomentumParameter> ("Par e momentum","TRemiMomentumParameter");
	if (Par2)
	{
		Par2->scaleX = 1.000000;
		Par2->scaleY = 1.000000;
		Par2->scaleT = 1.000000;
		Par2->shiftX = 0.000000;
		Par2->shiftY = 0.000000;
		Par2->shiftT = 0.000000;
		Par2->scalePx = 1.000000;
		Par2->scalePy = 1.000000;
		Par2->scalePz = 1.000000;
		Par2->shiftV_x = 0.000000;
		Par2->shiftV_y = 0.000000;
		Par2->scaleEn = 1.000000;
		Par2->MagneticField = 0.000000;
		Par2->u = 20.000000;
		Par2->accel = 0.110000;
		Par2->drift = 0.220000;
		Par2->ACCEL_DIRECTION = 1;
		Par2->MASS = 1;
		Par2->CHARGE = -1;
		Par2->MinRadius = 0.000000;
		Par2->NewtonPo = 2.000000;
		Par2->NewtonEpsilon = 0.000100;
		Par2->NewtonMaxI = 20;
	}
	TRemiMomentumParameter* Par3 = GetParameter<TRemiMomentumParameter> ("Par i momentum","TRemiMomentumParameter");
	if (Par3)
	{
		Par3->scaleX = 1.000000;
		Par3->scaleY = 1.000000;
		Par3->scaleT = 1.000000;
		Par3->shiftX = 0.000000;
		Par3->shiftY = 0.000000;
		Par3->shiftT = 0.000000;
		Par3->scalePx = 1.000000;
		Par3->scalePy = 1.000000;
		Par3->scalePz = 1.000000;
		Par3->shiftV_x = 0.000000;
		Par3->shiftV_y = 0.000000;
		Par3->scaleEn = 1.000000;
		Par3->MagneticField = 0.000000;
		Par3->u = 20.000000;
		Par3->accel = 0.110000;
		Par3->drift = 0.220000;
		Par3->ACCEL_DIRECTION = 1;
		Par3->MASS = 1;
		Par3->CHARGE = -1;
		Par3->MinRadius = 0.000000;
		Par3->NewtonPo = 2.000000;
		Par3->NewtonEpsilon = 0.000100;
		Par3->NewtonMaxI = 20;
	}
}
