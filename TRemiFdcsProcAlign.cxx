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
	mNumThetaM = FdcsConfig->read ("align_num_phi_mol", 1);
	mNumTheta2 = FdcsConfig->read ("align_num_theta_e2", 1);
	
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
	Int_t hist_fdcs3d_smoothing = FdcsConfig->read ("align_hist_fdcs3d_smoothing", 0); 
	
	Double_t hist_scat_min = FdcsConfig->read ("align_hist_scat_min", 0.); // minimum scattering angle to plot
	Double_t hist_scat_max = FdcsConfig->read ("align_hist_scat_max", 45.); // maximum scattering angle to plot
	Int_t hist_scat_bins = FdcsConfig->read ("align_hist_scat_bins", 90); // number of bins in scattering angle histograms

	Double_t hist_en1_min = FdcsConfig->read ("align_hist_en1_min", 0.); // minimum first electron energy to plot
	Double_t hist_en1_max = FdcsConfig->read ("align_hist_en1_max", 200.); // maximum first electron energy to plot
	Int_t hist_en1_bins = FdcsConfig->read("align_hist_en1_bins", 50); // number of bins in first electron energy histograms
	
	Double_t hist_en2_min = FdcsConfig->read ("align_hist_en2_min", 0.); // minimum second electron energy to plot
	Double_t hist_en2_max = FdcsConfig->read ("align_hist_en2_max", 30.); // maximum second electron energy to plot
	Int_t hist_en2_bins = FdcsConfig->read ("align_hist_en2_bins", 60); // number of bins in second electron energy histograms

	Double_t hist_enI_min = FdcsConfig->read ("align_hist_enI_min", 0.); // minimum ion energy to plot
	Double_t hist_enI_max = FdcsConfig->read ("align_hist_enI_max", 1.); // maximum ion energy to plot
	Int_t hist_enI_bins = FdcsConfig->read ("align_hist_enI_bins", 60); // number of bins in ion energy histograms

	Double_t hist_thetaM_min = FdcsConfig->read ("align_hist_thetaM_min", 0.); // minimum polar angle of mol. axis to plot
	Double_t hist_thetaM_max = FdcsConfig->read ("align_hist_thetaM_max", 90.); // maximum polar angle of mol. axis to plot
	Int_t hist_thetaM_bins = FdcsConfig->read ("align_hist_thetaM_bins", 90); // number of bins in polar angle of mol. axis histograms

	Double_t hist_phiM_min = FdcsConfig->read ("align_hist_phiM_min", 0.); // minimum azimuthal angle of mol. axis to plot
	Double_t hist_phiM_max = FdcsConfig->read ("align_hist_phiM_max", 180.); // maximum azimuthal angle of mol. axis to plot
	Int_t hist_phiM_bins = FdcsConfig->read ("align_hist_phiM_bins", 90); // number of bins in azimuthal angle of mol. axis histograms
	
	Double_t hist_3d_thetaM_min = FdcsConfig->read ("align_3d_hist_thetaM_min", 0.); // minimum polar angle of mol. axis to plot in 3d plots
	Double_t hist_3d_thetaM_max = FdcsConfig->read ("align_3d_hist_thetaM_max", 180.); // maximum polar angle of mol. axis to plot in 3d plots
	Int_t hist_3d_thetaM_bins = FdcsConfig->read ("align_3d_hist_thetaM_bins", 16); // number of bins in polar angle of mol. axis histograms  in 3d plots

	Double_t hist_3d_phiM_min = FdcsConfig->read ("align_3d_hist_phiM_min", 0.); // minimum azimuthal angle of mol. axis to plot in 3d plots
	Double_t hist_3d_phiM_max = FdcsConfig->read ("align_3d_hist_phiM_max", 360.); // maximum azimuthal angle of mol. axis to plot in 3d plots
	Int_t hist_3d_phiM_bins = FdcsConfig->read ("align_3d_hist_phiM_bins", 30); // number of bins in azimuthal angle of mol. axis histograms in 3d plots
	
	
	Double_t hist_mom_min = FdcsConfig->read ("align_hist_mom_min", 0.); // Minimum absolute momentum value of fragment ion
	Double_t hist_mom_max = FdcsConfig->read ("align_hist_mom_max", 10.); // Maximum absolute momentum value of fragment ion
	Int_t hist_mom_bins = FdcsConfig->read ("align_hist_mom_bins", 100); // number of bins for momentum value hist.
	
	mNumAlign = FdcsConfig->read ("align_num_alignments", 0);	// number of alignments of molecular axis

	mNumOrien = FdcsConfig->read ("orien_num_orientations", 0);	// number of orientations of molecular axis
	
	mIonMass = 1836 * FdcsConfig->read("align_ion_mass_amu", 1);	// mass of the ion

	//-------------------//
	// Create histograms //
	//-------------------//
	
	TString basefolder, folder, name, title, axisname;
	Long_t i, j, k; // loop variables, have to be Long_t because TString additions will fail with Int_t
	
	basefolder = "Fdcs/O"; 
	
	// Histograms averaged over all phi angles
	
	folder = basefolder + "/pav";
	fThetaM_pav = MakeSinusodialH1<TH1F> ("O_ThetaM_pav", "Polar angle of mol. axis for averaged PhiM", hist_thetaM_bins, hist_thetaM_min, hist_thetaM_max, folder);
	
	fThetaE1_pav = std::vector<TH1F*> (mNumThetaM);
	fEnE1_pav = std::vector<TH1F*> (mNumThetaM);
	fEnE2_pav = std::vector<TH1F*> (mNumThetaM);
	fCopl_pav = std::vector<vector<vector<TH1F*> > > (mNumThetaM);
	fPerp_pav = std::vector<vector<vector<TH1F*> > > (mNumThetaM);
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
		
		fCopl_pav[i] = std::vector<vector<TH1F*> > (mNumScat);
		fPerp_pav[i] = std::vector<vector<TH1F*> > (mNumScat);
		for (j=0; j<mNumScat; j++) // loop over scattering angles
		{
			fCopl_pav[i][j] = std::vector<TH1F*> (mNumEn2);
			fPerp_pav[i][j] = std::vector<TH1F*> (mNumEn2);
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
	
	//-------------------------------------------------------------------//
	// Histograms for analysis of molecular axis depending on kinematics //
	//-------------------------------------------------------------------//
	folder = basefolder + "/mol";
	
	fMol_Theta_all = MakeSinusodialH1<TH1F> ("O_MolTheta", "Polar angle of molecular axis", hist_thetaM_bins, hist_thetaM_min, hist_thetaM_max, folder);
	fMol_Phi_all = MakeH1<TH1F> ("O_MolPhi", "Azimuthal angle of molecular axis", hist_phiM_bins, hist_phiM_min, hist_phiM_max, folder);
	fMol_all = MakeSphericalH2<TH2F> ("O_MolAxis", "Molecular axis", hist_3d_thetaM_bins, hist_3d_thetaM_min, hist_3d_thetaM_max, hist_3d_phiM_bins, hist_3d_phiM_min, hist_3d_phiM_max, folder, "Theta_M", "Phi_M");
	fMol_Qangle_all = MakeSinusodialH1<TH1F> ("O_Mol_Qangle", "Angle between molecular axis and q", hist_thetaM_bins, hist_thetaM_min, 2*hist_thetaM_max, folder);
	fMol_QangleSym_all = MakeSinusodialH1<TH1F> ("O_Mol_QangleS", "Angle between molecular axis and q", hist_thetaM_bins/2, hist_thetaM_min, hist_thetaM_max, folder);
	
	fMol_Theta_scat = std::vector<TH1F*> (mNumScat);
	fMol_Phi_scat = std::vector<TH1F*> (mNumScat);
	fMol_scat = std::vector<TH2F*> (mNumScat);
	fMol_Qangle_scat = std::vector<TH1F*> (mNumScat);
	fMol_QangleSym_scat = std::vector<TH1F*> (mNumScat);
	
	fMol_Theta2 = std::vector< std::vector< std::vector<TH2F*> > > (mNumScat);
	fMol_Theta = std::vector< std::vector<TH1F*> > (mNumScat);
	fMol_Phi = std::vector< std::vector<TH1F*> > (mNumScat);
	fMol = std::vector< std::vector<TH2F*> > (mNumScat);
	fMol_Qangle = std::vector< std::vector<TH1F*> > (mNumScat);
	fMol_QangleSym = std::vector< std::vector<TH1F*> > (mNumScat);
	for (j=0; j<mNumScat; j++) // loop over scattering angles
	{
		folder = basefolder + "/mol/S" + j;
			
		name = "O_MolTheta_"; name += j;
		title = "Polar angle of molecular axis for Scat "; title = title + j;
		fMol_Theta_scat[j] = MakeSinusodialH1<TH1F> (name, title, hist_thetaM_bins, hist_thetaM_min, hist_thetaM_max, folder);
					
		name = "O_MolPhi_"; name += j;
		title = "Azimuthal angle of molecular axis for Scat "; title = title + j;
		fMol_Phi_scat[j] = MakeH1<TH1F> (name, title, hist_phiM_bins, hist_phiM_min, hist_phiM_max, folder);
					
		name = "O_MolAxis_"; name += j;
		title = "Molecular axis for Scat "; title = title + j;
		fMol_scat[j] = MakeSphericalH2<TH2F> (name, title, hist_3d_thetaM_bins, hist_3d_thetaM_min, hist_3d_thetaM_max, hist_3d_phiM_bins, hist_3d_phiM_min, hist_3d_phiM_max, folder, "Theta_M", "Phi_M");
					
		name = "O_Mol_Qangle_"; name += j;
		title = "Angle between molecular axis and q for Scat "; title = title + j;
		fMol_Qangle_scat[j] = MakeSinusodialH1<TH1F> (name, title, hist_thetaM_bins, hist_thetaM_min, 2*hist_thetaM_max, folder);
		
		name = "O_Mol_QangleS_"; name += j;
		title = "Angle between molecular axis and q for Scat "; title = title + j;
		fMol_QangleSym_scat[j] = MakeSinusodialH1<TH1F> (name, title, hist_thetaM_bins/2, hist_thetaM_min, hist_thetaM_max, folder);
		
		fMol_Theta2[j] = std::vector< std::vector<TH2F*> > (mNumEn2);
		fMol_Theta[j] = std::vector<TH1F*> (mNumEn2);
		fMol_Phi[j] = std::vector<TH1F*> (mNumEn2);
		fMol[j] = std::vector<TH2F*> (mNumEn2);
		fMol_QangleSym[j] = std::vector<TH1F*> (mNumEn2);
		fMol_Qangle[j] = std::vector<TH1F*> (mNumEn2);
		for (k=0; k<mNumEn2; k++) // loop over second electron energies
		{
			folder = basefolder + "/mol/S" + j + "/E" + k;
			
			name = "O_MolTheta_"; name += j; name+= k;
			title = "Polar angle of molecular axis for Scat "; title = title + j + ", En2 " + k;
			fMol_Theta[j][k] = MakeSinusodialH1<TH1F> (name, title, hist_thetaM_bins, hist_thetaM_min, hist_thetaM_max, folder);
					
			name = "O_MolPhi_"; name += j; name+= k;
			title = "Azimuthal angle of molecular axis for Scat "; title = title + j + ", En2 " + k;
			fMol_Phi[j][k] = MakeH1<TH1F> (name, title, hist_phiM_bins, hist_phiM_min, hist_phiM_max, folder);
					
			name = "O_MolAxis_"; name += j; name+= k;
			title = "Molecular axis for Scat "; title = title + j + ", En2 " + k;
			fMol[j][k] = MakeSphericalH2<TH2F> (name, title, hist_3d_thetaM_bins, hist_3d_thetaM_min, hist_3d_thetaM_max, hist_3d_phiM_bins, hist_3d_phiM_min, hist_3d_phiM_max, folder, "Theta_M", "Phi_M");
					
			name = "O_Mol_Qangle_"; name += j; name+= k;
			title = "Angle between molecular axis and q for Scat "; title = title + j + ", En2 " + k;
			fMol_Qangle[j][k] = MakeSinusodialH1<TH1F> (name, title, hist_thetaM_bins, hist_thetaM_min, 2*hist_thetaM_max, folder);
							
			name = "O_Mol_QangleS_"; name += j; name+= k;
			title = "Angle between molecular axis and q for Scat "; title = title + j + ", En2 " + k;
			fMol_QangleSym[j][k] = MakeSinusodialH1<TH1F> (name, title, hist_thetaM_bins/2, hist_thetaM_min, hist_thetaM_max, folder);
			
			fMol_Theta2[j][k] = std::vector<TH2F*> (mNumTheta2);
			for (i=0; i<mNumTheta2; i++)
			{
				folder = basefolder + "/mol/S" + j + "/E" + k + "/2Th" + i;
				
				name = "O_Mol_" ; name += j; name += k; name += i;
				title = "Molecular axis for Scat "; title = title + j + ", En2 " + k + ", 2nd e theta " + i;
				fMol_Theta2[j][k][i] = MakeSphericalH2<TH2F>(name, title, hist_3d_thetaM_bins, hist_3d_thetaM_min, hist_3d_thetaM_max, hist_3d_phiM_bins, hist_3d_phiM_min, hist_3d_phiM_max, folder, "Theta_M", "Phi_M");
			}
		}
	}
	fMol_Theta_en = std::vector<TH1F*> (mNumEn2);
	fMol_Phi_en = std::vector<TH1F*> (mNumEn2);
	fMol_en = std::vector<TH2F*> (mNumEn2);
	fMol_Qangle_en = std::vector<TH1F*> (mNumEn2);
	fMol_QangleSym_en = std::vector<TH1F*> (mNumEn2);
	fTheta_en = std::vector<TH1F*> (mNumEn2);
	for (k=0; k<mNumEn2; k++) // loop over second electron energies
	{
		folder = basefolder + "/mol/E" + k;
			
		name = "O_MolTheta_E"; name+= k;
		title = "Polar angle of molecular axis for En2 "; title = title + k;
		fMol_Theta_en[k] = MakeSinusodialH1<TH1F> (name, title, hist_thetaM_bins, hist_thetaM_min, hist_thetaM_max, folder);
					
		name = "O_MolPhi_E"; name+= k;
		title = "Azimuthal angle of molecular axis for En2 "; title = title + k;
		fMol_Phi_en[k] = MakeH1<TH1F> (name, title, hist_phiM_bins, hist_phiM_min, hist_phiM_max, folder);
					
		name = "O_MolAxis_E"; name+= k;
		title = "Molecular axis for En2 "; title = title + k;
		fMol_en[k] = MakeSphericalH2<TH2F> (name, title, hist_3d_thetaM_bins, hist_3d_thetaM_min, hist_3d_thetaM_max, hist_3d_phiM_bins, hist_3d_phiM_min, hist_3d_phiM_max, folder, "Theta_M", "Phi_M");
					
		name = "O_Mol_Qangle_E"; name+= k;
		title = "Angle between molecular axis and q for En2 "; title = title + k;
		fMol_Qangle_en[k] = MakeSinusodialH1<TH1F> (name, title, hist_thetaM_bins, hist_thetaM_min, 2*hist_thetaM_max, folder);
						
		name = "O_Mol_QangleS_E"; name+= k;
		title = "Angle between molecular axis and q for En2 "; title = title + k;
		fMol_QangleSym_en[k] = MakeSinusodialH1<TH1F> (name, title, hist_thetaM_bins/2, hist_thetaM_min, hist_thetaM_max, folder);
		
		folder = basefolder + "/other";
		name = "Theta_e2_"; name += k;
		fTheta_en[k] = MakeSinusodialH1<TH1F> (name, "Theta", 100, 0, 180, folder);
	}

	
	//--------------------------------------------------------------//
	// Histograms and constants for aligned molecular axis analysis //
	//--------------------------------------------------------------//
	if (mNumAlign>0)
	{
		TString fieldname, basename="align_";
		mAlignPhi = std::vector<Double_t> (mNumAlign);
		mAlignTheta = std::vector<Double_t> (mNumAlign);
		fThetaE1_Align = std::vector<TH1F*> (mNumAlign);
		fEnE1_Align = std::vector<TH1F*> (mNumAlign);
		fEnE2_Align = std::vector<TH1F*> (mNumAlign);
		fEnI_EnE2_Align = std::vector<TH2F*> (mNumAlign);
		fThetaE1_En_Align = std::vector< std::vector<TH1F*> > (mNumAlign);
		fCopl_Align = std::vector< std::vector< std::vector<TH1F*> > > (mNumAlign);
		fPerp_Align = std::vector< std::vector< std::vector<TH1F*> > > (mNumAlign);
		fNorm_Align = std::vector< std::vector< std::vector<TH1F*> > > (mNumAlign);
		f3dplot_Align = std::vector< std::vector< std::vector<TH2F*> > > (mNumAlign);
		f3dplotSchulz_Align = std::vector< std::vector< std::vector<TH2F*> > > (mNumAlign);
		fThetaE1_qAlign = std::vector<TH1F*> (mNumAlign);
		fEnE1_qAlign = std::vector<TH1F*> (mNumAlign);
		fEnE2_qAlign = std::vector<TH1F*> (mNumAlign);
		fEnI_EnE2_qAlign = std::vector<TH2F*> (mNumAlign);
		fThetaE1_En_qAlign = std::vector< std::vector<TH1F*> > (mNumAlign);
		fCopl_qAlign = std::vector< std::vector< std::vector<TH1F*> > > (mNumAlign);
		fPerp_qAlign = std::vector< std::vector< std::vector<TH1F*> > > (mNumAlign);
		fNorm_qAlign = std::vector< std::vector< std::vector<TH1F*> > > (mNumAlign);
		f3dplot_qAlign = std::vector< std::vector< std::vector<TH2F*> > > (mNumAlign);
		f3dplotSchulz_qAlign = std::vector< std::vector< std::vector<TH2F*> > > (mNumAlign);
		for (i=0; i<mNumAlign; i++) // loop over alignments
		{
			// Read current phi an theta angle from config file
			fieldname = basename + "mol_phi_" + i;
			mAlignPhi[i] = FdcsConfig->read(fieldname.Data(), 0.);
			fieldname = basename + "mol_theta_" + i;
			mAlignTheta[i] = FdcsConfig->read(fieldname.Data(), 0.);
			
			// make histograms
			folder = basefolder + "/align/" + i + "/other";
			
			name = "A_Scat_"; name += i;
			title = "Scattering angle for phi_M="; title += mAlignPhi[i]; title += " theta_M="; title += mAlignTheta[i];
			fThetaE1_Align[i] = MakeSinusodialH1<TH1F> (name, title, hist_scat_bins, hist_scat_min, hist_scat_max, folder);
			
			name = "A_EnE1_"; name += i;
			title = "First electron energy for phi_M="; title += mAlignPhi[i]; title += " theta_M="; title += mAlignTheta[i];
			fEnE1_Align[i] = MakeH1<TH1F> (name, title, hist_en1_bins, hist_en1_min, hist_en1_max, folder);
			
			name = "A_EnE2_"; name += i;
			title = "Second electron energy for phi_M="; title += mAlignPhi[i]; title += " theta_M="; title += mAlignTheta[i];
			fEnE2_Align[i] = MakeH1<TH1F> (name, title, hist_en2_bins, hist_en2_min, hist_en2_max, folder);
			
			name = "A_EnI_EnE2_"; name += i;
			title = "Ion energy vs. second electron energy for phi_M="; title += mAlignPhi[i]; title += " theta_M="; title += mAlignTheta[i];
			fEnI_EnE2_Align[i] = MakeH2<TH2F> (name, title, hist_en2_bins, hist_en2_min, hist_en2_max, hist_enI_bins, hist_enI_min, hist_enI_max, folder, "Energy E2 [eV]", "Energy ion [eV]");
			
			folder = basefolder + "/qalign/" + i + "/other";
			
			name = "qA_Scat_"; name += i;
			title = "Scattering angle for phi_M="; title += mAlignPhi[i]; title += " theta_M="; title += mAlignTheta[i];
			fThetaE1_qAlign[i] = MakeSinusodialH1<TH1F> (name, title, hist_scat_bins, hist_scat_min, hist_scat_max, folder);
			
			name = "qA_EnE1_"; name += i;
			title = "First electron energy for phi_M="; title += mAlignPhi[i]; title += " theta_M="; title += mAlignTheta[i];
			fEnE1_qAlign[i] = MakeH1<TH1F> (name, title, hist_en1_bins, hist_en1_min, hist_en1_max, folder);
			
			name = "qA_EnE2_"; name += i;
			title = "Second electron energy for phi_M="; title += mAlignPhi[i]; title += " theta_M="; title += mAlignTheta[i];
			fEnE2_qAlign[i] = MakeH1<TH1F> (name, title, hist_en2_bins, hist_en2_min, hist_en2_max, folder);
			
			name = "qA_EnI_EnE2_"; name += i;
			title = "Ion energy vs. second electron energy for phi_M="; title += mAlignPhi[i]; title += " theta_M="; title += mAlignTheta[i];
			fEnI_EnE2_qAlign[i] = MakeH2<TH2F> (name, title, hist_en2_bins, hist_en2_min, hist_en2_max, hist_enI_bins, hist_enI_min, hist_enI_max, folder, "Energy E2 [eV]", "Energy ion [eV]");
			
			fThetaE1_En_Align[i] = std::vector<TH1F*> (mNumEn2);
			fThetaE1_En_qAlign[i] = std::vector<TH1F*> (mNumEn2);
			
			for (k=0; k<mNumEn2; k++) // Loop over energies
			{
				folder = basefolder + "/align/" + i + "/other/ScatE";
				
				name = "A_Scat_E"; name = name + k + "_" + i;
				title = "Scattering angle for phi_M="; title += mAlignPhi[i]; title += " theta_M="; title += mAlignTheta[i]; title = title + ", En e2 " + k;
				fThetaE1_En_Align[i][k] = MakeSinusodialH1<TH1F> (name, title, hist_scat_bins, hist_scat_min, hist_scat_max, folder);
				
				folder = basefolder + "/qalign/" + i + "/other/ScatE";
				
				name = "qA_Scat_E"; name += k; name += "_"; name += i;
				title = "Scattering angle for phi_M="; title += mAlignPhi[i]; title += " theta_M="; title += mAlignTheta[i]; title = title + ", En e2 " + k;
				fThetaE1_En_qAlign[i][k] = MakeSinusodialH1<TH1F> (name, title, hist_scat_bins, hist_scat_min, hist_scat_max, folder);
			}
			
			fCopl_Align[i] = std::vector< std::vector<TH1F*> > (mNumScat);
			fPerp_Align[i] = std::vector< std::vector<TH1F*> > (mNumScat);
			fNorm_Align[i] = std::vector< std::vector<TH1F*> > (mNumScat);
			f3dplot_Align[i] = std::vector< std::vector<TH2F*> > (mNumScat);
			f3dplotSchulz_Align[i] = std::vector< std::vector<TH2F*> > (mNumScat);
			fCopl_qAlign[i] = std::vector< std::vector<TH1F*> > (mNumScat);
			fPerp_qAlign[i] = std::vector< std::vector<TH1F*> > (mNumScat);
			fNorm_qAlign[i] = std::vector< std::vector<TH1F*> > (mNumScat);
			f3dplot_qAlign[i] = std::vector< std::vector<TH2F*> > (mNumScat);
			f3dplotSchulz_qAlign[i] = std::vector< std::vector<TH2F*> > (mNumScat);
			for (j=0; j<mNumScat; j++)
			{
				fCopl_Align[i][j] = std::vector<TH1F*> (mNumEn2);
				fPerp_Align[i][j] = std::vector<TH1F*> (mNumEn2);
				fNorm_Align[i][j] = std::vector<TH1F*> (mNumEn2);
				f3dplot_Align[i][j] = std::vector<TH2F*> (mNumEn2);
				f3dplotSchulz_Align[i][j] = std::vector<TH2F*> (mNumEn2);
				fCopl_qAlign[i][j] = std::vector<TH1F*> (mNumEn2);
				fPerp_qAlign[i][j] = std::vector<TH1F*> (mNumEn2);
				fNorm_qAlign[i][j] = std::vector<TH1F*> (mNumEn2);
				f3dplot_qAlign[i][j] = std::vector<TH2F*> (mNumEn2);
				f3dplotSchulz_qAlign[i][j] = std::vector<TH2F*> (mNumEn2);
				for (k=0; k<mNumEn2; k++)
				{
					folder = basefolder + "/align/" + i + "/S" + j + "/E" + k;
					
					name = "A_Copl_"; name+= i; name+= j; name+= k;
					title = "Coplanar Fdcs with phi_M="; title += mAlignPhi[i]; title += " theta_M="; title += mAlignTheta[i]; title = title + " Scat " + j + " En2 " + k;
					fCopl_Align[i][j][k] = MakeH1<TH1F> (name, title, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder, "Theta e2");
					
					name = "A_Perp_"; name+= i; name+= j; name+= k;
					title = "Perpendicular plane Fdcs with phi_M="; title += mAlignPhi[i]; title += " theta_M="; title += mAlignTheta[i]; title = title + " Scat " + j + " En2 " + k;
					fPerp_Align[i][j][k] = MakeH1<TH1F> (name, title, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder, "Theta e2");
					
					name = "A_Norm_"; name+= i; name+= j; name+= k;
					title = "Normal plane Fdcs with phi_M="; title += mAlignPhi[i]; title += " theta_M="; title += mAlignTheta[i]; title = title + " Scat " + j + " En2 " + k;
					fNorm_Align[i][j][k] = MakeH1<TH1F> (name, title, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder, "Phi e2");
					
					name = "A_3D_"; name+= i; name+= j; name+= k;
					title = "3d Fdcs with phi_M="; title += mAlignPhi[i]; title += " theta_M="; title += mAlignTheta[i]; title = title + " Scat " + j + " En2 " + k;
					f3dplot_Align[i][j][k] = MakeSphericalH2<TH2F> (name, title, hist_fdcs3d_phibins, hist_fdcs3d_phimin, hist_fdcs3d_phimax, hist_fdcs3d_thetabins, hist_fdcs3d_thetamin, hist_fdcs3d_thetamax, folder, "Theta e2", "Phi e2");
					
					name = "A_3Dold_"; name+= i; name+= j; name+= k;
					title = "3d Fdcs with phi_M="; title += mAlignPhi[i]; title += " theta_M="; title += mAlignTheta[i]; title = title + " Scat " + j + " En2 " + k;
					f3dplotSchulz_Align[i][j][k] = MakeH2<TH2F> (name, title, hist_fdcs3d_phibins, hist_fdcs3d_phimin, hist_fdcs3d_phimax, hist_fdcs3d_thetabins, hist_fdcs3d_thetamin, hist_fdcs3d_thetamax, folder, "Theta e2", "Phi e2");
					
					folder = basefolder + "/qalign/" + i + "/S" + j + "/E" + k;
					
					name = "qA_Copl_"; name+= i; name+= j; name+= k;
					title = "Coplanar Fdcs with phi_M="; title += mAlignPhi[i]; title += " theta_M="; title += mAlignTheta[i]; title = title + " Scat " + j + " En2 " + k;
					fCopl_qAlign[i][j][k] = MakeH1<TH1F> (name, title, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder, "Theta e2");
					
					name = "qA_Perp_"; name+= i; name+= j; name+= k;
					title = "Perpendicular plane Fdcs with phi_M="; title += mAlignPhi[i]; title += " theta_M="; title += mAlignTheta[i]; title = title + " Scat " + j + " En2 " + k;
					fPerp_qAlign[i][j][k] = MakeH1<TH1F> (name, title, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder, "Theta e2");
					
					name = "qA_Norm_"; name+= i; name+= j; name+= k;
					title = "Normal plane Fdcs with phi_M="; title += mAlignPhi[i]; title += " theta_M="; title += mAlignTheta[i]; title = title + " Scat " + j + " En2 " + k;
					fNorm_qAlign[i][j][k] = MakeH1<TH1F> (name, title, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder, "Phi e2");
					
					name = "qA_3D_"; name+= i; name+= j; name+= k;
					title = "3d Fdcs with phi_M="; title += mAlignPhi[i]; title += " theta_M="; title += mAlignTheta[i]; title = title + " Scat " + j + " En2 " + k;
					f3dplot_qAlign[i][j][k] = MakeSphericalH2<TH2F> (name, title, hist_fdcs3d_phibins, hist_fdcs3d_phimin, hist_fdcs3d_phimax, hist_fdcs3d_thetabins, hist_fdcs3d_thetamin, hist_fdcs3d_thetamax, folder, "Theta e2", "Phi e2");
					
					name = "qA_3Dold_"; name+= i; name+= j; name+= k;
					title = "3d Fdcs with phi_M="; title += mAlignPhi[i]; title += " theta_M="; title += mAlignTheta[i]; title = title + " Scat " + j + " En2 " + k;
					f3dplotSchulz_qAlign[i][j][k] = MakeH2<TH2F> (name, title, hist_fdcs3d_phibins, hist_fdcs3d_phimin, hist_fdcs3d_phimax, hist_fdcs3d_thetabins, hist_fdcs3d_thetamin, hist_fdcs3d_thetamax, folder, "Theta e2", "Phi e2");
					
				}
			}
		}
	}
	
	//--------------------------------------------------------------//
	// Histograms and constants for oriented molecular axis analysis //
	//--------------------------------------------------------------//
	if (mNumOrien>0)
	{
		TString fieldname, basename="orien_";
		mOrienPhi = std::vector<Double_t> (mNumOrien);
		mOrienTheta = std::vector<Double_t> (mNumOrien);
		fThetaE1_Orien = std::vector<TH1F*> (mNumOrien);
		fEnE1_Orien = std::vector<TH1F*> (mNumOrien);
		fEnE2_Orien = std::vector<TH1F*> (mNumOrien);
		fCopl_Orien = std::vector< std::vector< std::vector<TH1F*> > > (mNumOrien);
		fPerp_Orien = std::vector< std::vector< std::vector<TH1F*> > > (mNumOrien);
		fNorm_Orien = std::vector< std::vector< std::vector<TH1F*> > > (mNumOrien);
		f3dplot_Orien = std::vector< std::vector< std::vector<TH2F*> > > (mNumOrien);
		f3dplotSchulz_Orien = std::vector< std::vector< std::vector<TH2F*> > > (mNumOrien);
		fThetaE1_qOrien = std::vector<TH1F*> (mNumOrien);
		fEnE1_qOrien = std::vector<TH1F*> (mNumOrien);
		fEnE2_qOrien = std::vector<TH1F*> (mNumOrien);
		fCopl_qOrien = std::vector< std::vector< std::vector<TH1F*> > > (mNumOrien);
		fPerp_qOrien = std::vector< std::vector< std::vector<TH1F*> > > (mNumOrien);
		fNorm_qOrien = std::vector< std::vector< std::vector<TH1F*> > > (mNumOrien);
		f3dplot_qOrien = std::vector< std::vector< std::vector<TH2F*> > > (mNumOrien);
		f3dplotSchulz_qOrien = std::vector< std::vector< std::vector<TH2F*> > > (mNumOrien);
		for (i=0; i<mNumOrien; i++) // loop over orienments
		{
			// Read current phi an theta angle from config file
			fieldname = basename + "mol_phi_" + i;
			mOrienPhi[i] = FdcsConfig->read(fieldname.Data(), 0.);
			fieldname = basename + "mol_theta_" + i;
			mOrienTheta[i] = FdcsConfig->read(fieldname.Data(), 0.);
			
			// make histograms
			folder = basefolder + "/orien/" + i + "/other";
			
			name = "Or_Scat_"; name += i;
			title = "Scattering angle for phi_M="; title += mOrienPhi[i]; title += " theta_M="; title += mOrienTheta[i];
			fThetaE1_Orien[i] = MakeSinusodialH1<TH1F> (name, title, hist_scat_bins, hist_scat_min, hist_scat_max, folder);
			
			name = "Or_EnE1_"; name += i;
			title = "First electron energy for phi_M="; title += mOrienPhi[i]; title += " theta_M="; title += mOrienTheta[i];
			fEnE1_Orien[i] = MakeH1<TH1F> (name, title, hist_en1_bins, hist_en1_min, hist_en1_max, folder);
			
			name = "Or_EnE2_"; name += i;
			title = "Second electron energy for phi_M="; title += mOrienPhi[i]; title += " theta_M="; title += mOrienTheta[i];
			fEnE2_Orien[i] = MakeH1<TH1F> (name, title, hist_en2_bins, hist_en2_min, hist_en2_max, folder);
			
			folder = basefolder + "/qorien/" + i + "/other";
			
			name = "qOr_Scat_"; name += i;
			title = "Scattering angle for phi_M="; title += mOrienPhi[i]; title += " theta_M="; title += mOrienTheta[i];
			fThetaE1_qOrien[i] = MakeSinusodialH1<TH1F> (name, title, hist_scat_bins, hist_scat_min, hist_scat_max, folder);
			
			name = "qOr_EnE1_"; name += i;
			title = "First electron energy for phi_M="; title += mOrienPhi[i]; title += " theta_M="; title += mOrienTheta[i];
			fEnE1_qOrien[i] = MakeH1<TH1F> (name, title, hist_en1_bins, hist_en1_min, hist_en1_max, folder);
			
			name = "qOr_EnE2_"; name += i;
			title = "Second electron energy for phi_M="; title += mOrienPhi[i]; title += " theta_M="; title += mOrienTheta[i];
			fEnE2_qOrien[i] = MakeH1<TH1F> (name, title, hist_en2_bins, hist_en2_min, hist_en2_max, folder);
			
			
			fCopl_Orien[i] = std::vector< std::vector<TH1F*> > (mNumScat);
			fPerp_Orien[i] = std::vector< std::vector<TH1F*> > (mNumScat);
			fNorm_Orien[i] = std::vector< std::vector<TH1F*> > (mNumScat);
			f3dplot_Orien[i] = std::vector< std::vector<TH2F*> > (mNumScat);
			f3dplotSchulz_Orien[i] = std::vector< std::vector<TH2F*> > (mNumScat);
			fCopl_qOrien[i] = std::vector< std::vector<TH1F*> > (mNumScat);
			fPerp_qOrien[i] = std::vector< std::vector<TH1F*> > (mNumScat);
			fNorm_qOrien[i] = std::vector< std::vector<TH1F*> > (mNumScat);
			f3dplot_qOrien[i] = std::vector< std::vector<TH2F*> > (mNumScat);
			f3dplotSchulz_qOrien[i] = std::vector< std::vector<TH2F*> > (mNumScat);
			for (j=0; j<mNumScat; j++)
			{
				fCopl_Orien[i][j] = std::vector<TH1F*> (mNumEn2);
				fPerp_Orien[i][j] = std::vector<TH1F*> (mNumEn2);
				fNorm_Orien[i][j] = std::vector<TH1F*> (mNumEn2);
				f3dplot_Orien[i][j] = std::vector<TH2F*> (mNumEn2);
				f3dplotSchulz_Orien[i][j] = std::vector<TH2F*> (mNumEn2);
				fCopl_qOrien[i][j] = std::vector<TH1F*> (mNumEn2);
				fPerp_qOrien[i][j] = std::vector<TH1F*> (mNumEn2);
				fNorm_qOrien[i][j] = std::vector<TH1F*> (mNumEn2);
				f3dplot_qOrien[i][j] = std::vector<TH2F*> (mNumEn2);
				f3dplotSchulz_qOrien[i][j] = std::vector<TH2F*> (mNumEn2);
				for (k=0; k<mNumEn2; k++)
				{
					folder = basefolder + "/orien/" + i + "/S" + j + "/E" + k;
					
					name = "Or_Copl_"; name+= i; name+= j; name+= k;
					title = "Coplanar Fdcs with phi_M="; title += mOrienPhi[i]; title += " theta_M="; title += mOrienTheta[i]; title = title + " Scat " + j + " En2 " + k;
					fCopl_Orien[i][j][k] = MakeH1<TH1F> (name, title, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder);
					
					name = "Or_Perp_"; name+= i; name+= j; name+= k;
					title = "Perpendicular plane Fdcs with phi_M="; title += mOrienPhi[i]; title += " theta_M="; title += mOrienTheta[i]; title = title + " Scat " + j + " En2 " + k;
					fPerp_Orien[i][j][k] = MakeH1<TH1F> (name, title, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder);
					
					name = "Or_Norm_"; name+= i; name+= j; name+= k;
					title = "Normal plane Fdcs with phi_M="; title += mOrienPhi[i]; title += " theta_M="; title += mOrienTheta[i]; title = title + " Scat " + j + " En2 " + k;
					fNorm_Orien[i][j][k] = MakeH1<TH1F> (name, title, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder);
					
					name = "Or_3D_"; name+= i; name+= j; name+= k;
					title = "3d Fdcs with phi_M="; title += mOrienPhi[i]; title += " theta_M="; title += mOrienTheta[i]; title = title + " Scat " + j + " En2 " + k;
					f3dplot_Orien[i][j][k] = MakeSphericalH2<TH2F> (name, title, hist_fdcs3d_phibins, hist_fdcs3d_phimin, hist_fdcs3d_phimax, hist_fdcs3d_thetabins, hist_fdcs3d_thetamin, hist_fdcs3d_thetamax, folder, "Theta e2", "Phi e2");
					
					name = "Or_3Dold_"; name+= i; name+= j; name+= k;
					title = "3d Fdcs with phi_M="; title += mOrienPhi[i]; title += " theta_M="; title += mOrienTheta[i]; title = title + " Scat " + j + " En2 " + k;
					f3dplotSchulz_Orien[i][j][k] = MakeH2<TH2F> (name, title, hist_fdcs3d_phibins, hist_fdcs3d_phimin, hist_fdcs3d_phimax, hist_fdcs3d_thetabins, hist_fdcs3d_thetamin, hist_fdcs3d_thetamax, folder, "Theta e2", "Phi e2");
					
					folder = basefolder + "/qorien/" + i + "/S" + j + "/E" + k;
					
					name = "qOr_Copl_"; name+= i; name+= j; name+= k;
					title = "Coplanar Fdcs with phi_M="; title += mOrienPhi[i]; title += " theta_M="; title += mOrienTheta[i]; title = title + " Scat " + j + " En2 " + k;
					fCopl_qOrien[i][j][k] = MakeH1<TH1F> (name, title, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder);
					
					name = "qOr_Perp_"; name+= i; name+= j; name+= k;
					title = "Perpendicular plane Fdcs with phi_M="; title += mOrienPhi[i]; title += " theta_M="; title += mOrienTheta[i]; title = title + " Scat " + j + " En2 " + k;
					fPerp_qOrien[i][j][k] = MakeH1<TH1F> (name, title, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder);
					
					name = "qOr_Norm_"; name+= i; name+= j; name+= k;
					title = "Normal plane Fdcs with phi_M="; title += mOrienPhi[i]; title += " theta_M="; title += mOrienTheta[i]; title = title + " Scat " + j + " En2 " + k;
					fNorm_qOrien[i][j][k] = MakeH1<TH1F> (name, title, hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder);
					
					name = "qOr_3D_"; name+= i; name+= j; name+= k;
					title = "3d Fdcs with phi_M="; title += mOrienPhi[i]; title += " theta_M="; title += mOrienTheta[i]; title = title + " Scat " + j + " En2 " + k;
					f3dplot_qOrien[i][j][k] = MakeSphericalH2<TH2F> (name, title, hist_fdcs3d_phibins, hist_fdcs3d_phimin, hist_fdcs3d_phimax, hist_fdcs3d_thetabins, hist_fdcs3d_thetamin, hist_fdcs3d_thetamax, folder, "Theta e2", "Phi e2");
					
					name = "qOr_3Dold_"; name+= i; name+= j; name+= k;
					title = "3d Fdcs with phi_M="; title += mOrienPhi[i]; title += " theta_M="; title += mOrienTheta[i]; title = title + " Scat " + j + " En2 " + k;
					f3dplotSchulz_qOrien[i][j][k] = MakeH2<TH2F> (name, title, hist_fdcs3d_phibins, hist_fdcs3d_phimin, hist_fdcs3d_phimax, hist_fdcs3d_thetabins, hist_fdcs3d_thetamin, hist_fdcs3d_thetamax, folder, "Theta e2", "Phi e2");
					
				}
			}
		}
	}
	
	// additional histograms
	folder = basefolder + "/other";
	
	fTheta_e2 = MakeH1<TH1F>("O_ThetaE2", "Polar angle of coplanar second electron", hist_fdcs_bins, hist_fdcs_min, hist_fdcs_max, folder);
	
	fMomM = MakeH1<TH1F> ("O_IonMom", "Momentum of the fragment ion", hist_mom_bins, hist_mom_min, hist_mom_max, folder);
	
	fMomXCut = MakeH1<TH1F> ("O_IonMomX", "Fragment ion momentum cut along x-axis", hist_mom_bins, hist_mom_min, hist_mom_max, folder);
	fMomYCut = MakeH1<TH1F> ("O_IonMomY", "Fragment ion momentum cut along y-axis", hist_mom_bins, hist_mom_min, hist_mom_max, folder);
	fMomZCut = MakeH1<TH1F> ("O_IonMomZ", "Fragment ion momentum cut along z-axis", hist_mom_bins, hist_mom_min, hist_mom_max, folder);
	
	fPhiM = MakeH1<TH1F> ("O_PhiM", "Azimuthal angle of mol. axis", hist_phiM_bins, hist_phiM_min, hist_phiM_max, folder);
	fEnI_EnE2 = MakeH2<TH2F> ("O_EnI_EnE2", "Ion energy vs. emitted electron energy", hist_en2_bins, hist_en2_min, hist_en2_max, hist_enI_bins, hist_enI_min, hist_enI_max, folder, "Energy E2 [eV]", "Energy ion [eV]");
	
	// histograms for ion momentum depending on second electron energy
	fMomM_e2 = std::vector<TH1F*> (mNumEn2);
	folder = basefolder + "/other/ion_e2";
	for (i=0; i<mNumEn2; i++)
	{   
		name = "O_IonMom_"; name += i;
		title = "Ion momentum for second electron energy "; title += i;
		fMomM_e2[i] = MakeH1<TH1F>(name, title, hist_mom_bins, hist_mom_min, hist_mom_max, folder);
	}
	
	cout << "**** TRemiFdcsProcAlign: Created Histograms" << endl;
	
	//-------------------//
	// Create conditions //
	//-------------------//
	
	Double_t thetaM_values[mNumThetaM+1];
	for (i=0; i<=mNumThetaM; i++)
		thetaM_values[i] = 0;
	fconar_theta_m = MakeIncWinCondArray("O_c_thetaM", mNumThetaM, thetaM_values, "O_ThetaM_pav", basefolder);
	
	Double_t scat_values[mNumScat+1];
	for (i=0; i<=mNumScat; i++)
		scat_values[i] = 0;
	fconar_scat = MakeIncWinCondArray("O_c_scat", mNumScat, scat_values, "Scat", basefolder);
	
	Double_t enE2_values[mNumEn2];
	for (i=0; i<=mNumEn2; i++)
		enE2_values[i] = 0;
	fconar_en_e2 = MakeIncWinCondArray("O_c_enE2", mNumEn2, enE2_values, "Ene_e2", basefolder);
	
	Double_t thetaE2_values[mNumTheta2];
	for (i=0; i<=mNumTheta2; i++)
		thetaE2_values[i] = 0;
	fconar_theta_e2 = MakeIncWinCondArray("O_c_thetaE2", mNumTheta2, thetaE2_values, "O_ThetaE2", basefolder);
	
	fcon_mom = MakeWinCon("O_c_IonMom", "Fragment ion momentum condition", 0, 10, "O_IonMom", basefolder);

	cout << "**** TRemiFdcsProcAlign: Created conditions" << endl;
}

