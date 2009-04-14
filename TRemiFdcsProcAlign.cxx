#include "TRemiFdcsProcAlign.h"

#include "TRemiPxyz.h"
#include "TRemiFdcsParameter.h"

#include "TString.h"

/** 
 * \brief Default constructor
 */
TRemiFdcsProcAlign::TRemiFdcsProcAlign()
{
	ConfigFile *FdcsConfig = new ConfigFile ("Fdcs.conf");
	Init(FdcsConfig);
}

/**
 * \brief Constructor with a ConfigFile object being transmitted
 */
TRemiFdcsProcAlign::TRemiFdcsProcAlign(ConfigFile *FdcsConfig)
{
	Init(FdcsConfig);
}

/**
 * \brief Destructor
 */
TRemiFdcsProcAlign::~TRemiFdcsProcAlign()
{
}

/**
 * \brief Initialise member objects
 */
void TRemiFdcsProcAlign::Init (ConfigFile *FdcsConfig)
{
	//-----------------------//
	// Load member constants //
	//-----------------------//
	
	mNumEn2 = FdcsConfig->read ("align_num_energies_e2", 1);
	mNumScat = FdcsConfig->read ("align_num_scattering_angles", 1);
	mNumThetaM = FdcsConfig->read ("align_num_theta_mol", 1);
	mNumPhiM = FdcsConfig->read ("align_num_phi_mol", 1);
	
	//-----------------------------------//
	// Load constants for initialisation //
	//-----------------------------------//
	 
	Double_t hist_fdcs_min = FdcsConfig->read ("align_hist_fdcs_min", 0.);	// minimum angle in a FDCS histogram
	Double_t hist_fdcs_max = FdcsConfig->read ("align_hist_fdcs_max", 360.); // maximum angle in a FDCS histogram
	Int_t hist_fdcs_bins = FdcsConfig->read ("align_hist_fdcs_bins", 20); // number of bins in a FDCS histogram

	Double_t hist_fdcs3d_phimin = FdcsConfig->read ("align_hist_fdcs3d_phimin", 0.);	// minimum phi angle in a FDCS 3d histogram
	Double_t hist_fdcs3d_phimax = FdcsConfig->read ("align_hist_fdcs3d_phimax", 180.); // maximum phi angle in a FDCS 3d histogram
	Int_t hist_fdcs3d_phibins = FdcsConfig->read ("align_hist_fdcs3d_phibins", 18); // number of phi bins in a FDCS 3d histogram
	Double_t hist_fdcs3d_thetamin = FdcsConfig->read ("align_hist_fdcs3d_thetamin", 0.);	// minimum theta angle in a FDCS 3d histogram
	Double_t hist_fdcs3d_thetamax = FdcsConfig->read ("align_hist_fdcs3d_thetamax", 360.); // maximum theta angle in a FDCS 3d histogram
	Int_t hist_fdcs3d_thetabins = FdcsConfig->read ("align_hist_fdcs3d_thetabins", 36); // number of theta bins in a FDCS 3d histogram
	
	Double_t hist_scat_min = FdcsConfig->read ("align_hist_scat_min", 0.); // minimum scattering angle to plot
	Double_t hist_scat_max = FdcsConfig->read ("align_hist_scat_max", 45.); // maximum scattering angle to plot
	Int_t hist_scat_bins = FdcsConfig->read ("align_hist_scat_bins", 90); // number of bins in scattering angle histograms

	Double_t hist_en1_min = FdcsConfig->read ("align_hist_en1_min", 0.); // minimum first electron energy to plot
	Double_t hist_en1_max = FdcsConfig->read ("align_hist_en1_max", 200.); // maximum first electron energy to plot
	Int_t hist_en1_bins = FdcsConfig->read("align_hist_en1_bins", 50); // number of bins in first electron energy histograms
	
	Double_t hist_en2_min = FdcsConfig->read ("align_hist_en2_min", 0.); // minimum second electron energy to plot
	Double_t hist_en2_max = FdcsConfig->read ("align_hist_en2_max", 30.); // maximum second electron energy to plot
	Int_t hist_en2_bins = FdcsConfig->read ("align_hist_en2_bins", 60); // number of bins in second electron energy histograms

	Double_t hist_thetaM_min = FdcsConfig->read ("align_hist_thetaM_min", 0.); // minimum polar angle of mol. axis to plot
	Double_t hist_thetaM_max = FdcsConfig->read ("align_hist_thetaM_max", 90.); // maximum polar angle of mol. axis to plot
	Int_t hist_thetaM_bins = FdcsConfig->read ("align_hist_thetaM_bins", 90); // number of bins in polar angle of mol. axis histograms

	Double_t hist_phiM_min = FdcsConfig->read ("align_hist_phiM_min", 0.); // minimum azimuthal angle of mol. axis to plot
	Double_t hist_phiM_max = FdcsConfig->read ("align_hist_phiM_max", 180.); // maximum azimuthal angle of mol. axis to plot
	Int_t hist_phiM_bins = FdcsConfig->read ("align_hist_phiM_bins", 90); // number of bins in azimuthal angle of mol. axis histograms
	
	Double_t hist_mom_max = FdcsConfig->read ("align_hist_mom_max", 10.); // Maximum absolute momentum value of fragment ion
	Int_t hist_mom_bins = FdcsConfig->read ("align_hist_mom_bins", 100); // number of bins for momentum value hist.
	
	mNumAlign = FdcsConfig->read ("align_num_alignments", 0);	// number of alignments of molecular axis

	//-------------------//
	// Create histograms //
	//-------------------//
	
	TString basefolder, folder, name, title, axisname;
	Long_t i, j, k, l; // loop variables, have to be Long_t because TString additions will fail with Int_t
	
	basefolder = "Fdcs/O"; folder = basefolder;
	fPhiM = MakeH1<TH1F> ("O_PhiM", "Azimuthal angle of mol. axis", hist_phiM_bins, hist_phiM_min, hist_phiM_max, folder);
	
	// Histograms averaged over all phi angles
	
	folder = basefolder + "/pav";
	fThetaM_pav = MakeSinusodialH1<TH1F> ("O_ThetaM_pav", "Polar angle of mol. axis for averaged PhiM", hist_thetaM_bins, hist_thetaM_min, hist_thetaM_max, folder);
	
	fThetaE1_pav = vector<TH1F*> (mNumThetaM);
	fEnE1_pav = vector<TH1F*> (mNumThetaM);
	fEnE2_pav = vector<TH1F*> (mNumThetaM);
	fCopl_pav = vector<vector<vector<TH1F*> > > (mNumThetaM);
	fPerp_pav = vector<vector<vector<TH1F*> > > (mNumThetaM);
	for (i=0; i<mNumThetaM; i++) // loop over theta angles of molecular axis
	{
		folder = basefolder + "/pav/T"; folder += i;
		
		name = "O_Scat_pav_"; name += i; 
		title = "Scattering angle for averaged PhiM, ThetaM condition "; title += i;
		fThetaE1_pav[i] = MakeSinusodialH1<TH1F> (name, title, hist_scat_bins, hist_scat_min, hist_scat_max, folder);
		
		name = "O_EnE1_pav_"; name += i;
		title = "First electron energy for averaged PhiM, ThetaM condition "; title += i;
		fEnE1_pav[i] = MakeH1<TH1F> (name, title, hist_en1_bins, hist_en1_min, hist_en1_max, folder);
		
		name = "O_EnE2_pav_"; name += i;
		title = "Second electron energy for averaged PhiM, ThetaM condition "; title += i;
		fEnE2_pav[i] = MakeH1<TH1F> (name, title, hist_en2_bins, hist_en2_min, hist_en2_max, folder);
		
		fCopl_pav[i] = vector<vector<TH1F*> > (mNumScat);
		fPerp_pav[i] = vector<vector<TH1F*> > (mNumScat);
		for (j=0; j<mNumScat; j++) // loop over scattering angles
		{
			fCopl_pav[i][j] = vector<TH1F*> (mNumEn2);
			fPerp_pav[i][j] = vector<TH1F*> (mNumEn2);
			for (k=0; k<mNumEn2; k++) // loop over second electron energies
			{
				folder = basefolder + "/pav/T" + i + "/S" + j + "/E" + k;
				name = "O_Copl_pav_"; name += i; name += j; name += k;
				title = "Coplanar CS for averaged PhiM, ThetaM "; title = title + i + ", Scat " + j + ", En2 " + k;
				fCopl_pav[i][j][k] = MakeH1<TH1F> (name, title, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder);
				
				name = "O_Perp_pav_"; name += i; name += j; name += k;
				title = "Perndicular CS for averaged PhiM, ThetaM "; title = title + i + ", Scat " + j + ", En2 " + k;
				fPerp_pav[i][j][k] = MakeH1<TH1F> (name, title, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder);
			}
		}
	}
	
	// Histograms distinguishing both phi and theta
	
	fThetaM = vector<TH1F*> (mNumPhiM);
	fEnE1 = vector< vector<TH1F*> > (mNumPhiM);
	fEnE2 = vector< vector<TH1F*> > (mNumPhiM);
	fThetaE1 = vector< vector<TH1F*> > (mNumPhiM);
	fCopl = vector< vector<vector<vector<TH1F*> > > > (mNumPhiM);
	fPerp = vector< vector<vector<vector<TH1F*> > > > (mNumPhiM);
	for (l=0; l<mNumPhiM; l++) // loop over phi angles of molecular axis
	{
		folder = basefolder + "/p" + l;
		name = "O_ThetaM_"; name += l;
		title = "Polar angle of mol. axis with PhiM "; title += l;
		fThetaM[l] = MakeSinusodialH1<TH1F> (name , title, hist_thetaM_bins, hist_thetaM_min, hist_thetaM_max, folder);
		
		fThetaE1[l] = vector<TH1F*> (mNumThetaM);
		fEnE1[l] = vector<TH1F*> (mNumThetaM);
		fEnE2[l] = vector<TH1F*> (mNumThetaM);
		fCopl[l] = vector<vector<vector<TH1F*> > > (mNumThetaM);
		fPerp[l] = vector<vector<vector<TH1F*> > > (mNumThetaM);
		for (i=0; i<mNumThetaM; i++) // loop over theta angles of molecular axis
		{
			folder = basefolder + "/p" + l + "/T" + i;
			
			name = "O_Scat_"; name += l; name += i; 
			title = "Scattering angle for PhiM "; title = title + l +", ThetaM " + i;
			fThetaE1[l][i] = MakeSinusodialH1<TH1F> (name, title, hist_scat_bins, hist_scat_min, hist_scat_max, folder);
			
			name = "O_EnE1_"; name += l; name += i;
			title = "First electron energy for PhiM "; title = title + l +", ThetaM " + i;
			fEnE1[l][i] = MakeH1<TH1F> (name, title, hist_en1_bins, hist_en1_min, hist_en1_max, folder);
			
			name = "O_EnE2_"; name += l; name += i;
			title = "Second electron energy for PhiM "; title = title + l +", ThetaM " + i;
			fEnE2[l][i] = MakeH1<TH1F> (name, title, hist_en2_bins, hist_en2_min, hist_en2_max, folder);
			
			fCopl[l][i] = vector<vector<TH1F*> > (mNumScat);
			fPerp[l][i] = vector<vector<TH1F*> > (mNumScat);
			for (j=0; j<mNumScat; j++) // loop over scattering angles
			{
				fCopl[l][i][j] = vector<TH1F*> (mNumEn2);
				fPerp[l][i][j] = vector<TH1F*> (mNumEn2);
				for (k=0; k<mNumEn2; k++) // loop over second electron energies
				{
					folder = basefolder + "/p" + l + "/T" + i + "/S" + j + "/E" + k;
					name = "O_Copl_"; name += l; name += i; name += j; name += k;
					title = "Coplanar CS for PhiM "; title = title + l + ", ThetaM " + i + ", Scat " + j + ", En2 " + k;
					fCopl[l][i][j][k] = MakeH1<TH1F> (name, title, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder, "Theta e2");
					
					name = "O_Perp_"; name += l; name += i; name += j; name += k;
					title = "Perndicular CS for PhiM "; title = title + l + ", ThetaM " + i + ", Scat " + j + ", En2 " + k;
					fPerp[l][i][j][k] = MakeH1<TH1F> (name, title, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder, "Theta e2");
				}
			}
		}
	}
	
	// Histograms for orientation of the molecule along one of the 3 axes
	
	fThetaE1_3A = vector<TH1F*> (mNumThetaM);
	fEnE1_3A = vector<TH1F*> (mNumThetaM);
	fEnE2_3A = vector<TH1F*> (mNumThetaM);
	fCopl_3A = vector<vector<vector<TH1F*> > > (mNumThetaM);
	fPerp_3A = vector<vector<vector<TH1F*> > > (mNumThetaM);
	for (i=0; i<3; i++) // loop over three cases
	{
		switch (i)
		{
			case 0 : axisname = "colinear molecule"; break;
			case 1 : axisname = "coplanar-perpendicular molecule"; break;
			case 2 : axisname = "fully perpendicular molecule"; break;
			default: break;
		}
		folder = basefolder + "/axes/"; folder += i;
		
		name = "O_Scat_3A_"; name += i; 
		title = "Scattering angle for " + axisname;
		fThetaE1_3A[i] = MakeSinusodialH1<TH1F> (name, title, hist_scat_bins, hist_scat_min, hist_scat_max, folder);
		
		name = "O_EnE1_3A_"; name += i;
		title = "First electron energy for " + axisname;
		fEnE1_3A[i] = MakeH1<TH1F> (name, title, hist_en1_bins, hist_en1_min, hist_en1_max, folder);
		
		name = "O_EnE2_3A_"; name += i;
		title = "Second electron energy " + axisname;
		fEnE2_3A[i] = MakeH1<TH1F> (name, title, hist_en2_bins, hist_en2_min, hist_en2_max, folder);
		
		fCopl_3A[i] = vector<vector<TH1F*> > (mNumScat);
		fPerp_3A[i] = vector<vector<TH1F*> > (mNumScat);
		for (j=0; j<mNumScat; j++) // loop over scattering angles
		{
			fCopl_3A[i][j] = vector<TH1F*> (mNumEn2);
			fPerp_3A[i][j] = vector<TH1F*> (mNumEn2);
			for (k=0; k<mNumEn2; k++) // loop over second electron energies
			{
				folder = basefolder + "/axes/" + i + "/S" + j + "/E" + k;
				name = "O_Copl_3A_"; name += i; name += j; name += k;
				title = "Coplanar CS for " + axisname + ", Scat " + j + ", En2 " + k;
				fCopl_3A[i][j][k] = MakeH1<TH1F> (name, title, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder);
				
				name = "O_Perp_3A_"; name += i; name += j; name += k;
				title = "Perpendicular CS for averaged PhiM, ThetaM "; title = title + i + ", Scat " + j + ", En2 " + k;
				fPerp_3A[i][j][k] = MakeH1<TH1F> (name, title, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder);
			}
		}
	}
	
	//--------------------------------------------------------------//
	// Histograms and constants for aligned molecular axis analysis //
	//--------------------------------------------------------------//
	if (mNumAlign>0)
	{
		TString fieldname, basename="align_";
		mAlignPhi = vector<Double_t> (mNumAlign);
		mAlignTheta = vector<Double_t> (mNumAlign);
		fCopl_Align = vector< vector< vector<TH1F*> > > (mNumAlign);
		fPerp_Align = vector< vector< vector<TH1F*> > > (mNumAlign);
		fNorm_Align = vector< vector< vector<TH1F*> > > (mNumAlign);
		f3dplot_Align = vector< vector< vector<TH2F*> > > (mNumAlign);
		for (i=0; i<mNumAlign; i++) // loop over alignments
		{
			// Read current phi an theta angle from config file
			fieldname = basename + "mol_phi_" + i;
			mAlignPhi[i] = FdcsConfig->read(fieldname.Data(), 0.);
			fieldname = basename + "mol_theta_" + i;
			mAlignTheta[i] = FdcsConfig->read(fieldname.Data(), 0.);
			
			// make histograms
			fCopl_Align[i] = vector< vector<TH1F*> > (mNumScat);
			fPerp_Align[i] = vector< vector<TH1F*> > (mNumScat);
			fNorm_Align[i] = vector< vector<TH1F*> > (mNumScat);
			f3dplot_Align[i] = vector< vector<TH2F*> > (mNumScat);
			for (j=0; j<mNumScat; j++)
			{
				fCopl_Align[i][j] = vector<TH1F*> (mNumEn2);
				fPerp_Align[i][j] = vector<TH1F*> (mNumEn2);
				fNorm_Align[i][j] = vector<TH1F*> (mNumEn2);
				f3dplot_Align[i][j] = vector<TH2F*> (mNumEn2);
				for (k=0; k<mNumEn2; k++)
				{
					folder = basefolder + "/align/" + i + "/S" + j + "/E" + k;
					
					name = "A_Copl_"; name+= i; name+= j; name+= k;
					title = "Coplanar Fdcs with phi_M="; title += mAlignPhi[i]; title += " theta_M="; title += mAlignTheta[i]; title = title + " Scat " + j + " En2 " + k;
					fCopl_Align[i][j][k] = MakeH1<TH1F> (name, title, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder);
					
					name = "A_Perp_"; name+= i; name+= j; name+= k;
					title = "Perpendicular plane Fdcs with phi_M="; title += mAlignPhi[i]; title += " theta_M="; title += mAlignTheta[i]; title = title + " Scat " + j + " En2 " + k;
					fPerp_Align[i][j][k] = MakeH1<TH1F> (name, title, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder);
					
					name = "A_Norm_"; name+= i; name+= j; name+= k;
					title = "Normal plane Fdcs with phi_M="; title += mAlignPhi[i]; title += " theta_M="; title += mAlignTheta[i]; title = title + " Scat " + j + " En2 " + k;
					fNorm_Align[i][j][k] = MakeH1<TH1F> (name, title, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder);
					
					name = "A_3D_"; name+= i; name+= j; name+= k;
					title = "3d Fdcs with phi_M="; title += mAlignPhi[i]; title += " theta_M="; title += mAlignTheta[i]; title = title + " Scat " + j + " En2 " + k;
					f3dplot_Align[i][j][k] = MakeSphericalH2<TH2F> (name, title, hist_fdcs3d_phibins, hist_fdcs3d_phimin, hist_fdcs3d_phimax, hist_fdcs3d_thetabins, hist_fdcs3d_thetamin, hist_fdcs3d_thetamax, folder, "Theta e2", "Phi e2");
					
				}
			}
		}
	}
	
	// additional histograms
	folder = basefolder;
	fMomM = MakeH1<TH1F> ("O_IonMom", "Momentum of the fragment ion", hist_mom_bins, 0, hist_mom_max, folder);
	
	cout << "**** TRemiFdcsProcAlign: Created Histograms" << endl;
	
	//-------------------//
	// Create conditions //
	//-------------------//
	
	Double_t thetaM_values[mNumThetaM+1];
	for (i=0; i<=mNumThetaM; i++)
		thetaM_values[i] = 0;
	fconar_theta_m = MakeIncWinCondArray("O_c_thetaM", mNumThetaM, thetaM_values, "O_ThetaM_pav", basefolder);
	
	Double_t phiM_values[mNumPhiM+1];
	for (i=0; i<=mNumPhiM; i++)
		phiM_values[i] = 0;
	fconar_phi_m = MakeIncWinCondArray("O_c_phiM", mNumPhiM, phiM_values, "O_PhiM", basefolder);
	
	Double_t scat_values[mNumScat+1];
	for (i=0; i<=mNumScat; i++)
		scat_values[i] = 0;
	fconar_scat = MakeIncWinCondArray("O_c_scat", mNumScat, scat_values, "Scat", basefolder);
	
	Double_t enE2_values[mNumEn2];
	for (i=0; i<=mNumEn2; i++)
		enE2_values[i] = 0;
	fconar_en_e2 = MakeIncWinCondArray("O_c_enE2", mNumEn2, enE2_values, "En_e2", basefolder);
	
	fcon_mom = MakeWinCond("O_c_IonMom", "Fragment ion momentum condition", 0, 10, "O_IonMom", folder);

	cout << "**** TRemiFdcsProcAlign: Created conditions" << endl;
}

