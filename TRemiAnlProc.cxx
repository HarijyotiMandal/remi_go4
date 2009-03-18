//---------------------------------------------------------------
//        Go4 Release Package v2.8-0 (build 20800) 
//                      23-Sep-2004
//---------------------------------------------------------------
//	 The GSI Online Offline Object Oriented (Go4) Project
//	 Experiment Data Processing at DVEE department, GSI
//---------------------------------------------------------------
//
//Copyright (C) 2000- Gesellschaft f. Schwerionenforschung, GSI
//                    Planckstr. 1, 64291 Darmstadt, Germany
//Contact:            http://go4.gsi.de
//----------------------------------------------------------------
//This software can be used under the license agreements as stated
//in Go4License.txt file which is part of the distribution.
//----------------------------------------------------------------
#include "TRemiAnlProc.h"

#include "Riostream.h"
#include "ConfigFile.h"

#include "TH1.h"
#include "TH2.h"
#include "TMath.h"
#include "TRandom3.h"

#include "TGo4WinCond.h"

#include "TRemiAnlEvent.h"
#include "TRemiUnpackEvent.h"
#include "TRemiPelectronParameter.h"
#include "TRemiPionParameter.h"
#include "TRemiNewtonParameter.h"

#include "UserFunction.h"

//***********************************************************
// this one is used in TRemiAnlFact
TRemiAnlProc::TRemiAnlProc(const char* name)
  :TGo4EventProcessor(name)
{
	Int_t j;
	Long_t i;
	Text_t chis[64];
	Text_t chead[64];
	
	cout << "**** TRemiAnlProc: Create" << endl;
	
		// Creation of pointer to UserFunctions
	fFunction = new UserFunction();

	
	//----------------------------------------------------//
	// Load options and constants from configuration file //
	//----------------------------------------------------//
	
	ConfigFile *AnlConf = new ConfigFile("Anl.conf");
	
	mNumIon = AnlConf->read ("num_ions", 1);
	mNumElec = AnlConf->read ("num_electrons", 2);
	
	mUseDissociation = AnlConf->read ("use_dissociation", false);

	mHistPionMax = AnlConf->read ("anl_hist_pion_max", 5.);
	Int_t hist_pion_bins = AnlConf->read ("anl_hist_pion_bins", 100);

	Double_t hist_esum_min = AnlConf->read ("anl_hist_esum_min", 0.);
	Double_t hist_esum_max = AnlConf->read ("anl_hist_esum_max", 250.);
	Int_t hist_esum_bins = AnlConf->read ("anl_hist_esum_bins", 500);
	
	
	//-----------------------------------------------------------------//
	// Creation of parameters (check if restored from auto save file): //
	//-----------------------------------------------------------------//

	fParamome = MakeParameter<TRemiPelectronParameter> ("Par momelec", "Anl");
	fParamomr = MakeParameter<TRemiPionParameter> ("Par momrec", "Anl");
	fParanewt = MakeParameter<TRemiNewtonParameter> ("Par newton", "Anl");

	//----------------------------//
	// Initialize other constants //
	//----------------------------//
  
  // physical constants
	EMASS = 9.10938215e-31;
	ECHARGE = 1.602176487e-19;
	AUP = 1.99285179e-24; // momentum conversion au to SI
	NANO = 1e-9;
	MILLI = 1e-3;
	PI = 3.1415926536;
	TWOPI = 2. * 3.1415926536;
	RAD2DEG = 180. / 3.1415926536;
	AMU = 1.660538782e-27;
	EP2EV = (Float_t) (AUP / EMASS * AUP / 2 / ECHARGE); // conversion from electron momentum squared in a.u.^2 to electron energy in eV

  // constants for Newton algorithm
	n_dm = fParamome->DRIFT * (Float_t) (EMASS / NANO / AUP);
	n_twoam = 2 * fParamome->ACCEL * (Float_t) (EMASS / NANO / AUP);
	n_twomqu = 2 * fParamome->U * (Float_t) ( EMASS * ECHARGE / (AUP*AUP) );
	
  // constants for old longitudinal momentum calculation
	pelong_thelp1 = (Float_t) sqrt(2 * EMASS / (fParamome->U * ECHARGE)) * NANO * fParamome->ACCEL;
	pelong_thelp2 = (Float_t) sqrt(fParamome->U * ECHARGE / (2 * EMASS)) * NANO / fParamome->ACCEL;
	pelong_p = (Float_t) (sqrt(2 * ECHARGE * EMASS * fParamome->U) / AUP );
	
  // constant for transversial electron momentum
	petrans_const = PI * MILLI * (Float_t) (EMASS / (NANO * AUP));
	
  // constants for ion momentum calculation
	prtrans_const = fParamomr->MASS * (Float_t) ( AMU * MILLI / (AUP * NANO) );
	prlong_const = fParamomr->U * fParamomr->CHARGE / fParamomr->ACCEL * (Float_t) ( ECHARGE * NANO / AUP );

	// boundaries for spectra
	PEZ_MIN = -2;
	PEZ_MAX = 5;
	PET_MAX = 2;

	
	//-------------------//
	// Create histograms //
	//-------------------//
	
	fPz_r    = MakeH1<TH1I> ("Pz_r", "ion - longitudinal momentum", 500, -mHistPionMax, mHistPionMax, "Anl/momentum");
	fPxy_r   = MakeH2<TH2I> ("Pxy_r", "ion - transverse momentum",200, -mHistPionMax, mHistPionMax, 200, -mHistPionMax, mHistPionMax, "Anl/momentum");
	for(j=0;j<3;j++)
	{
		sprintf(chis,"Pz_e%1d",j+1);  sprintf(chead,"electron %1d - longitudinal momentum",j+1);
		fPz_e[j] = MakeH1<TH1I> (chis,chead,550,-1.49,4.00, "Anl/momentum");
		sprintf(chis,"Pzr_e%1d",j+1);  sprintf(chead,"electron %1d - pz vs. pr",j+1);
		fPzr_e[j] = MakeH2<TH2I> (chis,chead,550,-1.49,4.00,200,0.01,2.00, "Anl/momentum");
		sprintf(chis,"Pxy_e%1d",j+1);  sprintf(chead,"electron %1d - px vs py",j+1);
		fPxy_e[j] = MakeH2<TH2I> (chis,chead,501,-2.50,2.50,501,-2.50,2.50, "Anl/momentum");
	
	}
	fPz_sum    = MakeH2<TH2I> ("Pz_sum", "Sum-Momentum - longitudinal vs. pz_r",500,0.01,5.00,200,-1.49,2.50, "Anl/momentum/sum");
	fPzsum    = MakeH1<TH1I> ("Pzsum", "Sum-Momentum(z-Dir):pz_e0+pz_e1+pz_r",500,0.01,5.00, "Anl/momentum/sum");
	fPx_Pxsum = MakeH2<TH2I> ("Px_Pxsum", "Px r+e1+e2 vs. Px r",101,-2.50,2.50,101,-2.50,2.50, "Anl/momentum/sum");
	fPx_sum = MakeH1<TH1I> ("Px_sum", "Px sum(r+e1+e2)",101,-2.50,2.50, "Anl/momentum/sum");
	fPy_Pysum = MakeH2<TH2I> ("Py_Pysum", "Py r+e1+e2 vs. Py r",101,-2.50,2.50,101,-2.50,2.50, "Anl/momentum/sum");
	fPy_sum = MakeH1<TH1I> ("Py_sum", "Py sum(r+e1+e2)",101,-2.50,2.50, "Anl/momentum/sum");
	fPxr_esum = MakeH2<TH2I> ("Pxr_esum", "Px e1+e2 vs. Px r",101,-2.50,2.50,101,-2.50,2.50, "Anl/momentum/sum");
	fPyr_esum = MakeH2<TH2I> ("Pyr_esum", "Py e1+e2 vs. Py r",101,-2.50,2.50,101,-2.50,2.50, "Anl/momentum/sum");
	fE_sum = MakeH1<TH1I> ("E_sum", "Energy - sum",500,0,250, "Anl/energy");
	fE_sum_cpsum = MakeH1<TH1I> ("E_sum_cpsum", "Energy - sum, condition for Pz sum applies",500,0,250, "Anl/energy");
	fEn_pz = MakeH2<TH2I> ("En_pz", "Energy sum vs. longitudinal momentum e1 and e2",250,1,250,600,-2,4, "Anl/energy");
	fE_e = MakeH2<TH2I>  ("E_e", "Energy electron1 vs electron2",500,1,250,500,1,250, "Anl/energy");
	fPhi_ToF = MakeH2<TH2I> ("Phi_ToF", "Azimuthal angle vs  ToF",300,1,300,180,1,360, "Anl/check");
	fQ_value = MakeH2<TH2I> ("Q_value", "Q_value",201,-1.00,1.00,200,-1.99,2.00, "Anl/check");
	fPhie_phir = MakeH2<TH2I> ("Phie_phir", "Mutual angle recoil - el",180,1,360,180,1,360, "Anl/check/check");
	fRad_alpha = MakeH2<TH2I> ("Rad_alpha", "radius vs. # of revolutions",600,100,700,250,0,50, "Anl/check");
	fXy_r= MakeH2<TH2I> ("Xy_r", "xr vs. yr", 200, -50, 50, 200, -50, 50, "Anl/check");
	fXYr_input = MakeH2<TH2I> ("XYr_input", "xr vs. yr as come from Unpack step", 200, -50, 50, 200, -50, 50, "Anl/check");
	
	fNewtonMomI =	MakeH1<TH1I> ("Newton_mom_i", "Newton iterations for momentum", 20,.5,20.5, "Anl/check");
	fNewtonTofI =	MakeH1<TH1I> ("Newton_tof_i", "Newton iterations for Tof", 20,.5,20.5, "Anl/check");
	fNewtonTo   =	MakeH1<TH1F> ("Newton_to", "To spectrum from NI", 500,0,500, "Anl/check");
	fTdiffe1e2   =	MakeH1<TH1F> ("Tdiffe1e2", "time diff between e1 and e2", 500,0,500, "Anl/check");
	fTdiffe1r   =	MakeH1<TH1F> ("Tdiffe1r", "time diff between e1 and r", 500,0,500, "Anl/check");
	
	fPxy_con_es = MakeH2<TH2I> ("Pxy_con_es", "ion - transversal momentum with energy sum condition", 100, -mHistPionMax, mHistPionMax, 100, -mHistPionMax, mHistPionMax, "Anl/con_es");
	fPz_con_es = MakeH1<TH1I> ("Pz_con_es", "ion - longitudinal momentum with energy sum condition", 100, -mHistPionMax, mHistPionMax, "Anl/con_es");
	
	
	cout << "**** TRemiAnlProc: Created histograms" << endl;


  //------------------------//
  // Creation of conditions //
  //------------------------//

	fcon_psum= MakeWinCond("c_psum", "Condition momentum sum", 0, 10, "Pzsum", "Anl");
	fcon_esum= MakeWinCond("c_esum", "Condition Energy sum", 0, 200, "E_sum", "Anl");
	
	cout << "**** TRemiAnlProc: Created conditions" << endl;
	
	//-------------------------//
	// Create momentum objects //
	//-------------------------//

	Pe = vector<TRemiPxyz*> (mNumElec);
	for (i=0; i<mNumElec; i++)
		Pe[i] = new TRemiPxyz (kTRUE);
	Pr = vector<TRemiPxyz*> (mNumIon);
	for (i=0; i<mNumIon; i++)
		Pr[i] = new TRemiPxyz (kTRUE);
	
	// Create Dissociation handler if required
	if (mUseDissociation)
		fDissociation = new TRemiAnlProcDiss (AnlConf, fParamomr, fParamome);

}
//***********************************************************
TRemiAnlProc::TRemiAnlProc() 
  : TGo4EventProcessor("e2eAnlProc"),fInput(0)
{ 
}
//***********************************************************
TRemiAnlProc::~TRemiAnlProc() 
{ 
}

