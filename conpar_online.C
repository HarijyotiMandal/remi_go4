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
	TRemiSpectParameter* Par1 = GetParameter<TRemiSpectParameter> ("Par Spectrometer","TRemiSpectParameter");
	if (Par1)
	{
		Par1->AccelLength = 10.000000;
		Par1->DriftLength = 0.000000;
		Par1->Voltage = 100.000000;
		Par1->MagneticField = 0.000000;
	}
	TRemiSingleParameter* Par2 = GetParameter<TRemiSingleParameter> ("Par single 0","TRemiSingleParameter");
	if (Par2)
	{
		Par2->RelativeIntensity = 1.000000;
		Par2->Momentum = 0.000000;
		Par2->Beta = 0.000000;
		Par2->Temperature = 10.000000;
	}
	TRemiIonParameter* Par3 = GetParameter<TRemiIonParameter> ("Par single 0 ion","TRemiIonParameter");
	if (Par3)
	{
		Par3->Mass = 4;
		Par3->Charge = 1;
	}
	TRemiSingleParameter* Par4 = GetParameter<TRemiSingleParameter> ("Par single 1","TRemiSingleParameter");
	if (Par4)
	{
		Par4->RelativeIntensity = 0.500000;
		Par4->Momentum = 0.000000;
		Par4->Beta = 0.000000;
		Par4->Temperature = 10.000000;
	}
	TRemiIonParameter* Par5 = GetParameter<TRemiIonParameter> ("Par single 1 ion","TRemiIonParameter");
	if (Par5)
	{
		Par5->Mass = 28;
		Par5->Charge = 1;
	}
	TRemiSingleParameter* Par6 = GetParameter<TRemiSingleParameter> ("Par single 2","TRemiSingleParameter");
	if (Par6)
	{
		Par6->RelativeIntensity = 0.200000;
		Par6->Momentum = 0.000000;
		Par6->Beta = 0.000000;
		Par6->Temperature = 10.000000;
	}
	TRemiIonParameter* Par7 = GetParameter<TRemiIonParameter> ("Par single 2 ion","TRemiIonParameter");
	if (Par7)
	{
		Par7->Mass = 32;
		Par7->Charge = 1;
	}
}
