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
#include "Te2eAnlProc.h"
#include "Riostream.h"

#include "TH1.h"
#include "TH2.h"
#include "TGraph.h"
#include "TMultiGraph.h"

#include "TGo4WinCond.h"
#include "TGo4Picture.h"

#include "Te2eAnlEvent.h"
#include "Te2eUnpackEvent.h"
#include "Te2eParameter.h"
#include "Te2ePelectronParameter.h"
#include "Te2ePionParameter.h"

#include "math.h"
#include "TRandom3.h"
#include "UserFunction.h"
//***********************************************************
// this one is used in Te2eAnlFact
Te2eAnlProc::Te2eAnlProc(const char* name)
  :TGo4EventProcessor(name)
{
  Int_t j;
  Text_t chis[64];
  Text_t chead[64];

  
  cout << "**** Te2eAnlProc: Create" << endl;
  //// init user analysis objects:
//  fParam1 = (Te2eParameter*)  GetParameter("e2ePar1");
//  fParam2 = (Te2eParameter*)  GetParameter("e2ePar2");
//  fWinCon = (TGo4WinCond *)   GetAnalysisCondition("wincon1");

  //-----------------------------------------------------------------//
  // Creation of parameters (check if restored from auto save file): //
  //-----------------------------------------------------------------//

  if(GetParameter("Par momelec")==0)
    {// no auto save, create new
      fParamome = new Te2ePelectronParameter("Par momelec");
      AddParameter(fParamome);
      fParamome->scalePx=1.03;
      fParamome->scalePy=0.97;
      fParamome->scalePz=1.045;
      fParamome->scaleT=0.95;
      fParamome->U=18;
      fParamome->cyclotron=44;
      fParamome->cutradius=780;
      fParamome->DET_MM2PIXEL=8.1e-3;    // 80mm/(4800+4900)pixel

      fParamomr = new Te2ePionParameter("Par momrec");
      AddParameter(fParamomr);
      fParamomr->scalePx=0.7;
      fParamomr->scalePy=0.27;
      fParamomr->scalePz=1;
      fParamomr->xo=495;
      fParamomr->yo=393;
      fParamomr->to=45295;
      fParamomr->U=18;
      fParamomr->MASS=80;
      fParamomr->CHARGE=1;
      fParamomr->DET_MM2PIXEL=0.052;     //40mm/(907-142)pixel
      
      cout << "**** Te2eAnlProc: Created parameter" << endl;

    }
  else // got them from autosave file, restore pointers
    {
      fParamome=(Te2ePelectronParameter *)GetParameter("Par momelec");
      fParamomr=(Te2ePionParameter *)GetParameter("Par momrec");
      cout << "**** Te2eAnlProc: Restored parameter from autosave" << endl;
    }


    // Creation of pointer to UserFunctions
       fFunction = new UserFunction();

  //-------------------//
  // Create histograms //
  //-------------------//
      fPz_r    = 	fFunction->MakeH1I ("Pz_r", "ion - longitudinal momentum",501,-2.50,2.50, "Anl/momentum");
      fPxy_r   = 	fFunction->MakeH2I ("Pxy_r", "ion - transverse momentum",201,-2.00,2.00,201,-2.00,2.00, "Anl/momentum");
	for(j=0;j<3;j++)
	{
		sprintf(chis,"Pz_e%1d",j+1);  sprintf(chead,"electron %1d - longitudinal momentum",j+1);
		fPz_e[j] = 	fFunction->MakeH1I (chis,chead,550,-1.49,4.00, "Anl/momentum");
		sprintf(chis,"Pzr_e%1d",j+1);  sprintf(chead,"electron %1d - pz vs. pr",j+1);
		fPzr_e[j] = 	fFunction->MakeH2I (chis,chead,550,-1.49,4.00,200,0.01,2.00, "Anl/momentum");
		sprintf(chis,"Pxy_e%1d",j+1);  sprintf(chead,"electron %1d - px vs py",j+1);
		fPxy_e[j] = 	fFunction->MakeH2I (chis,chead,501,-2.50,2.50,501,-2.50,2.50, "Anl/momentum");
	
	}
      fPz_sum    = 	fFunction->MakeH2I ("Pz_sum", "Sum-Momentum - longitudinal vs. pz_r",500,0.01,5.00,200,-1.49,2.50, "Anl/momentum/sum");
      fPzsum    = 	fFunction->MakeH1I ("Pzsum", "Sum-Momentum(z-Dir):pz_e0+pz_e1+pz_r",500,0.01,5.00, "Anl/momentum/sum");
      fPx_Pxsum = 	fFunction->MakeH2I ("Px_Pxsum", "Px r+e1+e2 vs. Px r",101,-2.50,2.50,101,-2.50,2.50, "Anl/momentum/sum");
      fPx_sum = 	fFunction->MakeH1I ("Px_sum", "Px sum(r+e1+e2)",101,-2.50,2.50, "Anl/momentum/sum");
      fPy_Pysum = 	fFunction->MakeH2I ("Py_Pysum", "Py r+e1+e2 vs. Py r",101,-2.50,2.50,101,-2.50,2.50, "Anl/momentum/sum");
      fPy_sum = 	fFunction->MakeH1I ("Py_sum", "Py sum(r+e1+e2)",101,-2.50,2.50, "Anl/momentum/sum");
      fPxr_esum = 	fFunction->MakeH2I ("Pxr_esum", "Px e1+e2 vs. Px r",101,-2.50,2.50,101,-2.50,2.50, "Anl/momentum/sum");
      fPyr_esum = 	fFunction->MakeH2I ("Pyr_esum", "Py e1+e2 vs. Py r",101,-2.50,2.50,101,-2.50,2.50, "Anl/momentum/sum");
      fE_sum = 		fFunction->MakeH1I ("E_sum", "Energy - sum",500,0,250, "Anl/energy");
      fE_sum_cpsum = 	fFunction->MakeH1I ("E_sum_cpsum", "Energy - sum, condition for Pz sum applies",500,0,250, "Anl/energy");
      fEn_pz = 		fFunction->MakeH2I ("En_pz", "Energy sum vs. longitudinal momentum e1 and e2",250,1,250,600,-2,4, "Anl/energy");
      fE_e = 		fFunction->MakeH2I  ("E_e", "Energy electron1 vs electron2",500,1,250,500,1,250, "Anl/energy");
      fPhi_ToF = 	fFunction->MakeH2I ("Phi_ToF", "Azimuthal angle vs  ToF",300,1,300,180,1,360, "Anl");
      fQ_value = 	fFunction->MakeH2I ("Q_value", "Q_value",201,-1.00,1.00,200,-1.99,2.00, "Anl");
      fPhie_phir = 	fFunction->MakeH2I ("Phie_phir", "Mutual angle recoil - el",180,1,360,180,1,360, "Anl");
      fRad_alpha = 	fFunction->MakeH2I ("Rad_alpha", "radius vs. # of revolutions",600,101,700,250,1,5000, "Anl");
      fXy_r= 		fFunction->MakeH2I ("Xy_r", "xr vs. yr",201,-200,200,201,-200,200, "Anl");
      
      fNewtonI =	fFunction->MakeH1I ("Newton_i", "Newton iterations", 20,.5,20.5, "Anl");
      
	cout << "**** Te2eAnlProc: Created histograms" << endl;


  //------------------------//
  // Creation of conditions //
  //------------------------//

	fcon_psum= fFunction->MakeWinCond("c_psum", "Condition momentum sum", 0, 10, "Anl", "Pzsum");
	fcon_esum= fFunction->MakeWinCond("c_esum", "Condition Energy sum", 57, 108, "Anl", "E_sum");
	
	cout << "**** Te2eAnlProc: Created conditions" << endl;


  if (GetPicture("PicPsum")==0)
    {// no auto save, create new
      // in the upper two pads, the condition limits can be set,
      // in the lower two pads, the resulting histograms are shown
	fPicPsum = new TGo4Picture("PicPsum","Momentum Sum - transverse components",2,2);
	fPicPsum->Pic(0,0)->AddObject(fPx_Pxsum);
	fPicPsum->Pic(0,1)->AddObject(fPx_sum);
	fPicPsum->Pic(1,0)->AddObject(fPy_Pysum);
	fPicPsum->Pic(1,1)->AddObject(fPy_sum);

	fPicPsum->SetDrawOption("COL");
	AddPicture(fPicPsum);
	}
  else  // got them from autosave file, restore pointers
    {
	fPicPsum = GetPicture("PicPsum");
    }
  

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

  //----------------------//
  // Initialize constants //
  //----------------------//
  
  // constants for Newton algorithm
	n_dm = fParamome->DRIFT * (Float_t) (EMASS / NANO / AUP);
	n_twoam = 2 * fParamome->ACCEL * (Float_t) (EMASS / NANO / AUP);
	n_twomqu = 2 * fParamome->U * (Float_t) ( EMASS * ECHARGE / (AUP*AUP) );
	
  // constants for old longitudinal momentum calculation
	pelong_thelp = (Float_t) sqrt(fParamome->U * ECHARGE / (2 * EMASS)) * NANO / fParamome->ACCEL;
	pelong_p = (Float_t) (sqrt(2 * ECHARGE * EMASS * fParamome->U) / AUP );
	
  // constant for transversial electron momentum
	petrans_const = fParamome->DET_MM2PIXEL * PI * MILLI * (Float_t) (EMASS / (NANO * AUP));
	
  // constants for ion momentum calculation
	prtrans_const = fParamomr->DET_MM2PIXEL * fParamomr->MASS * (Float_t) ( AMU * MILLI / (AUP * NANO) );
	prlong_const = fParamomr->U * fParamomr->CHARGE / fParamomr->ACCEL * (Float_t) ( ECHARGE * NANO / AUP );


}
//***********************************************************
Te2eAnlProc::Te2eAnlProc() 
  : TGo4EventProcessor("e2eAnlProc"),fInput(0)
{ 
}
//***********************************************************
Te2eAnlProc::~Te2eAnlProc() 
{ 
}

