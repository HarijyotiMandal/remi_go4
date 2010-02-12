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
	SetWindowCondition("c_Tsum_u",9788.14,12245.8);
	SetWindowCondition("c_Tsum_v",10042.4,12076.3);
	SetWindowCondition("c_Tsum_w",10211.9,13093.2);
	SetWindowCondition("c_Tof_r1",27012.7,29046.6);

	x[0] = -20;	y[0] = -20;
	x[1] = -20;	y[1] = 20;
	x[2] = 20;	y[2] = 20;
	x[3] = 20;	y[3] = -20;
	x[4] = -20;	y[4] = -20;
	SetPolyCondition("Poly_r1",5,x,y);

	SetWindowCondition("c_Tsum_x",0,20000);
	SetWindowCondition("c_Tsum_y",0,20000);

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
		Par2->SIZE_PIXEL = 9850.000000;
		Par2->SIZE_MM = 80.000000;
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
	TRemiDelaylineParameter* Par4 = GetParameter<TRemiDelaylineParameter> ("Par r hexanode","TRemiDelaylineParameter");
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
		Par4->SIZE_PIXEL = 9850.000000;
		Par4->SIZE_MM = 80.000000;
	}
	TRemiReconstructParameter* Par5 = GetParameter<TRemiReconstructParameter> ("Par r reconstruct","TRemiReconstructParameter");
	if (Par5)
	{
		Par5->useTsumCheckHits = 0;
		Par5->TsumCheckLastHit = 1;
		Par5->useRecoDelayline = 0;
		Par5->useRecoMCP = 0;
		Par5->TsumCenter1 = 0.000000;
		Par5->TsumCenter2 = 0.000000;
		Par5->TsumCenter3 = 0.000000;
	}
}
