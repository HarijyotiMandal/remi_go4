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
	
	SetWindowCondition("c_tasum", 4099.32,4392.59);
	SetWindowCondition("c_tbsum", 4152.17,4840.21);
	SetWindowCondition("c_tcsum", 3961.05,4840.21);

	SetWindowConditionInArray("c_th_i", 0, 0, 20);
	SetWindowConditionInArray("c_th_i", 1, 40, 50);
	SetWindowConditionInArray("c_th_i", 2, 85, 90);
	
	
	// Set parameter values
	
	TRemiDelaylineParameter* Parr = GetParameter<TRemiDelaylineParameter> ("Par rec", "TRemiDelaylineParameter");
	if (Parr)
	{
		Parr->scaleU=1.02;
		Parr->scaleV=1.02;
		Parr->scaleW=.96;
		Parr->shiftW=-0.3;
		Parr->distancemax=1.;
		Parr->xo[0]=0;
		Parr->yo[0]=0;
		Parr->phi=51;
		Parr->SIZE_PIXEL=9850;
		Parr->SIZE_MM=80;
	}
	
	TRemiDelaylineHoleParameter* Parrh = GetParameter<TRemiDelaylineHoleParameter> ("Par r hole", "TRemiDelaylineHoleParameter");
	if (Parrh)
	{
		Parrh->U_WIDTH=79;
		Parrh->U_HOLE_LEFT=-2.7;
		Parrh->U_HOLE_RIGHT=4.9;
		Parrh->V_WIDTH=80.6;
		Parrh->V_HOLE_LEFT=-3.95;
		Parrh->V_HOLE_RIGHT=3.95;
		Parrh->W_WIDTH=80.6;
		Parrh->W_HOLE_LEFT=-3;
		Parrh->W_HOLE_RIGHT=5;
		Parrh->edge_remove=3.;
		Parrh->distancemax=.5;
		Parrh->Prio_uv=3;
		Parrh->Prio_uw=1;
		Parrh->Prio_vw=2;
	}
	
	
	// Set Polygon conditions
	
	// Poly_r1
   x[0] = -34.385114; y[0] = 7.874016;
   x[1] = -34.385114; y[1] = 8.120079;
   x[2] = -33.778318; y[2] = -21.899607;
   x[3] = -10.113269; y[3] = -35.925197;
   x[4] = 1.213592; y[4] = -38.877953;
   x[5] = 22.855987; y[5] = -20.915355;
   x[6] = 22.451457; y[6] = 10.334646;
   x[7] = -5.056634; y[7] = 27.066930;
   x[8] = -34.385114; y[8] = 7.874016;
	SetPolyCondition("Poly_r1", 9, x, y);
	
	return kTRUE;

}