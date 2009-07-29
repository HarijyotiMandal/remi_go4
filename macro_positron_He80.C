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
	SetWindowCondition("c_Tsum_u", 6440.68,6800.1);
	SetWindowCondition("c_Tsum_v", 6376.96,6770.68);
	SetWindowCondition("c_Tsum_w", 6682.27,6960.52);
	
	// sum condition for positron on Hexanode
	SetWindowCondition("c_Tsum_a", 6379.56,6976.2);
	SetWindowCondition("c_Tsum_b", 6415.13,6887.27);
	SetWindowCondition("c_Tsum_c", 6676.66,7203.55);

	SetWindowCondition("c_Tof_e1", 5770.76,6420.3, kTRUE); //changed
	SetWindowCondition("c_Rad_e1 ", 7.92593,13.1852);
	
	SetWindowCondition("c_Tof_p1", 5813.72,6287.76, kTRUE);
	SetWindowCondition("c_Rad_p1 ", 5.5343,12.9998);
	
	SetWindowCondition("c_Tof_r1", 3429.23,9462.83, kTRUE);

	SetWindowCondition("c_tdiffpr", 14269.3 ,14476.9);
	SetWindowCondition("c_tdiffer", 14125.6,14317.7);
	
	// POLYCONDITIONS
	// Poly_e1 [Unpack]
	x[0] = -33.169291; y[0] = -8.389262;
	x[1] = -31.397638; y[1] = 2.097315;
	x[2] = -28.838583; y[2] = 15.310403;
	x[3] = -20.374016; y[3] = 27.894295;
	x[4] = -4.035433; y[4] = 31.040269;
	x[5] = 11.909449; y[5] = 28.523490;
	x[6] = 22.145669; y[6] = 17.827181;
	x[7] = 27.460630; y[7] = 9.228188;
	x[8] = 29.035433; y[8] = -1.468121;
	x[9] = 25.492126; y[9] = -19.295302;
	x[10] = 18.799213; y[10] = -27.474832;
	x[11] = 8.169291; y[11] = -31.459732;
	x[12] = -9.153543; y[12] = -29.572148;
	x[13] = -24.704725; y[13] = -23.489933;
	x[14] = -32.775591; y[14] = -7.969799;
	SetPolyCondition("Poly_e1", 15, x, y);  //ATTENTION second parameter in SetPolyCondition has to be adjusted to points in array
	
	// Poly_p1 [Unpack]
	x[0] = -25.492126; y[0] = -25.167785;
	x[1] = -35.334646; y[1] = -3.984899;
	x[2] = -34.350394; y[2] = 15.100671;
	x[3] = -24.507874; y[3] = 31.250000;
	x[4] = -0.885827; y[4] = 37.961410;
	x[5] = 16.240158; y[5] = 33.137584;
	x[6] = 32.578740; y[6] = 23.280201;
	x[7] = 40.059055; y[7] = -1.887584;
	x[8] = 32.775591; y[8] = -18.036913;
	x[9] = 21.358268; y[9] = -29.781879;
	x[10] = -5.216535; y[10] = -37.332215;
	x[11] = -26.476378; y[11] = -25.167785;
	SetPolyCondition("Poly_p1", 12, x, y);  //ATTENTION second parameter in SetPolyCondition has to be adjusted to points in array
	
	// Poly_r1 [Unpack]
	x[0] = -25.492126; y[0] = -25.167785;
	x[1] = -35.334646; y[1] = -3.984899;
	x[2] = -34.350394; y[2] = 15.100671;
	x[3] = -24.507874; y[3] = 31.250000;
	x[4] = -0.885827; y[4] = 37.961410;
	x[5] = 16.240158; y[5] = 33.137584;
	x[6] = 32.578740; y[6] = 23.280201;
	x[7] = 40.059055; y[7] = -1.887584;
	x[8] = 32.775591; y[8] = -18.036913;
	x[9] = 21.358268; y[9] = -29.781879;
	x[10] = -5.216535; y[10] = -37.332215;
	x[11] = -26.476378; y[11] = -25.167785;
	SetPolyCondition("Poly_r1", 12, x, y);  //ATTENTION second parameter in SetPolyCondition has to be adjusted to points in array
	
	
	// PolyCondition for recoil ion in Analysis Step (Time difference condition is already appield) [Anl]
	x[0] = -12.962963; y[0] = -13.302365;
	x[1] = -9.027778; y[1] = -8.234797;
	x[2] = -5.092593; y[2] = -2.744932;
	x[3] = -1.851852; y[3] = -3.378378;
	x[4] = 2.546296; y[4] = -5.489865;
	x[5] = -0.462963; y[5] = -12.668919;
	x[6] = -5.324074; y[6] = -20.270270;
	x[7] = -8.333333; y[7] = -24.282095;
	x[8] = -12.268519; y[8] = -25.971284;
	x[9] = -14.351852; y[9] = -21.537162;
	x[10] = -14.814815; y[10] = -17.736487;
	x[11] = -13.194444; y[11] = -13.513514;
	SetPolyCondition("c_ionXY",12,x,y); 
	
	// Points only for lower half of detector
