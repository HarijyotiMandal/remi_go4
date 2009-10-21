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
#include "TRemiFdcsProc.h"

#include "ConfigFile.h"

#include "Riostream.h"

#include "TH1.h"
#include "TH2.h"

#include "TGo4WinCond.h"
#include "TGo4CondArray.h"
#include "TGo4PolyCond.h"

#include "TRemiFdcsEvent.h"
#include "TRemiAnlEvent.h"
#include "TRemiPxyz.h"
#include "TRemiFdcsParameter.h"
#include "TRemiFdcsProcAlign.h"

//***********************************************************
/**
 * \brief Principal constructor, is used in TRemiFdcsFact
 */
TRemiFdcsProc::TRemiFdcsProc(const char* name)
  :TGo4EventProcessor(name)
{
	Long_t i,j;
	TString hname, htitle, folder, basefolder = "Fdcs";
	
	cout << "**** TRemiFdcsProc: Create" << endl;
	
	//---------------------------------------//
	// Initialise constants from Config file //
	//---------------------------------------//
	
	ConfigFile *FdcsConfig = new ConfigFile ("Fdcs.conf");
	mNumScat = FdcsConfig->read ("fdcs_num_scattering_angles", 3);
	mNumEnElec = FdcsConfig->read ("fdcs_num_energies_electron", 9);
	mNumElec2 = FdcsConfig->read ("num_electrons", 1);
	mNumElec1 = FdcsConfig->read("num_positrons",1);
	mNumIon = FdcsConfig->read("num_ions",1);
	mNumPzrCuts = FdcsConfig->read ("fdcs_num_pzr_cuts", 5);
	mUseAligned = FdcsConfig->read ("use_aligned", false);
	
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
	
	Double_t hist_pos_en_min = FdcsConfig->read ("fdcs_positrons_hist_en_min", 0.); // minimum positron energy to plot
	Double_t hist_pos_en_max = FdcsConfig->read ("fdcs_positrons_hist_en_max", 200.); // maximum positron energy to plot
	Int_t hist_pos_en_bins = FdcsConfig->read ("fdcs_electrons_hist_en_bins", 50); // number of bins in positron energy histograms

	Double_t hist_elec_en_min = FdcsConfig->read ("fdcs_electrons_hist_en_min", 0.); // minimum electron energy to plot
	Double_t hist_elec_en_max = FdcsConfig->read ("fdcs_electrons_hist_en_max", 30.); // maximum electron energy to plot
	Int_t hist_elec_en_bins = FdcsConfig->read ("fdcs_electrons_hist_en_bins", 60); // number of bins in electron energy histograms
	
	Double_t hist_pzr_zmin = FdcsConfig->read ("fdcs_hist_pzr_zmin", -1.5); // minimum Pz in Pz vs. Pr plots for electron
	Double_t hist_pzr_zmax = FdcsConfig->read ("fdcs_hist_pzr_zmax", 1.5); // maximum Pz in Pz vs. Pr plots for electron
	Int_t hist_pzr_zbins = FdcsConfig->read ("fdcs_hist_pzr_zbins", 300); // number of Pz bins in Pz in Pz vs. Pr plots for electron
	Double_t hist_pzr_rmin = FdcsConfig->read ("fdcs_hist_pzr_rmin", 0.); // minimum Pr in Pz vs. Pr plots for electron
	Double_t hist_pzr_rmax = FdcsConfig->read ("fdcs_hist_pzr_rmax", 1.5); // maximum Pr in Pz vs. Pr plots for electron
	Int_t hist_pzr_rbins = FdcsConfig->read ("fdcs_hist_pzr_rbins", 150); // number of Pr bins in Pz in Pz vs. Pr plots for electron
	
	Double_t hist_recoil_min = FdcsConfig->read ("fdcs_ions_hist_min", -3.); // minimum recoil momentum to plot
	Double_t hist_recoil_max = FdcsConfig->read ("fdcs_ions_hist_max", 3.); // maximum recoil momentum to plot
	Int_t hist_recoil_bins = FdcsConfig->read ("fdcs_ions_hist_bins", 100); // No. of recoil momentum bins

	cout << "**** TRemiFdcsProc: Loaded configuration settings" << endl;
	
	
	//------------------------//
	// Creation of parameters //
	//------------------------//
	
	fParafdcs = MakeParameter<TRemiFdcsParameter> ("Par fdcs", "Fdcs");
	cout << "**** TRemiFdcsProc: Created parameter object 'Par fdcs'" << endl;
	
	//------------------------//
	// Creation of Histograms //
	//------------------------//
	
	// FDCS histograms
	
	// initialise first-level std::vectors
	fFdcs = std::vector< std::vector<TH1F*> > (mNumScat);
	fPerp = std::vector< std::vector<TH1F*> > (mNumScat);
	f3dplot = std::vector< std::vector<TH2F*> > (mNumScat);
	fQmag = std::vector< std::vector<TH1F*> > (mNumScat);
	fQtheta = std::vector< std::vector<TH1F*> > (mNumScat);
	fPxy_recoil = std::vector< std::vector<TH2F*> > (mNumScat);
	for(i = 0; i<mNumScat; i++)
	{
		// initialise second-level std::vectors
		fFdcs[i] = std::vector<TH1F*> (mNumEnElec);
		fPerp[i] = std::vector<TH1F*> (mNumEnElec);
		f3dplot[i] = std::vector<TH2F*> (mNumEnElec);
		fQmag[i] = std::vector<TH1F*> (mNumEnElec);
		fQtheta[i] = std::vector<TH1F*> (mNumEnElec);
		fPxy_recoil[i] = std::vector<TH2F*> (mNumEnElec);
		for(j =0;j<mNumEnElec;j++)
		{
			folder = basefolder + "/CS/" + i + "/" + j;

			hname = "Copl_"; hname += i; hname += j;
			htitle = "Coplanar FDCS, Scat "; htitle = htitle + i + ", EnElec " + j;
			fFdcs[i][j] = MakeH1<TH1F> (hname, htitle, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder, "Theta elec");
	
			hname = "Perp_"; hname += i; hname += j;
			htitle = "Perpendicular FDCS, Scat "; htitle = htitle + i + ", EnElec " + j;
			fPerp[i][j] = MakeH1<TH1F> (hname, htitle, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder, "Theta elec");
	
			hname = "3dplot_"; hname += i; hname += j;
			htitle = "FDCS 3D, Scat "; htitle = htitle + i + ", EnElec " + j;
			f3dplot[i][j] = MakeSphericalH2<TH2F> (hname, htitle, hist_fdcs3d_phibins, hist_fdcs3d_phimin, hist_fdcs3d_phimax, hist_fdcs3d_thetabins, hist_fdcs3d_thetamin, hist_fdcs3d_thetamax, folder, "Theta elec", "Phi elec");
	
			hname = "Qmag_"; hname += i; hname += j;
			htitle = "Magnitude mom. transfer, Scat "; htitle = htitle + i + ", EnElec " + j;
			fQmag[i][j] = MakeH1<TH1F> (hname, htitle, hist_kk_bins, hist_kk_min, hist_kk_max, folder);
	
			hname = "Qtheta_"; hname += i; hname += j;
			htitle = "Polar angle mom. transfer, Scat "; htitle = htitle + i + ", EnElec " + j;
			fQtheta[i][j] = MakeH1<TH1F> (hname, htitle, hist_ktheta_bins, hist_ktheta_min, hist_ktheta_max, folder);
	
			hname = "Pxy_rec_"; hname += i; hname += j;
			htitle = "Transverse recoil momentum, Scat "; htitle = htitle + i + ", EnElec " + j;
			fPxy_recoil[i][j] = MakeH2<TH2F> (hname, htitle, hist_recoil_bins, hist_recoil_min, hist_recoil_max, hist_recoil_bins, hist_recoil_min, hist_recoil_max, folder, "recoil Px", "recoil Py");
		}
	}
		
	// histograms for cuts through Pzr_overl
	folder = basefolder + "/other/Pzr_cut";
	fPzr_cut = std::vector<TH1F*> (mNumPzrCuts);
	for (i=0; i<mNumPzrCuts; i++)
	{
		hname = "Pzr_cut"; hname+= i;
		htitle = "Horizontal cut "; htitle = htitle + i + " from Pzr_overlayed";
		fPzr_cut[i] = MakeH1<TH1F> (hname, htitle, hist_pzr_zbins, hist_pzr_zmin, hist_pzr_zmax, folder, "Pz elec");
	}
		
	// other histograms
	folder = basefolder + "/other";
	fKarte   = MakeH2<TH2F> ("Karte", "Energy elec vs. momentum transfer", hist_kk_bins, hist_kk_min, hist_kk_max, hist_elec_en_bins, hist_elec_en_min, hist_elec_en_max, folder, "|q|", "En e2");
	fPxy_estreu = MakeH2<TH2F> ("Pxy_estreu", "Transverse electron momenta", hist_pzr_zbins, hist_pzr_zmin, hist_pzr_zmax, hist_pzr_zbins, hist_pzr_zmin, hist_pzr_zmax, folder, "Px elec", "Py elec");
	fPhi_k   = MakeH1<TH1F> ("Phi_k", "Azimuthal-angle momentum-transfer",360,0,360, folder);
	fPzr_estreu = MakeH2<TH2F> ("Pzr_estreu", "Electron Momenta - scattering-plane", hist_pzr_zbins, hist_pzr_zmin, hist_pzr_zmax, hist_pzr_zbins, hist_pzr_zmin, hist_pzr_zmax , folder, "Pz e2", "Px e2");
	fPzr_overl = MakeH2<TH2F> ("Pzr_overl", "Electron Momenta - overlayed", hist_pzr_zbins, hist_pzr_zmin, hist_pzr_zmax, hist_pzr_rbins, hist_pzr_rmin, hist_pzr_rmax, folder, "Pz elec", "Pr elec");
	fKk = MakeH1<TH1F> ("Kk", "|q|", hist_kk_bins, hist_kk_min, hist_kk_max, folder);
	fScat = MakeSinusodialH1<TH1F> ("Scat", "Scattering angle", hist_scat_bins, hist_scat_min, hist_scat_max, folder);
	fEn_e = std::vector<TH1F*> (mNumElec2);
	fEn_p = std::vector<TH1F*> (mNumElec1);
	fEn_e[0] = MakeH1<TH1F> ("En_e", "Energy electron", hist_elec_en_bins, hist_elec_en_min, hist_elec_en_max, folder);
	fEn_p[0] = MakeH1<TH1F> ("En_p", "Energy positron", hist_pos_en_bins, hist_pos_en_min, hist_pos_en_max, folder);
	fScatEnElec= MakeH2<TH2F> ("Scat_EnElec", "Energie electron vs. scattering angle", hist_scat_bins, hist_scat_min, hist_scat_max, hist_elec_en_bins, hist_elec_en_min, hist_elec_en_max, folder, "Scattering angle", "Energie electron");
	
	cout << "**** TRemiFdcsProc: Created Histograms" << endl;
	
	// ---------------------- //
	// Creation of conditions //
	// ---------------------- //
	
	// Condition array for electron energy
	Double_t en_elec_values[mNumEnElec+1]; 
	for (i=0; i<=mNumEnElec; i++)
		en_elec_values[i]=0;
	fconar_en_elec = MakeIncWinCondArray("c_en_elec", mNumEnElec, en_elec_values, "En_e", "Fdcs");
	
	// Condition array for scattering agle
	Double_t scatvalues[mNumScat+1]; 
	for (i=0; i<=mNumScat; i++)
		scatvalues[i]=0;
	fconar_th_pos = MakeIncWinCondArray("c_th_pos", mNumScat, scatvalues, "Scat", "Fdcs");
			
	// Condition array for transversal electron momentum
	Double_t prvalues[mNumPzrCuts+1];
	for (i=0; i<=mNumPzrCuts; i++)
		prvalues[i]=0;
	fconar_pr_elec = MakeIncWinCondArray("c_pr_elec", mNumPzrCuts, prvalues, "", "Fdcs");
			
	// Poly condition array for overlaying of measurements
	Double_t xvalues[5]={-2,-2,4,4,-2};
	Double_t yvalues[5]={0,3,3,0,0};
	TCutG* cut = new TCutG ("initialcut", 5, xvalues, yvalues);
	fconar_polycut = MakePolyCondArray("c_polycut", 4, cut, "Pzr_overl", "Fdcs");
	
	//-------------------------//
	// Create momentum objects //
	//-------------------------//
	
	mMomElec = std::vector<TRemiPxyz*> (mNumElec2);
	for (i=0; i<mNumElec2; i++)
		mMomElec[i] = new TRemiPxyz (kTRUE);
		
	mMomPos = std::vector<TRemiPxyz*> (mNumElec1);
	for (i=0; i<mNumElec1; i++)
		mMomPos[i] = new TRemiPxyz (kTRUE);
		
	mMomIon = std::vector<TRemiPxyz*> (mNumIon);
	for (i=0; i<mNumIon; i++)
		mMomIon[i] = new TRemiPxyz (kTRUE);
	
	Po = new TRemiPxyz (0, 0, fParafdcs->P_Proj, kTRUE);
	Pq = new TRemiPxyz (kTRUE);
	
	// Initialise Object for oriented molecules
	if (mUseAligned)
		fAligned = new TRemiFdcsProcAlign (FdcsConfig);

	
	cout << "**** TRemiFdcsProc: Created Conditions" << endl;
}
//***********************************************************
TRemiFdcsProc::TRemiFdcsProc() 
: TGo4EventProcessor("e2eFdcsProc"),fInput(0)
{ 
}
//***********************************************************
TRemiFdcsProc::~TRemiFdcsProc() 
{ 
}
//***********************************************************

