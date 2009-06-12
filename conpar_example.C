/**
 * \file
 * \brief Sample macro file for Go4 to set parameters and conditions
 * 
 * Has to be run within the Go4 analysis window (or called from a .lml file).
 * 
 * Note: The name of the main function in this script file has to be identical to the file name
 */

#include "ConPar.Ch"

/**
 * \brief Main function. Has to carry the name of the file
 */
Bool_t conpar_example()
{
	#ifndef __GO4ANAMACRO__
	cout << "Macro can execute only in analysis" << endl;
	return kFALSE;
	#endif
	Double_t x[200], y[200]; // need this definition for PolyConditions

	// Set Window conditions
	
	SetWindowCondition("c_Tsum_u", 5182.29,7656.25);
	SetWindowCondition("c_Tsum_v", 5507.81,7526.04);
	SetWindowCondition("c_Tsum_w", 5182.29,8046.87);
	
	SetWindowCondition("c_Tof_e1", 12669.5,15127.1,kTRUE);
	SetWindowCondition("c_Tof_p1", 5765.35,6361.02,kTRUE);
	SetWindowCondition("c_Tof_r1", 27012.7,29046.6,kTRUE);

	SetWindowCondition("c_tdiff", 14000.0,15000.0);
	
	// Set parameter values
	
	TRemiHexAnodeParameter* Parr = GetParameter<TRemiHexAnodeParameter> ("Par e hexanode", "TRemiHexAnodeParameter");
	if (Parr)
	{
		Parr->scaleU=1.02;
		Parr->scaleV=1.02;
		Parr->scaleW=.96;
		Parr->shiftW=1.9;
		Parr->distancemax=1.;
		Parr->xo[0]=0;
		Parr->yo[0]=0;
		Parr->phi=51;
		Parr->SIZE_PIXEL=9850;
		Parr->SIZE_MM=80;
	}
	
	TRemiWaSParameter* Parrh = GetParameter<TRemiWaSParameter> ("Par r WaS", "TRemiWaSParameter");
	if (Parrh)
	{
		Parrh->ADCscale[0]=1.3;
		Parrh->ADCscale[1]=.9;
		Parrh->ADCscale[2]=2.3;
		Parrh->scalex=5000;
		Parrh->scaley=5000;
		Parrh->xo=53;
		Parrh->yo=50;
		Parrh->phi=-145;
		Parrh->to=0;
		Parrh->SIZE_MM=40;
		Parrh->SIZE_PIXEL=1000;
		Parrh->useCR=0; 
		Parrh->mw=0;
		Parrh->ms=0;
		Parrh->ws=0;
	}
	
	TRemiNewtonParameter* Parrn = GetParameter<TRemiNewtonParameter> ("Par newton", "TRemiNewtonParameter");
	if (Parrn)
	{
		Parrn->NewtonTo=300;
		Parrn->NewtonPoSum=2.4;
		Parrn->NewtonDelta=1e-5;
		Parrn->NewtonItNum=20;
		
		Parrn->NewtonTo=300;
		Parrn->NewtonPoSum=2.4;
		Parrn->NewtonDelta=1e-5;
		Parrn->NewtonItNum=20;
	}
	
	TRemiPionParameter* Parrm = GetParameter<TRemiPionParameter> ("Par momrec", "TRemiPionParameter");
	if (Parrm)
	{
		Parrm->to=14800;
		Parrm->MASS=4;
		Parrm->NewtonPo=10;
	}
	
	TRemiPelectronParameter* Parre = GetParameter<TRemiPelectronParameter> ("Par momelec", "TRemiPelectronParameter");
	if (Parre)
	{
		Parre->scalePz=1.;
		Parre->scaleT=1.;
		Parre->P_Proj=2.71;
	}
	
	return kTRUE;

}