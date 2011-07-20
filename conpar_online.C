#include "ConPar.Ch"

Bool_t conpar_online()
{
	// #ifndef __GO4ANAMACRO__
	// cout << "Macro can execute only in analysis" << endl;
	// return kFALSE;
	// #endif

	Double_t x[200], y[200];

	// Set Conditions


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
	TRemiGaussParameter* Par1 = GetParameter<TRemiGaussParameter> ("Par Input Gauss","TRemiGaussParameter");
	if (Par1)
	{
		Par1->Center = 28.000000;
		Par1->Sigma = 0.700000;
		Par1->Amplitude = 1.000000;
		Par1->Offset = 0.000000;
	}
	TRemiGaussParameter* Par2 = GetParameter<TRemiGaussParameter> ("Par Time Filter","TRemiGaussParameter");
	if (Par2)
	{
		Par2->Center = 0.000000;
		Par2->Sigma = 100.000000;
		Par2->Amplitude = 1.000000;
		Par2->Offset = 0.000000;
	}
	TRemiDelayParameter* Par3 = GetParameter<TRemiDelayParameter> ("Par delay","TRemiDelayParameter");
	if (Par3)
	{
		Par3->Delay = -30.000000;
	}
}
