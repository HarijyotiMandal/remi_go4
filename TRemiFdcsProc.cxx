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
#include "TH3.h"
#include "TCrown.h"
#include "TArrow.h"
#include "TF1.h"
#include "TClass.h"

#include "TGo4WinCond.h"
#include "TGo4CondArray.h"
#include "TGo4PolyCond.h"
#include "TGo4Picture.h"

#include "TRemiFdcsEvent.h"
#include "TRemiCalcEvent.h"
#include "TRemiPxyz.h"
#include "TRemiFdcsParameter.h"
#include "TRemiElasticParameter.h"
#include "TRemiFdcsProcAlign.h"
#include "TRemiFdcsProcCoulomb.h"

#include "TRandom3.h"

#include <algorithm>


//***********************************************************
/**
 * \brief Principal constructor, is used in TRemiFdcsFact
 */
TRemiFdcsProc::TRemiFdcsProc(const char* name)
  :TGo4EventProcessor(name), TRemiIncludeFunctions("Fdcs")
{
	Long_t i,j,k;
	TString hname, htitle, folder, basefolder = "Fdcs";
	TString picname, pictitle;

	cout << "**** TRemiFdcsProc: Create" << endl;

	//---------------------------------------//
	// Initialise constants from Config file //
	//---------------------------------------//

// 	ConfigFile *FdcsConf = new ConfigFile ("Fdcs.conf");
	mNumScat = fConfigFile->read ("fdcs_num_scattering_angles", 3);
	mNumEnE2 = fConfigFile->read ("fdcs_num_energies_e2", 9);
	mNumPsi = fConfigFile->read ("fdcs_num_psi_angles", 1);
	mNumElec = fConfigFile->read ("num_electrons", 2);
	mNumIon = fConfigFile->read ("num_ions", 1);
	mNumPzrCuts = fConfigFile->read ("fdcs_num_pzr_cuts", 5);
	mUseAligned = fConfigFile->read ("fdcs_use_aligned", false);
	mUseCoulomb = fConfigFile->read ("fdcs_use_coulomb", false);
	mUseScale = fConfigFile->read ("fdcs_use_scale", false);
	mUseRndm = fConfigFile->read ("fdcs_use_test_rndm", false);

	Double_t hist_fdcs_min = fConfigFile->read ("fdcs_hist_fdcs_min", 0.);	// minimum angle in a FDCS histogram
	Double_t hist_fdcs_max = fConfigFile->read ("fdcs_hist_fdcs_max", 360.); // maximum angle in a FDCS histogram
	Int_t hist_fdcs_bins = fConfigFile->read ("fdcs_hist_fdcs_bins", 36); // number of bins in a FDCS histogram

	Double_t hist_fdcs3d_phimin = fConfigFile->read ("fdcs_hist_fdcs3d_phimin", 0.);	// minimum phi angle in a FDCS 3d histogram
	Double_t hist_fdcs3d_phimax = fConfigFile->read ("fdcs_hist_fdcs3d_phimax", 360.); // maximum phi angle in a FDCS 3d histogram
	Int_t hist_fdcs3d_phibins = fConfigFile->read ("fdcs_hist_fdcs3d_phibins", 36); // number of phi bins in a FDCS 3d histogram
	Double_t hist_fdcs3d_thetamin = fConfigFile->read ("fdcs_hist_fdcs3d_thetamin", 0.);	// minimum theta angle in a FDCS 3d histogram
	Double_t hist_fdcs3d_thetamax = fConfigFile->read ("fdcs_hist_fdcs3d_thetamax", 180.); // maximum theta angle in a FDCS 3d histogram
	Int_t hist_fdcs3d_thetabins = fConfigFile->read ("fdcs_hist_fdcs3d_thetabins", 18); // number of theta bins in a FDCS 3d histogram
	Int_t hist_fdcs3d_perpbins = fConfigFile->read ("fdcs_hist_fdcs3d_perpbins", 36); // number of theta bins in a FDCS perpendicular map
	mNumTheta = hist_fdcs3d_perpbins;
	theta_inc = 180/mNumTheta;
	Int_t hist_fdcs3d_smoothing = fConfigFile->read ("fdcs_hist_fdcs3d_smoothing", 0); // smoothing degree in FDCS 3D histograms

	Double_t hist_kk_min = fConfigFile->read ("fdcs_hist_kk_min", 0.); // minimum momentum transfer to plot
	Double_t hist_kk_max = fConfigFile->read ("fdcs_hist_kk_max", 2.); // maximum momentum transfer to plot
	Int_t hist_kk_bins = fConfigFile->read ("fdcs_hist_kk_bins", 100); // No. bins for momentum transfer plots

	Double_t hist_ktheta_min = fConfigFile->read ("fdcs_hist_ktheta_min", 0.); // minimum momentum transfer angle to plot
	Double_t hist_ktheta_max = fConfigFile->read ("fdcs_hist_ktheta_max", 2.); // maximum momentum transfer angle to plot
	Int_t hist_ktheta_bins = fConfigFile->read ("fdcs_hist_ktheta_bins", 100); // No. bins for momentum transfer angle plots

	Double_t hist_scat_min = fConfigFile->read ("fdcs_hist_scat_min", 0.); // minimum scattering angle to plot
	Double_t hist_scat_max = fConfigFile->read ("fdcs_hist_scat_max", 45.); // maximum scattering angle to plot
	Int_t hist_scat_bins = fConfigFile->read ("fdcs_hist_scat_bins", 90); // number of bins in scattering angle histograms

	Double_t hist_en1_min = fConfigFile->read ("fdcs_hist_en1_min", 0.); // minimum first electron energy to plot
	Double_t hist_en1_max = fConfigFile->read ("fdcs_hist_en1_max", 200.); // maximum first electron energy to plot
	Int_t hist_en1_bins = fConfigFile->read("fdcs_hist_en1_bins", 50); // number of bins in first electron energy histograms

	Double_t hist_en2_min = fConfigFile->read ("fdcs_hist_en2_min", 0.); // minimum second electron energy to plot
	Double_t hist_en2_max = fConfigFile->read ("fdcs_hist_en2_max", 30.); // maximum second electron energy to plot
	Int_t hist_en2_bins = fConfigFile->read ("fdcs_hist_en2_bins", 60); // number of bins in second electron energy histograms

	Double_t hist_pzr_zmin = fConfigFile->read ("fdcs_hist_pzr_zmin", -1.5);
	Double_t hist_pzr_zmax = fConfigFile->read ("fdcs_hist_pzr_zmax", 1.5);
	Int_t hist_pzr_zbins = fConfigFile->read ("fdcs_hist_pzr_zbins", 300);
	Double_t hist_pzr_rmin = fConfigFile->read ("fdcs_hist_pzr_rmin", 0.);
	Double_t hist_pzr_rmax = fConfigFile->read ("fdcs_hist_pzr_rmax", 1.5);
	Int_t hist_pzr_rbins = fConfigFile->read ("fdcs_hist_pzr_rbins", 150);

	Double_t hist_recoil_min = fConfigFile->read ("fdcs_hist_recoil_min", -3.);
	Double_t hist_recoil_max = fConfigFile->read ("fdcs_hist_recoil_max", 3.);
	Int_t hist_recoil_bins = fConfigFile->read ("fdcs_hist_recoil_bins", 100);

	Double_t hist_kick_min = fConfigFile->read ("fdcs_hist_recoil_kick_min", -.5);
	Double_t hist_kick_max = fConfigFile->read ("fdcs_hist_recoil_kick_max", .5);
	Int_t hist_kick_bins = fConfigFile->read ("fdcs_hist_recoil_kick_bins", 50);

	cout << "**** TRemiFdcsProc: Loaded configuration settings" << endl;


	//------------------------//
	// Creation of parameters //
	//------------------------//

	fParafdcs = MakeParam<TRemiFdcsParameter> ("Par fdcs", "Fdcs");
	cout << "**** TRemiFdcsProc: Created parameter object 'Par fdcs'" << endl;
	fParaElastic = MakeParam<TRemiElasticParameter> ("Par elastic", "Fdcs");
	cout << "**** TRemiFdcsProc: Created parameter object 'Par elastic'" << endl;

	//------------------------//
	// Creation of Histograms //
	//------------------------//

	// FDCS histograms

	// initialise first-level vectors
	fDdcs = std::vector<TH1F*> (mNumScat);
	fFdcs = std::vector< std::vector<TH1F*> > (mNumScat);
	fPerp = std::vector< std::vector<TH1F*> > (mNumScat);
	fNorm = std::vector< std::vector<TH1F*> > (mNumScat);
	fNormPhi = std::vector< std::vector<TH1F*> > (mNumScat);
	fqNorm = std::vector< std::vector<TH1F*> > (mNumScat);
	fqPerp = std::vector< std::vector<TH1F*> > (mNumScat);
	f3dplot = std::vector< std::vector<TH2F*> > (mNumScat);
	f3dplotSchulz = std::vector< std::vector<TH2F*> > (mNumScat);
	f3dplotS = std::vector< std::vector<TH2Fsmooth*> > (mNumScat);
	fQmag = std::vector< std::vector<TH1F*> > (mNumScat);
	fQtheta = std::vector< std::vector<TH1F*> > (mNumScat);
	fPe_copl = std::vector< std::vector<TH2F*> > (mNumScat);
	fPe_plane = std::vector< std::vector<TH2F*> > (mNumScat);
	fP_recoil = std::vector< std::vector<TH1F*> > (mNumScat);
	fPxy_recoil = std::vector< std::vector<TH2F*> > (mNumScat);
	fPxz_recoil = std::vector< std::vector<TH2F*> > (mNumScat);
	fPyz_recoil = std::vector< std::vector<TH2F*> > (mNumScat);
	fPxy_kick = std::vector< std::vector<TH2F*> > (mNumScat);
	fPxz_kick = std::vector< std::vector<TH2F*> > (mNumScat);
	fPyz_kick = std::vector< std::vector<TH2F*> > (mNumScat);
	fPsi = std::vector< std::vector<TH1F*> > (mNumScat);
	fFdcs_psi = std::vector< std::vector< std::vector<TH1F*> > > (mNumScat);
	for(i = 0; i<mNumScat; i++)
	{
		// initialise second-level vectors
		fFdcs[i] = std::vector<TH1F*> (mNumEnE2);
		fPerp[i] = std::vector<TH1F*> (mNumEnE2);
		fNorm[i] = std::vector<TH1F*> (mNumEnE2);
		fNormPhi[i] = std::vector<TH1F*> (mNumEnE2);
		fqNorm[i] = std::vector<TH1F*> (mNumEnE2);
		fqPerp[i] = std::vector<TH1F*> (mNumEnE2);
		f3dplot[i] = std::vector<TH2F*> (mNumEnE2);
		f3dplotSchulz[i] = std::vector<TH2F*> (mNumEnE2);
		f3dplotS[i] = std::vector<TH2Fsmooth*> (mNumEnE2);
		fQmag[i] = std::vector<TH1F*> (mNumEnE2);
		fQtheta[i] = std::vector<TH1F*> (mNumEnE2);
		fPe_copl[i] = std::vector<TH2F*> (mNumEnE2);
		fPe_plane[i] = std::vector<TH2F*> (mNumEnE2);
		fP_recoil[i] = std::vector<TH1F*> (mNumEnE2);
		fPxy_recoil[i] = std::vector<TH2F*> (mNumEnE2);
		fPxz_recoil[i] = std::vector<TH2F*> (mNumEnE2);
		fPyz_recoil[i] = std::vector<TH2F*> (mNumEnE2);
		fPxy_kick[i] = std::vector<TH2F*> (mNumEnE2);
		fPxz_kick[i] = std::vector<TH2F*> (mNumEnE2);
		fPyz_kick[i] = std::vector<TH2F*> (mNumEnE2);
		fPsi[i] = std::vector<TH1F*> (mNumEnE2);
		fFdcs_psi[i] = std::vector< std::vector<TH1F*> > (mNumEnE2);
		
		folder = basefolder + "/CS/S" + i;
		
		hname = "Ddcs_"; hname += i;
		htitle = "Scattering plane DDCS, Scat "; htitle = htitle + i;
		fDdcs[i][j] = MakeH1<TH1F> (hname, htitle, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder, "Theta e2");
		
		for(j =0;j<mNumEnE2;j++)
		{
			folder = basefolder + "/CS/S" + i + "/E" + j;

			hname = "Copl_"; hname += i; hname += j;
			htitle = "Scattering plane FDCS, Scat "; htitle = htitle + i + ", En2 " + j;
			fFdcs[i][j] = MakeH1<TH1F> (hname, htitle, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder, "Theta e2");

			if ((i==0) && (j==0))
				fFdcs[0][0]->SetDefaultSumw2(); // Activate weighted errors for all following histograms. This only has to be done for the very first histogram!

			hname = "Perp_"; hname += i; hname += j;
			htitle = "Perpendicular plane FDCS, Scat "; htitle = htitle + i + ", En2 " + j;
			fPerp[i][j] = MakeH1<TH1F> (hname, htitle, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder, "Theta e2");

			hname = "Norm_"; hname += i; hname += j;
			htitle = "Normal plane FDCS, Scat "; htitle = htitle + i + ", En2 " + j;
			fNorm[i][j] = MakeH1<TH1F> (hname, htitle, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder, "Phi e2");

			hname = "Qnorm_"; hname += i; hname += j;
			htitle = "Perp to q plane FDCS, Scat "; htitle = htitle + i + ", En2 " + j;
			fqNorm[i][j] = MakeH1<TH1F> (hname, htitle, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder, "Phi e2");

			hname = "Qperp_"; hname += i; hname += j;
			htitle = "Copl to q plane FDCS, Scat "; htitle = htitle + i + ", En2 " + j;
			fqPerp[i][j] = MakeH1<TH1F> (hname, htitle, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder, "Phi e2");

			hname = "NormPhi_"; hname += i; hname += j;
			htitle = "Phi angle between electrons in Normal plane"; htitle = htitle + i + ", En2 " + j;
			fNormPhi[i][j] = MakeH1<TH1F> (hname, htitle, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder, "Phi e2, e1");

			hname = "3dplot_"; hname += i; hname += j;
			htitle = "FDCS 3D, Scat "; htitle = htitle + i + ", En2 " + j;
			f3dplot[i][j] = MakeSphericalH2<TH2F> (hname, htitle, hist_fdcs3d_thetabins, hist_fdcs3d_thetamin, hist_fdcs3d_thetamax, hist_fdcs3d_phibins, hist_fdcs3d_phimin, hist_fdcs3d_phimax, folder, "Theta e2", "Phi e2");

			hname = "3dplotOld_"; hname += i; hname += j;
			htitle = "FDCS 3D, Scat "; htitle = htitle + i + ", En2 " + j;
			f3dplotSchulz[i][j] = MakeH2<TH2F> (hname, htitle, hist_fdcs3d_phibins, hist_fdcs3d_phimin, hist_fdcs3d_phimax, hist_fdcs3d_thetabins, hist_fdcs3d_thetamin, hist_fdcs3d_thetamax, folder, "Theta e2", "Phi e2");

			hname = "3dplotS_"; hname += i; hname += j;
			htitle = "FDCS 3D smoothed, Scat "; htitle = htitle + i + ", En2 " + j;
			f3dplotS[i][j] = MakeSphericalH2smooth<TH2Fsmooth> (hname, htitle, hist_fdcs3d_thetabins, hist_fdcs3d_thetamin, hist_fdcs3d_thetamax, hist_fdcs3d_phibins, hist_fdcs3d_phimin, hist_fdcs3d_phimax, hist_fdcs3d_smoothing, folder, "Theta e2", "Phi e2");

			folder = basefolder + "/CS/S" + i + "/E" + j + "/info";

			hname = "Qmag_"; hname += i; hname += j;
			htitle = "Magnitude mom. transfer, Scat "; htitle = htitle + i + ", En2 " + j;
			fQmag[i][j] = MakeH1<TH1F> (hname, htitle, hist_kk_bins, hist_kk_min, hist_kk_max, folder);

			hname = "Qtheta_"; hname += i; hname += j;
			htitle = "Polar angle mom. transfer, Scat "; htitle = htitle + i + ", En2 " + j;
			fQtheta[i][j] = MakeH1<TH1F> (hname, htitle, hist_ktheta_bins, hist_ktheta_min, hist_ktheta_max, folder);

			hname = "Pe_copl_"; hname += i; hname += j;
			htitle = "Electron coplanar momentum, Scat "; htitle = htitle + i + ", En2 " + j;
			fPe_copl[i][j] = MakeH2<TH2F> (hname, htitle, hist_pzr_zbins, hist_pzr_zmin, hist_pzr_zmax, 2*hist_pzr_rbins, -hist_pzr_rmax, hist_pzr_rmax, folder, "electron Pz", "electron Px");

			hname = "Pe_plane_"; hname += i; hname += j;
			htitle = "Electron FDCS - All perp planes, Scat "; htitle = htitle + i + ", En2 " + j;
			fPe_plane[i][j] = MakeH2<TH2F> (hname, htitle, hist_fdcs3d_thetabins, -180, 180, hist_fdcs3d_perpbins, 0, 180, folder,"Phi e2", "Theta Plane");

			hname = "P_rec_"; hname += i; hname += j;
			htitle = "Recoil ion momentum, Scat "; htitle = htitle + i + ", En2 " + j;
			fP_recoil[i][j] = MakeH1<TH1F> (hname, htitle, hist_recoil_bins, 0, hist_recoil_max, folder);

			hname = "Pxy_rec_"; hname += i; hname += j;
			htitle = "Transverse recoil momentum, Scat "; htitle = htitle + i + ", En2 " + j;
			fPxy_recoil[i][j] = MakeH2<TH2F> (hname, htitle, hist_recoil_bins, hist_recoil_min, hist_recoil_max, hist_recoil_bins, hist_recoil_min, hist_recoil_max, folder, "recoil Px", "recoil Py");

			hname = "Pxz_rec_"; hname += i; hname += j;
			htitle = "Scattering plane recoil momentum, Scat "; htitle = htitle + i + ", En2 " + j;
			fPxz_recoil[i][j] = MakeH2<TH2F> (hname, htitle, hist_recoil_bins, hist_recoil_min, hist_recoil_max, hist_recoil_bins, hist_recoil_min, hist_recoil_max, folder, "recoil Pz", "recoil Px");

			hname = "Pyz_rec_"; hname += i; hname += j;
			htitle = "Perpendicular plane recoil momentum, Scat "; htitle = htitle + i + ", En2 " + j;
			fPyz_recoil[i][j] = MakeH2<TH2F> (hname, htitle, hist_recoil_bins, hist_recoil_min, hist_recoil_max, hist_recoil_bins, hist_recoil_min, hist_recoil_max, folder, "recoil Pz", "recoil Py");

			hname = "Pxy_rkick_"; hname += i; hname += j;
			htitle = "Transverse recoil momentum kick, Scat "; htitle = htitle + i + ", En2 " + j;
			fPxy_kick[i][j] = MakeH2<TH2F> (hname, htitle, hist_kick_bins, hist_kick_min, hist_kick_max, hist_kick_bins, hist_kick_min, hist_kick_max, folder, "recoil Px", "recoil Py");

			hname = "Pxz_rkick_"; hname += i; hname += j;
			htitle = "Scattering plane recoil momentum kick, Scat "; htitle = htitle + i + ", En2 " + j;
			fPxz_kick[i][j] = MakeH2<TH2F> (hname, htitle, hist_kick_bins, hist_kick_min, hist_kick_max, hist_kick_bins, hist_kick_min, hist_kick_max, folder, "recoil Pz", "recoil Px");

			hname = "Pyz_rkick_"; hname += i; hname += j;
			htitle = "Perpendicular plane recoil momentum kick, Scat "; htitle = htitle + i + ", En2 " + j;
			fPyz_kick[i][j] = MakeH2<TH2F> (hname, htitle, hist_kick_bins, hist_kick_min, hist_kick_max, hist_kick_bins, hist_kick_min, hist_kick_max, folder, "recoil Pz", "recoil Py");

			hname = "Psi_"; hname += i; hname += j;
			htitle = "Angle between electron-electron plane and projectile, Scat "; htitle = htitle + i + ", En2 " + j;
			fPsi[i][j] = MakeH1<TH1F> (hname, htitle, hist_ktheta_bins, hist_ktheta_min, hist_ktheta_max, folder);

			// Spectra for differen psi angles:
			folder = basefolder + "/CS/S" + i + "/E" + j + "/psi";
			fFdcs_psi[i][j] = std::vector<TH1F*> (mNumPsi);
			for (k=0; k<mNumPsi; k++)
			{
				hname = "Psi"; hname += k; hname += "_"; hname += i; hname += j;
				htitle = "Fdcs in plane determined by psi "; htitle = htitle + k + ", Scat " + i + ", En2 " + j;
				fFdcs_psi[i][j][k] = MakeH1<TH1F> (hname, htitle, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder);
			}
		}
	}

	// other histograms
	folder = basefolder + "/other";
	fKarte   = MakeH2<TH2F> ("Karte", "Energy e2 vs. momentum transfer", hist_kk_bins, hist_kk_min, hist_kk_max, hist_en2_bins, hist_en2_min, hist_en2_max, folder, "|q|", "En e2");
	fFDCSall = MakeH3<TH3F> ("FDCSall", " ", hist_scat_bins, hist_scat_min, hist_scat_max, hist_en2_bins, hist_en2_min, hist_en2_max, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder, "scat. angle [deg.]", "E_e2 [eV]", "theta_e2 [deg.]");
	
	fPxy_estreu = MakeH2<TH2F> ("Pxy_estreu", "Transverse electron momenta", hist_pzr_zbins, hist_pzr_zmin, hist_pzr_zmax, hist_pzr_zbins, hist_pzr_zmin, hist_pzr_zmax, folder, "Px e2", "Py e2");
	fPzr_estreu = MakeH2<TH2F> ("Pzr_estreu", "Electron Momenta - scattering-plane", hist_pzr_zbins, hist_pzr_zmin, hist_pzr_zmax, 2*hist_pzr_rbins, -hist_pzr_rmax, hist_pzr_rmax , folder, "Pz e2", "Px e2");
	fPzr_eperp = MakeH2<TH2F> ("Pzr_eperp", "Electron Momenta - perpendicular-plane", hist_pzr_zbins, hist_pzr_zmin, hist_pzr_zmax, 2*hist_pzr_rbins, -hist_pzr_rmax, hist_pzr_rmax , folder, "Pz e2", "Px e2");
	fPzr_overl = MakeH2<TH2F> ("Pzr_overl", "Electron Momenta - overlayed", hist_pzr_zbins, hist_pzr_zmin, hist_pzr_zmax, hist_pzr_rbins, hist_pzr_rmin, hist_pzr_rmax, folder, "Pz e2", "Pr e2");
	fKk = MakeH1<TH1F> ("Kk", "|q|", hist_kk_bins, hist_kk_min, hist_kk_max, folder);
	fPhi_k   = MakeH1<TH1F> ("Phi_k", "Azimuthal-angle momentum-transfer",360,0,360, folder);
	fScat = MakeH1<TH1F> ("Scat", "Scattering angle", hist_scat_bins, hist_scat_min, hist_scat_max, folder , "Scattering angle e1 [deg.]");
	fScatPzion = MakeH2<TH2F> ("ScatPzion" , "Scattering angle projectile vs. ion longitudinal momentum" , "fdcs_hist_scat_bins", "fdcs_hist_scat_min", "fdcs_hist_scat_max" , "fdcs_hist_ion_bins" , "fdcs_hist_ion_min" , "fdcs_hist_ion_max" , folder , "Scattering angle e1 [deg.]", "Pz ion [a.u.]" );

	fEn_e = std::vector<TH1F*> (mNumElec);

	fEn_e[0] = MakeH1<TH1F> ("Ene_e1", "Energy first electron", hist_en1_bins, hist_en1_min, hist_en1_max, folder);
	fEn_e[1] = MakeH1<TH1F> ("Ene_e2", "Energy second electron", hist_en2_bins, hist_en2_min, hist_en2_max, folder);
	fScatE2 = MakeH2<TH2F> ("Scat_Ene_e2", "Energy e2 vs. scattering angle", hist_scat_bins, hist_scat_min, hist_scat_max, hist_en2_bins, hist_en2_min, hist_en2_max, folder, "Scattering angle", "Energie e2");
	fscale = MakeH1<TH1F> ("scale_app", "applied scale factors",8,-0.5,7.5,folder,"scale factor No.");
	fCrossNorm = MakeH1<TH1F>("cross_norm_factor", "cross normalization factors",150,0,1.5,folder,"cross norm factor");
	fPsi_all = MakeH1<TH1F> ("Psi", "Angle between electron-electron plane and projectile", hist_ktheta_bins, hist_ktheta_min, hist_ktheta_max, folder);

	// special histograms
	folder = basefolder + "/special";
	fPerpEn_e = std::vector<TH1F*> (mNumElec);
	fPerpEn_e[0] = MakeH1<TH1F> ("PerpEn_e1", "Energy first electron - 90 degree emission", hist_en1_bins, hist_en1_min, hist_en1_max, folder);
	fPerpEn_e[1] = MakeH1<TH1F> ("PerpEn_e2", "Energy second electron - 90 degree emission", hist_en2_bins, hist_en2_min, hist_en1_max, folder);
	fNTheta = MakeH1<TH1F> ("NTheta_dist", "Theta distribution for elastic scattering", 360, 0, 180, folder);
	fNPhi = MakeH1<TH1F> ("NPhi_dist", "Phi distribution for elastic scattering", 720, 0, 360, folder);


	cout << "**** TRemiFdcsProc: Created Histograms" << endl;

	// ---------------------- //
	// Creation of conditions //
	// ---------------------- //

	// Condition array for second electron energy
	Double_t en2values[mNumEnE2+1];
	for (i=0; i<=mNumEnE2; i++)
		en2values[i]=0;
	fconar_en_e2 = MakeIncWinCondArray("c_en_e2", mNumEnE2, en2values, "Ene_e2", "Fdcs");

	// Condition array for scattering agle
	Double_t scatvalues[mNumScat+1];
	for (i=0; i<=mNumScat; i++)
		scatvalues[i]=0;
	fconar_th_e1 = MakeIncWinCondArray("c_th_e1", mNumScat, scatvalues, "Scat", "Fdcs");

	// condition array for psi angle
	Double_t psivalues[mNumScat+1];
	for (i=0; i<=mNumPsi; i++)
		psivalues[i]=0;
	fconar_psi = MakeIncWinCondArray("c_psi", mNumPsi, psivalues, "Psi_all", "Fdcs");

	// Poly condition array for overlaying of measurements
	Double_t xvalues[5]={-2,-2,4,4,-2};
	Double_t yvalues[5]={0,3,3,0,0};
	TCutG* cut = new TCutG ("initialcut", 5, xvalues, yvalues);
	fconar_polycut = MakePolyConArray("c_polycut", 4, cut, "Pzr_overl", "Fdcs");

	// Condition to select ion momentum for averaged analysis
	fcon_mom = MakeWinCon("c_IonMom", "Selecting ion momentum for Fdcs analysis", 0, 10, "", "Fdcs");

	cout << "**** TRemiFdcsProc: Created Conditions" << endl;

	//-------------------------//
	// Create momentum objects //
	//-------------------------//

	Pr = new TRemiPxyz (kTRUE);
	Pe = std::vector<TRemiPxyz*> (mNumElec);
	for (i=0; i<mNumElec; i++)
		Pe[i] = new TRemiPxyz (kTRUE);
	Po = new TRemiPxyz (0, 0, fParafdcs->P_Proj, kTRUE);
	Pq = new TRemiPxyz (kTRUE);
	mNormal = new TRemiPxyz (kTRUE);
	mNormalScat = new TRemiPxyz (0, 1, 0, kTRUE);
	mPkick = new TRemiPxyz (kTRUE);
	mRadiusE = std::vector<Double_t> (mNumElec);


	//--------------------------//
	//     Create pictures      //
	//--------------------------//
	fPzx_coplS = std::vector<TGo4Picture*> (mNumScat);
	fPic_copl_S = std::vector<TGo4Picture*> (mNumScat);
	fPic_perp_S = std::vector<TGo4Picture*> (mNumScat);
	fPic_norm_S = std::vector<TGo4Picture*> (mNumScat);
	fPic_norm_phi_S = std::vector<TGo4Picture*> (mNumScat);
	fPic_perp_all_S = std::vector<TGo4Picture*> (mNumScat);
	fPzx_coplE = std::vector<TGo4Picture*> (mNumEnE2);
	fPic_copl_E = std::vector<TGo4Picture*> (mNumEnE2);
	fPic_perp_E = std::vector<TGo4Picture*> (mNumEnE2);
	fPic_norm_E = std::vector<TGo4Picture*> (mNumEnE2);
	fPic_norm_phi_E = std::vector<TGo4Picture*> (mNumEnE2);
	fPic_perp_all_E = std::vector<TGo4Picture*> (mNumEnE2);
	arc = std::vector<TCrown*> (mNumEnE2);

	TF1* fa1[hist_fdcs_bins+2];
	Double_t ang_inc = (hist_fdcs_max-hist_fdcs_min)/Double_t(hist_fdcs_bins);
	TString line = "fa", line_name;

	for(Long_t m=0;m<=hist_fdcs_bins+1;m++) // the lines for each histogram
	{
		line_name = line + m;
		if(Double_t(m)*ang_inc<=90 || Double_t(m)*ang_inc>=270)
			fa1[m] = new TF1(line_name,"[0]*x",0,1.5);
		else fa1[m] = new TF1(line_name,"[0]*x",-1.5,0);
		fa1[m]->SetParameter(0, TMath::Tan(TMath::DegToRad()* Double_t(m)*ang_inc));
		fa1[m]->SetLineWidth(1);
	}

	// coplanar e2 momentum pictures for each scattering angle
	// with radial lines corresponding to the actual binning in
	// 1D fdcs plots
	// also comparrative pictures for fdcs per scattering angle and energy
	for(i=0;i<mNumScat;i++) // the pictures according to the scattering angles
	{
	  picname = "Pzx_S"; picname += i;
	  pictitle = "Coplanar momentum picture for scattering angle S"; pictitle += i;
	  fPzx_coplS[i] = MakePicture(picname, pictitle, "Fdcs/2D_copl", (mNumEnE2-1)/3+1, 3);

		picname = "Pcopl_S"; picname += i;
		pictitle = "Coplanar FDCS for scattering angle S"; pictitle +=i;
		fPic_copl_S[i] = MakePicture(picname, pictitle, "Fdcs/Copl", (mNumEnE2-1)/3+1, 3);

		picname = "Pperp_S"; picname += i;
		pictitle = "Perpendicular FDCS for scattering angle S"; pictitle +=i;
		fPic_perp_S[i] = MakePicture(picname, pictitle, "Fdcs/Perp", (mNumEnE2-1)/3+1, 3);

		picname = "Pnorm_S"; picname += i;
		pictitle = "Normal FDCS for scattering angle S"; pictitle +=i;
		fPic_norm_S[i] = MakePicture(picname, pictitle, "Fdcs/Norm/Lab", (mNumEnE2-1)/3+1, 3);

		picname = "Pnorm_phi_S"; picname += i;
		pictitle = "Phi angle for scattering angle S"; pictitle +=i;
		fPic_norm_phi_S[i] = MakePicture(picname, pictitle, "Fdcs/Norm/ee", (mNumEnE2-1)/3+1, 3);

		picname = "Pperp_all_S"; picname += i;
		pictitle = "Perp map for scattering angle S"; pictitle +=i;
		fPic_perp_all_S[i] = MakePicture(picname, pictitle, "Fdcs/Norm/map", (mNumEnE2-1)/3+1, 3);

		for(j=0; j<mNumEnE2; j++) // the slots per picture according to the energy conditions of e2
		{
			AddHistToPicture(fPe_copl[i][j], fPzx_coplS[i], j/3, j%3);
			AddHistToPicture(fFdcs[i][j], fPic_copl_S[i], j/3, j%3);
			AddHistToPicture(fPerp[i][j], fPic_perp_S[i], j/3, j%3);
			AddHistToPicture(fNorm[i][j], fPic_norm_S[i], j/3, j%3);
			AddHistToPicture(fNormPhi[i][j], fPic_norm_phi_S[i], j/3, j%3);
			AddHistToPicture(fPe_plane[i][j], fPic_perp_all_S[i], j/3, j%3);
			for(Int_t m=0;m<=hist_fdcs_bins+1;m++) // the lines for each histogram
			{
				TF1* temp = new TF1();
				*temp = *fa1[m];
				fPzx_coplS[i]->Pic(j/3,j%3)->AddSpecialObject(temp,"same");
			}
		}
	}

	for(i=0;i<mNumEnE2;i++)
	{
		picname = "Pzx_E"; picname += i;
	  pictitle = "Coplanar momentum picture for ejection energy"; pictitle += i;
	  fPzx_coplE[i] = MakePicture(picname, pictitle, "Fdcs/2D_copl", (mNumScat-1)/3+1, 3);
		
		picname = "Pcopl_E"; picname += i;
		pictitle = "Coplanar FDCS for ejection energy E"; pictitle +=i;
		fPic_copl_E[i] = MakePicture(picname, pictitle, "Fdcs/Copl", (mNumScat-1)/3+1, 3);

		picname = "Pperp_E"; picname += i;
		pictitle = "Perpendicular FDCS for ejection energy E"; pictitle +=i;
		fPic_perp_E[i] = MakePicture(picname, pictitle, "Fdcs/Perp", (mNumScat-1)/3+1, 3);

		picname = "Pnorm_E"; picname += i;
		pictitle = "Normal FDCS for ejection energy E"; pictitle +=i;
		fPic_norm_E[i] = MakePicture(picname, pictitle, "Fdcs/Norm/Lab", (mNumScat-1)/3+1, 3);

		picname = "Pnorm_phi_E"; picname += i;
		pictitle = "Phi angle for ejection energy E"; pictitle +=i;
		fPic_norm_phi_E[i] = MakePicture(picname, pictitle, "Fdcs/Norm/ee", (mNumScat-1)/3+1, 3);

		picname = "Pperp_all_E"; picname += i;
		pictitle = "Perp map for ejection energy E"; pictitle +=i;
		fPic_perp_all_E[i] = MakePicture(picname, pictitle, "Fdcs/Norm/map", (mNumEnE2-1)/3+1, 3);

		for(j=0;j<mNumScat;j++)
		{
			AddHistToPicture(fPe_copl[j][i], fPzx_coplE[i], j/3, j%3);
			AddHistToPicture(fFdcs[j][i], fPic_copl_E[i], j/3, j%3);
			AddHistToPicture(fPerp[j][i], fPic_perp_E[i], j/3, j%3);
			AddHistToPicture(fNorm[j][i], fPic_norm_E[i], j/3, j%3);
			AddHistToPicture(fNormPhi[j][i], fPic_norm_phi_E[i], j/3, j%3);
			AddHistToPicture(fPe_plane[j][i], fPic_perp_all_E[i], j/3, j%3);
			for(Int_t m=0;m<=hist_fdcs_bins+1;m++) // the lines for each histogram
			{
				TF1* temp = new TF1();
				*temp = *fa1[m];
				fPzx_coplE[i]->Pic(j/3,j%3)->AddSpecialObject(temp,"same");
				fFdcs[j][i]->SetFillColor(46);
				fPerp[j][i]->SetFillColor(38);
				fNorm[j][i]->SetFillColor(29);
			}
		}
	}


	// momentum space overlay with energy e2 conditions
	// displayed as arcs
	fPzrTotPic = MakePicture("Pzr_overlay_e2","Pzr overlay with en_e2 conditions","Fdcs",1,1);
	AddHistToPicture(fPzr_estreu, fPzrTotPic, 0, 0);
	ClearPicture(fPzrTotPic,0,0);
	for(i=mNumEnE2-1;i>=0;i--)
	{
		arc[i] = new TCrown(0,0,0.27*sqrt(fconar_en_e2->At(i)->GetXLow()),0.27*sqrt(fconar_en_e2->At(i)->GetXUp()),0,360);
		arc[i]->SetFillStyle(3002);
		arc[i]->SetFillColor(2+i);
		arc[i]->SetLineStyle(1);
		fPzrTotPic->Pic(0,0)->AddSpecialObject(arc[i]);
	}
	cout << "**** TRemiFdcsProc: Created Pictures" << endl;


	//----------------------//
	// Create other objects //
	//----------------------//

	// Object for scaling
	if (mUseScale)
		fScaleCuts = new TRemiFdcsProcScale (fConfigFile);

	// Object for oriented molecules
	if (mUseAligned)
		fAligned = new TRemiFdcsProcAlign (fConfigFile);
	
	// Object for oriented molecules
	if (mUseCoulomb)
		fCoulomb = new TRemiFdcsProcCoulomb (fConfigFile);
	
	// Object for oriented molecules
	if (mUseRndm)
		fRndm = new TRemiFdcsProcRandom (fConfigFile);

	scat_width = std::vector<Double_t> (mNumScat);
	energy_width = std::vector<Double_t> (mNumEnE2);
}

