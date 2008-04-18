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
  Text_t cdir[16];
  Text_t ccon[16];

  
  cout << "**** Te2eAnlProc: Create" << endl;
  //// init user analysis objects:
//  fParam1 = (Te2eParameter*)  GetParameter("e2ePar1");
//  fParam2 = (Te2eParameter*)  GetParameter("e2ePar2");
//  fWinCon = (TGo4WinCond *)   GetAnalysisCondition("wincon1");

  // Creation of parameters (check if restored from auto save file):

  if(GetParameter("Par momelec")==0)
    {// no auto save, create new
      fParamome = new Te2eParameter("Par momelec");
      AddParameter(fParamome);
      fParamome->scalex=1.03;
      fParamome->scaley=0.97;
      fParamome->scalez=1.045;
//      fParamome->shiftx=10;
//      fParamome->shifty=3;
      fParamome->xo[0]=-150;
      fParamome->yo[0]=-20;
      fParamome->xo[1]=-150;
      fParamome->yo[1]=-20;
      fParamome->xo[2]=-150;
      fParamome->yo[2]=-20;
      fParamome->phi=0;
      fParamome->to=0.95;
      fParamome->U=22;
      fParamome->q[0]=32.7;
      fParamome->q[1]=1.0;
      fParamome->qoff[0]=780;fParamome->qoff[1]=780;fParamome->qoff[2]=780;

      fParamomr = new Te2eParameter("Par momrec");
      AddParameter(fParamomr);
      fParamomr->scalex=0.7;
      fParamomr->scaley=0.27;
      fParamomr->scalez=1;
      fParamomr->xo[0]=495;
      fParamomr->yo[0]=393;
      fParamomr->phi=0;
      fParamomr->q[0]=1.0;
      fParamomr->to=45295;
      fParamomr->U=22;
      fParamomr->qoff[0]=5000,fParamomr->qoff[1]=5000;
      cout << "**** Te2eAnlProc: Created parameter" << endl;

    }
  else // got them from autosave file, restore pointers
    {
      fParamome=(Te2eParameter *)GetParameter("Par momelec");
      fParamomr=(Te2eParameter *)GetParameter("Par momrec");
      cout << "**** Te2eAnlProc: Restored parameter from autosave" << endl;
    }


    // Creation of pointer to UserFunctions
       fFunction = new UserFunction();


  // we must check, if the histograms have been restored from auto-save file 
  if(GetHistogram("Pz_r")==0)
    { // no auto-save file, create new
      fPz_r    = new TH1I ("Pz_r", "ion - longitudinal momentum",501,-2.50,2.50);
      fPxy_r   = new TH2I ("Pxy_r", "ion - transverse momentum",201,-2.00,2.00,201,-2.00,2.00);
      fPz_sum    = new TH2I ("Pz_sum", "Sum-Momentum - longitudinal vs. pz_r",500,0.01,5.00,200,-1.49,2.50);
      fPzsum    = new TH1I ("Pzsum", "Sum-Momentum(z-Dir):pz_e0+pz_e1+pz_r",500,0.01,5.00);
      fQ_value = new TH2I ("Q_value", "Q_value",201,-1.00,1.00,200,-1.99,2.00);
      fPx_Pxsum = new TH2I ("Px_Pxsum", "Px r+e1+e2 vs. Px r",101,-2.50,2.50,101,-2.50,2.50);
      fPx_sum = new TH1I ("Px_sum", "Px sum(r+e1+e2)",101,-2.50,2.50);
      fPy_Pysum = new TH2I ("Py_Pysum", "Py r+e1+e2 vs. Py r",101,-2.50,2.50,101,-2.50,2.50);
      fPy_sum = new TH1I ("Py_sum", "Py sum(r+e1+e2)",101,-2.50,2.50);
      fPxr_esum = new TH2I ("Pxr_esum", "Px e1+e2 vs. Px r",101,-2.50,2.50,101,-2.50,2.50);
      fPyr_esum = new TH2I ("Pyr_esum", "Py e1+e2 vs. Py r",101,-2.50,2.50,101,-2.50,2.50);
      fPhi_ToF = new TH2I ("Phi_ToF", "Azimuthal angle vs  ToF",300,1,300,180,1,360);
      fPhie_phir = new TH2I ("Phie_phir", "Mutual angle recoil - el",180,1,360,180,1,360);
      fRad_alpha = new TH2I ("Rad_alpha", "radius vs. # of revolutions",600,101,700,250,1,5000);
      fE_sum = new TH1I ("E_sum", "Energy - sum",500,0,250);
      fEn_pz = new TH2I ("En_pz", "radius vs. # of revolutions",250,1,250,600,-2,4);
      fE_e = new TH2I ("E_e", "Energy electron1 vs electron2",500,1,250,500,1,250);
      fXy_r= new TH2I ("Xy_r", "xr vs. yr",201,-200,200,201,-200,200);
	for(j=0;j<3;j++)
	{
		sprintf(chis,"Pz_e%1d",j+1);  sprintf(chead,"electron %1d - longitudinal momentum",j+1);
		fPz_e[j] = new TH1I (chis,chead,550,-1.49,4.00);
		sprintf(chis,"Pzr_e%1d",j+1);  sprintf(chead,"electron %1d - pz vs. pr",j+1);
		fPzr_e[j] = new TH2I (chis,chead,550,-1.49,4.00,200,0.01,2.00);
		sprintf(chis,"Pxy_e%1d",j+1);  sprintf(chead,"electron %1d - px vs py",j+1);
		fPxy_e[j] = new TH2I (chis,chead,501,-2.50,2.50,501,-2.50,2.50);
		AddHistogram(fPz_e[j],"momentum");
		AddHistogram(fPzr_e[j],"momentum");
		AddHistogram(fPxy_e[j],"momentum");
	}
      AddHistogram(fPz_r,"momentum");
      AddHistogram(fPxy_r,"momentum");
      AddHistogram(fPz_sum);
      AddHistogram(fPzsum);
      AddHistogram(fQ_value);
      AddHistogram(fPx_Pxsum);
      AddHistogram(fPx_sum);
      AddHistogram(fPy_Pysum);
      AddHistogram(fPy_sum);
      AddHistogram(fPxr_esum);      
      AddHistogram(fPyr_esum);    
      AddHistogram(fPhi_ToF);
      AddHistogram(fPhie_phir);
      AddHistogram(fRad_alpha);
      AddHistogram(fE_sum);
      AddHistogram(fEn_pz);
      AddHistogram(fE_e);
      AddHistogram(fXy_r);
    }
  else
    { // restored from auto-save file, get pointers
      fPz_r    =(TH1I*)GetHistogram("momentum/Pz_r");
      fPxy_r   =(TH2I*)GetHistogram("momentum/Pxy_r");
      fPz_sum    =(TH2I*)GetHistogram("Pz_sum");
      fPzsum    =(TH1I*)GetHistogram("Pzsum");
      fQ_value =(TH2I*)GetHistogram("Q_value");
      fPx_Pxsum =(TH2I*)GetHistogram("Px_Pxsum");
      fPx_sum =(TH1I*)GetHistogram("Px_sum");
      fPy_Pysum =(TH2I*)GetHistogram("Py_Pysum");
      fPy_sum =(TH1I*)GetHistogram("Py_sum");
      fPxr_esum =(TH2I*)GetHistogram("Pxr_esum");
      fPyr_esum =(TH2I*)GetHistogram("Pyr_esum");
      fPhi_ToF =(TH2I*)GetHistogram("Phi_ToF");
      fPhie_phir =(TH2I*)GetHistogram("Phie_phir");
      fRad_alpha =(TH2I*)GetHistogram("Rad_alpha");
      fE_sum =(TH1I*)GetHistogram("E_sum");
      fEn_pz =(TH2I*)GetHistogram("En_pz");
      fE_e =(TH2I*)GetHistogram("E_e");
      fXy_r= (TH2I*)GetHistogram("Xy_r");
	for(j=0;j<3;j++)
	{
		sprintf(chis,"momentum/Pz_e%1d",j+1);
		fPz_e[j]  = (TH1I*)GetHistogram(chis);
		sprintf(chis,"momentum/Pzr_e%1d",j+1);
		fPzr_e[j] = (TH2I*)GetHistogram(chis);
		sprintf(chis,"momentum/Pxy_e%1d",j+1);
		fPxy_e[j] = (TH2I*)GetHistogram(chis);
	}
	
      cout << "AnlProc: Restored histograms from autosave" << endl;
  }

  // Creation of conditions (check if restored from auto save file):
  if(GetAnalysisCondition("c_psum")==0)
    {// no auto save, create new

		fcon_psum= new TGo4WinCond("c_psum");
		fcon_psum->SetValues(0,10);
		AddAnalysisCondition(fcon_psum);

		fcon_esum= new TGo4WinCond("c_esum");
		fcon_esum->SetValues(0,220);
		AddAnalysisCondition(fcon_esum);

      cout << "**** Te2eProc: Created conditions" << endl;
    }
  else // got them from autosave file, restore pointers
    {

		fcon_psum  = (TGo4WinCond*)  GetAnalysisCondition("c_psum");
		fcon_psum->ResetCounts();

		fcon_esum  = (TGo4WinCond*)  GetAnalysisCondition("c_esum");
		fcon_esum->ResetCounts();


      cout << "**** Te2eProc: Restored conditions from autosave" << endl;
    }

  // connect histograms to conditions. will be drawn when condition is edited.

	fcon_psum->SetHistogram("Pzsum");
	fcon_esum->SetHistogram("Ensum_e");
	
	fcon_psum->Enable();
	fcon_esum->Enable();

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
//***********************************************************

