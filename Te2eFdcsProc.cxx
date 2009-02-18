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
#include "TLine.h"

#include "TGo4WinCond.h"
#include "TGo4CondArray.h"
#include "TGo4PolyCond.h"

#include "Te2eFdcsEvent.h"
#include "Te2eAnlEvent.h"
#include "Te2eFdcsParameter.h"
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
  
  // number of angles and energies to go through.
  // Without modification of the header file values up to 15 can be chosen
  angles=4;
  energies=7;

  
  cout << "**** Te2eFdcsProc: Create" << endl;

  ////// Creation of parameters (check if restored from auto save file):

  if(GetParameter("Par fdcs")==0)
    {// no auto save, create new
      fParafdcs = new Te2eFdcsParameter("Par fdcs");
      AddParameter(fParafdcs);
      fParafdcs->scale=1.0;
	  fParafdcs->accept=5;
      cout << "**** Te2eFdcsProc: Created parameter" << endl;

    }
  else // got them from autosave file, restore pointers
    {
      fParafdcs=(Te2eFdcsParameter *)GetParameter("Par fdcs");
      cout << "**** Te2eFdcsProc: Restored parameter from autosave" << endl;
    }


    // Creation of pointer to UserFunctions
       fFunction = new UserFunction();

  //------------------------//
  // Creation of Histograms //
  //------------------------//
      
	for(i = 0; i<angles; i++)
	{
		for(j =0;j<energies;j++)
		{
			  sprintf(cdir,"Fdcs/CS/%1d/%1d",i,j);

			  sprintf(chis,"Fdcs%1d%1d",i,j); sprintf(chead,"FDCS streu %1d en2 %1d",i,j);
	   	     	  fFdcs[i][j] = fFunction->MakeH1F (chis,chead,36,0,360, cdir);

			  sprintf(chis,"Perp%1d%1d",i,j); sprintf(chead,"Perpendicular streu %1d en2 %1d",i,j);
	   	     	  fPerp[i][j] = fFunction->MakeH1F (chis,chead,36,0,360, cdir);

			  sprintf(chis,"3dplot%1d%1d",i,j); sprintf(chead,"3d - Polarplot streu %1d en2 %1d",i,j);
	   	     	  f3dplot[i][j] = fFunction->MakeH2F (chis,chead,19,0,190,37,0,370, cdir);

			  sprintf(chis,"Fdcs_ion%1d%1d",i,j); sprintf(chead,"FDCS_ion streu %1d en2 %1d",i,j);
	   	     	  fFdcs_ion[i][j] = fFunction->MakeH1F (chis,chead,36,0,360, cdir);

			  sprintf(chis,"Perp_ion%1d%1d",i,j); sprintf(chead,"Perpendicular_ion streu %1d en2 %1d",i,j);
	   	     	  fPerp_ion[i][j] = fFunction->MakeH1F (chis,chead,36,0,360, cdir);

			  sprintf(chis,"3dplot_ion%1d%1d",i,j); sprintf(chead,"3d - Polarplot_ion streu %1d en2 %1d",i,j);
	   	     	  f3dplot_ion[i][j] = fFunction->MakeH2F (chis,chead,19,0,190,37,0,370, cdir);
				  
			  sprintf(chis,"Pz_px%1d%1d",i,j); sprintf(chead,"3d - long.vs trans. mom. en2 (%1d %1d)",i,j);
				  fPz_px[i][j] = fFunction->MakeH2F (chis,chead,400,-1.99,2.00,400,-1.99,2.00, cdir);
				  
			  sprintf(chis,"Qmag%1d%1d",i,j); sprintf(chead,"q - Magnitude streu %1d en2 %1d",i,j);
	   	     	  fQmag[i][j] = fFunction->MakeH1F (chis,chead,100,0,2, cdir);

			  sprintf(chis,"Qtheta%1d%1d",i,j); sprintf(chead,"q - Angle streu %1d en2 %1d",i,j);
	   	     	  fQtheta[i][j] = fFunction->MakeH1F (chis,chead,90,0,90, cdir);

			  sprintf(chis,"Pxy_recoil%1d%1d",i,j); sprintf(chead,"Transverse recoil momenta streu %1d en2 %1d",i,j);
	   	     	  fPxy_recoil[i][j] = fFunction->MakeH2F (chis,chead,125,-2.49,2.50,125,-2.49,2.50, cdir);
		}
	}
	
    sprintf (cdir, "Fdcs/Pzr_cut");
	fPrz = fFunction->MakeH2F ("Prz", "Electron Momenta - flipped",150,0.01,1.50,300,-1.49,1.50, "Fdcs/Pzr_cut");
	for (i=0;i<5;i++)
	{
	   sprintf (chis, "Pzr_cut%1d", i); sprintf(chead, "Horizontal cut %1d from Pzr_overlayed", i);
	   fPzr_cut[i] = fFunction->MakeH1F (chis, chead, 300, -1.5, 1.5, cdir);
	}
      
	fKarte   = fFunction->MakeH2F ("Karte", "Karte",125,0.01,2.5,120,0.1,24, "Fdcs");
	fPxy_estreu = fFunction->MakeH2F ("Pxy_estreu", "Transverse electron momenta",300,-2.99,3.00,300,-2.99,3.00, "Fdcs");
	fPhi_k   = fFunction->MakeH1F ("Phi_k", "Azimuthal-angle momentum-transfer",360,1,360, "Fdcs");
	fPzr_estreu = fFunction->MakeH2F ("Pzr_estreu", "Electron Momenta - scattering-plane",400,-1.99,2.00,400,-1.99,2.00, "Fdcs");
	fPzr_overl = fFunction->MakeH2F ("Pzr_overl", "Electron Momenta - overlayed",300,-1.49,1.50,150,0.01,1.50, "Fdcs");
	fPzr_en = fFunction->MakeH2F ("Pzr_en", "Electron Momenta - Energyshells",300,-1.49,1.50,150,0.01,1.50, "Fdcs");
	fDx_dt = fFunction->MakeH2F ("Dx_dt", "Check Dead-Time",300,0,300,500,-499,500, "Fdcs");
	fKk = fFunction->MakeH1F ("Kk","|q|",100,0,2, "Fdcs");
	fScat = fFunction->MakeH1F ("Scat", "Scattering angle", 90, 0, 90, "Fdcs");
	fEn_e[0] = fFunction->MakeH1F ("En_e1", "Energy first electron", 100, 0, 100, "Fdcs");
	fEn_e[1] = fFunction->MakeH1F ("En_e2", "Energy second electron", 100, 0, 100, "Fdcs");
	
	


  // ---------------------- //
  // Creation of conditions //
  // ---------------------- //
  
        // Condition array for second electron energy
        Double_t en2values[7]={0., 1.5, 2.5, 3.5, 5., 7., 9.5}; // array of boundary values for condition array. Note that the array has to have one element more than there are conditions in the array
        fconar_en_e2 = fFunction->MakeIncWinCondArray("c_en_e2", energies, en2values, "Fdcs", "En_e2");

        // Condition array for momentum transfer
        Double_t kkvalues[6]={.2, .55, .85, 1.15, 1.5, 1.75}; 
        fconar_kk = fFunction->MakeIncWinCondArray("c_kk", 5, kkvalues, "Fdcs", "Kk");

        // Condition array for scattering agle
        Double_t scatvalues[4]={5., 7., 10., 14.}; 
        fconar_th_e1 = fFunction->MakeIncWinCondArray("c_th_e1", angles, scatvalues, "Fdcs", "Scat");
        
        // Condition array for transversal electron momentum
        Double_t lowvalues[5]={.25, .45, .65, .85, 1.05};
        Double_t highvalues[5]={.3, .5, .7, .9, 1.1};
        fconar_pr_e2 = fFunction->MakeWinCondArray("c_pr_e2", 5, lowvalues, highvalues, "Fdcs", "Prz");
        
        // Poly condition array for overlaying of measurements
		Double_t xvalues[5]={-2,-2,4,4,-2};
		Double_t yvalues[5]={0,3,3,0,0};
        TCutG* cut = new TCutG ("initialcut", 5, xvalues, yvalues);
		fconar_polycut = fFunction->MakePolyCondArray("c_polycut", 4, cut, "Fdcs", "Pzr_overl");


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
	
	
	// Ion variables
		Float_t flag_pr, Px_r, Py_r, Pz_r, Pr_r;
	
	// Momentum-transfer and FDCS-related stuff
		Float_t kx, ky, kz, kr, kk, kk_ion, phi_scat, phi_k, theta_k, theta_polar, phi_polar;
		Float_t nf=1, ac;
	
	
	
		for(i=0; i<2; i++)
		{
			flag_pe[i]=fInput->fiFlage[i];  
			Px_e[i]=fInput->fiPxe[i];  
			Py_e[i]=fInput->fiPye[i];
			Pz_e[i]=fInput->fiPze[i];
			Pr_e[i]=sqrt(pow(Px_e[i],2)+pow(Py_e[i],2));
				
			en_e[i]=(pow(Pr_e[i],2)+pow(Pz_e[i],2))*13.61; //fInput->fiEne[i];;
		}
		flag_pr=fInput->fiFlagr;  
		Px_r=fInput->fiPxr;  
		Py_r=fInput->fiPyr;  
		Pz_r=fInput->fiPzr;
		Pr_r=sqrt(pow(Px_r,2)+pow(Py_r,2));
		
		
	// momentum transfer
		kx = -Px_e[0];
		ky = -Py_e[0];
		kr=sqrt(pow(kx,2)+pow(ky,2));
		kz=sqrt((en_e[0]+en_e[1]+15.94)/13.61)-Pz_e[0];

		kk=sqrt(pow(kr,2)+pow(kz,2));
		kk_ion=sqrt(pow(Px_e[1]+Px_r,2)+pow(Pz_e[1]+Pz_r,2));
		theta_k=atan(kr/kz)*180/3.14;
		
