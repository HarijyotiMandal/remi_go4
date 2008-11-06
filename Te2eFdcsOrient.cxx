#include "Te2eFdcsOrient.h"

/** 
 * \brief Default constructor
 */
Te2eFdcsOrient::Te2eFdcsOrient()
{
	mNumEn2 = 1;
	mNumScat = 1;
	mNumThetaM = 1;
	mNumPhiM = 1;
	Init();
}

/**
 * \brief Constructor with a ConfigFile object being transmitted
 */
Te2eFdcsOrient::Te2eFdcsOrient(ConfigFile *FdcsConfig)
{
	mNumEn2 = FdcsConfig->read<Int_t> ("orient_num_energies_e2");
	mNumScat = FdcsConfig->read<Int_t> ("orient_num_scattering_angles");
	mNumThetaM = FdcsConfig->read<Int_t> ("orient_num_theta_mol");
	mNumPhiM = FdcsConfig->read<Int_t> ("orient_num_phi_mol");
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
/*	TString
	
	//-------------------//
	// Create histograms //
	//-------------------//
	
	fThetaE1_pav = vector<TH1F*> (mNumThetaM);
	fEnE1_pav = vector<TH1F*> (mNumThetaM);
	fEnE2_pav = vector<TH1F*> (mNumThetaM);
	for (i=0; i<ion_angles; i++)
	{
		sprintf (cdir, "Fdcs/Diss/th_i_%1d", i);
		sprintf (chis, "Theta_e1_ci_%1d", i); sprintf (chead, cdir, i);
		fTheta_e1_ci[i] = fFunction->MakeH1<TH1F> (chis, chead, 500, 0, 90, cdir);
		sprintf (chis, "En_e1_ci_%1d", i); sprintf (chead, cdir, i);
		fEn_e1_ci[i] = fFunction->MakeH1F (chis, chead, 100, 100, 200, cdir);
		sprintf (chis, "En_e2_ci_%1d", i); sprintf (chead, cdir, i);
		fEn_e2_ci[i] = fFunction->MakeH1F (chis, chead, 100, 0, 50, cdir);
	}
	fTheta_i = fFunction->MakeSinusodialH1<TH1F> ("Theta_i", "Polar angle of the ion", 20, 0, 90, "Fdcs/Diss");
	//-------------------//
	// Create conditions //
	//-------------------//
	
	Double_t theta_m_values[mNumThetaM+1] = 0;
	fconar_theta_m = MakeIncWinCondArray("o_C_thetaM", mNumThetaM, theta_m_values, "o_ThetaM_pav", "Fdcs/O");
	
	Double_t phi_m_values[mNumPhiM+1] = 0;
	fconar_phi_m = MakeIncWinCondArray("o_C_phiM", mNumPhiM, phi_m_values, "o_PhiM");
*/

}

ClassImp(Te2eFdcsOrient);

