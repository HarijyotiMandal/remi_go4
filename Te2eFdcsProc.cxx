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

#include "ConfigFile.h"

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
#include "Te2eFdcsParameter.h"
#include "Te2eParameter.h"
#include "Te2ePxyz.h"
#include "Te2eFdcsOrient.h"

#include "math.h"
#include "UserFunction.h"
//***********************************************************
/**
 * \brief Principal constructor, is used in Te2eFdcsFact
 */
Te2eFdcsProc::Te2eFdcsProc(const char* name)
  :TGo4EventProcessor(name)
{
	Long_t i,j;
	TString hname, htitle, folder, basefolder = "Fdcs";
	
	//---------------------------------------//
	// Initialise constants from Config file //
	//---------------------------------------//
	
	ConfigFile *FdcsConfig = new ConfigFile ("Fdcs.conf");
	mNumScat = FdcsConfig->read ("fdcs_num_scattering_angles", 3);
	mNumEnE2 = FdcsConfig->read ("fdcs_num_energies_e2", 9);
	mNumElec = FdcsConfig->read ("num_electrons", 2);
	mNumPzrCuts = FdcsConfig->read ("fdcs_num_pzr_cuts", 5);
	bool useOriented = FdcsConfig->read ("use_orient", false);
	
	Double_t hist_fdcs_min = FdcsConfig->read ("fdcs_hist_fdcs_min", 0.);	// minimum angle in a FDCS histogram
	Double_t hist_fdcs_max = FdcsConfig->read ("fdcs_hist_fdcs_max", 360.); // maximum angle in a FDCS histogram
	Int_t hist_fdcs_bins = FdcsConfig->read ("fdcs_hist_fdcs_bins", 36); // number of bins in a FDCS histogram

	Double_t hist_fdcs3d_phimin = FdcsConfig->read ("fdcs_hist_fdcs3d_phimin", 0.);	// minimum phi angle in a FDCS 3d histogram
	Double_t hist_fdcs3d_phimax = FdcsConfig->read ("fdcs_hist_fdcs3d_phimax", 180.); // maximum phi angle in a FDCS 3d histogram
	Int_t hist_fdcs3d_phibins = FdcsConfig->read ("fdcs_hist_fdcs3d_phibins", 18); // number of phi bins in a FDCS 3d histogram
	Double_t hist_fdcs3d_thetamin = FdcsConfig->read ("fdcs_hist_fdcs3d_thetamin", 0.);	// minimum theta angle in a FDCS 3d histogram
	Double_t hist_fdcs3d_thetamax = FdcsConfig->read ("fdcs_hist_fdcs3d_thetamax", 360.); // maximum theta angle in a FDCS 3d histogram
	Int_t hist_fdcs3d_thetabins = FdcsConfig->read ("fdcs_hist_fdcs3d_thetabins", 36); // number of theta bins in a FDCS 3d histogram
	
	Double_t hist_kk_min = FdcsConfig->read ("fdcs_hist_kk_min", 0.); // minimum momentum transfer to plot
	Double_t hist_kk_max = FdcsConfig->read ("fdcs_hist_kk_max", 2.); // maximum momentum transfer to plot
	Int_t hist_kk_bins = FdcsConfig->read ("fdcs_hist_kk_bins", 100); // No. bins for momentum transfer plots

	Double_t hist_ktheta_min = FdcsConfig->read ("fdcs_hist_ktheta_min", 0.); // minimum momentum transfer angle to plot
	Double_t hist_ktheta_max = FdcsConfig->read ("fdcs_hist_ktheta_max", 2.); // maximum momentum transfer angle to plot
	Int_t hist_ktheta_bins = FdcsConfig->read ("fdcs_hist_ktheta_bins", 100); // No. bins for momentum transfer angle plots

	Double_t hist_scat_min = FdcsConfig->read ("fdcs_hist_scat_min", 0.); // minimum scattering angle to plot
	Double_t hist_scat_max = FdcsConfig->read ("fdcs_hist_scat_max", 45.); // maximum scattering angle to plot
	Int_t hist_scat_bins = FdcsConfig->read ("fdcs_hist_scat_bins", 90); // number of bins in scattering angle histograms

	Double_t hist_en1_min = FdcsConfig->read ("fdcs_hist_en1_min", 0.); // minimum first electron energy to plot
	Double_t hist_en1_max = FdcsConfig->read ("fdcs_hist_en1_max", 200.); // maximum first electron energy to plot
	Int_t hist_en1_bins = FdcsConfig->read("fdcs_hist_en1_bins", 50); // number of bins in first electron energy histograms

	Double_t hist_en2_min = FdcsConfig->read ("fdcs_hist_en2_min", 0.); // minimum second electron energy to plot
	Double_t hist_en2_max = FdcsConfig->read ("fdcs_hist_en2_max", 30.); // maximum second electron energy to plot
	Int_t hist_en2_bins = FdcsConfig->read ("fdcs_hist_en2_bins", 60); // number of bins in second electron energy histograms
	
	Double_t hist_pzr_zmin = FdcsConfig->read ("fdcs_hist_pzr_zmin", -1.5); 
	Double_t hist_pzr_zmax = FdcsConfig->read ("fdcs_hist_pzr_zmax", 1.5); 
	Int_t hist_pzr_zbins = FdcsConfig->read ("fdcs_hist_pzr_zbins", 300); 
	Double_t hist_pzr_rmin = FdcsConfig->read ("fdcs_hist_pzr_rmin", 0); 
	Double_t hist_pzr_rmax = FdcsConfig->read ("fdcs_hist_pzr_rmax", 1.5); 
	Int_t hist_pzr_rbins = FdcsConfig->read ("fdcs_hist_pzr_rbins", 150); 
	
	Double_t hist_recoil_min = FdcsConfig->read ("fdcs_hist_recoil_min", -3);
	Double_t hist_recoil_max = FdcsConfig->read ("fdcs_hist_recoil_max", 3);
	Int_t hist_recoil_bins = FdcsConfig->read ("fdcs_hist_recoil_bins", 100);

	cout << "**** Te2eFdcsProc: Create" << endl;
	
	// Creation of pointer to UserFunctions
	fFunction = new UserFunction();
	
	////// Creation of parameters (check if restored from auto save file):
	
	fParafdcs = MakeParameter<Te2eFdcsParameter> ("Par fdcs", "Fdcs");
	
	//------------------------//
	// Creation of Histograms //
	//------------------------//
	

	fFdcs = vector< vector<TH1F*> > (mNumScat);
	fPerp = vector< vector<TH1F*> > (mNumScat);
	f3dplot = vector< vector<TH2F*> > (mNumScat);
	fQmag = vector< vector<TH1F*> > (mNumScat);
	fQtheta = vector< vector<TH1F*> > (mNumScat);
	fPxy_recoil = vector< vector<TH2F*> > (mNumScat);
	for(i = 0; i<mNumScat; i++)
	{
		fFdcs[i] = vector<TH1F*> (mNumEnE2);
		fPerp[i] = vector<TH1F*> (mNumEnE2);
		f3dplot[i] = vector<TH2F*> (mNumEnE2);
		fQmag[i] = vector<TH1F*> (mNumEnE2);
		fQtheta[i] = vector<TH1F*> (mNumEnE2);
		fPxy_recoil[i] = vector<TH2F*> (mNumEnE2);
		for(j =0;j<mNumEnE2;j++)
		{
			folder = basefolder + "/CS/" + i + "/" + j;

			hname = "Copl_"; hname += i; hname += j;
			htitle = "Coplanar FDCS, Scat "; htitle = htitle + i + ", En2 " + j;
			fFdcs[i][j] = MakeH1<TH1F> (hname, htitle, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder);
	
			hname = "Perp_"; hname += i; hname += j;
			htitle = "Perpendicular FDCS, Scat "; htitle = htitle + i + ", En2 " + j;
			fPerp[i][j] = MakeH1<TH1F> (hname, htitle, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder);
	
			hname = "3dplot_"; hname += i; hname += j;
			htitle = "FDCS 3D, Scat "; htitle = htitle + i + ", En2 " + j;
			f3dplot[i][j] = MakeH2<TH2F> (hname, htitle, hist_fdcs3d_phibins, hist_fdcs3d_phimin, hist_fdcs3d_phimax, hist_fdcs3d_thetabins, hist_fdcs3d_thetamin, hist_fdcs3d_thetamax, folder, "Theta", "Phi");
	
			hname = "Qmag_"; hname += i; hname += j;
			htitle = "Magnitude mom. transfer, Scat "; htitle = htitle + i + ", En2 " + j;
			fQmag[i][j] = MakeH1<TH1F> (hname, htitle, hist_kk_bins, hist_kk_min, hist_kk_max, folder);
	
			hname = "Qtheta_"; hname += i; hname += j;
			htitle = "Polar angle mom. transfer, Scat "; htitle = htitle + i + ", En2 " + j;
			fQtheta[i][j] = MakeH1<TH1F> (hname, htitle, hist_ktheta_bins, hist_ktheta_min, hist_ktheta_max, folder);
	
			hname = "Pxy_rec_"; hname += i; hname += j;
			htitle = "Transverse recoil momentum, Scat "; htitle = htitle + i + ", En2 " + j;
			fPxy_recoil[i][j] = MakeH2<TH2F> (hname, htitle, hist_recoil_bins, hist_recoil_min, hist_recoil_max, hist_recoil_bins, hist_recoil_min, hist_recoil_max, folder);
		}
	}
		
	folder = basefolder + "/other/Pzr_cut";
	fPzr_cut = vector<TH1F*> (mNumPzrCuts);
	for (i=0; i<mNumPzrCuts; i++)
	{
		hname = "Pzr_cut"; hname+= i;
		htitle = "Horizontal cut "; htitle = htitle + i + " from Pzr_overlayed";
		fPzr_cut[i] = MakeH1<TH1F> (hname, htitle, hist_pzr_zbins, hist_pzr_zmin, hist_pzr_zmax, folder);
	}
		
	// other histograms
	folder = basefolder + "/other";
	fKarte   = MakeH2<TH2F> ("Karte", "Energy e2 vs. momentum transfer", hist_kk_bins, hist_kk_min, hist_kk_max, hist_en2_bins, hist_en2_min, hist_en2_max, folder, "|q|", "En e2");
	fPxy_estreu = MakeH2<TH2F> ("Pxy_estreu", "Transverse electron momenta", hist_pzr_zbins, hist_pzr_zmin, hist_pzr_zmax, hist_pzr_zbins, hist_pzr_zmin, hist_pzr_zmax, folder, "Px e2", "Py e2");
	fPhi_k   = MakeH1<TH1F> ("Phi_k", "Azimuthal-angle momentum-transfer",360,0,360, folder);
	fPzr_estreu = MakeH2<TH2F> ("Pzr_estreu", "Electron Momenta - scattering-plane", hist_pzr_zbins, hist_pzr_zmin, hist_pzr_zmax, hist_pzr_zbins, hist_pzr_zmin, hist_pzr_zmax , folder, "Pz e2", "Px e2");
	fPzr_overl = MakeH2<TH2F> ("Pzr_overl", "Electron Momenta - overlayed", hist_pzr_zbins, hist_pzr_zmin, hist_pzr_zmax, hist_pzr_rbins, hist_pzr_rmin, hist_pzr_rmax, folder, "Pz e2", "Pr e2");
	fKk = MakeH1<TH1F> ("Kk", "|q|", hist_kk_bins, hist_kk_min, hist_kk_max, folder);
	fScat = MakeSinusodialH1<TH1F> ("Scat", "Scattering angle", hist_scat_bins, hist_scat_min, hist_scat_max, folder);
	fEn_e = vector<TH1F*> (mNumElec);
	fEn_e[0] = MakeH1<TH1F> ("En_e1", "Energy first electron", hist_en1_bins, hist_en1_min, hist_en1_max, folder);
	fEn_e[1] = MakeH1<TH1F> ("En_e2", "Energy second electron", hist_en2_bins, hist_en2_min, hist_en2_max, folder);
	fScatE2 = MakeH2<TH2F> ("Scat_En_e2", "Energie e2 vs. scattering angle", hist_scat_bins, hist_scat_min, hist_scat_max, hist_en2_bins, hist_en2_min, hist_en2_max, folder, "Scattering angle", "Energie e2");
	
	cout << "**** Te2eFdcsProc: Created Histograms" << endl;
	
	// ---------------------- //
	// Creation of conditions //
	// ---------------------- //
	
	// Condition array for second electron energy
	Double_t en2values[mNumEnE2+1]; 
	for (i=0; i<=mNumEnE2; i++)
		en2values[i]=0;
	fconar_en_e2 = MakeIncWinCondArray("c_en_e2", mNumEnE2, en2values, "En_e2", "Fdcs");
	
	// Condition array for scattering agle
	Double_t scatvalues[mNumScat+1]; 
	for (i=0; i<=mNumScat; i++)
		scatvalues[i]=0;
	fconar_th_e1 = MakeIncWinCondArray("c_th_e1", mNumScat, scatvalues, "Scat", "Fdcs");
			
	// Condition array for transversal electron momentum
	Double_t prvalues[mNumPzrCuts+1];
	for (i=0; i<=mNumPzrCuts; i++)
		prvalues[i]=0;
	fconar_pr_e2 = MakeIncWinCondArray("c_pr_e2", mNumPzrCuts, prvalues, "", "Fdcs");
			
	// Poly condition array for overlaying of measurements
	Double_t xvalues[5]={-2,-2,4,4,-2};
	Double_t yvalues[5]={0,3,3,0,0};
	TCutG* cut = new TCutG ("initialcut", 5, xvalues, yvalues);
	fconar_polycut = MakePolyCondArray("c_polycut", 4, cut, "Pzr_overl", "Fdcs");
	
	// Create momentum objects
	Pr = new Te2ePxyz (kTRUE);
	Pe = vector<Te2ePxyz*> (mNumElec);
	for (i=0; i<mNumElec; i++)
		Pe[i] = new Te2ePxyz (kTRUE);
	Po = new Te2ePxyz (0, 0, fParafdcs->P_Proj, kTRUE);
	Pq = new Te2ePxyz (kTRUE);
	
	// Initialise Object for oriented molecules
	if (useOriented)
		fOriented = new Te2eFdcsOrient (FdcsConfig);

	
	cout << "**** Te2eFdcsProc: Created Conditions" << endl;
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
		Float_t flag_pr, Px_r, Py_r, Pz_r;
		
		// Momentum-transfer and FDCS-related stuff
		Float_t kx, ky, kz, kr, kk, kk_ion, phi_scat, phi_k, theta_k, theta_polar, phi_polar;
		Float_t nf;
		
		
		
		for(i=0; i<mNumElec; i++)
		{
			flag_pe[i]=fInput->fiFlage[i];  
			Px_e[i]=fInput->fiPxe[i];  
			Py_e[i]=fInput->fiPye[i];
			Pz_e[i]=fInput->fiPze[i];
			Pr_e[i]=sqrt(pow(Px_e[i],2)+pow(Py_e[i],2));
			en_e[i]=fInput->fiEne[i];
			Pe[i]->SetXYZ (fInput->fiPxe[i], fInput->fiPye[i], fInput->fiPze[i]);
			Pe[i]->SetEnabled (fInput->fiFlage);
		}
		flag_pr=fInput->fiFlagr;  
		Px_r=fInput->fiPxr;  
		Py_r=fInput->fiPyr;  
		Pz_r=fInput->fiPzr;  
		Pr->SetXYZ(fInput->fiPxr, fInput->fiPyr, fInput->fiPzr);
		Pr->SetEnabled(fInput->fiFlagr);
		
	
		nf=fParafdcs->scale;             ///////////Normalize factor
		if(nf<0)nf=1.00;
		
		//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
		//                calculate FDCS                           //
		//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
		
		if(Pe[0]->Enabled() && Pe[1]->Enabled() && Pr->Enabled())   // only take tripple-coincidences
		{	
			
			*Pq = *Po - *Pe[0]; // calculate momentum transfer: q = p_o - p_1
			
		/** \todo Use the new Te2ePxyz class for the momentum transfer calulcation, angle determination and rotation */
			kx = -Px_e[0];
			ky = -Py_e[0];
			kr=sqrt(pow(kx,2)+pow(ky,2));
			kz=sqrt((en_e[0]+en_e[1]+15.8)/13.61)-Pz_e[0];
	
			kk=sqrt(pow(kr,2)+pow(kz,2));
			kk_ion=sqrt(pow(Px_e[1]+Px_r,2)+pow(Pz_e[1]+Pz_r,2));
	
	
			theta_k=atan(kr/kz)*180/3.14;
			
		// calculate scattering-angle of the projectile
			phi_scat = fFunction->AzimuthalAngle(Pz_e[0], Pr_e[0],0,0)*180/3.14;		
		// determine Angle of the scattering-plane
			phi_k = fFunction->AzimuthalAngle(kx,ky,0,0)*180/3.14;
	
		// Rotate all momentum-vectors in the scattering-plane-system
			fFunction->RotateXY(0,0,-phi_k,Px_e[0],Py_e[0]);		
			fFunction->RotateXY(0,0,-phi_k,Px_e[1],Py_e[1]);		
			fFunction->RotateXY(0,0,-phi_k,Px_r,Py_r);
			
			Pr->RotateZ(-1*(Pq->Phi()));
			Pe[1]->RotateZ(-1*(Pq->Phi()));
			Pe[0]->RotateZ(-1*(Pq->Phi()));
	
			
		// and only when there no other measurement...
			if ( ( (fParafdcs->polycon[0]==0) || ( (fParafdcs->polycon[0]>0) && ((fconar_polycut->At(0))->Test(Pz_e[1],Pr_e[1])) ) || ( (fParafdcs->polycon[0]<0) && (!(fconar_polycut->At(0))->Test(Pz_e[1],Pr_e[1])) ) ) 
				&& ( (fParafdcs->polycon[1]==0) || ( (fParafdcs->polycon[1]>0) && ((fconar_polycut->At(1))->Test(Pz_e[1],Pr_e[1])) ) || ( (fParafdcs->polycon[1]<0) && (!(fconar_polycut->At(1))->Test(Pz_e[1],Pr_e[1])) ) ) 
				&& ( (fParafdcs->polycon[2]==0) || ( (fParafdcs->polycon[2]>0) && ((fconar_polycut->At(2))->Test(Pz_e[1],Pr_e[1])) ) || ( (fParafdcs->polycon[2]<0) && (!(fconar_polycut->At(2))->Test(Pz_e[1],Pr_e[1])) ) ) 
				&& ( (fParafdcs->polycon[3]==0) || ( (fParafdcs->polycon[3]>0) && ((fconar_polycut->At(3))->Test(Pz_e[1],Pr_e[1])) ) || ( (fParafdcs->polycon[3]<0) && (!(fconar_polycut->At(3))->Test(Pz_e[1],Pr_e[1])) ) ) )
			{	
				
			
			// fill momentum objects 
// 				Pr->SetXYZ (Px_r, Py_r, Pz_r);
// 				Pe[0]->SetXYZ (Px_e[0], Py_e[0], Pz_e[0]);
// 				Pe[1]->SetXYZ (Px_e[1], Py_e[1], Pz_e[1]);
				
			// Run analysis for oriented molecule
				if (fOriented)
					fOriented->AnalyseEvent(Pr, Pe[0], Pe[1], fParafdcs);
			
			// Fill some histograms
				fKarte->Fill(Pq->Length(), Pe[1]->Energy(), fParafdcs->scale);
				fPhi_k->Fill(Pq->Phi(), fParafdcs->scale);
// 				fKk->Fill(kk, fParafdcs->scale);
				fKk->Fill(Pq->Length(), fParafdcs->scale);
				fScat->Fill(Pe[0]->Theta(), fParafdcs->scale);
				fEn_e[0]->Fill(Pe[0]->Energy(), fParafdcs->scale);
				fEn_e[1]->Fill(Pe[1]->Energy(), fParafdcs->scale);
				fScatE2->Fill(Pe[0]->Theta(), Pe[1]->Energy(), fParafdcs->scale);
				fPzr_overl->Fill(Pe[1]->Z(),Pe[1]->Rho(), fParafdcs->scale);
				
			// Cuts through Pzr plot
				for (i=0;i<5;i++)
					if ((fconar_pr_e2->At(i))->Test(Pe[1]->Rho()))
						fPzr_cut[i]->Fill(Pe[1]->Z(), fParafdcs->scale);
	
				// get events only in scattering-plane
/*				t_help=sqrt(pow(Px_e[1],2)+pow(Pz_e[1],2));
				if (t_help == 0) 
					t_help = 0.001;
				if((fabs(Py_e[1] / t_help) < 0.17))
					fPzr_estreu->Fill(Pz_e[1],Px_e[1], fParafdcs->scale);*/
				if (Pe[1]->OutOfScatPlane() < fParafdcs->OutOfPlane)
					fPzr_estreu->Fill(Pe[1]->Z(), Pe[1]->X(), fParafdcs->scale);
				
				for(k=0;k<mNumScat;k++)   // go through for all scattering angles
					for(l=0;(l<mNumEnE2);l++)  // go through for all energies
						if((fconar_th_e1->At(k))->Test(Pe[0]->Theta()) && (fconar_en_e2->At(l))->Test(Pe[1]->Energy()))
						{
							fPxy_recoil[k][l]->Fill(Pr->X(),Pr->Y());
							fQmag[k][l]->Fill(Pq->Length());
							fQtheta[k][l]->Fill(Pq->Theta());
						// coplanar +/- 10 degrees	
							t_help=sqrt(pow(Px_e[1],2)+pow(Pz_e[1],2));
							if (t_help == 0) 
								t_help = 0.001;
							if(fabs(Py_e[1] / t_help) < 0.17)
							{
								// different representation...   	theta_e[1] = atan(Px_e[1]/Pz_e[1])*180/3.14+180;
								theta_e[1] = fFunction->AzimuthalAngle(Pz_e[1],Px_e[1],0,0)*180/3.14;
// 								fFdcs[k][l]->Fill(theta_e[1], fParafdcs->scale);		
							}			
							if (Pe[1]->OutOfScatPlane() < fParafdcs->OutOfPlane)
								fFdcs[k][l]->Fill(Pe[1]->Theta2Pi(), fParafdcs->scale);
							
						// FDCS in perp plane
							fFunction->RotateXY(0,0,-90,Px_e[1],Py_e[1]);		
						// coplanar +/- 10 degrees	
							t_help=sqrt(pow(Px_e[1],2)+pow(Pz_e[1],2));
							if (t_help == 0) 
								t_help = 0.001;
							if(fabs(Py_e[1] / t_help) < 0.17)
							{
								theta_e[1] = fFunction->AzimuthalAngle(Pz_e[1],Px_e[1],0,0)*180/3.14;
// 								fPerp[k][l]->Fill(theta_e[1], fParafdcs->scale);		
							}
							Pe[1]->RotateZ(-90);			
							if (Pe[1]->OutOfScatPlane() < fParafdcs->OutOfPlane)
								fPerp[k][l]->Fill(Pe[1]->Theta2Pi(), fParafdcs->scale);
 							Pe[1]->RotateZ(90);
							f3dplot[k][l]->Fill(Pe[1]->Theta(), Pe[1]->Phi(), fParafdcs->scale);
	
					// -----------------------//	
					// FDCS in 3-d polar-plot //
					// -----------------------//	
						
						//Schulzsche Methode
							for(i=0;i<180;i=i+10)
							{
									t_help=sqrt(pow(Px_e[1],2)+pow(Pz_e[1],2));
								if (t_help == 0) 
									t_help = 0.001;
								if(fabs(Py_e[1] / t_help) < 0.17)
								{
									if(Px_e[1]<0) 
										t_help=-Pr_e[1];
									else 
										t_help=Pr_e[1];
									theta_e[1] = fFunction->AzimuthalAngle(Pz_e[1],t_help,0,0)*180/3.14;
								// transform mNumScat
									phi_polar=i-90;
									if (theta_e[1] >180)
									{
										theta_polar = 360-theta_e[1];
										phi_polar=phi_polar+180;
									}
									else 
									{
										theta_polar=theta_e[1];
										if (phi_polar<0) 
											phi_polar=360+phi_polar;
									}
// 									f3dplot[k][l]->Fill(theta_polar,phi_polar, fParafdcs->scale);
								}
								fFunction->RotateXY(0,0,10,Px_e[1],Py_e[1]);		
							}//for(i=0;i<180;i=i+10)
							//Rotate back to initial position
							fFunction->RotateXY(0,0,-90,Px_e[1],Py_e[1]);	
		
						}//if in c_kk an in c_en_e2
			
			}//if(fcon_polycut->Test(Pz_e[1],Pr_e[1]))
			
			poutevt->SetValid(kTRUE);       // events are not stored until kTRUE is set
	
		} // only take triple coincidences
		
	} //  if (fInput->IsValid())

} // Fdcs Processor

//----------------------------END OF GO4 SOURCE FILE ---------------------


//----------------------------END OF GO4 SOURCE FILE ---------------------

