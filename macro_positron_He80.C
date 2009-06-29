/**
 * \file
 * \brief Sample macro file for Go4 to set parameters and conditions
 * 
 * Has to be run within the Go4 analysis window (or called from a .lml file).
 * 
 * Note: The name of the main function in this script file has to be identical to the file name
 * !This makro file has been adapted for positron experiment! 
 */

#include "ConPar.Ch"

/**
 * \brief Main function. Has to carry the name of the file
 */
Bool_t macro_positron_He80()
{
	#ifndef __GO4ANAMACRO__
	cout << "Macro can execute only in analysis" << endl;
	return kFALSE;
	#endif
	Double_t x[200], y[200]; // need this definition for PolyConditions

	// SET WINDOW CONDITIONS
	
	// sum condition for recoil ion on Hexanode 
	SetWindowCondition("c_Tsum_u", 5180.01,6853.71);
	SetWindowCondition("c_Tsum_v", 6376.96,6770.68);
	SetWindowCondition("c_Tsum_w", 6682.27,6960.52);
	
	// sum condition for positron on Hexanode
	SetWindowCondition("c_Tsum_a", 6379.56,6976.2);
	SetWindowCondition("c_Tsum_b", 6415.13,6887.27);
	SetWindowCondition("c_Tsum_c", 6676.66,7203.55);

	SetWindowCondition("c_Tof_e1", 3314.11,9361.35); //changed
	SetWindowCondition("c_Tof_p1", 3408.82,9056.7);
	SetWindowCondition("c_Tof_r1", 3429.23,9462.83);

	SetWindowCondition("c_tdiff", 14000.0,15000.0);
	SetWindowCondition("c_esum", 14000.0,15000.0);
	SetWindowCondition("c_psum", 14000.0,15000.0);
	
	// POLYCONDITIONS
	// Poly_e1
      	x[0] = -10.310591; y[0] = 1.805054;
   	x[1] = -8.146640; y[1] = 8.348375;
   	x[2] = -4.837067; y[2] = 12.409747;
   	x[3] = -0.381874; y[3] = 11.055957;
   	x[4] = 1.654786; y[4] = 7.445848;
   	x[5] = 2.673116; y[5] = -0.225632;
   	x[6] = 0.381874; y[6] = -5.866426;
   	x[7] = -4.964358; y[7] = -6.317690;
   	x[8] = -10.310591; y[8] = 0.902527;
	SetPolyCondition("Poly_e1", 9, x, y);  //ATTENTION second parameter in SetPolyCondition has to be adjusted to points in array
	
	// Poly_p1
	x[0] = -10.310591; y[0] = 1.805054;
   	x[1] = -8.146640; y[1] = 8.348375;
   	x[2] = -4.837067; y[2] = 12.409747;
   	x[3] = -0.381874; y[3] = 11.055957;
   	x[4] = 1.654786; y[4] = 7.445848;
   	x[5] = 2.673116; y[5] = -0.225632;
   	x[6] = 0.381874; y[6] = -5.866426;
   	x[7] = -4.964358; y[7] = -6.317690;
   	x[8] = -10.310591; y[8] = 0.902527;
	SetPolyCondition("Poly_p1", 9, x, y);  //ATTENTION second parameter in SetPolyCondition has to be adjusted to points in array
	
	// Poly_r1
 	x[0] = -10.310591; y[0] = 0.902527;
   	x[1] = -8.146640; y[1] = 8.348375;
   	x[2] = -4.837067; y[2] = 12.409747;
   	x[3] = -0.381874; y[3] = 11.055957;
   	x[4] = 1.654786; y[4] = 7.445848;
   	x[5] = 2.673116; y[5] = -0.225632;
   	x[6] = 0.381874; y[6] = -5.866426;
   	x[7] = -4.964358; y[7] = -6.317690;
   	x[8] = -10.310591; y[8] = 0.902527;
	SetPolyCondition("Poly_r1", 9, x, y);  //ATTENTION second parameter in SetPolyCondition has to be adjusted to points in array
	
	
	// SET PARAMETER VALUES
	
	// parameter for electrons on WAS-detector
	TRemiWaSParameter* Par_de = GetParameter<TRemiWaSParameter>
("Par e WaS", "TRemiWaSParameter");
	if (Par_de)
	{
	Par_de->ADCscale[0]=1.3;
	Par_de->ADCscale[1]=.9;
	Par_de->ADCscale[2]=2.3;
	Par_de->scalex=5000;
	Par_de->scaley=5000;
	Par_de->xo=53;
	Par_de->yo=50;
	Par_de->phi=-145;
	Par_de->to=0;
	Par_de->SIZE_MM=40;
	Par_de->SIZE_PIXEL=1000;
	Par_de->useCR=1;   //use cross-talk 
	Par_de->mw=0;
	Par_de->ms=0;
	Par_de->ws=0;
	}
	else
	{
	cout << "!Attention failure in setting electron parameter throug macro!" << endl;
	}
	
	// parameter for positron on Hexanode-detector
	TRemiHexAnodeParameter* Par_dp = GetParameter<TRemiHexAnodeParameter>
("Par p hexanode", "TRemiHexAnodeParameter");
	if (Par_dp)
	{
	Par_dp->scaleU=1;
	Par_dp->scaleV=0.97;
	Par_dp->scaleW=0.95;
	Par_dp->shiftW=-2;
	Par_dp->distancemax=1;
	Par_dp->to=144.26;
	Par_dp->xo[0]=0;
	Par_dp->xo[1]=0;
	Par_dp->xo[2]=0;
	Par_dp->yo[0]=0;
	Par_dp->yo[1]=0;
	Par_dp->yo[2]=0;
	Par_dp->phi=0;
	Par_dp->TDC_CHAN2NS=.025;
	Par_dp->SIZE_PIXEL=9850;
	Par_dp->SIZE_MM=80;
	}
	
	// reconstruct parameter for positron
	TRemiReconstructParameter* Par_rp = GetParameter<TRemiReconstructParameter> ("Par p reconstruct",
"TRemiReconstructParameter");
	if (Par_rp)
	{
	Par_rp->useTsumCheckHits = kFALSE;
	Par_rp->TsumCheckLastHit = 1;
	Par_rp->useRecoDelayline = kFALSE;
	Par_rp->useRecoMCP = kFALSE;
	Par_rp->TsumCenter1 = 0;
	Par_rp->TsumCenter2 = 0;
	Par_rp->TsumCenter3 = 0;
	}
	
	// parameter for recoil ion on Hexanode-detector
	TRemiHexAnodeParameter* Par_dr = GetParameter<TRemiHexAnodeParameter>
("Par r hexanode", "TRemiHexAnodeParameter");
	if(Par_dr)
	 {
	 Par_dr->UpdateFrom(Par_dp);  // inherits parameters from Hexanode
	 }
	 
	 // reconstruct parameter for recoil ion
	TRemiReconstructParameter* Par_rr = GetParameter<TRemiReconstructParameter> ("Par p reconstruct",
"TRemiReconstructParameter");
	if (Par_rr)
	{
	Par_rr->UpdateFrom(Par_rp);
	}
	
	// parameter for Newton iteration
	TRemiNewtonParameter* Par_n = GetParameter<TRemiNewtonParameter> ("Par newton",
"TRemiNewtonParameter");
	if (Par_n)
	{
		Par_n->NewtonTo=301;
		Par_n->NewtonPoSum=2.41;
		Par_n->NewtonDelta=1.1e-5;
		Par_n->NewtonItNum=21;
	}
	
	// paratmeter for recoil ion properties
	TRemiPionParameter* Par_r = GetParameter<TRemiPionParameter> ("Par momrec",
"TRemiPionParameter");
	if (Par_r)
	{
	Par_r->scalePx=1;
	Par_r->scalePy=1;
	Par_r->scalePz=1;
	Par_r->scaleT=1;
	Par_r->xo=0; 
	Par_r->yo=0;  
	Par_r->to=15000; 
	Par_r->U=20;
	Par_r->ACCEL=.11;
	Par_r->DRIFT=.22;
	Par_r->MASS=4;
	Par_r->MOL_MASS=2;
	Par_r->CHARGE=1;
	
	Par_r->NewtonPo=1.2;
	Par_r->NewtonEpsilon=1e-6;
	Par_r->NewtonMaxI=20;
	
	//Par_r->jetX; 
	//Par_r->jetPy; 
	}
	
	// paratmeter for electron properties
	TRemiPelectronParameter* Par_e = GetParameter<TRemiPelectronParameter> ("Par momelec",
"TRemiPelectronParameter");
	if (Par_e)
	{
	Par_e->cyclotron = 30;
	Par_e->scalePx=1;
	Par_e->scalePy=1;
	Par_e->scalePz=1;
	Par_e->scaleT=1;
	Par_e->deltaT = 0;
	Par_e->cutradius=5;
	Par_e->U=20;
	Par_e->ACCEL=.11;
	Par_e->DRIFT=.22;
	Par_e->P_Proj=1;
	
	Par_e->NewtonPo=1.2;
	Par_e->NewtonEpsilon=1e-4;
	Par_e->NewtonMaxI=20;
	}
	
	// parameter for electron properties
	TRemiPpositronParameter* Par_p = GetParameter<TRemiPpositronParameter> ("Par mompos",
"TRemiPpositronParameter");
	if (Par_p)
	{
	Par_p->cyclotron = 30;
	Par_p->scalePx=1;
	Par_p->scalePy=1;
	Par_p->scalePz=1;
	Par_p->scaleT=1;
	Par_p->deltaT = 0;
	Par_p->cutradius=5;
	Par_p->U=20;
	Par_p->ACCEL=.08;
	Par_p->DRIFT=.16;
	Par_p->P_Proj=1;
	
	Par_p->NewtonPo=1.2;
	Par_p->NewtonEpsilon=1e-4;
	Par_p->NewtonMaxI=20;
	}
	
	return kTRUE;

}