// 	x[0] = 31.712963; y[0] = -19.003378;
// 	x[1] = 0.694444; y[1] = -4.856419;
// 	x[2] = -10.416667; y[2] = 1.900338;
// 	x[3] = -31.712963; y[3] = 14.780406;
// 	x[4] = -34.027778; y[4] = -1.478041;
// 	x[5] = -23.611111; y[5] = -21.748311;
// 	x[6] = -7.870370; y[6] = -33.150338;
// 	x[7] = 14.583334; y[7] = -28.716217;
// 	x[8] = 30.555556; y[8] = -18.581081;
// 	SetPolyCondition("c_ionXY",9,x,y); //ATTENTION second parameter in SetPolyCondition has to be adjusted to points in array
// 	
	// SET PARAMETER VALUES
	
	// parameter for electrons on WAS-detector
	TRemiWaSParameter* Par_de = GetParameter<TRemiWaSParameter>
("Par e WaS", "TRemiWaSParameter");
	if (Par_de)
	{
	Par_de->ADCscale[0]=1.3;
	Par_de->ADCscale[1]=.9;
	Par_de->ADCscale[2]=2.3;
	Par_de->scalex=1.09;
	Par_de->scaley=1.57;
	Par_de->xo=155;
	Par_de->yo=166;
	Par_de->phi=0;
	Par_de->to=0;
	Par_de->SIZE_MM=80;
	Par_de->SIZE_PIXEL=0.151;
	Par_de->useCR=0;   //use cross-talk 
	Par_de->mw=0;
	Par_de->ms=0;
	Par_de->ws=0;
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
	Par_dp->phi=27.5;
	Par_dp->TDC_CHAN2NS=.025;
	Par_dp->SIZE_PIXEL=9850;
	Par_dp->SIZE_MM=80;
	}
	
