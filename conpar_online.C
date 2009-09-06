/**
 * \file
 * \brief Macro file to set parameters and conditions during online data monitoring in Barcelona
 * 
 * This is usually run directly by the code for online data monitoring.
 * 
 * Note: The name of the main function in this script file has to be identical to the file name
 */

#include "ConPar.Ch"

/**
 * \brief Main function. Has to carry the name of the file
 */
Bool_t conpar_online()
{
// 	#ifndef __GO4ANAMACRO__
// 	cout << "Macro can execute only in analysis" << endl;
// 	return kFALSE;
// 	#endif
	Double_t x[200], y[200]; // need this definition for PolyConditions

	// Set Window conditions
	
	SetWindowCondition("c_Tsum_xe", 9788.14,12245.8);
	SetWindowCondition("c_Tsum_ye", 10042.4,12076.3);
	
	SetWindowCondition("c_Tsum_xi", 9788.14,12245.8);
	SetWindowCondition("c_Tsum_yi", 10042.4,12076.3);
	
	SetWindowCondition("c_Tof_e1", 12669.5,15127.1);
	SetWindowCondition("c_Tof_i1", 27012.7,29046.6);

	
	
	// Set parameter values
	
	TRemiDelaylineParameter* ParaElec = GetParameter<TRemiDelaylineParameter> ("Par e delayline", "TRemiDelaylineParameter");
	if (ParaElec)
	{
		ParaElec->scaleX=1.;
		ParaElec->scaleY=1.;
		ParaElec->xo[0]=0;
		ParaElec->yo[0]=0;
		ParaElec->phi=0;
		ParaElec->size_pixel=9850;
		ParaElec->size_mm=80;
		ParaElec->tolerance=5;
	}
	
	TRemiDelaylineParameter* ParaIon = GetParameter<TRemiDelaylineParameter> ("Par i delayline", "TRemiDelaylineParameter");
	if (ParaIon)
	{
		ParaIon->scaleX=1.;
		ParaIon->scaleY=1.;
		ParaIon->xo[0]=0;
		ParaIon->yo[0]=0;
		ParaIon->phi=0;
		ParaIon->size_pixel=9850;
		ParaIon->size_mm=80;
		ParaIon->tolerance=5;
	}
	
	return kTRUE;

}