//******************************//
// Start of the Event processor //
//------------------------------//

void Te2eAnlProc::e2eEventAnalysis(Te2eAnlEvent* poutevt) 
{

	fInput  = (Te2eUnpackEvent*) GetInputEvent();

	if (fInput->IsValid())
	{
		Int_t i;
		Bool_t flag_e[3], flag_r;
		Float_t xe[3], ye[3];
		Float_t te[3];
		Float_t xr, yr, tr;
		
		// Electron variables
		
		Float_t t_help,xx, phi_h, alpha;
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
		Int_t n_i;
		
		// other variables
		Float_t randomhelp;
	
	
		// Read input data
		for(i=0; i<3; i++)
		{
			flag_e[i]=fInput->fiFlage[i];  
			xe[i]=fInput->fiXe[i];  
			ye[i]=fInput->fiYe[i];
			u[i]=fInput->fiU[i];
			te[i]=(fInput->fiTe[i]);
		}
		flag_r=fInput->fiFlagr;  
		xr=fInput->fiXr;  
		yr=fInput->fiYr;
		tr=fInput->fiTr;

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//             calculate electron momenta                  //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

	for(i=0; i<3; i++)
	{
		if(flag_e[i])
		{
				flag_e[i]=kFALSE;
				rade[i]=sqrt(pow(xe[i],2)+pow(ye[i],2));
	
			// Longitudinal momentum in au
			
			if (fParamome->useNewton)
			{
				// use Newton method to get electron momentum
				n_te = te[i] * fParamome->scaleT;
				n_epsilon = n_te * fParamome->NewtonEpsilon; // threshold value at which the equation should be fulfilled
				pz_e[i] = fParamome->NewtonPo; // set momentum to start value;
				n_arg = pz_e[i]*pz_e[i] + n_twomqu;
				n_sqrtarg = sqrt(n_arg);
				n_tof = n_te - n_dm / n_sqrtarg - n_twoam / ( pz_e[i] + n_sqrtarg ); // value of the funktion tof at current pz
				n_i = 0;
				while ( (n_i < fParamome->NewtonMaxI) && (n_epsilon < fabs(n_tof) ) )
				{
					n_dtof = n_dm * pz_e[i] / pow(n_arg, 1.5) + n_twoam / (n_arg + pz_e[i] * n_sqrtarg); // value of the derivative dtof/dpz at current pz
					pz_e[i] = pz_e[i] - n_tof / n_dtof; // Newton step to get new pz
					n_i++;
					n_arg = pz_e[i]*pz_e[i] + n_twomqu;
					n_sqrtarg = sqrt(n_arg);
					n_tof = n_te - n_dm / n_sqrtarg - n_twoam / ( pz_e[i] + n_sqrtarg ); // value of the funktion tof at current pz
				}
				pz_e[i] *= fParamome->scalePz; // final scaling of Pz
				fNewtonI->Fill(n_i); // iterations spectrum
			}
			else 
			{
				// use inversion approximation formula to get electron momentum
				// WARNING: This method only works for DRIFT = 2 ACCEL
				t_help=(te[i]) * pelong_thelp * (fParamome->scaleT);
				if(t_help==0) t_help=t_help+0.001;
				if (t_help>0) 
				{
					xx=A1+B1/(t_help)+C1*(t_help)+D1*sin(t_help);
					pz_e[i] = (fParamome->scalePz) * xx * pelong_p;
				}
				else return; 
			}
	
			// Transversalimpus in au
			if (rade[i] >= fParamome->cutradius )
			{
					flag_e[i]=kTRUE;
				alpha = TWOPI * te[i] / (fParamome->cyclotron);				  // durchlaufener Winkel in rad
				alpha = fmod((Double_t)alpha, TWOPI);
				if (alpha == 0) alpha = alpha + 0.001;
				pr_e[i] = petrans_const * rade[i] / ((fParamome->cyclotron) * fabs(sin(0.5*alpha)));
				phi_h = fFunction->AzimuthalAngle(xe[i],ye[i],0,0);
				phi_e[i] = fFunction->Modulo( (Double_t)phi_h-0.5*alpha, TWOPI);     // azimuthwinkel in rad
				px_e[i] = fParamome->scalePx * pr_e[i] * cos(phi_e[i]);
				py_e[i] = fParamome->scalePy * pr_e[i] * sin(phi_e[i]);			
			}
			else return;
		}
		if(flag_e[i])
		{
		// Electron Energy
			en_e[i]=EP2EV*(pow(pz_e[i],2)+pow(pr_e[i],2));
		// Fill some spectra
			fPz_e[i]->Fill(pz_e[i]);    
			fPzr_e[i]->Fill(pz_e[i],pr_e[i]);
			fPxy_e[i]->Fill(px_e[i],py_e[i]);
		}
	}//for(i=0; i<3; i++)
	
	if (flag_e[1]) fRad_alpha->Fill(100* te[1] / (fParamome->cyclotron),rade[1]); 
  
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                calculate ion momenta                    //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

	if(flag_r && flag_e[0])
	{
	// transverse momenta
		xr_d = (xr - fParamomr->xo + ((Float_t)gRandom->Rndm()-0.5)) * fParamomr->scalePx;
		yr_d = (yr - fParamomr->yo + ((Float_t)gRandom->Rndm()-0.5)) * fParamomr->scalePy;
		fXy_r->Fill(xr_d, yr_d);
	
		px_r =  prtrans_const / tr * xr_d;
		py_r =  prtrans_const / tr * yr_d;
	
		phi_r= fFunction->AzimuthalAngle(px_r,py_r,0,0);
		fPxy_r->Fill(px_r,py_r);
	
	// longitudinal momentum
		t_help=tr;
		//	t_help = (fParamomr->qoff[0])*tac[0]+te[0];
		pz_r = prlong_const * (t_help - fParamomr->to + ((Float_t)gRandom->Rndm()-0.5)) * fParamomr->scalePz;
		fPz_r->Fill(pz_r);  
	
	}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                only chose true events                    //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

	if(flag_e[0] && flag_e[1] && flag_r)   // only take tripple-coincidences for histograms
	{
		phi_help=fFunction->Modulo((Double_t)(phi_r-phi_e[1]), TWOPI);
		fPhie_phir->Fill(phi_help*RAD2DEG, phi_e[1]*RAD2DEG);
		//  Q-value
		//	p_sum=pz_e[1]+pz_r-(0.9037+en_e[1]/27.22)/8.57;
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
		randomhelp=((Float_t)gRandom->Rndm()-0.5)*5; // creates a random number between -2.5 and 2.5
		fPxr_esum->Fill(randomhelp,-1*randomhelp); // creates a diagonal line in Pxr_esum
		fPyr_esum->Fill(randomhelp,-1*randomhelp); // creates a diagonal line in Pyr_esum
		
		if(fcon_psum->Test(p_sum))
		{
		fE_sum_cpsum->Fill(en_e[0]+en_e[1]);
		fEn_pz->Fill(e_sum,pz_e[0]);
		fEn_pz->Fill(e_sum,pz_e[1]);
		fE_e->Fill(en_e[0],en_e[1]);
		}
		fPhi_ToF->Fill(te[1]-te[0],rade[0]*fParamome->DET_MM2PIXEL);
	
		fQ_value->Fill(p_sum,pz_r);
		fE_sum->Fill(en_e[0]+en_e[1]);
	} // triple coincidences
	
	//----------------------------//
	// Write data to output event //
	//----------------------------//
	if(flag_e[0] && flag_r)   // only take double-coincidences for output
	{
		for(i=0;i<3;i++)
		{
			poutevt->fiFlage[i]=flag_e[i];
			poutevt->fiPxe[i]=px_e[i];
			poutevt->fiPye[i]=py_e[i];
			poutevt->fiPze[i]=pz_e[i];
			poutevt->fiEne[i]=en_e[i];
		}
		poutevt->fiFlagr=flag_r;
		poutevt->fiPxr=px_r;
		poutevt->fiPyr=py_r;
		poutevt->fiPzr=pz_r;
		if (fcon_esum->Test(e_sum) && fcon_psum->Test(p_sum))  
			poutevt->SetValid(kTRUE);       // events are not stored until kTRUE is set
		else  
			poutevt->SetValid(kFALSE);
	} // double-coincidences
	} //  if (inputevt->IsValid())
} // Anl Event Processor

//----------------------------END OF GO4 SOURCE FILE ---------------------



