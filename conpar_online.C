#include "ConPar.Ch"

Bool_t conpar_online()
{
	// #ifndef __GO4ANAMACRO__
	// cout << "Macro can execute only in analysis" << endl;
	// return kFALSE;
	// #endif

	Double_t x[200], y[200];

	// Set Conditions

	SetWindowCondition("c_plongsum",-0.2,0.2);
	SetWindowCondition("c_PxSum",-5,5);
	SetWindowCondition("c_PySum",-5,5);
	SetWindowCondition("c_PzSum",-2,2);
	SetWindowCondition("c_ene1",0,35);

	SetWindowConditionInArray("c_Ener_e",0,0,35);
	SetWindowConditionInArray("c_Ener_e",1,0,35);
	SetWindowConditionInArray("c_Ener_e",2,0,35);
	SetWindowConditionInArray("c_Ener_e",3,0,35);
	SetWindowConditionInArray("c_Ener_e",4,0,35);
	SetWindowConditionInArray("c_Ener_e",5,19.2016,20.0217);
	SetWindowConditionInArray("c_Ener_e",6,3.98957,5.7937);
	SetWindowConditionInArray("c_Ener_e",7,7.18779,8.86891);
	SetWindowConditionInArray("c_Ener_e",8,10.222,12.0671);
	SetWindowConditionInArray("c_Ener_e",9,13.7892,15.2653);
	SetWindowConditionInArray("c_Ener_e",10,16.9875,18.5866);
	SetWindowConditionInArray("c_Ener_e",11,20.3,21.8);


	SetWindowConditionInArray("c_AdcEner_e",0,0,4095);
	SetWindowConditionInArray("c_AdcEner_e",1,0,4095);
	SetWindowConditionInArray("c_AdcEner_e",2,0,4095);
	SetWindowConditionInArray("c_AdcEner_e",3,0,4095);
	SetWindowConditionInArray("c_AdcEner_e",4,0,4095);
	SetWindowConditionInArray("c_AdcEner_e",5,0,4095);


	SetWindowConditionInArray("c_Plong_e",0,-1.5,-0.04);
	SetWindowConditionInArray("c_Plong_e",1,0,1.5);

	SetWindowCondition("c_Px_e1",-1.5,1.5);
	SetWindowCondition("c_Py_e1",-1.5,1.5);
	SetWindowCondition("c_Plong_e1",-1.99732,1.97721);
	SetWindowCondition("c_en_e1",0,35);

	SetWindowConditionInArray("c_DelayEn_e1",0,0,4095);
	SetWindowConditionInArray("c_DelayEn_e1",1,0,4095);
	SetWindowConditionInArray("c_DelayEn_e1",2,0,4095);
	SetWindowConditionInArray("c_DelayEn_e1",3,0,4095);
	SetWindowConditionInArray("c_DelayEn_e1",4,0,4095);
	SetWindowConditionInArray("c_DelayEn_e1",5,0,4095);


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
		Par3->scaleX = 1.000000;
		Par3->scaleY = 1.000000;
		Par3->scaleT = 0.827600;
		Par3->shiftX = 0.560000;
		Par3->shiftY = 0.610000;
		Par3->shiftT = 0.000000;
		Par3->scalePx = 1.010000;
		Par3->scalePy = 0.990000;
		Par3->scalePz = 1.068000;
		Par3->shiftV_x = 0.000000;
		Par3->shiftV_y = -0.001000;
		Par3->scaleEn = 0.951000;
		Par3->MagneticField = 7.760000;
		Par3->u = -144.000000;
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
		Par4->scaleX = 1.000000;
		Par4->scaleY = 1.000000;
		Par4->scaleT = 0.830170;
		Par4->shiftX = -0.450000;
		Par4->shiftY = -5.160000;
		Par4->shiftT = 0.000000;
		Par4->scalePx = 1.000000;
		Par4->scalePy = 1.000000;
		Par4->scalePz = 1.000000;
		Par4->shiftV_x = 0.000000;
		Par4->shiftV_y = 0.000000;
		Par4->scaleEn = 1.000000;
		Par4->MagneticField = 7.760000;
		Par4->u = 144.000000;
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
}
