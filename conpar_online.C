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
	SetWindowCondition("c_Tof_e1",0,1000);

	x[0] = -41;	y[0] = -41;
	x[1] = -41;	y[1] = 41;
	x[2] = 41;	y[2] = 41;
	x[3] = 41;	y[3] = -41;
	x[4] = -41;	y[4] = -41;
	SetPolyCondition("Poly_e1",5,x,y);

	SetWindowCondition("c_Rad_e1",0,41);
	SetWindowCondition("c_Tsum_xe",0,20000);
	SetWindowCondition("c_Tsum_ye",0,20000);
	SetWindowCondition("c_Tof_i1",11795.4,12831.6);

	x[0] = -41;	y[0] = -41;
	x[1] = -41;	y[1] = 41;
	x[2] = 41;	y[2] = 41;
	x[3] = 41;	y[3] = -41;
	x[4] = -41;	y[4] = -41;
	SetPolyCondition("Poly_i1",5,x,y);

	SetWindowCondition("c_Tsum_xi",0,20000);
	SetWindowCondition("c_Tsum_yi",0,20000);
	SetWindowCondition("c_plongsum",-2,2);
	SetWindowCondition("c_PxSum",-15,15);
	SetWindowCondition("c_PySum",-15,15);
	SetWindowCondition("c_PzSum",-5,5);
	SetWindowCondition("c_ene1",0,35);

	SetWindowConditionInArray("c_Ener_e",0,0,35);
	SetWindowConditionInArray("c_Ener_e",1,0,35);
	SetWindowConditionInArray("c_Ener_e",2,0,35);
	SetWindowConditionInArray("c_Ener_e",3,0,35);
	SetWindowConditionInArray("c_Ener_e",4,0,35);
	SetWindowConditionInArray("c_Ener_e",5,0,35);
	SetWindowConditionInArray("c_Ener_e",6,0,35);
	SetWindowConditionInArray("c_Ener_e",7,0,35);
	SetWindowConditionInArray("c_Ener_e",8,0,35);
	SetWindowConditionInArray("c_Ener_e",9,0,35);
	SetWindowConditionInArray("c_Ener_e",10,0,35);
	SetWindowConditionInArray("c_Ener_e",11,0,35);


	SetWindowConditionInArray("c_AdcEner_e",0,0,4095);
	SetWindowConditionInArray("c_AdcEner_e",1,0,4095);
	SetWindowConditionInArray("c_AdcEner_e",2,0,4095);
	SetWindowConditionInArray("c_AdcEner_e",3,0,4095);
	SetWindowConditionInArray("c_AdcEner_e",4,0,4095);
	SetWindowConditionInArray("c_AdcEner_e",5,0,4095);


	SetWindowConditionInArray("c_Plong_e",0,-10,10);
	SetWindowConditionInArray("c_Plong_e",1,-10,10);

	SetWindowCondition("c_Px_e1",-1.5,1.5);
	SetWindowCondition("c_Py_e1",-1.5,1.5);
	SetWindowCondition("c_Plong_e1",-2,2);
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
	TRemiUnpackParameter* Par1 = GetParameter<TRemiUnpackParameter> ("Par unpack global","TRemiUnpackParameter");
	if (Par1)
	{
		Par1->to = 0.000000;
		Par1->delay_shift = 0.000000;
	}
	TRemiTofRelatedParameter* Par2 = GetParameter<TRemiTofRelatedParameter> ("Par e tof related","TRemiTofRelatedParameter");
	if (Par2)
	{
		Par2->tof_center[0] = 60.000000;
		Par2->tof_center[1] = 0.000000;
		Par2->tof_center[2] = 0.000000;
	}
	TRemiDelaylineParameter* Par3 = GetParameter<TRemiDelaylineParameter> ("Par e delayline","TRemiDelaylineParameter");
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
	TRemiTofRelatedParameter* Par4 = GetParameter<TRemiTofRelatedParameter> ("Par i tof related","TRemiTofRelatedParameter");
	if (Par4)
	{
		Par4->tof_center[0] = 12315.000000;
		Par4->tof_center[1] = 0.000000;
		Par4->tof_center[2] = 0.000000;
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
	TRemiCalcParameterElecCal* Par7 = GetParameter<TRemiCalcParameterElecCal> ("Par e Energy calibration","TRemiCalcParameterElecCal");
	if (Par7)
	{
		Par7->energy_offset = 2.000000;
		Par7->energy_dist = 3.200000;
		Par7->height1 = 1000.000000;
		Par7->height2 = 500.000000;
	}
	TRemiMomentumParameter* Par8 = GetParameter<TRemiMomentumParameter> ("Par e momentum","TRemiMomentumParameter");
	if (Par8)
	{
		Par8->scaleX = 1.000000;
		Par8->scaleY = 1.000000;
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
	TRemiMomentumParameter* Par9 = GetParameter<TRemiMomentumParameter> ("Par i momentum","TRemiMomentumParameter");
	if (Par9)
	{
		Par9->scaleX = 1.000000;
		Par9->scaleY = 1.000000;
		Par9->scaleT = 1.000000;
		Par9->shiftX = 0.000000;
		Par9->shiftY = 0.000000;
		Par9->shiftT = 0.000000;
		Par9->scalePx = 1.000000;
		Par9->scalePy = 1.000000;
		Par9->scalePz = 1.000000;
		Par9->shiftV_x = 0.000000;
		Par9->shiftV_y = 0.000000;
		Par9->scaleEn = 1.000000;
		Par9->MagneticField = 0.000000;
		Par9->u = 20.000000;
		Par9->accel = 0.110000;
		Par9->drift = 0.220000;
		Par9->ACCEL_DIRECTION = 1;
		Par9->MASS = 1;
		Par9->CHARGE = -1;
		Par9->MinRadius = 0.000000;
		Par9->NewtonPo = 2.000000;
		Par9->NewtonEpsilon = 0.000100;
		Par9->NewtonMaxI = 20;
	}
	TRemiFinishParameter* Par10 = GetParameter<TRemiFinishParameter> ("Par finish","TRemiFinishParameter");
	if (Par10)
	{
		Par10->P_Proj = 0.000000;
	}
}
