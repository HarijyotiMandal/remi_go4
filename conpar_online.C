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

	TObjArray* DataMembers;
	DataMembers = OpenParameter ("Par Auto HistExport");
		SetParameterMember (DataMembers, "useAutoExport", "0");
		SetParameterMember (DataMembers, "SearchString", "*");
		SetParameterMember (DataMembers, "AsciiFolder", "hist/");
		SetParameterMember (DataMembers, "useGnuplot", "0");
		SetParameterMember (DataMembers, "EpsFolder", "hist/");
	SaveParameter (DataMembers, "Par Auto HistExport");
	
	DataMembers = OpenParameter ("Par Spectrometer");
		SetParameterMember (DataMembers, "AccelLength", "10.000000");
		SetParameterMember (DataMembers, "DriftLength", "0.000000");
		SetParameterMember (DataMembers, "Voltage", "100.000000");
		SetParameterMember (DataMembers, "MagneticField", "0.000000");
	SaveParameter (DataMembers, "Par Spectrometer");
	
	DataMembers = OpenParameter ("Par Beam");
		SetParameterMember (DataMembers, "Velocity", "1.000000");
		SetParameterMember (DataMembers, "Theta", "90.000000");
		SetParameterMember (DataMembers, "Phi", "270.000000");
	SaveParameter (DataMembers, "Par Beam");
	
	DataMembers = OpenParameter ("Par single 0");
		SetParameterMember (DataMembers, "RelativeIntensity", "1.000000");
		SetParameterMember (DataMembers, "Momentum", "1.000000");
		SetParameterMember (DataMembers, "Beta", "0.000000");
		SetParameterMember (DataMembers, "Theta", "0.000000");
		SetParameterMember (DataMembers, "Phi", "0.000000");
		SetParameterMember (DataMembers, "Temperature", "10.000000");
	SaveParameter (DataMembers, "Par single 0");
	
	DataMembers = OpenParameter ("Par single 0 ion");
		SetParameterMember (DataMembers, "Mass", "4");
		SetParameterMember (DataMembers, "Charge", "1");
	SaveParameter (DataMembers, "Par single 0 ion");
	
	DataMembers = OpenParameter ("Par single 1");
		SetParameterMember (DataMembers, "RelativeIntensity", "0.500000");
		SetParameterMember (DataMembers, "Momentum", "0.000000");
		SetParameterMember (DataMembers, "Beta", "0.000000");
		SetParameterMember (DataMembers, "Theta", "0.000000");
		SetParameterMember (DataMembers, "Phi", "0.000000");
		SetParameterMember (DataMembers, "Temperature", "10.000000");
	SaveParameter (DataMembers, "Par single 1");
	
	DataMembers = OpenParameter ("Par single 1 ion");
		SetParameterMember (DataMembers, "Mass", "28");
		SetParameterMember (DataMembers, "Charge", "1");
	SaveParameter (DataMembers, "Par single 1 ion");
	
	DataMembers = OpenParameter ("Par single 2");
		SetParameterMember (DataMembers, "RelativeIntensity", "0.200000");
		SetParameterMember (DataMembers, "Momentum", "0.000000");
		SetParameterMember (DataMembers, "Beta", "0.000000");
		SetParameterMember (DataMembers, "Theta", "0.000000");
		SetParameterMember (DataMembers, "Phi", "0.000000");
		SetParameterMember (DataMembers, "Temperature", "10.000000");
	SaveParameter (DataMembers, "Par single 2");
	
	DataMembers = OpenParameter ("Par single 2 ion");
		SetParameterMember (DataMembers, "Mass", "32");
		SetParameterMember (DataMembers, "Charge", "1");
	SaveParameter (DataMembers, "Par single 2 ion");
	
	DataMembers = OpenParameter ("Par double 0");
		SetParameterMember (DataMembers, "RelativeIntensity", "1.000000");
		SetParameterMember (DataMembers, "Distance", "1.000000");
		SetParameterMember (DataMembers, "Beta", "1.000000");
		SetParameterMember (DataMembers, "Theta", "0.000000");
		SetParameterMember (DataMembers, "Phi", "0.000000");
		SetParameterMember (DataMembers, "Temperature", "10.000000");
	SaveParameter (DataMembers, "Par double 0");
	
	DataMembers = OpenParameter ("Par double 0 ionA");
		SetParameterMember (DataMembers, "Mass", "1");
		SetParameterMember (DataMembers, "Charge", "1");
	SaveParameter (DataMembers, "Par double 0 ionA");
	
	DataMembers = OpenParameter ("Par double 0 ionB");
		SetParameterMember (DataMembers, "Mass", "1");
		SetParameterMember (DataMembers, "Charge", "1");
	SaveParameter (DataMembers, "Par double 0 ionB");
	
}