TRemiFdcsProc::TRemiFdcsProc()
: TGo4EventProcessor("RemiFdcsProc"),fInput(0)
{
}

TRemiFdcsProc::~TRemiFdcsProc()
{
}

/**
* \brief Check Event Class
*/
Bool_t TRemiFdcsProc::CheckEventClass(TClass* fl)
{
		return fl->InheritsFrom(TRemiFdcsEvent::Class());
}

/**
 * \brief Event processor
 *
 * This functions is called once for every event
 */
Bool_t TRemiFdcsProc::BuildEvent(TGo4EventElement* dest)
{

	fInput  = (TRemiCalcEvent*) GetInputEvent();
	fInput->CheckSizes(mNumElec, mNumIon);
	Bool_t valid = 0;

	if (fInput->IsValid())
	{
		Int_t i,k,l;
		Int_t theta_ang;
		Bool_t valid_inp = kTRUE;
		Double_t scat_angle, cross_norm;

		//-----------------//
		// Get input event //
		//-----------------//

		// electrons
		for(i=0; i<mNumElec; i++)
		{
			Pe[i]->SetXYZ (fInput->fiPxe[i], fInput->fiPye[i], fInput->fiPze[i]);
			Pe[i]->SetEnabled (fInput->fiFlage[i]);
			mRadiusE[i] = fInput->fiRe[i];
			valid_inp *= Pe[i]->Enabled();
		}
		// sort electrons according to their momentum
		sort (Pe.begin(), Pe.end());

		// ion
		Pr->SetXYZ(fInput->fiPxr[0], fInput->fiPyr[0], fInput->fiPzr[0]);
		Pr->SetEnabled(fInput->fiFlagr[0]);
		
		// if active checks for isotropic distribution
		// NOTE: this routine overwrites all input events
		if(mUseRndm)
			fRndm->RandomizeEvent(Pe);

		//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
		//                calculate FDCS                           //
		//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

		if(valid_inp && Pr->Enabled())   // only take tripple-coincidences
		{
			// calculate momentum transfer: q = p_o - p_1
			*Pq = *Po - *Pe[0];
			
			// routine for coulomb explosion with 1 electron and 1 ion
			if(mUseCoulomb && mNumElec==1)
				fCoulomb->AnalyseEvent(Pr, Pe[0], Pq, fParafdcs);
			
		// Check for the polygon conditions to overlay certain measurements. Setting the parameter fParafdcs->polycon[i] determines the behaviour for the condition i (where i is 0, 1, 2, 3).
		// 0 will ignore the condition
		// 1 will test the event for this condition
		// -1 will test the event for this condition and negate the result
			if ( (( (fParafdcs->polycon[0]==0) || ( (fParafdcs->polycon[0]>0) && ((fconar_polycut->At(0))->Test(Pe[1]->Z(),Pe[1]->Rho())) ) || ( (fParafdcs->polycon[0]<0) && (!(fconar_polycut->At(0))->Test(Pe[1]->Z(),Pe[1]->Rho())) ) )
				&& ( (fParafdcs->polycon[1]==0) || ( (fParafdcs->polycon[1]>0) && ((fconar_polycut->At(1))->Test(Pe[1]->Z(),Pe[1]->Rho())) ) || ( (fParafdcs->polycon[1]<0) && (!(fconar_polycut->At(1))->Test(Pe[1]->Z(),Pe[1]->Rho())) ) )
				&& ( (fParafdcs->polycon[2]==0) || ( (fParafdcs->polycon[2]>0) && ((fconar_polycut->At(2))->Test(Pe[1]->Z(),Pe[1]->Rho())) ) || ( (fParafdcs->polycon[2]<0) && (!(fconar_polycut->At(2))->Test(Pe[1]->Z(),Pe[1]->Rho())) ) )
				&& ( (fParafdcs->polycon[3]==0) || ( (fParafdcs->polycon[3]>0) && ((fconar_polycut->At(3))->Test(Pe[1]->Z(),Pe[1]->Rho())) ) || ( (fParafdcs->polycon[3]<0) && (!(fconar_polycut->At(3))->Test(Pe[1]->Z(),Pe[1]->Rho())) ) )) && mNumElec>1)
			{

				// Fill Scale histograms if used
				if (mUseScale)
					fScaleCuts->FillScaleHistograms(Pe[1]);


				Double_t scale_current; // Current scale factor to apply for this event

			// Choose scale factor. The if statements are arranged in a logical tree so that for each event only three Test calls to the polygon conditions are made.
			// If no polygon condition is active only scale_default will be applied
			if( !((fParafdcs->polycon[0]==0) && (fParafdcs->polycon[1]==0)  && (fParafdcs->polycon[2]==0) && (fParafdcs->polycon[3]==0)) )
			{
				if ( (fconar_polycut->At(1))->Test(Pe[1]->Z(), Pe[1]->Rho()) )
				{
					if ( (fconar_polycut->At(2))->Test(Pe[1]->Z(), Pe[1]->Rho()) )
					{ // 1 true, 2 true
						if ( (fconar_polycut->At(3))->Test(Pe[1]->Z(), Pe[1]->Rho()) ){
							scale_current = fParafdcs->scale_123;
							fscale->Fill(7);
						}else{
							scale_current = fParafdcs->scale_12;
							fscale->Fill(4);
						}
					}
					else
					{ // 1 true, 2 false
						if ( (fconar_polycut->At(3))->Test(Pe[1]->Z(), Pe[1]->Rho()) ){
							scale_current = fParafdcs->scale_13;
							fscale->Fill(5);
						}else{
							scale_current = fParafdcs->scale_1;
							fscale->Fill(1);
						}
					}
				}
				else
				{
					if ( (fconar_polycut->At(2))->Test(Pe[1]->Z(), Pe[1]->Rho()) )
					{ // 1 false, 2 true
						if ( (fconar_polycut->At(3))->Test(Pe[1]->Z(), Pe[1]->Rho()) ){
							scale_current = fParafdcs->scale_23;
							fscale->Fill(6);
						}else{
							scale_current = fParafdcs->scale_2;
							fscale->Fill(2);
						}
					}
					else
					{ // 1 false, 2 false
						if ( (fconar_polycut->At(3))->Test(Pe[1]->Z(), Pe[1]->Rho()) ){
							scale_current = fParafdcs->scale_3;
							fscale->Fill(3);
						}else{
							scale_current = fParafdcs->scale_default; // all false. This case should usually not happen if at least one of three conditions 1,2,3 has been applied through the fParafdcs->polycon parameters
							fscale->Fill(0);
						}
					}
				}
			}else{
				scale_current = fParafdcs->scale_default;
				fscale->Fill(0);
			}

			// -----------------------------
			// Elastic scattering simulation
			if(fParaElastic->useElastic){
				TRandom3 pre(0);
				Double_t NTheta=0, NPhi=0;
				if(((Float_t)pre.Rndm())<(fParaElastic->preOccur)){// enable elastic scattering before ionization
					for(i=0;i<mNumElec;i++){
						ElasticScattering(Pe[i],NTheta,NPhi);
					}
				}else ElasticScattering(Pe[0],NTheta,NPhi);
			}
			// -----------------------------

			fPhi_k->Fill(Pq->Phi(), scale_current);

			// Rotate all momentum-vectors in the scattering-plane-system. Now the azimuthal angle Phi of the momentum transfer becomes zero, making it 180 for the first electron
				Pr->RotateZ( -1*(Pq->Phi()) );
				Pe[1]->RotateZ( -1*(Pq->Phi()) );
				Pe[0]->RotateZ( -1*(Pq->Phi()) );
				*Pq = *Po - *Pe[0]; // re-calculate momentum transfer

			// Calculate collision kick to molecular ion
				*mPkick = (*Pq - *Pe[1])*.5; // WARNING: Here is a magic number! Mass ratio of 1/2 does only apply for special reactions

			// Calculate normal vector of electron-electron plane
				*mNormal = (*Pe[0]) % (*Pe[1]);
// 				Double_t psi = 90 - TMath::Abs(mNormal->Angle(*mNormalScat)-90);
				mNormal->RotateY(-90); // rotate normal vector in the frame where the normal vector of the scattering plane is in z direction
				Double_t psi = 90 - mNormal->PhiSym();
				
				// cross normalization routine:
				// every event is normalized to sin(scat_angle)
				if(fParafdcs->useCrossNorm)
				{
					scat_angle = TMath::Sin((Pe[0]->Theta())*TMath::DegToRad());
					if(scat_angle==0) scat_angle = 0.00001;
					scale_current /= scat_angle;
				}

			// Run analysis for aligned molecule
				if (mUseAligned)
					fAligned->AnalyseEvent(Pr, Pe[0], Pe[1], Pq, fParafdcs, scale_current);

			// Only proceed if momentum condition for the ion is fulfilled
				if (fcon_mom->Test(Pr->Length()))
				{

				// Fill some histograms
					fKarte->Fill(Pq->Length(), Pe[1]->Energy(), scale_current);
					fKk->Fill(Pq->Length(), scale_current);
					fScat->Fill(Pe[0]->Theta(), scale_current);
					fScatPzion->Fill(Pe[0]->Theta(), Pr->Z(), scale_current);
					fEn_e[0]->Fill(Pe[0]->Energy(), scale_current);
					fEn_e[1]->Fill(Pe[1]->Energy(), scale_current);
					// ----------------------------
					if( fabs(Pe[1]->Z()) < 0.03 ){
						fPerpEn_e[0]->Fill(Pe[0]->Energy(), scale_current);
						fPerpEn_e[1]->Fill(Pe[1]->Energy(), scale_current);
					}
					// ----------------------------
					fScatE2->Fill(Pe[0]->Theta(), Pe[1]->Energy(), scale_current);
					fPzr_overl->Fill(Pe[1]->Z(),Pe[1]->Rho(), scale_current);
					fPsi_all->Fill(psi, scale_current);
					// ----------------------------
					
					// get events only in scattering-plane
					if (Pe[1]->OutOfScatPlane() < fParafdcs->OutOfPlane)
					{
						fPzr_estreu->Fill(Pe[1]->Z(), Pe[1]->X(), scale_current);
						fPxy_estreu->Fill(Pe[1]->X(), Pe[1]->Y(), scale_current);
					}
					// get events only in perpendicular-plane
					Pe[1]->RotateZ(-90);
					if (Pe[1]->OutOfScatPlane() < fParafdcs->OutOfPlane)
					{
						fPzr_eperp->Fill(Pe[1]->Z(), Pe[1]->X(), scale_current);
					}
					Pe[1]->RotateZ(90);
					
					fFDCSall->Fill(Pe[0]->Theta(),Pe[1]->Energy(),Pe[1]->Theta2Pi(), scale_current);

					for(k=0;k<mNumScat;k++)   // go through conditions for scattering angles
						for(l=0;(l<mNumEnE2);l++)  // go through conditions for energies
							if((fconar_th_e1->At(k))->Test(Pe[0]->Theta()) && (fconar_en_e2->At(l))->Test(Pe[1]->Energy()))
							{
								if(fParafdcs->useCrossNorm)
								{
									// cross normalization routine:
									// every event is normalized to 
									// the widths of the scattering angle
									// and ejection energy conditions
									energy_width[l] = (fconar_en_e2->At(l))->GetXUp() - (fconar_en_e2->At(l))->GetXLow();
									if(energy_width[l]==0) energy_width[l]=1.;
									scat_width[k] = (fconar_th_e1->At(k))->GetXUp() - (fconar_th_e1->At(k))->GetXLow();
									if(scat_width[k]==0) scat_width[k]=1.;
									cross_norm = 1 / energy_width[l] / scat_width[k];
									scale_current *= cross_norm;
									fCrossNorm->Fill(scale_current);
								}
								// info histograms
								fPxy_recoil[k][l]->Fill(Pr->X(),Pr->Y(), scale_current);
								fPxz_recoil[k][l]->Fill(Pr->Z(),Pr->X(), scale_current);
								fPyz_recoil[k][l]->Fill(Pr->Z(),Pr->Y(), scale_current);
								fPxy_kick[k][l]->Fill(mPkick->X(),mPkick->Y(), scale_current);
								fPxz_kick[k][l]->Fill(mPkick->Z(),mPkick->X(), scale_current);
								fPyz_kick[k][l]->Fill(mPkick->Z(),mPkick->Y(), scale_current);
								fP_recoil[k][l]->Fill(Pr->Length(), scale_current);
								fQmag[k][l]->Fill(Pq->Length(), scale_current);
								fQtheta[k][l]->Fill(Pq->Theta(), scale_current);
								fPsi[k][l]->Fill(psi, scale_current);

							// coplanar FDCS
								if (Pe[1]->OutOfScatPlane() < fParafdcs->OutOfPlane)
								{
									fFdcs[k][l]->Fill(Pe[1]->Theta2Pi(), scale_current);
									fPe_copl[k][l]->Fill(Pe[1]->Z(), Pe[1]->X(), scale_current);
								}

							// FDCS in perp plane
								Pe[1]->RotateZ(-90);
								if (Pe[1]->OutOfScatPlane() < fParafdcs->OutOfPlane)
									fPerp[k][l]->Fill(Pe[1]->Theta2Pi(), scale_current);
								for(theta_ang=0;theta_ang<=180;theta_ang+=theta_inc)
								{
									if (Pe[1]->OutOfScatPlane() < theta_inc)
									{
										if (Pe[1]->Phi() > 180)
											fPe_plane[k][l]->Fill(Pe[1]->Theta2Pi()-360,theta_ang, scale_current);
										else
											fPe_plane[k][l]->Fill(Pe[1]->Theta2Pi(),theta_ang, scale_current);
									}
									Pe[1]->RotateX(-theta_inc);
								}
								Pe[1]->RotateX(180);
								Pe[1]->RotateZ(90);

							// normal plane cross section (plot phi angle if theta is close to 90 deg)
								if ( TMath::Abs(Pe[1]->ThetaSym() - 90) < fParafdcs->OutOfPlane )
								{
									fNorm[k][l]->Fill(Pe[1]->Phi(), scale_current);
									if (Pe[1]->Phi() > 180)
										fNormPhi[k][l]->Fill(Pe[1]->Phi()-180, scale_current);
									else
										fNormPhi[k][l]->Fill(Pe[1]->Phi()+180, scale_current);
								}

						  // plane normal to momentum transfer
								Pe[1]->RotateY(-1 * Pq->Theta());
								if (Pe[1]->ThetaSym() > (90 - fParafdcs->OutOfPlane) )
									fqNorm[k][l]->Fill(Pe[1]->Phi(), scale_current);
								Pe[1]->RotateZ(-90);
								if (Pe[1]->OutOfScatPlane() < fParafdcs->OutOfPlane)
									fqPerp[k][l]->Fill(Pe[1]->Theta2Pi(), scale_current);
								Pe[1]->RotateZ(90);
								Pe[1]->RotateY( Pq->Theta() );

							// fill 3D plot (The histograms have been designed to directly plot spherical data, i.e. each bin covers the same fraction of solid angle. Therefore we can feed the angles directly into the histograms and don't have to use Schulz's method
								f3dplot[k][l]->Fill(Pe[1]->Theta(), Pe[1]->Phi(), scale_current);
								f3dplotS[k][l]->Fill(Pe[1]->Theta(), Pe[1]->Phi(), scale_current);

							// for X Ren: Here we do the schulz method again
// 								Pe[1]->RotateZ(-90);
								Int_t phi_polar;
								for(Int_t ii=0; ii<180; ii+=10)
								{
									if(Pe[1]->OutOfScatPlane() < fParafdcs->OutOfPlane)
									{
// 										phi_polar=i-90;
										phi_polar=ii;
										// Check if momentum is in the "back side" of the sphere
										if (Pe[1]->X() < 0)
										{
											phi_polar=phi_polar+180;
										}
										f3dplotSchulz[k][l]->Fill(Pe[1]->Theta(), phi_polar, scale_current);

									}
									Pe[1]->RotateZ(10);
								}//for(i=0;i<180;i=i+10)
								//Rotate back to initial position
								Pe[1]->RotateZ(180);

							// fill FDCS for psi geometries
// 								for (i=0; i<mNumPsi; i++) // go through Psi angle conditions
// 									if ((fconar_psi->At(i))->Test(psi))
// 								{
// 									fFdcs_psi[k][l][i]->Fill(Pe[1]->Theta2Pi(), scale_current);
// 								}

							}
				}

			}//if(fcon_polycut->Test(Pz_e[1],Pr_e[1]))

			valid = kTRUE;       // events are not stored until kTRUE is set

		} // only take triple coincidences

	} //  if (fInput->IsValid())
	return valid;
} // Fdcs Processor