/**
 * \brief Event processor
 * 
 * This functions is called once for every event
 */
void TRemiFdcsProc::FdcsProcessor (TRemiFdcsEvent* poutevt) 
{
	
	fInput  = (TRemiAnlEvent*) GetInputEvent();
	
	if (fInput->IsValid())
	{
		Int_t i,k,l;
		
		//-----------------//
		// Get input event //
		//-----------------//
	
		
		// ion
		for (i=0; i<mNumIon; i++)
		{
			mMomIon[i]->SetXYZ(fInput->fiPxr[i], fInput->fiPyr[i], fInput->fiPzr[i]);
			mMomIon[i]->SetEnabled(fInput->fiFlagr[i]);
		}
		
		// positrons
		for(i=0; i<mNumElec1; i++)
		{
			mMomPos[i]->SetXYZ (fInput->fiPxe1[i], fInput->fiPye1[i], fInput->fiPze1[i]);
			mMomPos[i]->SetEnabled (fInput->fiFlage1[i]);
		}
		
		// electrons
		for(i=0; i<mNumElec2; i++)
		{
			mMomElec[i]->SetXYZ (fInput->fiPxe2[i], fInput->fiPye2[i], fInput->fiPze2[i]);
			mMomElec[i]->SetEnabled (fInput->fiFlage2[i]);
		}

		
		
		//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
		//                calculate FDCS                           //
		//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
		
		if(mMomPos[0]->Enabled() && mMomElec[0]->Enabled() && mMomIon[0]->Enabled())   // only take tripple-coincidences
		{	
			
			
		// Check for the polygon conditions to overlay certain measurements. Setting the parameter fParafdcs->polycon[i] determines the behaviour for the condition i (where i is 0, 1, 2, 3). 
		// 0 will ignore the condition
		// 1 will test the event for this condition
		// -1 will test the event for this condition and negate the result
			if ( ( (fParafdcs->polycon[0]==0) || ( (fParafdcs->polycon[0]>0) && ((fconar_polycut->At(0))->Test(mMomElec[0]->Z(),mMomElec[0]->Rho())) ) || ( (fParafdcs->polycon[0]<0) && (!(fconar_polycut->At(0))->Test(mMomElec[0]->Z(),mMomElec[0]->Rho())) ) ) 
				&& ( (fParafdcs->polycon[1]==0) || ( (fParafdcs->polycon[1]>0) && ((fconar_polycut->At(1))->Test(mMomElec[0]->Z(),mMomElec[0]->Rho())) ) || ( (fParafdcs->polycon[1]<0) && (!(fconar_polycut->At(1))->Test(mMomElec[0]->Z(),mMomElec[0]->Rho())) ) ) 
				&& ( (fParafdcs->polycon[2]==0) || ( (fParafdcs->polycon[2]>0) && ((fconar_polycut->At(2))->Test(mMomElec[0]->Z(),mMomElec[0]->Rho())) ) || ( (fParafdcs->polycon[2]<0) && (!(fconar_polycut->At(2))->Test(mMomElec[0]->Z(),mMomElec[0]->Rho())) ) ) 
				&& ( (fParafdcs->polycon[3]==0) || ( (fParafdcs->polycon[3]>0) && ((fconar_polycut->At(3))->Test(mMomElec[0]->Z(),mMomElec[0]->Rho())) ) || ( (fParafdcs->polycon[3]<0) && (!(fconar_polycut->At(3))->Test(mMomElec[0]->Z(),mMomElec[0]->Rho())) ) ) )
			{	
				
				
			// calculate momentum transfer: q = p_o - p_1	
				// previous version *Pq = *Po - *Pe[0]; 
				*Pq = *Po -*mMomPos[0];
			
			// Rotate all momentum-vectors in the scattering-plane-system. Now the azimuthal angle Phi of the momentum transfer becomes zero, making it 180 for the first electron
				mMomIon[0]->RotateZ( -1*(Pq->Phi()) );
				mMomElec[0]->RotateZ( -1*(Pq->Phi()) );
				mMomPos[0]->RotateZ( -1*(Pq->Phi()) );
				*Pq = *Po - *mMomPos[0]; // re-calculate momentum transfer
				
			// Run analysis for aligned molecule
				if (mUseAligned)
					fAligned->AnalyseEvent(mMomIon[0], mMomPos[0], mMomElec[0], fParafdcs);
			
			// Fill some histograms
				fKarte->Fill(Pq->Length(), mMomElec[0]->Energy(), fParafdcs->scale);
				fPhi_k->Fill(Pq->Phi(), fParafdcs->scale);
				fKk->Fill(Pq->Length(), fParafdcs->scale);
				fScat->Fill(mMomPos[0]->Theta(), fParafdcs->scale);
				fEn_p[0]->Fill(mMomPos[0]->Energy(), fParafdcs->scale);
				fEn_e[0]->Fill(mMomElec[0]->Energy(), fParafdcs->scale);
				fScatEnElec->Fill(mMomPos[0]->Theta(), mMomElec[0]->Energy(), fParafdcs->scale);
				fPzr_overl->Fill(mMomElec[0]->Z(),mMomElec[0]->Rho(), fParafdcs->scale);
				
			// Cuts through Pzr plot
				for (i=0;i<5;i++)
					if ((fconar_pr_elec->At(i))->Test(mMomElec[0]->Rho()))
						fPzr_cut[i]->Fill(mMomElec[0]->Z(), fParafdcs->scale);
	
				// get events only in scattering-plane
				if (mMomElec[0]->OutOfScatPlane() < fParafdcs->OutOfPlane)
				{
					fPzr_estreu->Fill(mMomElec[0]->Z(), mMomElec[0]->X(), fParafdcs->scale);
					fPxy_estreu->Fill(mMomElec[0]->X(), mMomElec[0]->Y(), fParafdcs->scale);
				}
				
				for(k=0;k<mNumScat;k++)   // go through conditions for scattering angles
					for(l=0;(l<mNumEnElec);l++)  // go through conditions for energies
						if((fconar_th_pos->At(k))->Test(mMomPos[0]->Theta()) && (fconar_en_elec->At(l))->Test(mMomElec[0]->Energy()))
						{
							fPxy_recoil[k][l]->Fill(mMomIon[0]->X(),mMomIon[0]->Y(), fParafdcs->scale);
							fQmag[k][l]->Fill(Pq->Length(), fParafdcs->scale);
							fQtheta[k][l]->Fill(Pq->Theta(), fParafdcs->scale);
						// coplanar FDCS
							if (mMomElec[0]->OutOfScatPlane() < fParafdcs->OutOfPlane)
								fFdcs[k][l]->Fill(mMomElec[0]->Theta2Pi(), fParafdcs->scale);
							
						// FDCS in perp plane
							mMomElec[0]->RotateZ(-90);
							if (mMomElec[0]->OutOfScatPlane() < fParafdcs->OutOfPlane)
								fPerp[k][l]->Fill(mMomElec[0]->Theta2Pi(), fParafdcs->scale);
 							mMomElec[0]->RotateZ(90);
							
						// fill 3D plot (The histograms have been designed to directly plot spherical data, i.e. each bin covers the same fraction of solid angle. Therefore we can feed the angles directly into the histograms and don't have to use Schulz's method
							f3dplot[k][l]->Fill(mMomElec[0]->Theta(), mMomElec[0]->Phi(), fParafdcs->scale);
		
						}
			
			}//if(fcon_polycut->Test(Pz_e[1],Pr_e[1]))
			
			poutevt->SetValid(kTRUE);       // events are not stored until kTRUE is set
	
		} // only take triple coincidences
		
	} //  if (fInput->IsValid())

} // Fdcs Processor

//----------------------------END OF GO4 SOURCE FILE ---------------------


//----------------------------END OF GO4 SOURCE FILE ---------------------

