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
  Text_t ccon[16];

  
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


  // we must check, if the histograms have been restored from auto-save file 
  if(GetHistogram("Karte")==0)
    {
//      fFdcs    = new TH1I ("Fdcs", "FDCS",73,0,360);
//      fPerp    = new TH1I ("Perp", "Perpendicular plane",73,0,360);
      fKarte   = new TH2I ("Karte", "Karte",125,0.01,2.5,120,0.1,24);
      fPxy_estreu = new TH2I ("Pxy_estreu", "Transverse electron momenta",300,-2.99,3.00,300,-2.99,3.00);
      fPhi_k   = new TH1I ("Phi_k", "Azimuthal-angle momentum-transfer",360,1,360);
      fPzr_estreu = new TH2I ("Pzr_estreu", "Electron Momenta - scattering-plane",400,-1.99,2.00,400,-1.99,2.00);
      fPzr_overl = new TH2I ("Pzr_overl", "Electron Momenta - overlayed",300,-1.49,1.50,150,0.01,1.50);
      fPzr_en = new TH2I ("Pzr_en", "Electron Momenta - Energyshells",300,-1.49,1.50,150,0.01,1.50);
      fDx_dt = new TH2I ("Dx_dt", "Check Dead-Time",300,0,300,500,-499,500);
      fKk = new TH1I ("Kk","|q|",100,0,2);
//      AddHistogram(fFdcs);
//      AddHistogram(fPerp);
	for(i = 0; i<5; i++)
	{
		for(j =0;j<5;j++)
			{
			  sprintf(cdir,"CS/%1d/%1d",i,j);

			  sprintf(chis,"Fdcs%1d%1d",i,j);
			  sprintf(chead,"FDCS streu %1d en2 %1d",i,j);
	   	     	  fFdcs[i][j] = new TH1I (chis,chead,36,0,360);
			  AddHistogram(fFdcs[i][j],cdir);

			  sprintf(chis,"Perp%1d%1d",i,j);
			  sprintf(chead,"Perpendicular streu %1d en2 %1d",i,j);
	   	     	  fPerp[i][j] = new TH1I (chis,chead,36,0,360);
			  AddHistogram(fPerp[i][j],cdir);

			  sprintf(chis,"3dplot%1d%1d",i,j);
			  sprintf(chead,"3d - Polarplot streu %1d en2 %1d",i,j);
	   	     	  f3dplot[i][j] = new TH2I (chis,chead,19,0,190,37,0,370);
			  AddHistogram(f3dplot[i][j],cdir);

			  sprintf(chis,"Fdcs_ion%1d%1d",i,j);
			  sprintf(chead,"FDCS_ion streu %1d en2 %1d",i,j);
	   	     	  fFdcs_ion[i][j] = new TH1I (chis,chead,36,0,360);
			  AddHistogram(fFdcs_ion[i][j],cdir);

			  sprintf(chis,"Perp_ion%1d%1d",i,j);
			  sprintf(chead,"Perpendicular_ion streu %1d en2 %1d",i,j);
	   	     	  fPerp_ion[i][j] = new TH1I (chis,chead,36,0,360);
			  AddHistogram(fPerp_ion[i][j],cdir);

			  sprintf(chis,"3dplot_ion%1d%1d",i,j);
			  sprintf(chead,"3d - Polarplot_ion streu %1d en2 %1d",i,j);
	   	     	  f3dplot_ion[i][j] = new TH2I (chis,chead,19,0,190,37,0,370);
			  AddHistogram(f3dplot_ion[i][j],cdir);

			  sprintf(chis,"Qmag%1d%1d",i,j);
			  sprintf(chead,"q - Magnitude streu %1d en2 %1d",i,j);
	   	     	  fQmag[i][j] = new TH1I (chis,chead,100,0,2);
			  AddHistogram(fQmag[i][j],cdir);

			  sprintf(chis,"Qtheta%1d%1d",i,j);
			  sprintf(chead,"q - Angle streu %1d en2 %1d",i,j);
	   	     	  fQtheta[i][j] = new TH1I (chis,chead,90,0,90);
			  AddHistogram(fQtheta[i][j],cdir);

			  sprintf(chis,"Pxy_recoil%1d%1d",i,j);
			  sprintf(chead,"Transverse recoil momenta streu %1d en2 %1d",i,j);
	   	     	  fPxy_recoil[i][j] = new TH2I (chis,chead,125,-2.49,2.50,125,-2.49,2.50);
			  AddHistogram(fPxy_recoil[i][j],cdir);
			}
		sprintf(chis,"Fdcs_vs_q%1d",i);
		sprintf(chead,"Fdcs vs q %1d",i);
		fFdcs_vs_q[i] = new TH2I (chis,chead,36,0,360,31,1,30);
		AddHistogram(fFdcs_vs_q[i],"CS");

		sprintf(chis,"Perp_vs_q%1d",i);
		sprintf(chead,"Perp vs q %1d",i);
		fPerp_vs_q[i] = new TH2I (chis,chead,36,0,360,31,1,30);
		AddHistogram(fPerp_vs_q[i],"CS");
	}     
      AddHistogram(fKarte);
      AddHistogram(fPxy_estreu);
      AddHistogram(fPhi_k);
      AddHistogram(fPzr_estreu);
      AddHistogram(fPzr_overl);
      AddHistogram(fPzr_en);
      AddHistogram(fDx_dt);
      AddHistogram(fKk);
    }
  else
    {

//      fFdcs    =(TH1I*)GetHistogram("Fdcs");
//      fPerp    =(TH1I*)GetHistogram("Perp");
      fKarte   =(TH2I*)GetHistogram("Karte");
      fPxy_estreu =(TH2I*)GetHistogram("Pxy_estreu");
      fPzr_estreu =(TH2I*)GetHistogram("Pzr_estreu");
      fPhi_k =(TH1I*)GetHistogram("Phi_k");
      fPzr_overl =(TH2I*)GetHistogram("Pzr_overl");
      fPzr_en =(TH2I*)GetHistogram("Pzr_en"); 
      fDx_dt =(TH2I*)GetHistogram("Dx_dt");
      fKk =(TH1I*)GetHistogram("Kk");
      
      for(i = 0; i<5; i++)
      {
	  for(j =0;j<5;j++)
	  {
	      sprintf(chis,"CS/%d/%d/Fdcs%1d%1d",i,j,i,j);
	      fFdcs[i][j] = (TH1I*)GetHistogram(chis);
	      sprintf(chis,"CS/%d/%d/Perp%1d%1d",i,j,i,j);
	      fPerp[i][j] = (TH1I*)GetHistogram(chis);
	      sprintf(chis,"CS/%d/%d/3dplot%1d%1d",i,j,i,j);
	      f3dplot[i][j] = (TH2I*)GetHistogram(chis);

	      sprintf(chis,"CS/%d/%d/Fdcs_ion%1d%1d",i,j,i,j);
	      fFdcs_ion[i][j] = (TH1I*)GetHistogram(chis);
	      sprintf(chis,"CS/%d/%d/Perp_ion%1d%1d",i,j,i,j);
	      fPerp_ion[i][j] = (TH1I*)GetHistogram(chis);
	      sprintf(chis,"CS/%d/%d/3dplot_ion%1d%1d",i,j,i,j);
	      f3dplot_ion[i][j] = (TH2I*)GetHistogram(chis);

	      sprintf(chis,"CS/%d/%d/Qmag%1d%1d",i,j,i,j);
	      fQmag[i][j] = (TH1I*)GetHistogram(chis);
	      sprintf(chis,"CS/%d/%d/Qtheta%1d%1d",i,j,i,j);
	      fQtheta[i][j] = (TH1I*)GetHistogram(chis);
	      sprintf(chis,"CS/%d/%d/Pxy_recoil%1d%1d",i,j,i,j);
	      fPxy_recoil[i][j] = (TH2I*)GetHistogram(chis);
	  }
	  sprintf(chis,"CS/Fdcs_vs_q%1d",i);
	  fFdcs_vs_q[i] = (TH2I*)GetHistogram(chis);
	  sprintf(chis,"CS/Perp_vs_q%1d",i);
	  fPerp_vs_q[i] = (TH2I*)GetHistogram(chis);
      }
  }

  // Creation of conditions (check if restored from auto save file):
  if(GetAnalysisCondition("c_kk")==0)
    {


	        fconar_kk = new TGo4CondArray("c_kk",5,kWINDOW);
		fconar_kk->SetValues(0,2);
		(fconar_kk->At(0))->SetValues(0.2,0.6);
		(fconar_kk->At(1))->SetValues(0.55,0.85);
		(fconar_kk->At(2))->SetValues(0.85,1.15);
		(fconar_kk->At(3))->SetValues(1.15,1.45);
		(fconar_kk->At(4))->SetValues(1.50,1.75);
		AddAnalysisCondition(fconar_kk);

	        fconar_en_e2 = new TGo4CondArray("c_en_e2",5,kWINDOW);
		fconar_en_e2->SetValues(0,35);
		(fconar_en_e2->At(0))->SetValues(0,5);
		(fconar_en_e2->At(1))->SetValues(2.5,7.5);
		(fconar_en_e2->At(2))->SetValues(7.5,12.5);
		(fconar_en_e2->At(3))->SetValues(12.5,17.5);
		(fconar_en_e2->At(4))->SetValues(17.5,22.5);
		AddAnalysisCondition(fconar_en_e2);

		fconar_th_e1 = new TGo4CondArray("c_th_e1",5,kWINDOW);
		fconar_th_e1->SetValues(2,30);
		(fconar_th_e1->At(0))->SetValues(4,6);
		(fconar_th_e1->At(1))->SetValues(9,11);
		(fconar_th_e1->At(2))->SetValues(13.5,16.5);
		(fconar_th_e1->At(3))->SetValues(18,22);
		(fconar_th_e1->At(4))->SetValues(23,27);
		AddAnalysisCondition(fconar_th_e1);

		//Set Polygon to initial values
		Double_t xvalues[5]={-2,-2,4,4,-2};
		Double_t yvalues[5]={0,3,3,0,0};

		TCutG* mycut= new TCutG("initialcut",5,xvalues,yvalues);

		fcon_polycut1= new TGo4PolyCond("c_polycut1");
		fcon_polycut1->SetValues(mycut); // copies mycat into fcon_polyar
		fcon_polycut1->Enable();        
 
		fcon_polycut2= new TGo4PolyCond("c_polycut2");
		fcon_polycut2->SetValues(mycut); // copies mycat into fcon_polyar
		fcon_polycut2->Enable();        


		AddAnalysisCondition(fcon_polycut1);
		AddAnalysisCondition(fcon_polycut2);



    		delete mycut; // mycat has been copied into the conditions



      cout << "**** Te2eProc: Created conditions" << endl;
    }
  else // got them from autosave file, restore pointers
    {
         	fconar_kk = (TGo4CondArray*) GetAnalysisCondition("c_kk");
		fconar_kk->ResetCounts();

         	fconar_en_e2 = (TGo4CondArray*) GetAnalysisCondition("c_en_e2");
		fconar_en_e2->ResetCounts();

		fconar_th_e1 = (TGo4CondArray*) GetAnalysisCondition("c_th_e1");
		fconar_th_e1->ResetCounts();

		fcon_polycut1=  (TGo4PolyCond*) GetAnalysisCondition("c_polycut1");
		fcon_polycut1->ResetCounts();

		fcon_polycut2=  (TGo4PolyCond*) GetAnalysisCondition("c_polycut2");
		fcon_polycut2->ResetCounts();


      cout << "**** Te2eProc: Restored conditions from autosave" << endl;
    }

  // connect histograms to conditions. will be drawn when condition is edited.

	fcon_polycut1->SetHistogram("Pzr_e1");
	fcon_polycut2->SetHistogram("Pzr_e2");

	fconar_kk->Enable();
	fconar_en_e2->Enable();
	fconar_th_e1->Enable();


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
     Float_t p_temp1,p_temp2;
// Electron variables
  Float_t flag_pe[3], Pz_e[3], Pr_e[3], Px_e[3], Py_e[3], phi_e[3], en_e[3], theta_e[3];
  Float_t X_e[3], Y_e[3], T_e[3];


// Ion variables
  Float_t flag_pr, Px_r, Py_r, Pz_r, phi_r;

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
 		if((fcon_polycut1->Test(Pz_e[1],Pr_e[1]))
		   && (fcon_polycut2->Test(Pz_e[1],Pr_e[1])))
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