/**
 * \brief Runs the analysis on an event with oriented molecule information
 * \param Mol Momentum information on a ionic fragment in the molecular frame
 * \param Pe1 First electron momentum vector
 * \param Pe2 Second electron momentum vector
 * \param ParaFdcs Parameter object of the Fdcs step
 * \param current_scale Current Fdcs scale factor for event
 */
void TRemiFdcsProcAlign::AnalyseEvent(TRemiPxyz *Mol, TRemiPxyz *Pe1, TRemiPxyz *Pe2, TRemiFdcsParameter *ParaFdcs, Float_t scale_current)
{
	Long_t i, j, k, l; 
	
	// fill ion momentum spectrum
	Double_t ion_mom = Mol->Length();
	fMomM->Fill(ion_mom, scale_current);
	
	// then only proceed, if momentum condition is fulfilled
	if (fcon_mom->Test(ion_mom))
	{
		
		// fill general spectra
		fPhiM->Fill(Mol->PhiSym(), scale_current);
		fThetaM_pav->Fill(Mol->ThetaSym(), scale_current);
		
		
		// Producing phiM-averaged spectra
		for (i=0; i<mNumThetaM; i++) // loop through Theta_M angle conditions
			if ( (fconar_theta_m->At(i))->Test(Mol->ThetaSym()) )
			{
				fEnE1_pav[i]->Fill(Pe1->Energy(), scale_current);
				fEnE2_pav[i]->Fill(Pe2->Energy(), scale_current);
				fThetaE1_pav[i]->Fill(Pe1->Theta(), scale_current);
				
				for (j=0; j<mNumScat; j++) // loop through Scattering angle conditions
					for (k=0; k<mNumEn2; k++) // loop through second electron energy conditions
						if ( (fconar_scat->At(j))->Test(Pe1->Theta()) && (fconar_en_e2->At(k))->Test(Pe2->Energy()) )
						{
							// coplanar cross section
							if (Pe2->OutOfScatPlane() < ParaFdcs->OutOfPlane)
								fCopl_pav[i][j][k]->Fill(Pe2->Theta2Pi(), scale_current);
							// perpendicular cross section (rotate second electron momentum, obtain cross section and rotate back)
							Pe2->RotateZ(90);
							if (Pe2->OutOfScatPlane() < ParaFdcs->OutOfPlane)
								fPerp_pav[i][j][k]->Fill(Pe2->Theta2Pi(), scale_current);
							Pe2->RotateZ(-90);
						}
			}
			
		// producing spectra depending on phiM and thetaM
		for (l=0; l<mNumPhiM; l++) // loop through Phi_M angle conditions
			if ( (fconar_phi_m->At(l))->Test(Mol->PhiSym()) )
			{
				fThetaM[l]->Fill(Mol->ThetaSym(), scale_current);
				
				for (i=0; i<mNumThetaM; i++) // loop through Theta_M angle conditions
					if ( (fconar_theta_m->At(i))->Test(Mol->ThetaSym()) )
				{
					fEnE1[l][i]->Fill(Pe1->Energy(), scale_current);
					fEnE2[l][i]->Fill(Pe2->Energy(), scale_current);
					fThetaE1[l][i]->Fill(Pe1->Theta(), scale_current);
				
					for (j=0; j<mNumScat; j++) // loop through Scattering angle conditions
						for (k=0; k<mNumEn2; k++) // loop through second electron energy conditions
							if ( (fconar_scat->At(j))->Test(Pe1->Theta()) && (fconar_en_e2->At(k))->Test(Pe2->Energy()) )
					{
							// coplanar cross section
						if (Pe2->OutOfScatPlane() < ParaFdcs->OutOfPlane)
							fCopl[l][i][j][k]->Fill(Pe2->Theta2Pi(), scale_current);
							// perpendicular cross section (rotate second electron momentum, obtain cross section and rotate back)
						Pe2->RotateZ(90);
						if (Pe2->OutOfScatPlane() < ParaFdcs->OutOfPlane)
							fPerp[l][i][j][k]->Fill(Pe2->Theta2Pi(), scale_current);
						Pe2->RotateZ(-90);
					}
				}
			}
			
		// producing spectra for special axes cases
		for (i=0; i<3; i++)
		{
			if (i == 1)
				Mol->RotateY(90); // generate coplanar-perpendicular situation
			else if (i == 2)
				Mol->RotateX(90); // generate fully perpendicular situation
			if (Mol->ThetaSym() < ParaFdcs->OrientedAxisTol)
			{
				fEnE1_3A[i]->Fill(Pe1->Energy(), scale_current);
				fEnE2_3A[i]->Fill(Pe2->Energy(), scale_current);
				fThetaE1_3A[i]->Fill(Pe1->Theta(), scale_current);
					
				for (j=0; j<mNumScat; j++) // loop through Scattering angle conditions
					for (k=0; k<mNumEn2; k++) // loop through second electron energy conditions
						if ( (fconar_scat->At(j))->Test(Pe1->Theta()) && (fconar_en_e2->At(k))->Test(Pe2->Energy()) )
				{
								// coplanar cross section
					if (Pe2->OutOfScatPlane() < ParaFdcs->OutOfPlane)
						fCopl_3A[i][j][k]->Fill(Pe2->Theta2Pi(), scale_current);
								// perpendicular cross section (rotate second electron momentum, obtain cross section and rotate back)
					Pe2->RotateZ(-90);
					if (Pe2->OutOfScatPlane() < ParaFdcs->OutOfPlane)
						fPerp_3A[i][j][k]->Fill(Pe2->Theta2Pi(), scale_current);
					Pe2->RotateZ(90);
				}
			}
			if (i == 1)
				Mol->RotateY(-90); // rotate back after coplanar-perpendicular situation
			else if (i == 2)
				Mol->RotateX(-90); // rotate back after fully perpendicular situation
		}
		
		// producing spectra for aligned casxes
		for (i=0; i<mNumAlign; i++)
		{
			// rotate coordinate system for molecule
			Mol->RotateZ(-mAlignPhi[i]);
			Mol->RotateY(-mAlignTheta[i]);
			
			if (Mol->ThetaSym() < ParaFdcs->OrientedAxisTol)
			{
					
				for (j=0; j<mNumScat; j++) // loop through Scattering angle conditions
					for (k=0; k<mNumEn2; k++) // loop through second electron energy conditions
						if ( (fconar_scat->At(j))->Test(Pe1->Theta()) && (fconar_en_e2->At(k))->Test(Pe2->Energy()) )
						{
							// coplanar cross section
							if (Pe2->OutOfScatPlane() < ParaFdcs->OutOfPlane)
								fCopl_Align[i][j][k]->Fill(Pe2->Theta2Pi(), scale_current);
							
							// perpendicular plane cross section (rotate second electron momentum, obtain cross section and rotate back)
							Pe2->RotateZ(-90);
							if (Pe2->OutOfScatPlane() < ParaFdcs->OutOfPlane)
								fPerp_Align[i][j][k]->Fill(Pe2->Theta2Pi(), scale_current);
							Pe2->RotateZ(90);
							
							// normal plane cross section (rotate second electron momentum, obtain cross section and rotate back)
							Pe2->RotateY(-90);
							Pe2->RotateZ(-90);
							if (Pe2->OutOfScatPlane() < ParaFdcs->OutOfPlane)
								fNorm_Align[i][j][k]->Fill(Pe2->Theta2Pi(), scale_current);
							Pe2->RotateZ(90);
							Pe2->RotateY(90);
							
							// 3d plot
							f3dplot_Align[i][j][k]->Fill(Pe2->Theta(), Pe2->Phi(), scale_current);
						}
			}
			
			// rotate molecule back into scattering plane system
			Mol->RotateY(mAlignTheta[i]);
			Mol->RotateZ(mAlignPhi[i]);
		}
	}
}

ClassImp(TRemiFdcsProcAlign);