// 	// reconstruct parameter for positron
// 	TRemiReconstructParameter* Par_rp = GetParameter<TRemiReconstructParameter> ("Par p reconstruct",
// "TRemiReconstructParameter");
// 	if (Par_rp)
// 	{
// 	Par_rp->useTsumCheckHits = kFALSE;
// 	Par_rp->TsumCheckLastHit = 1;
// 	Par_rp->useRecoDelayline = kFALSE;
// 	Par_rp->useRecoMCP = kFALSE;
// 	Par_rp->TsumCenter1 = 0;
// 	Par_rp->TsumCenter2 = 0;
// 	Par_rp->TsumCenter3 = 0;
// 	}
	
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
	Par_rp->useTsumCheckHits = kTRUE;
	Par_rp->TsumCheckLastHit = 10;
	Par_rp->useRecoDelayline = kTRUE;
	Par_rp->useRecoMCP = kTRUE;
	Par_rp->TsumCenter1 = 0;
	Par_rp->TsumCenter2 = 0;
	Par_rp->TsumCenter3 = 0;
	}
	
	// parameter for Newton iteration
	TRemiNewtonParameter* Par_n = GetParameter<TRemiNewtonParameter> ("Par newton",
"TRemiNewtonParameter");
	if (Par_n)
	{
		Par_n->NewtonTo=130;
		Par_n->NewtonPoSum=2.41;
		Par_n->NewtonDelta=1.1e-5;
		Par_n->NewtonItNum=21;
	}
	
	// paratmeter for recoil ion properties [Anl]
	TRemiMomentumParameter* Par_r = GetParameter<TRemiMomentumParameter> ("Par r momentum",
"TRemiMomentumParameter");
	if (Par_r)
	{
		Par_r->scalePx=1;
		Par_r->scalePy=1;
		Par_r->scalePz=1;
		Par_r->scaleT = 1.;
		Par_r->shiftT = 0.;
		Par_r->shiftX = 0.;//-2.1
		Par_r->shiftY = -1; //-15.4
		Par_r->shiftV_x = 0.;
		Par_r->shiftV_y = 0.;
		Par_r->MinRadius = 0.;
		Par_r->MagneticField = 0.;
		Par_r->NewtonPo = 1.2;
		Par_r->NewtonEpsilon = 0.0001;
		Par_r->NewtonMaxI= 20;
		Par_r->ACCEL_DIRECTION = 1;
		Par_r->U=20;
		Par_r->ACCEL=.08;
		Par_r->DRIFT=.16;
		Par_r->MASS=4;
		Par_r->CHARGE=1;
		
		/*Par_r->scalePx=1;
		Par_r->scalePy=1;
		Par_r->scalePz=1;
		Par_r->scaleT=1;
		Par_r->xo=0; 
		Par_r->yo=0;  
		Par_r->to=15000; 
		Par_r->U=20;
		Par_r->ACCEL=.08;
		Par_r->DRIFT=.16;
		Par_r->MASS=4;
		Par_r->MOL_MASS=2;
		Par_r->CHARGE=1;
		
		Par_r->NewtonPo=1.2;
		Par_r->NewtonEpsilon=1e-6;
		Par_r->NewtonMaxI=20;
		
		//Par_r->jetX; 
		//Par_r->jetPy; */
	}
	
	// paratmeter for electron properties [Anl]
	TRemiMomentumParameter* Par_e = GetParameter<TRemiMomentumParameter> ("Par e momentum",
"TRemiMomentumParameter");
	if (Par_e)
	{
		Par_e->scalePx=1;
		Par_e->scalePy=1;
		Par_e->scalePz=1;
		Par_e->scaleT = 1.;
		Par_e->shiftT = 0.;
		Par_e->shiftX = 0.;
		Par_e->shiftY = 0.;
		Par_e->shiftV_x = 0.;
		Par_e->shiftV_y = 0.;
		Par_e->MinRadius = 0.;
		Par_e->MagneticField = 6;
		Par_e->NewtonPo = 1.2;
		Par_e->NewtonEpsilon = 0.0001;
		Par_e->NewtonMaxI= 20;
		Par_e->ACCEL_DIRECTION = -1;
		Par_e->U=20;
		Par_e->ACCEL=.11;
		Par_e->DRIFT=.22;
		Par_e->MASS=1;
		Par_e->CHARGE=-1;
		
		/*Par_e->cyclotron = 30;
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
		Par_e->NewtonMaxI=30; */
	}
	
	// paratmeter for positron properties [Anl]
	TRemiMomentumParameter* Par_p = GetParameter<TRemiMomentumParameter> ("Par p momentum",
"TRemiMomentumParameter");
	if (Par_p)
	{
		Par_p->scalePx=1;
		Par_p->scalePy=1;
		Par_p->scalePz=1;
		Par_p->scaleT = 1.;
		Par_p->shiftT = 0.;
		Par_p->shiftX = 0.;
		Par_p->shiftY = 0.;
		Par_p->shiftV_x = 0.;
		Par_p->shiftV_y = 0.;
		Par_p->MinRadius = 0.;
		Par_p->MagneticField = 6;
		Par_p->NewtonPo = 1.2;
		Par_p->NewtonEpsilon = 0.0001;
		Par_p->NewtonMaxI= 20;
		Par_p->ACCEL_DIRECTION = -1;
		Par_p->U=20;
		Par_p->ACCEL=.08;
		Par_p->DRIFT=.16;
		Par_p->MASS=1;
		Par_p->CHARGE=-1;
	
		/*Par_p->cyclotron = 30;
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
		Par_p->NewtonMaxI=20; */
	}
	
	// Parameter for projectile momentum in a.u [Anl]
	TRemiAnlParameter* Par_anl = GetParameter<TRemiAnlParameter> ("Par analysis global", "TRemiAnlParameter");
	if (Par_anl)
	{
		Par_anl->P_Proj=2.41;
	}
	
	return kTRUE;

}