/**
 * \brief Runs the analysis on an event with oriented molecule information
 * \param Mol Momentum information on a ionic fragment in the molecular frame
 * \param Pe1 First electron momentum vector
 * \param Pe2 Second electron momentum vector
 * \param Pq Momentum transfer vector
 * \param ParaFdcs Parameter object of the Fdcs step
 * \param scale_current Current Fdcs scale factor for event
 */
void TRemiFdcsProcAlign::AnalyseEvent(TRemiPxyz *Mol, TRemiPxyz *Pe1, TRemiPxyz *Pe2, TRemiPxyz *Pq, TRemiFdcsParameter *ParaFdcs, Float_t scale_current)
{
	Long_t i, j, k; 
	
	// fill ion momentum spectrum
	Double_t ion_mom = Mol->Length();
	fMomM->Fill(ion_mom, scale_current);
	fEnI_EnE2->Fill(Pe2->Energy(), Mol->Energy(static_cast<Double_t>(mIonMass)), scale_current);
	if ((TMath::Sqrt(Mol->Y()*Mol->Y()+Mol->Z()*Mol->Z())/ion_mom)<ParaFdcs->SmallTransMomentum) 
		fMomXCut->Fill(TMath::Abs(Mol->X()), scale_current);
	if ((TMath::Sqrt(Mol->X()*Mol->X()+Mol->Z()*Mol->Z())/ion_mom)<ParaFdcs->SmallTransMomentum) 
		fMomYCut->Fill(TMath::Abs(Mol->Y()), scale_current);
	if ((TMath::Sqrt(Mol->X()*Mol->X()+Mol->Y()*Mol->Y())/ion_mom)<ParaFdcs->SmallTransMomentum) 
		fMomZCut->Fill(TMath::Abs(Mol->Z()), scale_current);
	
	// fill ion momentum spectra as function of second electron energy
	for (k=0; k<mNumEn2; k++)
		if ( (fconar_en_e2->At(k))->Test(Pe2->Energy()) )
			fMomM_e2[k]->Fill(Mol->Length());
		
	// then only proceed, if momentum condition is fulfilled
	if (fcon_mom->Test(ion_mom))
	{
		Double_t qangle = Mol->Angle(*Pq);
		Double_t qangle_sym = (qangle<90) ? qangle : 180-qangle;
		
		// fill general spectra
		fPhiM->Fill(Mol->PhiSym(), scale_current);
		fThetaM_pav->Fill(Mol->ThetaSym(), scale_current);
		
		fMol_Phi_all->Fill(Mol->PhiSym(), scale_current);
		fMol_Theta_all->Fill(Mol->ThetaSym(), scale_current);
		fMol_all->Fill(Mol->Theta(), Mol->Phi(), scale_current);
		fMol_Qangle_all->Fill(qangle, scale_current);
		fMol_QangleSym_all->Fill(qangle_sym, scale_current);
		
		if (Pe2->OutOfScatPlane() < ParaFdcs->OutOfPlane)
			fTheta_e2->Fill(Pe2->Theta2Pi(), scale_current);
		
		// producing spectra displaying molecular alignment
		for (j=0; j<mNumScat; j++) // loop through Scattering angle conditions
			if ( (fconar_scat->At(j))->Test(Pe1->Theta()) )
		{
			fMol_scat[j]->Fill(Mol->Theta(), Mol->Phi(), scale_current);
			fMol_Theta_scat[j]->Fill(Mol->ThetaSym(), scale_current);
			fMol_Phi_scat[j]->Fill(Mol->PhiSym(), scale_current);
			fMol_Qangle_scat[j]->Fill(qangle, scale_current);
			fMol_QangleSym_scat[j]->Fill(qangle_sym, scale_current);
			
			for (k=0; k<mNumEn2; k++) // loop through second electron energy conditions
				if ( (fconar_en_e2->At(k))->Test(Pe2->Energy()) )
			{
				fMol[j][k]->Fill(Mol->Theta(), Mol->Phi(), scale_current);
				fMol_Theta[j][k]->Fill(Mol->ThetaSym(), scale_current);
				fMol_Phi[j][k]->Fill(Mol->PhiSym(), scale_current);
				fMol_Qangle[j][k]->Fill(qangle, scale_current);
				fMol_QangleSym[j][k]->Fill(qangle_sym, scale_current);
			
				for (i=0; i<mNumTheta2; i++) // Loop through second electron theta angles
					if ( (Pe2->OutOfScatPlane() < ParaFdcs->OutOfPlane) && (fconar_theta_e2->At(i))->Test(Pe2->Theta2Pi()) )
					{
						fMol_Theta2[j][k][i]->Fill(Mol->Theta(), Mol->Phi(), scale_current);
					}
			}
			
		}
		for (k=0; k<mNumEn2; k++) // loop through second electron energy conditions
			if ( (fconar_en_e2->At(k))->Test(Pe2->Energy()) )
		{
			fMol_en[k]->Fill(Mol->Theta(), Mol->Phi(), scale_current);
			fMol_Theta_en[k]->Fill(Mol->ThetaSym(), scale_current);
			fMol_Phi_en[k]->Fill(Mol->PhiSym(), scale_current);
			fMol_Qangle_en[k]->Fill(qangle, scale_current);
			fMol_QangleSym_en[k]->Fill(qangle_sym, scale_current);
			
			fTheta_en[k]->Fill(Pe2->Theta(), scale_current);
		}

		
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
			
		// producing spectra for aligned molecules
		for (i=0; i<mNumAlign; i++)
		{
			// rotate coordinate system for molecule
			Mol->RotateZ(-mAlignPhi[i]);
			Mol->RotateY(-mAlignTheta[i]);
			
			if (Mol->ThetaSym() < ParaFdcs->AlignedAxisTol) 
			{
				fEnE1_Align[i]->Fill(Pe1->Energy(), scale_current);
				fEnE2_Align[i]->Fill(Pe2->Energy(), scale_current);
				fThetaE1_Align[i]->Fill(Pe1->Theta(), scale_current);
				fEnI_EnE2_Align[i]->Fill(Pe2->Energy(), Mol->Energy(mIonMass), scale_current);
				
				for (k=0; k<mNumEn2; k++) // loop through second electron energy conditions
					if ( ( fconar_en_e2->At(k))->Test(Pe2->Energy()) )
					{
						fThetaE1_En_Align[i][k]->Fill(Pe1->Theta(), scale_current);
					}
					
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
							
							// normal plane cross section (plot phi angle if theta is close to 90 deg)
							if (Pe2->ThetaSym() > (90 - ParaFdcs->OutOfPlane) )
								fNorm_Align[i][j][k]->Fill(Pe2->Phi(), scale_current);
							
							// 3d plot
							f3dplot_Align[i][j][k]->Fill(Pe2->Theta(), Pe2->Phi(), scale_current);
							
							// for X Ren: Here we do the schulz method again
							Int_t phi_polar;
							for(Int_t ii=0; ii<180; ii+=10)
							{
								if(Pe2->OutOfScatPlane() < ParaFdcs->OutOfPlane)
								{
									phi_polar=ii;
									// Check if momentum is in the "back side" of the sphere
									if (Pe2->X() < 0)
									{
										phi_polar=phi_polar+180;
									}
									f3dplotSchulz_Align[i][j][k]->Fill(Pe2->Theta(), phi_polar, scale_current);
								}
								Pe2->RotateZ(10);;
							}//for(i=0;i<180;i=i+10)
							//Rotate back to initial position
							Pe2->RotateZ(180);
							
						}
			}
			
			// rotate molecule back into scattering plane system
			Mol->RotateY(mAlignTheta[i]);
			Mol->RotateZ(mAlignPhi[i]);
			
			// now produce spectra for alignments relative to the momentum transfer
			
			// rotate coordinate system for molecule so that alignment angles are relative to the momentum transfer
			Mol->RotateY(-1*(Pq->Theta()));
			Mol->RotateZ(-mAlignPhi[i]);
			Mol->RotateY(-mAlignTheta[i]);
			
			if (Mol->ThetaSym() < ParaFdcs->AlignedAxisTol) 
			{
				fEnE1_qAlign[i]->Fill(Pe1->Energy(), scale_current);
				fEnE2_qAlign[i]->Fill(Pe2->Energy(), scale_current);
				fThetaE1_qAlign[i]->Fill(Pe1->Theta(), scale_current);
				fEnI_EnE2_qAlign[i]->Fill(Pe2->Energy(), Mol->Energy(mIonMass), scale_current);
				
				for (k=0; k<mNumEn2; k++) // loop through second electron energy conditions
					if ( ( fconar_en_e2->At(k))->Test(Pe2->Energy()) )
					{
						fThetaE1_En_qAlign[i][k]->Fill(Pe1->Theta(), scale_current);
					}
					
				for (j=0; j<mNumScat; j++) // loop through Scattering angle conditions
					for (k=0; k<mNumEn2; k++) // loop through second electron energy conditions
						if ( (fconar_scat->At(j))->Test(Pe1->Theta()) && (fconar_en_e2->At(k))->Test(Pe2->Energy()) )
				{
							// coplanar cross section
					if (Pe2->OutOfScatPlane() < ParaFdcs->OutOfPlane)
						fCopl_qAlign[i][j][k]->Fill(Pe2->Theta2Pi(), scale_current);
							
							// perpendicular plane cross section (rotate second electron momentum, obtain cross section and rotate back)
					Pe2->RotateZ(-90);
					if (Pe2->OutOfScatPlane() < ParaFdcs->OutOfPlane)
						fPerp_qAlign[i][j][k]->Fill(Pe2->Theta2Pi(), scale_current);
					Pe2->RotateZ(90);
							
							// normal plane cross section (plot phi angle if theta is close to 90 deg)
					if (Pe2->ThetaSym() > (90 - ParaFdcs->OutOfPlane) )
						fNorm_qAlign[i][j][k]->Fill(Pe2->Phi(), scale_current);
							
							// 3d plot
					f3dplot_qAlign[i][j][k]->Fill(Pe2->Theta(), Pe2->Phi(), scale_current);
					
					// for X Ren: Here we do the schulz method again
					Int_t phi_polar;
					for(Int_t ii=0; ii<180; ii+=10)
					{
						if(Pe2->OutOfScatPlane() < ParaFdcs->OutOfPlane)
						{
							phi_polar=ii;
							// Check if momentum is in the "back side" of the sphere
							if (Pe2->X() < 0)
							{
								phi_polar=phi_polar+180;
							}
							f3dplotSchulz_qAlign[i][j][k]->Fill(Pe2->Theta(), phi_polar, scale_current);
						}
						Pe2->RotateZ(10);;
					}//for(i=0;i<180;i=i+10)
					//Rotate back to initial position
					Pe2->RotateZ(180);
					
				}
			}
			
			// rotate molecule back into scattering plane system
			Mol->RotateY(mAlignTheta[i]);
			Mol->RotateZ(mAlignPhi[i]);
			Mol->RotateY(Pq->Theta());
		}
		
		
		// producing spectra for oriented molecules
		for (i=0; i<mNumOrien; i++)
		{
			// rotate coordinate system for molecule
			Mol->RotateZ(-mOrienPhi[i]);
			Mol->RotateY(-mOrienTheta[i]);
			
			if (Mol->Theta() < ParaFdcs->OrientedAxisTol)
			{
				fEnE1_Orien[i]->Fill(Pe1->Energy(), scale_current);
				fEnE2_Orien[i]->Fill(Pe2->Energy(), scale_current);
				fThetaE1_Orien[i]->Fill(Pe1->Theta(), scale_current);
				
				for (j=0; j<mNumScat; j++) // loop through Scattering angle conditions
					for (k=0; k<mNumEn2; k++) // loop through second electron energy conditions
						if ( (fconar_scat->At(j))->Test(Pe1->Theta()) && (fconar_en_e2->At(k))->Test(Pe2->Energy()) )
						{
							// coplanar cross section
							if (Pe2->OutOfScatPlane() < ParaFdcs->OutOfPlane)
								fCopl_Orien[i][j][k]->Fill(Pe2->Theta2Pi(), scale_current);
									
							// perpendicular plane cross section (rotate second electron momentum, obtain cross section and rotate back)
							Pe2->RotateZ(-90);
							if (Pe2->OutOfScatPlane() < ParaFdcs->OutOfPlane)
								fPerp_Orien[i][j][k]->Fill(Pe2->Theta2Pi(), scale_current);
							Pe2->RotateZ(90);
									
							// normal plane cross section (plot phi angle if theta is close to 90 deg)
							if (Pe2->ThetaSym() > (90 - ParaFdcs->OutOfPlane) )
								fNorm_Orien[i][j][k]->Fill(Pe2->Phi(), scale_current);
									
							// 3d plot
							f3dplot_Orien[i][j][k]->Fill(Pe2->Theta(), Pe2->Phi(), scale_current);
							
							// for X Ren: Here we do the schulz method again
							Int_t phi_polar;
							for(Int_t ii=0; ii<180; ii+=10)
							{
								if(Pe2->OutOfScatPlane() < ParaFdcs->OutOfPlane)
								{
									phi_polar=ii;
									// Check if momentum is in the "back side" of the sphere
									if (Pe2->X() < 0)
									{
										phi_polar=phi_polar+180;
									}
									f3dplotSchulz_Orien[i][j][k]->Fill(Pe2->Theta(), phi_polar, scale_current);
								}
								Pe2->RotateZ(10);;
							}//for(i=0;i<180;i=i+10)
							//Rotate back to initial position
							Pe2->RotateZ(180);
							
						}
			}
			
			// rotate molecule back into scattering plane system
			Mol->RotateY(mOrienTheta[i]);
			Mol->RotateZ(mOrienPhi[i]);
			
			// now produce spectra for alignments relative to the momentum transfer
			
			// rotate coordinate system for molecule so that alignment angles are relative to the momentum transfer
			Mol->RotateY(-1*(Pq->Theta()));
			Mol->RotateZ(-mOrienPhi[i]);
			Mol->RotateY(-mOrienTheta[i]);
			
			if (Mol->Theta() < ParaFdcs->OrientedAxisTol)
			{
				fEnE1_qOrien[i]->Fill(Pe1->Energy(), scale_current);
				fEnE2_qOrien[i]->Fill(Pe2->Energy(), scale_current);
				fThetaE1_qOrien[i]->Fill(Pe1->Theta(), scale_current);
				
				for (j=0; j<mNumScat; j++) // loop through Scattering angle conditions
					for (k=0; k<mNumEn2; k++) // loop through second electron energy conditions
						if ( (fconar_scat->At(j))->Test(Pe1->Theta()) && (fconar_en_e2->At(k))->Test(Pe2->Energy()) )
				{
							// coplanar cross section
					if (Pe2->OutOfScatPlane() < ParaFdcs->OutOfPlane)
						fCopl_qOrien[i][j][k]->Fill(Pe2->Theta2Pi(), scale_current);
									
							// perpendicular plane cross section (rotate second electron momentum, obtain cross section and rotate back)
					Pe2->RotateZ(-90);
					if (Pe2->OutOfScatPlane() < ParaFdcs->OutOfPlane)
						fPerp_qOrien[i][j][k]->Fill(Pe2->Theta2Pi(), scale_current);
					Pe2->RotateZ(90);
									
							// normal plane cross section (plot phi angle if theta is close to 90 deg)
					if (Pe2->ThetaSym() > (90 - ParaFdcs->OutOfPlane) )
						fNorm_qOrien[i][j][k]->Fill(Pe2->Phi(), scale_current);
									
							// 3d plot
					f3dplot_qOrien[i][j][k]->Fill(Pe2->Theta(), Pe2->Phi(), scale_current);
					
					// for X Ren: Here we do the schulz method again
					Int_t phi_polar;
					for(Int_t ii=0; ii<180; ii+=10)
					{
						if(Pe2->OutOfScatPlane() < ParaFdcs->OutOfPlane)
						{
							phi_polar=ii;
							// Check if momentum is in the "back side" of the sphere
							if (Pe2->X() < 0)
							{
								phi_polar=phi_polar+180;
							}
							f3dplotSchulz_qOrien[i][j][k]->Fill(Pe2->Theta(), phi_polar, scale_current);
						}
						Pe2->RotateZ(10);;
					}//for(i=0;i<180;i=i+10)
					//Rotate back to initial position
					Pe2->RotateZ(180);
					
				}
			}
			
			// rotate molecule back into scattering plane system
			Mol->RotateY(mOrienTheta[i]);
			Mol->RotateZ(mOrienPhi[i]);
			Mol->RotateY(Pq->Theta());
		}

	}
}

ClassImp(TRemiFdcsProcAlign);

