#include "Te2eFdcsOrient.h"

#include "Te2ePxyz.h"
#include "Te2eFdcsParameter.h"

#include "TString.h"

/** 
 * \brief Default constructor
 */
Te2eFdcsOrient::Te2eFdcsOrient()
{
	ConfigFile *FdcsConfig = new ConfigFile ("Fdcs.conf");
	Init(FdcsConfig);
}

/**
 * \brief Constructor with a ConfigFile object being transmitted
 */
Te2eFdcsOrient::Te2eFdcsOrient(ConfigFile *FdcsConfig)
{
	Init(FdcsConfig);
}

/**
 * \brief Destructor
 */
Te2eFdcsOrient::~Te2eFdcsOrient()
{
}

/**
 * \brief Initialise member objects
 */
void Te2eFdcsOrient::Init (ConfigFile *FdcsConfig)
{
	//-----------------------//
	// Load member constants //
	//-----------------------//
	
	mNumEn2 = FdcsConfig->read ("orient_num_energies_e2", 1);
	mNumScat = FdcsConfig->read ("orient_num_scattering_angles", 1);
	mNumThetaM = FdcsConfig->read ("orient_num_theta_mol", 1);
	mNumPhiM = FdcsConfig->read ("orient_num_phi_mol", 1);
	
	//-----------------------------------//
	// Load constants for initialisation //
	//-----------------------------------//
	 
	Double_t hist_fdcs_min = FdcsConfig->read ("orient_hist_fdcs_min", 0.);	// minimum angle in a FDCS histogram
	Double_t hist_fdcs_max = FdcsConfig->read ("orient_hist_fdcs_max", 360.); // maximum angle in a FDCS histogram
	Int_t hist_fdcs_bins = FdcsConfig->read ("orient_hist_fdcs_bins", 20); // number of bins in a FDCS histogram

	Double_t hist_scat_min = FdcsConfig->read ("orient_hist_scat_min", 0.); // minimum scattering angle to plot
	Double_t hist_scat_max = FdcsConfig->read ("orient_hist_scat_max", 45.); // maximum scattering angle to plot
	Int_t hist_scat_bins = FdcsConfig->read ("orient_hist_scat_bins", 90); // number of bins in scattering angle histograms

	Double_t hist_en1_min = FdcsConfig->read ("orient_hist_en1_min", 0.); // minimum first electron energy to plot
	Double_t hist_en1_max = FdcsConfig->read ("orient_hist_en1_max", 200.); // maximum first electron energy to plot
	Int_t hist_en1_bins = FdcsConfig->read("orient_hist_en1_bins", 50); // number of bins in first electron energy histograms

	Double_t hist_en2_min = FdcsConfig->read ("orient_hist_en2_min", 0.); // minimum second electron energy to plot
	Double_t hist_en2_max = FdcsConfig->read ("orient_hist_en2_max", 30.); // maximum second electron energy to plot
	Int_t hist_en2_bins = FdcsConfig->read ("orient_hist_en2_bins", 60); // number of bins in second electron energy histograms

	Double_t hist_thetaM_min = FdcsConfig->read ("orient_hist_thetaM_min", 0.); // minimum polar angle of mol. axis to plot
	Double_t hist_thetaM_max = FdcsConfig->read ("orient_hist_thetaM_max", 90.); // maximum polar angle of mol. axis to plot
	Int_t hist_thetaM_bins = FdcsConfig->read ("orient_hist_thetaM_bins", 90); // number of bins in polar angle of mol. axis histograms

	Double_t hist_phiM_min = FdcsConfig->read ("orient_hist_phiM_min", 0.); // minimum azimuthal angle of mol. axis to plot
	Double_t hist_phiM_max = FdcsConfig->read ("orient_hist_phiM_max", 180.); // maximum azimuthal angle of mol. axis to plot
	Int_t hist_phiM_bins = FdcsConfig->read ("orient_hist_phiM_bins", 90); // number of bins in azimuthal angle of mol. axis histograms

	//-------------------//
	// Create histograms //
	//-------------------//
	
	TString basefolder, folder, name, title;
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
	
	cout << "**** Te2eFdcsOrient: Created Histograms" << endl;
	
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

	cout << "**** Te2eFdcsOrient: Created conditions" << endl;
}

/**
 * \brief Runs the analysis on an event with oriented molecule information
 * \param Mol Momentum information on a ionic fragment in the molecular frame
 * \param Pe1 First electron momentum vector
 * \param Pe2 Second electron momentum vector
 * \param Scale scaling factor
 */
void Te2eFdcsOrient::AnalyseEvent(Te2ePxyz *Mol, Te2ePxyz *Pe1, Te2ePxyz *Pe2, Te2eFdcsParameter *ParaFdcs)
{
	Long_t i, j, k, l; 
	
	// fill general spectra
	fPhiM->Fill(Mol->Phi(), ParaFdcs->scale);
	fThetaM_pav->Fill(Mol->ThetaSym(), ParaFdcs->scale);
	
	// Producing phiM-averaged spectra
	for (i=0; i<mNumThetaM; i++) // loop through Theta_M angle conditions
		if ( (fconar_theta_m->At(i))->Test(Mol->ThetaSym()) )
		{
			fEnE1_pav[i]->Fill(Pe1->Energy(), ParaFdcs->scale);
			fEnE2_pav[i]->Fill(Pe2->Energy(), ParaFdcs->scale);
			fThetaE1_pav[i]->Fill(Pe1->Theta(), ParaFdcs->scale);
			
			for (j=0; j<mNumScat; j++) // loop through Scattering angle conditions
				for (k=0; k<mNumEn2; k++) // loop through second electron energy conditions
					if ( (fconar_scat->At(j))->Test(Pe1->Theta()) && (fconar_en_e2->At(k))->Test(Pe2->Energy()) )
					{
						// coplanar cross section
						if (Pe2->OutOfScatPlane() < ParaFdcs->OutOfPlane)
							fCopl_pav[i][j][k]->Fill(Pe2->Theta2Pi(), ParaFdcs->scale);
					}
		}
}

ClassImp(Te2eFdcsOrient);

