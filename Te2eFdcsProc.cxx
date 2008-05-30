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
#include "Te2eFdcsProc.h"

#include "Riostream.h"

#include "TH1.h"
#include "TH2.h"
#include "TGraph.h"
#include "TMultiGraph.h"
#include "TCutG.h"

#include "TGo4WinCond.h"
#include "TGo4CondArray.h"
#include "TGo4PolyCond.h"

#include "Te2eFdcsEvent.h"
#include "Te2eAnlEvent.h"
#include "Te2eParameter.h"

#include "math.h"
#include "UserFunction.h"
//***********************************************************
// this one is used in Te2eFdcsFact
Te2eFdcsProc::Te2eFdcsProc(const char* name)
  :TGo4EventProcessor(name)
{
  Int_t i,j;
  Text_t chis[64];
  Text_t chead[64];
  Text_t cdir[16];

  
  cout << "**** Te2eFdcsProc: Create" << endl;

  ////// Creation of parameters (check if restored from auto save file):

  if(GetParameter("Par fdcs")==0)
    {// no auto save, create new
      fParafdcs = new Te2eParameter("Par fdcs");
      AddParameter(fParafdcs);
      fParafdcs->q[0]=1.0;
      cout << "**** Te2eFdcsProc: Created parameter" << endl;

    }
  else // got them from autosave file, restore pointers
    {
      fParafdcs=(Te2eParameter *)GetParameter("Par fdcs");
      cout << "**** Te2eFdcsProc: Restored parameter from autosave" << endl;
    }


    // Creation of pointer to UserFunctions
       fFunction = new UserFunction();

  //------------------------//
  // Creation of Histograms //
  //------------------------//
      
	for(i = 0; i<5; i++)
	{
		for(j =0;j<5;j++)
		{
			  sprintf(cdir,"Fdcs/CS/%1d/%1d",i,j);

			  sprintf(chis,"Fdcs%1d%1d",i,j); sprintf(chead,"FDCS streu %1d en2 %1d",i,j);
	   	     	  fFdcs[i][j] = fFunction->MakeH1I (chis,chead,36,0,360, cdir);

			  sprintf(chis,"Perp%1d%1d",i,j); sprintf(chead,"Perpendicular streu %1d en2 %1d",i,j);
	   	     	  fPerp[i][j] = fFunction->MakeH1I (chis,chead,36,0,360, cdir);

			  sprintf(chis,"3dplot%1d%1d",i,j); sprintf(chead,"3d - Polarplot streu %1d en2 %1d",i,j);
	   	     	  f3dplot[i][j] = fFunction->MakeH2I (chis,chead,19,0,190,37,0,370, cdir);

			  sprintf(chis,"Fdcs_ion%1d%1d",i,j); sprintf(chead,"FDCS_ion streu %1d en2 %1d",i,j);
	   	     	  fFdcs_ion[i][j] = fFunction->MakeH1I (chis,chead,36,0,360, cdir);

			  sprintf(chis,"Perp_ion%1d%1d",i,j); sprintf(chead,"Perpendicular_ion streu %1d en2 %1d",i,j);
	   	     	  fPerp_ion[i][j] = fFunction->MakeH1I (chis,chead,36,0,360, cdir);

			  sprintf(chis,"3dplot_ion%1d%1d",i,j); sprintf(chead,"3d - Polarplot_ion streu %1d en2 %1d",i,j);
	   	     	  f3dplot_ion[i][j] = fFunction->MakeH2I (chis,chead,19,0,190,37,0,370, cdir);

			  sprintf(chis,"Qmag%1d%1d",i,j); sprintf(chead,"q - Magnitude streu %1d en2 %1d",i,j);
	   	     	  fQmag[i][j] = fFunction->MakeH1I (chis,chead,100,0,2, cdir);

			  sprintf(chis,"Qtheta%1d%1d",i,j); sprintf(chead,"q - Angle streu %1d en2 %1d",i,j);
	   	     	  fQtheta[i][j] = fFunction->MakeH1I (chis,chead,90,0,90, cdir);

			  sprintf(chis,"Pxy_recoil%1d%1d",i,j); sprintf(chead,"Transverse recoil momenta streu %1d en2 %1d",i,j);
	   	     	  fPxy_recoil[i][j] = fFunction->MakeH2I (chis,chead,125,-2.49,2.50,125,-2.49,2.50, cdir);
		}
		sprintf(cdir,"Fdcs/CS/%1d",i);
		
		sprintf(chis,"Fdcs_vs_q%1d",i); sprintf(chead,"Fdcs vs q %1d",i);
		fFdcs_vs_q[i] = fFunction->MakeH2I (chis,chead,36,0,360,31,1,30, cdir);

		sprintf(chis,"Perp_vs_q%1d",i); sprintf(chead,"Perp vs q %1d",i);
		fPerp_vs_q[i] = fFunction->MakeH2I (chis,chead,36,0,360,31,1,30, cdir);
	}     
      
	fKarte   = fFunction->MakeH2I ("Karte", "Karte",125,0.01,2.5,120,0.1,24, "Fdcs");
	fPxy_estreu = fFunction->MakeH2I ("Pxy_estreu", "Transverse electron momenta",300,-2.99,3.00,300,-2.99,3.00, "Fdcs");
	fPhi_k   = fFunction->MakeH1I ("Phi_k", "Azimuthal-angle momentum-transfer",360,1,360, "Fdcs");
	fPzr_estreu = fFunction->MakeH2I ("Pzr_estreu", "Electron Momenta - scattering-plane",400,-1.99,2.00,400,-1.99,2.00, "Fdcs");
	fPzr_overl = fFunction->MakeH2I ("Pzr_overl", "Electron Momenta - overlayed",300,-1.49,1.50,150,0.01,1.50, "Fdcs");
	fPzr_en = fFunction->MakeH2I ("Pzr_en", "Electron Momenta - Energyshells",300,-1.49,1.50,150,0.01,1.50, "Fdcs");
	fDx_dt = fFunction->MakeH2I ("Dx_dt", "Check Dead-Time",300,0,300,500,-499,500, "Fdcs");
	fKk = fFunction->MakeH1I ("Kk","|q|",100,0,2, "Fdcs");
	fScat = fFunction->MakeH1I ("Scat", "Scattering angle", 90, 0, 90, "Fdcs");
	fEn_e[0] = fFunction->MakeH1I ("En_e1", "Energy first electron", 100, 0, 100, "Fdcs");
	fEn_e[1] = fFunction->MakeH1I ("En_e2", "Energy second electron", 100, 0, 100, "Fdcs");


  // ---------------------- //
  // Creation of conditions //
  // ---------------------- //
  
        // Condition array for second electron energy
        Double_t en2values[6]={0., 2.5, 7.5, 12.5, 17.5, 22.5}; // array of boundary values for condition array. Note that the array has to have one element more than there are conditions in the array
        fconar_kk = fFunction->MakeIncWinCondArray("c_en_e2", 5, en2values, "Fdcs", "En_e2");

        // Condition array for momentum transfer
        Double_t kkvalues[6]={.2, .55, .85, 1.15, 1.5, 1.75}; 
        fconar_en_e2 = fFunction->MakeIncWinCondArray("c_kk", 5, kkvalues, "Fdcs", "Kk");

        // Condition array for momentum transfer
        Double_t scatvalues[6]={.2, .55, .85, 1.15, 1.5, 1.75}; 
        fconar_th_e1 = fFunction->MakeIncWinCondArray("c_th_e1", 5, scatvalues, "Fdcs", "Scat");
        
        
	Double_t xvalues[5]={-2,-2,4,4,-2};
	Double_t yvalues[5]={0,3,3,0,0};
        TCutG* cut = new TCutG ("initialcut", 5, xvalues, yvalues);
	fconar_polycut = fFunction->MakePolyCondArray("c_polycut", 3, cut, "Fdcs", "Pzr_overl");


}
//***********************************************************
Te2eFdcsProc::Te2eFdcsProc() 
  : TGo4EventProcessor("e2eFdcsProc"),fInput(0)
{ 
}
//***********************************************************
Te2eFdcsProc::~Te2eFdcsProc() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
void Te2eFdcsProc::e2eFdcsAnalysis(Te2eFdcsEvent* poutevt) 
{

  fInput  = (Te2eAnlEvent*) GetInputEvent();

  if (fInput->IsValid())
 {

     Int_t i,k,l;
     Float_t t_help;
// Electron variables
  Float_t flag_pe[3], Pz_e[3], Pr_e[3], Px_e[3], Py_e[3], en_e[3], theta_e[3];
  Float_t X_e[3], Y_e[3], T_e[3];


// Ion variables
  Float_t flag_pr, Px_r, Py_r, Pz_r;

// Momentum-transfer and FDCS-related stuff
  Float_t kx, ky, kz, kr, kk, kk_ion, phi_scat, phi_k, theta_k, theta_polar, phi_polar;
  Float_t nf;

  
  
  	for(i=0; i<2; i++)
	{
  		flag_pe[i]=fInput->fiFlage[i];  
  		Px_e[i]=fInput->fiPxe[i];  
  		Py_e[i]=fInput->fiPye[i];
	  	Pz_e[i]=fInput->fiPze[i];
		X_e[i]=fInput->fiX[i];
		Y_e[i]=fInput->fiY[i];
		T_e[i]=fInput->fiT[i];
		Pr_e[i]=sqrt(pow(Px_e[i],2)+pow(Py_e[i],2));
		en_e[i]=(pow(Pr_e[i],2)+pow(Pz_e[i],2))*13.61;
  	}
	flag_pr=fInput->fiFlagr;  
	Px_r=fInput->fiPxr;  
	Py_r=fInput->fiPyr;  
	Pz_r=fInput->fiPzr;  

	nf=fParafdcs->q[0];             ///////////Normalize factor
	if(nf<0)nf=1.00;

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                calculate FDCS                           //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

  if(flag_pe[0] && flag_pe[1] && flag_pr)   // only take tripple-coincidences
  {	


                 kx = -Px_e[0];
		 ky = -Py_e[0];
		 kr=sqrt(pow(kx,2)+pow(ky,2));
		 kz=sqrt((en_e[0]+en_e[1]+15.8)/13.61)-Pz_e[0];

		 kk=sqrt(pow(kr,2)+pow(kz,2));
		 kk_ion=sqrt(pow(Px_e[1]+Px_r,2)+pow(Pz_e[1]+Pz_r,2));


		 theta_k=atan(kr/kz)*180/3.14;
		
	// calculate scattering-angle of the projectile
		phi_scat = atan(Pr_e[0]/Pz_e[0]);		
	// determine Angle of the scattering-plane
		phi_k = fFunction->AzimuthalAngle(kx,ky,0,0)*180/3.14;


	// Rotate all momentum-vectors in the scattering-plane-system
		fFunction->RotateXY(0,0,-phi_k,Px_e[0],Py_e[0]);		
		fFunction->RotateXY(0,0,-phi_k,Px_e[1],Py_e[1]);		

		fKarte->Fill(kk,en_e[1]);
		fPhi_k->Fill(fabs(phi_k));
		fKk->Fill(kk);
	// and only when there no other measurement...
		if(1)
// 		if((fcon_polycut1->Test(Pz_e[1],Pr_e[1]))
//		   && (fcon_polycut2->Test(Pz_e[1],Pr_e[1])))
//   		if(fcon_polycut1->Test(p_temp2,p_temp1)
//   		   && (fcon_polycut2->Test(p_temp2,p_temp1)))
		    {	
		      // get events only in scattering-plane..for histogramm filling
		      
		      for(k=0;k<5;k++)   //go through electron enerigies
		      {
			  if((fconar_en_e2->At(k))->Test(en_e[1]))
			  {
			    t_help=sqrt(pow(Px_e[1],2)+pow(Pz_e[1],2));
			    if (t_help == 0) t_help = 0.001;
			    if((fabs(Py_e[1] / t_help) < 0.17))
			    {			    
			      fPzr_estreu->Fill(Pz_e[1],Px_e[1]);
			      //    fPzr_estreu->Fill(p_temp2,p_temp1);
			      theta_e[1] = fFunction->AzimuthalAngle(Pz_e[1],Px_e[1],0,0)*180/3.14;
			      fFdcs_vs_q[k]->Fill(theta_e[1],phi_scat*180/3.1416,nf);
			    }			       
			    // FDCS in perp plane
			    fFunction->RotateXY(0,0,-90,Px_e[1],Py_e[1]);		
			    t_help=sqrt(pow(Px_e[1],2)+pow(Pz_e[1],2));
			    if (t_help == 0) t_help = 0.001;
			    if((fabs(Py_e[1] / t_help) < 0.17))
			    {			    
			      theta_e[1] = fFunction->AzimuthalAngle(Pz_e[1],Px_e[1],0,0)*180/3.14;
			      fPerp_vs_q[k]->Fill(theta_e[1],phi_scat*180/3.1416,nf);
			    }			       
			    fFunction->RotateXY(0,0,90,Px_e[1],Py_e[1]);		
			  }
		      }//for(k=
		
			
						fPzr_overl->Fill(Pz_e[1],Pr_e[1]);
			//fPzr_overl->Fill(p_temp2,p_temp1);
			
			for(k=0;k<5;k++)   //go through for all scattering angles
			{
			    if(k==3 && (fconar_en_e2->At(k))->Test(en_e[1])) fPzr_en->Fill(Pz_e[1],Pr_e[1]);
			    for(l=0;(l<5);l++)  //go through for all energies
			    {      
			      if((fconar_kk->At(k))->Test(kk) 
				 && (fconar_en_e2->At(l))->Test(en_e[1]))
			      {
				  fPxy_recoil[k][l]->Fill(Px_r,Py_r);
				  fQmag[k][l]->Fill(kk);
// 				  fQtheta[k][l]->Fill(theta_k);
 				  fQtheta[k][l]->Fill(phi_scat*10*180/3.14);
				  // coplanar +/- 10 degrees	
				  t_help=sqrt(pow(Px_e[1],2)+pow(Pz_e[1],2));
				    if (t_help == 0) t_help = 0.001;
				    if(fabs(Py_e[1] / t_help) < 0.17)
				    {
					// different representation...   	theta_e[1] = atan(Px_e[1]/Pz_e[1])*180/3.14+180;
					theta_e[1] = fFunction->AzimuthalAngle(Pz_e[1],Px_e[1],0,0)*180/3.14;
					fFdcs[k][l]->Fill(theta_e[1],nf);		
					if (k==2 && l==2 && theta_e[1] < 120) fDx_dt->Fill(2*(T_e[1]-T_e[0]),X_e[1]-X_e[0]);
				    }			
				    // FDCS in perp plane
				    fFunction->RotateXY(0,0,-90,Px_e[1],Py_e[1]);		
				    // coplanar +/- 10 degrees	
				    t_help=sqrt(pow(Px_e[1],2)+pow(Pz_e[1],2));
				    if (t_help == 0) t_help = 0.001;
				    if(fabs(Py_e[1] / t_help) < 0.17)
				    {
					theta_e[1] = fFunction->AzimuthalAngle(Pz_e[1],Px_e[1],0,0)*180/3.14;
					fPerp[k][l]->Fill(theta_e[1],nf);		
				    }			

		
				    
		    // FDCS in 3-d polar-plot
				    //Schulzsche Methode
				    for(i=0;i<180;i=i+10)
				    {
					t_help=sqrt(pow(Px_e[1],2)+pow(Pz_e[1],2));
					if (t_help == 0) t_help = 0.001;
					if(fabs(Py_e[1] / t_help) < 0.17)
					{
					    if(Px_e[1]<0) t_help=-Pr_e[1];
					    else t_help=Pr_e[1];
					    theta_e[1] = fFunction->AzimuthalAngle(Pz_e[1],t_help,0,0)*180/3.14;
					    // transform angles
					    phi_polar=i-90;
					    if (theta_e[1] >180)
					    {
						theta_polar = 360-theta_e[1];
						phi_polar=phi_polar+180;
					    }
					    else 
					    {
						theta_polar=theta_e[1];
						if (phi_polar<0) phi_polar=360+phi_polar;
					    }
					f3dplot[k][l]->Fill(theta_polar,phi_polar,nf);
					}
					fFunction->RotateXY(0,0,10,Px_e[1],Py_e[1]);		
				    }//for(i=0;i<180;i=i+10)
				    //Rotate back to initial position
				    fFunction->RotateXY(0,0,-90,Px_e[1],Py_e[1]);	
			      }//if in c_kk an in c_en_e2


			      //////////////////////////////////////////////////////////////////////
                              //                      cross sections from recoil momentum         //
			      //////////////////////////////////////////////////////////////////////
			      if((fconar_th_e1->At(k))->Test(phi_scat*180/3.1416) 
				 && (fconar_en_e2->At(l))->Test(en_e[1]))
			      {
				  // coplanar +/- 10 degrees	
				  t_help=sqrt(pow(Px_e[1],2)+pow(Pz_e[1],2));
				    if (t_help == 0) t_help = 0.001;
				    if(fabs(Py_e[1] / t_help) < 0.17)
				    {
					// different representation...   	theta_e[1] = atan(Px_e[1]/Pz_e[1])*180/3.14+180;
					theta_e[1] = fFunction->AzimuthalAngle(Pz_e[1],Px_e[1],0,0)*180/3.14;
					fFdcs_ion[k][l]->Fill(theta_e[1],nf);		
				    }			
				    // FDCS in perp plane
				    fFunction->RotateXY(0,0,-90,Px_e[1],Py_e[1]);		
				    // coplanar +/- 10 degrees	
				    t_help=sqrt(pow(Px_e[1],2)+pow(Pz_e[1],2));
				    if (t_help == 0) t_help = 0.001;
				    if(fabs(Py_e[1] / t_help) < 0.17)
				    {
					theta_e[1] = fFunction->AzimuthalAngle(Pz_e[1],Px_e[1],0,0)*180/3.14;
					fPerp_ion[k][l]->Fill(theta_e[1],nf);		
				    }			

		
				    
		    // FDCS in 3-d polar-plot
				    //Schulzsche Methode
				    for(i=0;i<180;i=i+10)
				    {
					t_help=sqrt(pow(Px_e[1],2)+pow(Pz_e[1],2));
					if (t_help == 0) t_help = 0.001;
					if(fabs(Py_e[1] / t_help) < 0.17)
					{
					    if(Px_e[1]<0) t_help=-Pr_e[1];
					    else t_help=Pr_e[1];
					    theta_e[1] = fFunction->AzimuthalAngle(Pz_e[1],t_help,0,0)*180/3.14;
					    // transform angles
					    phi_polar=i-90;
					    if (theta_e[1] >180)
					    {
						theta_polar = 360-theta_e[1];
						phi_polar=phi_polar+180;
					    }
					    else 
					    {
						theta_polar=theta_e[1];
						if (phi_polar<0) phi_polar=360+phi_polar;
					    }
					f3dplot_ion[k][l]->Fill(theta_polar,phi_polar,nf);
					}
					fFunction->RotateXY(0,0,10,Px_e[1],Py_e[1]);		
				    }//for(i=0;i<180;i=i+10)
				    //Rotate back to initial position
				    fFunction->RotateXY(0,0,-90,Px_e[1],Py_e[1]);	
			      }//if in c_kk an in c_en_e2



			      //////////////////////////////////////////////////////////////////////
                              //                      cross sections from recoil momentum         //
			      //////////////////////////////////////////////////////////////////////

			    }
			}
		    }//if(fcon_polycut->Test(Pz_e[1],Pr_e[1]))
	

  }

  poutevt->SetValid(kTRUE);       // events are not stored until kTRUE is set
  } //  if (poutevt->IsValid())
} // BuildCalEvent

//----------------------------END OF GO4 SOURCE FILE ---------------------


//----------------------------END OF GO4 SOURCE FILE ---------------------

