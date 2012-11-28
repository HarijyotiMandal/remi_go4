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
		SetParameterMember (DataMembers, "AccelLength", "16.980000");
		SetParameterMember (DataMembers, "DriftLength", "0.000000");
		SetParameterMember (DataMembers, "Voltage", "400.000000");
		SetParameterMember (DataMembers, "MagneticField", "0.000000");
		SetParameterMember (DataMembers, "MagneticTheta", "0.000000");
		SetParameterMember (DataMembers, "MagneticPhi", "0.000000");
	SaveParameter (DataMembers, "Par Spectrometer");
	
	DataMembers = OpenParameter ("Par Beam");
		SetParameterMember (DataMembers, "Velocity", "1.000000");
		SetParameterMember (DataMembers, "Theta", "90.000000");
		SetParameterMember (DataMembers, "Phi", "270.000000");
	SaveParameter (DataMembers, "Par Beam");
	
	DataMembers = OpenParameter ("Par ODE Triple");
		SetParameterMember (DataMembers, "Kappa", "0.010000");
		SetParameterMember (DataMembers, "Precision", "0.100000");
	SaveParameter (DataMembers, "Par ODE Triple");
	
	DataMembers = OpenParameter ("Par ODE Electrons");
		SetParameterMember (DataMembers, "Epsilon", "0.000010");
		SetParameterMember (DataMembers, "Precision", "0.001000");
	SaveParameter (DataMembers, "Par ODE Electrons");
	
	DataMembers = OpenParameter ("Par single 0");
		SetParameterMember (DataMembers, "RelativeIntensity", "0.000000");
		SetParameterMember (DataMembers, "Momentum", "1.000000");
		SetParameterMember (DataMembers, "Beta", "0.000000");
		SetParameterMember (DataMembers, "Theta", "0.000000");
		SetParameterMember (DataMembers, "Phi", "0.000000");
		SetParameterMember (DataMembers, "Temperature", "10.000000");
	SaveParameter (DataMembers, "Par single 0");
	
	DataMembers = OpenParameter ("Par single 0 ion");
		SetParameterMember (DataMembers, "Mass", "4");
		SetParameterMember (DataMembers, "Charge", "1");
		SetParameterMember (DataMembers, "Position", "0.000000");
	SaveParameter (DataMembers, "Par single 0 ion");
	
	DataMembers = OpenParameter ("Par double 0");
		SetParameterMember (DataMembers, "RelativeIntensity", "0.000000");
		SetParameterMember (DataMembers, "Distance", "3.000000");
		SetParameterMember (DataMembers, "Sigma", "0.000000");
		SetParameterMember (DataMembers, "Beta", "1.000000");
		SetParameterMember (DataMembers, "Theta", "0.000000");
		SetParameterMember (DataMembers, "Phi", "0.000000");
		SetParameterMember (DataMembers, "Temperature", "10.000000");
	SaveParameter (DataMembers, "Par double 0");
	
	DataMembers = OpenParameter ("Par double 0 ionA");
		SetParameterMember (DataMembers, "Mass", "1");
		SetParameterMember (DataMembers, "Charge", "1");
		SetParameterMember (DataMembers, "Position", "0.000000");
	SaveParameter (DataMembers, "Par double 0 ionA");
	
	DataMembers = OpenParameter ("Par double 0 ionB");
		SetParameterMember (DataMembers, "Mass", "1");
		SetParameterMember (DataMembers, "Charge", "1");
		SetParameterMember (DataMembers, "Position", "0.000000");
	SaveParameter (DataMembers, "Par double 0 ionB");
	
	DataMembers = OpenParameter ("Par triple 0");
		SetParameterMember (DataMembers, "RelativeIntensity", "0.000000");
		SetParameterMember (DataMembers, "Distance1", "1.000000");
		SetParameterMember (DataMembers, "Distance2", "1.000000");
		SetParameterMember (DataMembers, "Alpha", "90.000000");
		SetParameterMember (DataMembers, "Gamma", "0.000000");
		SetParameterMember (DataMembers, "Theta", "0.000000");
		SetParameterMember (DataMembers, "Phi", "0.000000");
		SetParameterMember (DataMembers, "Temperature", "10.000000");
		SetParameterMember (DataMembers, "Anisotrop", "0.000000");
		SetParameterMember (DataMembers, "Beta", "0.000000");
		SetParameterMember (DataMembers, "StepSize", "1052.500000");
	SaveParameter (DataMembers, "Par triple 0");
	
	DataMembers = OpenParameter ("Par triple 0 ionA");
		SetParameterMember (DataMembers, "Mass", "1");
		SetParameterMember (DataMembers, "Charge", "1");
		SetParameterMember (DataMembers, "Position", "0.000000");
	SaveParameter (DataMembers, "Par triple 0 ionA");
	
	DataMembers = OpenParameter ("Par triple 0 ionB");
		SetParameterMember (DataMembers, "Mass", "1");
		SetParameterMember (DataMembers, "Charge", "1");
		SetParameterMember (DataMembers, "Position", "0.000000");
	SaveParameter (DataMembers, "Par triple 0 ionB");
	
	DataMembers = OpenParameter ("Par triple 0 ionC");
		SetParameterMember (DataMembers, "Mass", "1");
		SetParameterMember (DataMembers, "Charge", "1");
		SetParameterMember (DataMembers, "Position", "0.000000");
	SaveParameter (DataMembers, "Par triple 0 ionC");
	
	DataMembers = OpenParameter ("Electron 0");
		SetParameterMember (DataMembers, "RelativeIntensity", "0.000000");
		SetParameterMember (DataMembers, "Energy", "0.000000");
		SetParameterMember (DataMembers, "SigmaEnergy", "0.000000");
		SetParameterMember (DataMembers, "Beta", "0.000000");
		SetParameterMember (DataMembers, "Theta", "0.000000");
		SetParameterMember (DataMembers, "Phi", "0.000000");
	SaveParameter (DataMembers, "Electron 0");
	
	DataMembers = OpenParameter ("Par delayed single 0");
		SetParameterMember (DataMembers, "RelativeIntensity", "0.000000");
		SetParameterMember (DataMembers, "Momentum", "0.000000");
		SetParameterMember (DataMembers, "Halflife", "0.000000");
		SetParameterMember (DataMembers, "Beta", "0.000000");
		SetParameterMember (DataMembers, "Theta", "0.000000");
		SetParameterMember (DataMembers, "Phi", "0.000000");
		SetParameterMember (DataMembers, "Temperature", "10.000000");
	SaveParameter (DataMembers, "Par delayed single 0");
	
	DataMembers = OpenParameter ("mother ion");
		SetParameterMember (DataMembers, "Mass", "1");
		SetParameterMember (DataMembers, "Charge", "1");
		SetParameterMember (DataMembers, "Position", "0.000000");
	SaveParameter (DataMembers, "mother ion");
	
	DataMembers = OpenParameter ("daughter ion");
		SetParameterMember (DataMembers, "Mass", "1");
		SetParameterMember (DataMembers, "Charge", "1");
		SetParameterMember (DataMembers, "Position", "0.000000");
	SaveParameter (DataMembers, "daughter ion");
	
	DataMembers = OpenParameter ("Par delayed double 0");
		SetParameterMember (DataMembers, "RelativeIntensity", "0.000000");
		SetParameterMember (DataMembers, "Distance", "6.500000");
		SetParameterMember (DataMembers, "Halflife", "50.000000");
		SetParameterMember (DataMembers, "TimeFixed", "1.000000");
		SetParameterMember (DataMembers, "TimeMax", "4000.000000");
		SetParameterMember (DataMembers, "Beta", "0.000000");
		SetParameterMember (DataMembers, "Theta", "0.000000");
		SetParameterMember (DataMembers, "Phi", "0.000000");
		SetParameterMember (DataMembers, "Temperature", "0.000000");
		SetParameterMember (DataMembers, "Time", "1400.000000");
	SaveParameter (DataMembers, "Par delayed double 0");
	
	DataMembers = OpenParameter ("Par double  mother ion0");
		SetParameterMember (DataMembers, "Mass", "40");
		SetParameterMember (DataMembers, "Charge", "2");
		SetParameterMember (DataMembers, "Position", "0.000000");
	SaveParameter (DataMembers, "Par double  mother ion0");
	
	DataMembers = OpenParameter ("daughter ionA0");
		SetParameterMember (DataMembers, "Mass", "26");
		SetParameterMember (DataMembers, "Charge", "1");
		SetParameterMember (DataMembers, "Position", "0.000000");
	SaveParameter (DataMembers, "daughter ionA0");
	
	DataMembers = OpenParameter ("daughter ionB0");
		SetParameterMember (DataMembers, "Mass", "14");
		SetParameterMember (DataMembers, "Charge", "1");
		SetParameterMember (DataMembers, "Position", "0.000000");
	SaveParameter (DataMembers, "daughter ionB0");
	
	DataMembers = OpenParameter ("Par delayed double 1");
		SetParameterMember (DataMembers, "RelativeIntensity", "1.000000");
		SetParameterMember (DataMembers, "Distance", "6.500000");
		SetParameterMember (DataMembers, "Halflife", "50.000000");
		SetParameterMember (DataMembers, "TimeFixed", "1.000000");
		SetParameterMember (DataMembers, "TimeMax", "4000.000000");
		SetParameterMember (DataMembers, "Beta", "0.000000");
		SetParameterMember (DataMembers, "Theta", "0.000000");
		SetParameterMember (DataMembers, "Phi", "0.000000");
		SetParameterMember (DataMembers, "Temperature", "2.000000");
		SetParameterMember (DataMembers, "Time", "0.000000");
	SaveParameter (DataMembers, "Par delayed double 1");
	
	DataMembers = OpenParameter ("Par double  mother ion1");
		SetParameterMember (DataMembers, "Mass", "40");
		SetParameterMember (DataMembers, "Charge", "2");
		SetParameterMember (DataMembers, "Position", "0.000000");
	SaveParameter (DataMembers, "Par double  mother ion1");
	
	DataMembers = OpenParameter ("daughter ionA1");
		SetParameterMember (DataMembers, "Mass", "1");
		SetParameterMember (DataMembers, "Charge", "1");
		SetParameterMember (DataMembers, "Position", "0.000000");
	SaveParameter (DataMembers, "daughter ionA1");
	
	DataMembers = OpenParameter ("daughter ionB1");
		SetParameterMember (DataMembers, "Mass", "39");
		SetParameterMember (DataMembers, "Charge", "1");
		SetParameterMember (DataMembers, "Position", "0.000000");
	SaveParameter (DataMembers, "daughter ionB1");
	
	DataMembers = OpenParameter ("Par delayed double 2");
		SetParameterMember (DataMembers, "RelativeIntensity", "0.000000");
		SetParameterMember (DataMembers, "Distance", "5.500000");
		SetParameterMember (DataMembers, "Halflife", "0.000000");
		SetParameterMember (DataMembers, "TimeFixed", "0.000000");
		SetParameterMember (DataMembers, "TimeMax", "500.000000");
		SetParameterMember (DataMembers, "Beta", "0.000000");
		SetParameterMember (DataMembers, "Theta", "0.000000");
		SetParameterMember (DataMembers, "Phi", "0.000000");
		SetParameterMember (DataMembers, "Temperature", "2.000000");
		SetParameterMember (DataMembers, "Time", "0.000000");
	SaveParameter (DataMembers, "Par delayed double 2");
	
	DataMembers = OpenParameter ("Par double  mother ion2");
		SetParameterMember (DataMembers, "Mass", "40");
		SetParameterMember (DataMembers, "Charge", "2");
		SetParameterMember (DataMembers, "Position", "0.000000");
	SaveParameter (DataMembers, "Par double  mother ion2");
	
	DataMembers = OpenParameter ("daughter ionA2");
		SetParameterMember (DataMembers, "Mass", "27");
		SetParameterMember (DataMembers, "Charge", "1");
		SetParameterMember (DataMembers, "Position", "0.000000");
	SaveParameter (DataMembers, "daughter ionA2");
	
	DataMembers = OpenParameter ("daughter ionB2");
		SetParameterMember (DataMembers, "Mass", "13");
		SetParameterMember (DataMembers, "Charge", "1");
		SetParameterMember (DataMembers, "Position", "0.000000");
	SaveParameter (DataMembers, "daughter ionB2");
	
}