/**
 * \brief Creates an elastic scattering angle by which an electron momentum vector is rotated
 */
void TRemiFdcsProc::ElasticScattering (TRemiPxyz* pvec, Double_t &NTheta, Double_t &NPhi)
{
	TRandom3 theta(0);
	TRandom3 phi(0);
	Float_t B=fParaElastic->strength;
	if(NTheta==0 || NPhi==0){ //whether NTheta or NPhi have been set before
		Double_t beta = (Float_t)theta.Rndm();
		NTheta = -B*TMath::Log(1-beta*(1-TMath::Exp(-180/B)));
		NPhi = 360*(Float_t)phi.Rndm();
		fNTheta->Fill(NTheta);
		fNPhi->Fill(NPhi);
	}
	Double_t PhiInit = pvec->Phi();
	Double_t ThetaInit = pvec->Theta();
	pvec->RotateZ(-1*PhiInit);	// Rotate into lab frame
	pvec->RotateY(-1*ThetaInit);// Rotate to z-axis
	pvec->RotateY(NTheta); 		// Add theta
	pvec->RotateZ(NPhi);		// Add phi
	pvec->RotateY(ThetaInit);	// Rotate back
	pvec->RotateZ(PhiInit);		// Rotate back
}
//----------------------------END OF GO4 SOURCE FILE ---------------------


//----------------------------END OF GO4 SOURCE FILE ---------------------