//-----------------------------------------------------------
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
  Int_t tac[2];

// Electron variables

  Float_t t_help,xx, phi_h, alpha, det_mm2pixel_e;
  Float_t pz_e[3], pr_e[3], px_e[3], py_e[3], u[3], phi_e[3], rade[3], en_e[3], theta_e[3], e_sum, p_sum;

// Ion variables
  Float_t xr_d,yr_d, px_r, py_r, pz_r, phi_r,det_mm2pixel_r, Mion_amu,radr,ionc;

// Momentum-transfer and FDCS-related stuff
  Float_t kx, ky, kz, kr, phi_scat, phi_k, phi_help;
  
  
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
	tac[0]=fInput->fiTac[0];  
	tac[1]=fInput->fiTac[1];  

  // Elektron momentum;
  const Float_t A1 =-0.051;
  const Float_t B1 = 1.508;
  const Float_t C1 =-0.466;
  const Float_t D1 = 0.2558;
  det_mm2pixel_e=8.1e-3;   //80mm/(4800+4900)pixel
  det_mm2pixel_r=0.052;     //40mm/(907-142)pixel
  Mion_amu=40;             //Argon Mass atomic unit
  ionc=1;                 // ion charge

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//             calculate electron momenta                  //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

  for(i=0; i<3; i++)
  {
	if(flag_e[i])
	{
	        flag_e[i]=kFALSE;
	        rade[i]=sqrt(pow(xe[i]-fParamome->xo[i],2)+pow(ye[i]-fParamome->yo[i],2));

		// Longitudinal momentum in au

		t_help=(te[i])*(2.69547e-3)*sqrt(fParamome->U)*(fParamome->to);
		if(t_help==0) t_help=t_help+0.001;
		if (t_help>0) 
		{
			xx=A1+B1/(t_help)+C1*(t_help)+D1*sin(t_help);
			pz_e[i] = (fParamome->scalez)*xx * sqrt(2*(fParamome->U)/27.22);
		}
		else return; 

		// Transversalimpus in au
		if (rade[i] >= fParamome->qoff[i] )
		{
		        flag_e[i]=kTRUE;
			alpha=2*3.14*te[i] / (fParamome->q[0]);				  // durchlaufener Winkel in rad
			alpha=fmod((Double_t)alpha,2*3.14);
			if (alpha == 0) alpha = alpha + 0.001;
			pr_e[i]=(fParamome->q[1])* (1.436027* rade[i]*det_mm2pixel_e)/((fParamome->q[0]) * fabs(sin(0.5*alpha)));
			phi_h = fFunction->AzimuthalAngle(xe[i],ye[i],fParamome->xo[i],fParamome->yo[i]);
			phi_e[i] = fFunction->Modulo((Double_t)phi_h-0.5*alpha,(Double_t)2*3.14);     // azimuthwinkel in rad
			px_e[i] = pr_e[i] * cos(phi_e[i]);
			py_e[i] = pr_e[i] * sin(phi_e[i]);			
		}
		else return;
	}
  	if(flag_e[i])
	{
	// Electron Energy
		en_e[i]=13.61*(pow(pz_e[i],2)+pow(pr_e[i],2));
	// Fill some spectra
		fPz_e[i]->Fill(pz_e[i]);    
		fPzr_e[i]->Fill(pz_e[i],pr_e[i]);
		fPxy_e[i]->Fill(px_e[i],py_e[i]);
	}
  }//for(i=0; i<3; i++)

  if (flag_e[1]) fRad_alpha->Fill(100* te[1] / (fParamome->q[0]),rade[1]); 
  
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                calculate ion momenta                    //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

  if(flag_r && flag_e[0])
  {
  // transverse momenta
	xr_d = xr - fParamomr->xo[0] + ((Float_t)gRandom->Rndm()-0.5);
	yr_d = yr - fParamomr->yo[0] + ((Float_t)gRandom->Rndm()-0.5);
	fXy_r->Fill((fParamomr->scalex)*xr_d,(fParamomr->scaley)*yr_d);
	radr=sqrt(pow((fParamomr->scalex)*xr_d,2)+pow((fParamomr->scaley)*yr_d,2));

	px_r =  (0.0263636) *sqrt(ionc*fParamome->U)*sqrt(Mion_amu)*(fParamomr->scalex)*xr_d*det_mm2pixel_r;
	py_r =  (0.0263636) *sqrt(ionc*fParamome->U)*sqrt(Mion_amu)*(fParamomr->scaley)*yr_d*det_mm2pixel_r;

  // rotate momenta
       	fFunction->RotateXY(0,0,fParamomr->phi,px_r,py_r);
	phi_r= fFunction->AzimuthalAngle(px_r,py_r,0,0);
	fPxy_r->Fill(px_r,py_r);

  // longitudinal momentum
	t_help=tr;
	//	t_help = (fParamomr->qoff[0])*tac[0]+te[0];
	pz_r = -(7.308e-4)*ionc*fParamomr->U * 
                   (fParamomr->to - t_help + ((Float_t)gRandom->Rndm()-0.5)) * fParamomr->scalez;
	fPz_r->Fill(pz_r);  

  }


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                only chose true events                    //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

  if(flag_e[0] && flag_e[1] && flag_r && pr_e[0]<2.6 && pr_e[1] <2.6)   // only take tripple-coincidences
  {
        phi_help=fFunction->Modulo((Double_t)(phi_r-phi_e[1]),(Double_t)2*3.14);
        fPhie_phir->Fill(phi_help*180/3.14,phi_e[1]*180/3.14);
	//Q-value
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

	if(fcon_psum->Test(p_sum))
	{
	  fEn_pz->Fill(e_sum,pz_e[0]);
	  fEn_pz->Fill(e_sum,pz_e[1]);
	  fE_e->Fill(en_e[0],en_e[1]);
	}
	fPhi_ToF->Fill(te[1]-te[0],rade[0]*det_mm2pixel_e);

	fQ_value->Fill(p_sum,pz_r);
	fE_sum->Fill(en_e[0]+en_e[1]);


	for(i=0;i<3;i++)
	{
	    poutevt->fiFlage[i]=flag_e[i];
	    poutevt->fiPxe[i]=px_e[i];
	    poutevt->fiPye[i]=py_e[i];
	    poutevt->fiPze[i]=pz_e[i];
	    poutevt->fiX[i]=u[i];
	    poutevt->fiY[i]=ye[i]-fParamome->yo[0];
	    poutevt->fiT[i]=te[i];
	}
	poutevt->fiFlagr=flag_r;
	poutevt->fiPxr=px_r;
	poutevt->fiPyr=py_r;
	poutevt->fiPzr=pz_r;
	if(fcon_esum->Test(e_sum) && fcon_psum->Test(p_sum))  
	{
	    poutevt->SetValid(kTRUE);       // events are not stored until kTRUE is set
	}else  poutevt->SetValid(kFALSE);

  }
  } //  if (poutevt->IsValid())
} // BuildCalEvent

//----------------------------END OF GO4 SOURCE FILE ---------------------


//----------------------------END OF GO4 SOURCE FILE ---------------------