//******************************//
// Start of the Event processor //
//------------------------------//

void TRemiAnlProc::AnlProcessor(TRemiAnlEvent* poutevt) 
{
	fInput  = (TRemiUnpackEvent*) GetInputEvent();
	
	if (fInput->IsValid())
	{
		
		Int_t i;
		Bool_t flag_e[3], flag_r;
		Float_t xe[3], ye[3];
		Float_t te[3];
		Float_t xr, yr, tr;
		
		// Time differences and global t0
		Float_t d_te, d_tr, t_0;
		
		// Electron variables
		Float_t t_help, xx_1, xx_2, phi_h, alpha;
		Float_t pz_e[3], pr_e[3], px_e[3], py_e[3], u[3], phi_e[3], rade[3], en_e[3], e_sum, p_sum;
		
		// Ion variables
		Float_t xr_d,yr_d, px_r, py_r, pz_r, phi_r;
		
		Float_t phi_help;
		
		// Elektron momentum;
		const Float_t A1 =-0.051;
		const Float_t B1 = 1.508;
		const Float_t C1 =-0.466;
		const Float_t D1 = 0.2558;
		
		// Variables used in Newton algorithm
		Float_t n_epsilon, n_tof, n_dtof, n_te;
		Float_t n_delta, n_psum, n_dpsum, n_to;
		Int_t np_i, nt_i;
		
		// other variables
		Float_t randomhelp;

	
	// Read input data
		for(i=0; i<NUM_ELEC; i++)
		{
			flag_e[i]=fInput->fiFlage[i];  
			xe[i]=fInput->fiXe[i];  
			ye[i]=fInput->fiYe[i];
			te[i]=(fInput->fiTe[i]) - fParamome->deltaT;
		}
		flag_r=fInput->fiFlagr[0];  
		xr=fInput->fiXr[0];  
		yr=fInput->fiYr[0];
		tr=fInput->fiTr[0];

		fXYr_input->Fill(xr, yr);

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//      Newton iteration of momenta and time origin        //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
		
		// differences from raw TOFs
		d_te=te[1]-te[0];
		d_tr=tr-te[0];
		fTdiffe1e2->Fill(d_te);
		fTdiffe1r->Fill(d_tr);
		
		// start value for first hit
		n_to = fParanewt->NewtonTo;
		nt_i = 0;
		
		do
		{
			// reference all times to first hit
			te[0]=n_to;
			te[1]=d_te+n_to;
			tr=d_tr+n_to;

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//             calculate electron momenta                  //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

			for(i=0; i<NUM_ELEC; i++)
			{
				if(flag_e[i])
				{
					flag_e[i]=kFALSE;
					rade[i]=sqrt(pow(xe[i],2)+pow(ye[i],2));

			
			// Longitudinal momentum in a.u. with Newton
							
					n_te = (te[i]-fParamome->deltaT) * fParamome->scaleT;
					// threshold value at which the equation should be fulfilled
					n_epsilon = n_te * fParamome->NewtonEpsilon; 
					// set momentum to start value;
					pz_e[i] = fParamome->NewtonPo;
					n_arg = pz_e[i]*pz_e[i] + n_twomqu;
					n_sqrtarg = sqrt(n_arg);
					// value of the funktion tof at current pz
					n_tof = n_te - n_dm / n_sqrtarg - n_twoam / ( pz_e[i] + n_sqrtarg ); 
					np_i = 0;
					while ( (np_i < fParamome->NewtonMaxI) && (n_epsilon < fabs(n_tof) ) )
					{
						// value of the derivative dtof/dpz at current pz
						n_dtof = n_dm * pz_e[i] / pow(n_arg, 1.5) + n_twoam / (n_arg + pz_e[i] * n_sqrtarg); 
						// Newton step to get new pz
						pz_e[i] = pz_e[i] - n_tof / n_dtof; 
						np_i++;
						n_arg = pz_e[i]*pz_e[i] + n_twomqu;
						n_sqrtarg = sqrt(n_arg);
						// value of the funktion tof at current pz
						n_tof = n_te - n_dm / n_sqrtarg - n_twoam / ( pz_e[i] + n_sqrtarg ); 
					}
					// final scaling of Pz
					pz_e[i] *= fParamome->scalePz; 
	
			// Transversal momentum in a.u.
					
					if (rade[i] >= fParamome->cutradius )
					{
						flag_e[i]=kTRUE;
						// angle due to cyclotron motion
						alpha = TWOPI * te[i] / (fParamome->cyclotron);
						alpha = fmod((Double_t)alpha, TWOPI);
						if (alpha == 0) alpha = alpha + 0.001;
						pr_e[i] = petrans_const * rade[i] / ((fParamome->cyclotron) * fabs(sin(0.5*alpha)));
						phi_h = fFunction->AzimuthalAngle(xe[i],ye[i],0,0);
						// azimuth in rad
						phi_e[i] = fFunction->Modulo( (Double_t)phi_h-0.5*alpha, TWOPI);
						px_e[i] = fParamome->scalePx * pr_e[i] * cos(phi_e[i]);
						py_e[i] = fParamome->scalePy * pr_e[i] * sin(phi_e[i]);			
					}
					//else return;
					
					// Electron Energy
					en_e[i]=EP2EV*(pow(pz_e[i],2)+pow(pr_e[i],2));
				}
			}//for(i=0; i<NUM_ELEC; i++) 
	
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                calculate ion momenta                    //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
						
			
		// transverse momenta
			xr_d = (xr - fParamomr->xo ) * fParamomr->scalePx;
			yr_d = (yr - fParamomr->yo ) * fParamomr->scalePy;
			
			px_r =  prtrans_const / tr * xr_d;
			py_r =  prtrans_const / tr * yr_d;
			
			phi_r= fFunction->AzimuthalAngle(px_r,py_r,0,0);
			
		// longitudinal momentum
			t_help=tr; //	t_help = (fParamomr->qoff[0])*tac[0]+te[0];
			pz_r = prlong_const * (t_help - fParamomr->to ) * fParamomr->scalePz;

		nt_i++;
		// p_sum at current to
		n_psum = pz_e[0] + pz_e[1] + pz_r;
		// Iteration precicion
		n_delta = n_psum * fParanewt->NewtonDelta;
		
		
		// dpsum/dto
		n_dpsum = (-B1 * pelong_thelp1/pow(n_to,2) + C1*pelong_thelp2 + D1*pelong_thelp2*cos(n_to * pelong_thelp2))*pelong_p + (-B1 * pelong_thelp1/pow((n_to + d_te),2) + C1*pelong_thelp2 + D1*pelong_thelp2*cos((n_to + d_te)*pelong_thelp2))*pelong_p + prlong_const;
			
		// Newton step to get new to
		n_to = n_to - n_psum/n_dpsum;
		
		}while( (nt_i < fParanewt->NewtonItNum) && (n_delta < fabs(n_psum)) );// while(to iteration)
		
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                final momentum spectra                   //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
		
	// iterations spectra
		fNewtonMomI->Fill(np_i);
		fNewtonTofI->Fill(nt_i);
		
	// momentum spectra
		fPz_e[i]->Fill(pz_e[i]);    
		fPzr_e[i]->Fill(pz_e[i],pr_e[i]);
		fPxy_e[i]->Fill(px_e[i],py_e[i]);
		
		fXy_r->Fill(xr_d, yr_d);
		fPxy_r->Fill(px_r,py_r);
		fPz_r->Fill(pz_r);  

	// misc.
		if (flag_e[1]) 
			fRad_alpha->Fill(100* te[1] / (fParamome->cyclotron),rade[1]);
		
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                only chose true events                    //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

		if(flag_e[0] && flag_e[1] && flag_r && (pr_e[0] < fParamome->P_Proj) && (pr_e[1] < fParamome->P_Proj) )   // only take tripple-coincidences
		{
			phi_help=fFunction->Modulo((Double_t)(phi_r-phi_e[1]), TWOPI);
			fPhie_phir->Fill(phi_help*RAD2DEG, phi_e[1]*RAD2DEG);
			
			e_sum=en_e[0]+en_e[1];
			p_sum=pz_e[0]+pz_e[1]+pz_r;
		
			fPx_Pxsum->Fill(px_r+px_e[0]+px_e[1],px_r);
			fPy_Pysum->Fill(py_r+py_e[0]+py_e[1],py_r);
			fPx_sum->Fill(px_r+px_e[0]+px_e[1]);
			fPy_sum->Fill(py_r+py_e[0]+py_e[1]);
			fPz_sum->Fill(p_sum,pz_r);
			fPzsum->Fill(p_sum);
			fPxr_esum->Fill(px_e[0]+px_e[1],px_r);	
			fPyr_esum->Fill(py_e[0]+py_e[1],py_r);	
			randomhelp=((Float_t)gRandom->Rndm()-0.5)*2*mHistPionMax; // creates a random number between -mHistPionMax and mHistPionMax
			fPxr_esum->Fill(randomhelp,-1*randomhelp); // creates a diagonal line in Pxr_esum
			fPyr_esum->Fill(randomhelp,-1*randomhelp); // creates a diagonal line in Pyr_esum
		
			
			// Fill some histograms 
			
			if(fcon_psum->Test(p_sum))
			{
				fE_sum_cpsum->Fill(en_e[0]+en_e[1]);
				fEn_pz->Fill(e_sum,pz_e[0]);
				fEn_pz->Fill(e_sum,pz_e[1]);
				fE_e->Fill(en_e[0],en_e[1]);
			}
			fPhi_ToF->Fill(te[1]-te[0],rade[0]);
		
			fQ_value->Fill(p_sum,pz_r);
			fE_sum->Fill(en_e[0]+en_e[1]);
			
			if (fcon_esum->Test(e_sum))
			{
				fPxy_con_es->Fill(px_r, py_r);
				fPz_con_es->Fill(pz_r);
			}
			
			Pr[0]->SetXYZ(px_r, py_r, pz_r);
			for (i=0; i<mNumElec; i++)
				Pe[i]->SetXYZ(px_e[i], py_e[i], pz_e[i]);
			
			// Analyse dissociation
			if (mUseDissociation)
			{
				fDissociation->AnalyseDissociation(Pr[0], Pe);
			}
		
		//----------------------------//
		// Write data to output event //
		//----------------------------//
			for(i=0;i<3;i++)
			{
				poutevt->fiFlage[i]=flag_e[i];
				poutevt->fiPxe[i]=px_e[i];
				poutevt->fiPye[i]=py_e[i];
				poutevt->fiPze[i]=pz_e[i];
				poutevt->fiEne[i]=en_e[i];
			}
			poutevt->fiFlagr=flag_r;
			poutevt->fiPxr = Pr[0]->X();
			poutevt->fiPyr = Pr[0]->Y();
			poutevt->fiPzr = Pr[0]->Z();
			if (fcon_esum->Test(e_sum) && fcon_psum->Test(p_sum))  
				poutevt->SetValid(kTRUE);       // events are not stored until kTRUE is set
			else  
				poutevt->SetValid(kFALSE);
		
		} // triple coincidences
	} //  if (inputevt->IsValid())
} // Anl Event Processor

//----------------------------END OF GO4 SOURCE FILE ---------------------