// 		if(!flag_pe[1]) en_e[1]=(pow(2.7,2)-(pow(Pr_e[0],2)+pow(Pz_e[0],2)+pow(Pz_r,2)+pow(Pr_r,2)+0.27*sqrt(15.94)))*13.61;
		
		// nf=fParafdcs->scale;             ///////////Normalize factor
		// if(nf<0)nf=1.00;
		
	// in-plane acceptance in degree
		ac=(fParafdcs->accept)*3.1415/180;

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                calculate FDCS                           //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

  if(flag_pe[0] && flag_pe[1] && flag_pr)   // only take tripple-coincidences
  {

	// calculate scattering-angle of the projectile
		phi_scat = fFunction->AzimuthalAngle(Pz_e[0], Pr_e[0],0,0)*180/3.14;		
	// determine Angle of the scattering-plane
		phi_k = fFunction->AzimuthalAngle(kx,ky,0,0)*180/3.14;


	// Rotate all momentum-vectors in the scattering-plane-system
		fFunction->RotateXY(0,0,-phi_k,Px_e[0],Py_e[0]);		
		fFunction->RotateXY(0,0,-phi_k,Px_e[1],Py_e[1]);		
		
			
	// process only if at least one poly-condition is fulfilled and the dataset belongs to specific poly-cut
		if(( ((fParafdcs->polycon[0])>0 && ((fconar_polycut->At(0))->Test(Pz_e[1],Pr_e[1]))) || ((fParafdcs->polycon[0])<0 &&  	(!(fconar_polycut->At(0))->Test(Pz_e[1],Pr_e[1]))) || ((fParafdcs->polycon[0])==0) ) && 
		( ((fParafdcs->polycon[1])>0 && ((fconar_polycut->At(1))->Test(Pz_e[1],Pr_e[1]))) || ((fParafdcs->polycon[1])<0 && (!(fconar_polycut->At(1))->Test(Pz_e[1],Pr_e[1]))) || ((fParafdcs->polycon[1])==0) ) &&
		( ((fParafdcs->polycon[2])>0 && ((fconar_polycut->At(2))->Test(Pz_e[1],Pr_e[1]))) || ((fParafdcs->polycon[2])<0 && (!(fconar_polycut->At(2))->Test(Pz_e[1],Pr_e[1]))) || ((fParafdcs->polycon[2])==0) ) &&
		( ((fParafdcs->polycon[3])>0 && ((fconar_polycut->At(3))->Test(Pz_e[1],Pr_e[1]))) || ((fParafdcs->polycon[3])<0 && (!(fconar_polycut->At(3))->Test(Pz_e[1],Pr_e[1]))) || ((fParafdcs->polycon[3])==0) ) )
		{
			
			// Assign scale factors for different number of matching poly-conditions
			if ( ((fconar_polycut->At(0))->Test(Pz_e[1],Pr_e[1])) && (!(fconar_polycut->At(1))->Test(Pz_e[1],Pr_e[1])) && (!(fconar_polycut->At(2))->Test(Pz_e[1],Pr_e[1])) ){ 
				nf=fParafdcs->cut_scale[0];
			}else if( (!(fconar_polycut->At(0))->Test(Pz_e[1],Pr_e[1])) && ((fconar_polycut->At(1))->Test(Pz_e[1],Pr_e[1])) && (!(fconar_polycut->At(2))->Test(Pz_e[1],Pr_e[1])) ){
				nf=fParafdcs->cut_scale[1];
			}else if( (!(fconar_polycut->At(0))->Test(Pz_e[1],Pr_e[1])) && (!(fconar_polycut->At(1))->Test(Pz_e[1],Pr_e[1])) && ((fconar_polycut->At(2))->Test(Pz_e[1],Pr_e[1])) ){
				nf=fParafdcs->cut_scale[2];
			}else if( ((fconar_polycut->At(0))->Test(Pz_e[1],Pr_e[1])) && ((fconar_polycut->At(1))->Test(Pz_e[1],Pr_e[1])) && (!(fconar_polycut->At(2))->Test(Pz_e[1],Pr_e[1])) ){
				nf=fParafdcs->cut_scale[3];
			}else if( ((fconar_polycut->At(0))->Test(Pz_e[1],Pr_e[1])) && (!(fconar_polycut->At(1))->Test(Pz_e[1],Pr_e[1])) && ((fconar_polycut->At(2))->Test(Pz_e[1],Pr_e[1])) ){
				nf=fParafdcs->cut_scale[4];
			}else if( (!(fconar_polycut->At(0))->Test(Pz_e[1],Pr_e[1])) && ((fconar_polycut->At(1))->Test(Pz_e[1],Pr_e[1])) && ((fconar_polycut->At(2))->Test(Pz_e[1],Pr_e[1])) ){
				nf=fParafdcs->cut_scale[5];
			}else if( ((fconar_polycut->At(0))->Test(Pz_e[1],Pr_e[1])) && ((fconar_polycut->At(1))->Test(Pz_e[1],Pr_e[1])) && ((fconar_polycut->At(2))->Test(Pz_e[1],Pr_e[1])) ){
				nf=fParafdcs->cut_scale[6];
			}
		      
		// Fill some histograms
			fKarte->Fill(kk,en_e[1],nf);
			fPhi_k->Fill(fabs(phi_k),nf);
			fKk->Fill(kk,nf);
			fScat->Fill(phi_scat,nf);
			fEn_e[0]->Fill(en_e[0],nf);
			fEn_e[1]->Fill(en_e[1],nf);
			fPzr_overl->Fill(Pz_e[1],Pr_e[1],nf);
			// flipped histogram for momentum cuts
			fPrz->Fill(Pr_e[1],Pz_e[1],nf);
			
		// Cuts through Pzr plot
			for (i=0;i<5;i++)
			     if ((fconar_pr_e2->At(i))->Test(Pr_e[1])) fPzr_cut[i]->Fill(Pz_e[1],nf);

		// get events only in scattering-plane
			t_help=sqrt(pow(Px_e[1],2)+pow(Pz_e[1],2));
			if (t_help == 0) t_help = 0.001;
			if((fabs(Py_e[1] / t_help) < ac)) fPzr_estreu->Fill(Pz_e[1],Px_e[1],nf);
		
			
			
			for(k=0;k<angles;k++)   //go through for all scattering angles
			{
			    for(l=0;(l<energies);l++)  //go through for all energies
			    {
			      if((fconar_th_e1->At(k))->Test(phi_scat) && (fconar_en_e2->At(l))->Test(en_e[1]))
			      {
					fPxy_recoil[k][l]->Fill(Px_r,Py_r);
					fQmag[k][l]->Fill(kk);
					fQtheta[k][l]->Fill(theta_k);
					// coplanar +/- 10 degrees	
					t_help=sqrt(pow(Px_e[1],2)+pow(Pz_e[1],2));
				    if (t_help == 0) t_help = 0.001;
				    if(fabs(Py_e[1] / t_help) < ac)
				    {
						fPz_px[k][l]->Fill(Pz_e[1],Px_e[1],nf);
						// different representation...   	theta_e[1] = atan(Px_e[1]/Pz_e[1])*180/3.14+180;
						theta_e[1] = fFunction->AzimuthalAngle(Pz_e[1],Px_e[1],0,0)*180/3.14;
						fFdcs[k][l]->Fill(theta_e[1],nf);		
				    }			
				    // FDCS in perp plane
				    fFunction->RotateXY(0,0,-90,Px_e[1],Py_e[1]);		
				    // coplanar +/- 10 degrees	
				    t_help=sqrt(pow(Px_e[1],2)+pow(Pz_e[1],2));
				    if (t_help == 0) t_help = 0.001;
				    if(fabs(Py_e[1] / t_help) < ac)
				    {
						theta_e[1] = fFunction->AzimuthalAngle(Pz_e[1],Px_e[1],0,0)*180/3.14;
						fPerp[k][l]->Fill(theta_e[1],nf);		
				    }			

		
				    
				// FDCS in 3-d polar-plot - Schulzsche Methode
				    for(i=0;i<180;i=i+10)
				    {
						t_help=sqrt(pow(Px_e[1],2)+pow(Pz_e[1],2));
						if (t_help == 0) t_help = 0.001;
						if(fabs(Py_e[1] / t_help) < ac)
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
				}
			}
		}// polycuts
  }else{
			
	//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
	//                cross sections from recoil momentum		        //
	//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
  
  
			Px_e[1]=(-Px_e[0]-Px_r);
			Py_e[1]=(-Py_e[0]-Py_r);
			Pz_e[1]=(2.7-Pz_e[0]-Pz_r);
			
			Pr_e[1]=sqrt(pow(Px_e[1],2)+pow(Py_e[1],2));
			en_e[1]=(pow(Pr_e[1],2)+pow(Pz_e[1],2))*13.61;
  
			// calculate scattering-angle of the projectile
			phi_scat = fFunction->AzimuthalAngle(Pz_e[0], Pr_e[0],0,0)*180/3.14;		
			// determine Angle of the scattering-plane
			phi_k = fFunction->AzimuthalAngle(kx,ky,0,0)*180/3.14;
						
			// Rotate all momentum-vectors in the scattering-plane-system
			fFunction->RotateXY(0,0,-phi_k,Px_e[0],Py_e[0]);		
			fFunction->RotateXY(0,0,-phi_k,Px_e[1],Py_e[1]);
	
  
			for(k=0;k<angles;k++)   //go through for all scattering angles
			{
				for(l=0;(l<energies);l++)  //go through for all energies
				{
					if((fconar_th_e1->At(k))->Test(phi_scat) && (fconar_en_e2->At(l))->Test(en_e[1]))
					{
							
						// coplanar +/- 10 degrees	
						t_help=sqrt(pow(Px_e[1],2)+pow(Pz_e[1],2));
						if (t_help == 0) t_help = 0.001;
						if(fabs(Py_e[1] / t_help) < ac)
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
						if(fabs(Py_e[1] / t_help) < ac)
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
							if(fabs(Py_e[1] / t_help) < ac)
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
			    }
			}
	}// if (!flag_e[1])
  poutevt->SetValid(kTRUE);       // events are not stored until kTRUE is set
  } //  if (poutevt->IsValid())
} // BuildCalEvent

//----------------------------END OF GO4 SOURCE FILE ---------------------


//----------------------------END OF GO4 SOURCE FILE ---------------------

