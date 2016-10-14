//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		Class to process a coincidence channel
//----------------------------------------------------------------

#include "TRemiCalcProcCoincidences.h"

#include "TRemiCalcProcMomentum.h"
#include "Parameters/TRemiMomentumParameter.h"
#include "../Core/Point/TRemiCoincidence.h"
#include "../Core/Point/TRemiParticle.h"

#include "TGo4WinCond.h"

#include "TH1.h"
#include "TH2.h"
#include "TMath.h"

/** 
 * \brief Default constructor. Not to be used!
 */
TRemiCalcProcCoincidences::TRemiCalcProcCoincidences()
{
}

/**
 * \brief Principal constructor using config file input
 * \param CalcConf ConfigFile object of the Analysis step
 * \param Index (Optional, default = 0) No. to identify a species within a group of particles
 */
TRemiCalcProcCoincidences::TRemiCalcProcCoincidences(ConfigFile* CalcConf, std::vector<TRemiCalcProcMomentum> &MomentumCalculators, Short_t Index): TRemiIncludeFunctions(CalcConf)
{
	TString fieldname, basename="calc_", coincbasename, hname, htitle, folder, basefolder = "Calc", cname, ctitle, hxtitle, hytitle, pname, ptitle, SumBinsName, SumMaxName, SumMinName, MomBinsName, MomMinName, MomMaxName, EnergyBinsName, EnergyMinName, EnergyMaxName, Particle;
	
	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//
	
	coincbasename.Form(basename + "coinc_%i_", Index);
	
	fieldname =  coincbasename + "shortname";
	mShortName = fConfigFile->read<TString>(fieldname.Data(), "Coin");
	fieldname =  coincbasename + "longname";
	mLongName = fConfigFile->read<std::string> (fieldname.Data(), "Coincidences");
	
	// Set identifier for this coincidence handler
	mIdentifier = mShortName.Hash();
	
	fieldname = coincbasename + "num_particles";
	mNumParticles = fConfigFile->read (fieldname.Data(), 0);
	
	mHaveSameSpecies = kFALSE;
	
	mParticleNames = std::vector<TString> (mNumParticles);
	mParticleIdentifiers = std::vector<UInt_t> (mNumParticles);
	for (UInt_t i=0; i<mNumParticles; i++)
	{
		fieldname.Form(coincbasename + "particle_%i_shortname", i);
		mParticleNames[i] = fConfigFile->read<TString>(fieldname.Data(), "");
		mParticleIdentifiers[i] = mParticleNames[i].Hash();
		
		// Check for repetition of one or more species in the definition of the coincidence handler
		for (UInt_t j=0; j<i; j++)
			if (mParticleIdentifiers[i] == mParticleIdentifiers[j])
				mHaveSameSpecies = kTRUE;
	}
	

//	fieldname = basename + Particle + "_hist_phi_bins";
//	Int_t HistPhiBins = fConfigFile->read(fieldname.Data(), 360);
//	fieldname = basename + Particle + "_hist_theta_bins";
//	Int_t HistThetaBins = fConfigFile->read(fieldname.Data(), 180);
	fieldname = basename + "hist_num_bins";
	Int_t HistNumBins = fConfigFile->read(fieldname.Data(), 50);

	SumBinsName = basename + "hist_psum_bins";
	Int_t HistSumBins = fConfigFile->read(SumBinsName.Data(), 100);
	SumMinName = basename + "hist_psum_min";
	Float_t HistSumMin = fConfigFile->read(SumMinName.Data(), -50.);
	SumMaxName = basename + "hist_psum_max";
	Float_t HistSumMax = fConfigFile->read(SumMaxName.Data(), 50.);
	
	SumBinsName = basename + "hist_esum_bins";
	Int_t HistESumBins = fConfigFile->read(SumBinsName.Data(), 100);
	SumMinName = basename + "hist_esum_min";
	Float_t HistESumMin = fConfigFile->read(SumMinName.Data(), -50.);
	SumMaxName = basename + "hist_esum_max";
	Float_t HistESumMax = fConfigFile->read(SumMaxName.Data(), 50.);
	
//	EnergyBinsName = basename + Particle + "_hist_energy_bins";
//	Int_t HistEnergyBins = fConfigFile->read(EnergyBinsName.Data(), 100);
//	EnergyMinName = basename + Particle + "_hist_energy_min";
//	Float_t HistEnergyMin = fConfigFile->read(EnergyMinName.Data(), 0.);
//	EnergyMaxName = basename + Particle + "_hist_energy_max";
//	Float_t HistEnergyMax = fConfigFile->read(EnergyMaxName.Data(), 100.);


	fieldname = "/nfs/us0/extern/benwo/ReMi/data/3D_data/data_" +  coincbasename  + ".txt";
	pFile = fopen(fieldname.Data(),"w");
	fprintf(pFile,"Plong of electron Py of electron Px of electron event number \n");
	
//-------------------------------------------------BW_20140521----------------------------------------------------
//-----------------------------creating a PtransPlong along polarization direction--------------------------------
	
	Double_t xPol = CalcConf->read ("calc_polarization_x", 0.);
	Double_t yPol = CalcConf->read ("calc_polarization_y", 0.);
	Double_t zPol = CalcConf->read ("calc_polarization_z", 0.);
	mPolarizationAxis = TRemiPxyz (xPol, yPol, zPol);
	
//-----------------------------------------------------------------------------------------------------------------
	
	//-----------------------//
	// Create member objects //
	//-----------------------//
	
	fPartIts = std::vector< std::vector<TRemiParticle*>::iterator > (mNumParticles);
	fPartBegins = std::vector< std::vector<TRemiParticle*>::iterator > (mNumParticles);
	fPartEnds = std::vector< std::vector<TRemiParticle*>::iterator > (mNumParticles);
	mFoundCoincidences = std::vector<TRemiCoincidence*> ();

	fMomentumCalculators = std::vector<TRemiCalcProcMomentum*> ();
	std::vector<TRemiCalcProcMomentum>::iterator ThisMomCalc;
	for (std::vector<UInt_t>::iterator ThisIdentifier = mParticleIdentifiers.begin(); ThisIdentifier != mParticleIdentifiers.end(); ++ThisIdentifier)
	{
		for (ThisMomCalc = MomentumCalculators.begin(); ThisMomCalc != MomentumCalculators.end(); ++ThisMomCalc)
		{
			if (ThisMomCalc->GetIdentifier() == *ThisIdentifier) 
			{
				fMomentumCalculators.push_back(&(*ThisMomCalc));
				break;
			}
		}
		if (ThisMomCalc == MomentumCalculators.end())
		{
			std::cout << "**** " << __FILE__ << ": Did not find a momentum calculator for coincidence " << mLongName << std::endl;
			mNumParticles -= 1;
		}
	}
	
	fPartIts = std::vector< std::vector<TRemiParticle*>::iterator > (mNumParticles);
	fPartBegins = std::vector< std::vector<TRemiParticle*>::iterator > (mNumParticles);
	fPartEnds = std::vector< std::vector<TRemiParticle*>::iterator > (mNumParticles);
	mFoundCoincidences = std::vector<TRemiCoincidence*> ();
	
	//-------------------//
	// Create histograms //
	//-------------------//

	folder = basefolder + "/Coinc/" + mShortName + "/sum";
	
	hname = "PxSum_" + mShortName;
	htitle = "X momentum sum " + mLongName;
	fHistPxSum = MakeH1<TH1I>(hname, htitle, HistSumBins, HistSumMin, HistSumMax, folder, "PxSum (a.u.)");
	
	hname = "PySum_" + mShortName;
	htitle = "Y momentum sum " + mLongName;
	fHistPySum = MakeH1<TH1I>(hname, htitle, HistSumBins, HistSumMin, HistSumMax, folder, "PySum (a.u.)");
	
	hname = "PzSum_" + mShortName;
	htitle = "Z momentum sum " + mLongName;
	fHistPzSum = MakeH1<TH1I>(hname, htitle, HistSumBins, HistSumMin, HistSumMax, folder, "PzSum (a.u.)");
	
	hname = "KER_" + mShortName;
	htitle = "Kin. energy release for " + mLongName + " coincidence";
	fHistKer = MakeH1<TH1I>(hname, htitle, HistESumBins, HistESumMin, HistESumMax, folder, "Energy (eV)");
	
	// Histograms for each individual particle
	fHistPx = std::vector<TH1I*> (mNumParticles);
	fHistPy = std::vector<TH1I*> (mNumParticles);
	fHistPz = std::vector<TH1I*> (mNumParticles);
	fHistPxy = std::vector<TH2I*> (mNumParticles);
	fHistPxz = std::vector<TH2I*> (mNumParticles);
	fHistPyz = std:: vector<TH2I*> (mNumParticles);
	fHistRadTof = std:: vector<TH2I*> (mNumParticles);
	fHistXTof = std:: vector<TH2I*> (mNumParticles);
	fHistYTof = std:: vector<TH2I*> (mNumParticles);
	fHistEnergy = std::vector<TH1I*> (mNumParticles);
	fHistKerVsEnergy = std::vector<TH2I*> (mNumParticles);
	fHistPhi = std::vector<TH1I*> (mNumParticles);
	fHistTheta = std::vector<TH1I*> (mNumParticles);
	fHistShperical = std::vector<TH2I*> (mNumParticles);
	fHist3Dmom = std::vector<TH2I*> (mNumParticles);
	fHistradiusmom = std::vector<TH2I*> (mNumParticles);
	fHistPxSumVsPx = std::vector<TH2I*> (mNumParticles);
	fHistPySumVsPy = std::vector<TH2I*> (mNumParticles);
	fHistPzSumVsPz = std::vector<TH2I*> (mNumParticles);
	
	fHistPxel2VsPxel1 = std::vector<TH2I*> (mNumParticles);
	fHistPxel2VsPxel11hit = std::vector<TH2I*> (mNumParticles);
	fHistPxel2VsPxel11hitsym = std::vector<TH2I*> (mNumParticles);
	
	fHistPyel2VsPyel1 = std::vector<TH2I*> (mNumParticles);
	fHistPyel2VsPyel11hit = std::vector<TH2I*> (mNumParticles);
	fHistPyel2VsPyel11hitsym = std::vector<TH2I*> (mNumParticles);
	
	fHistPzel2VsPzel1 = std::vector<TH2I*> (mNumParticles);
	fHistPzel2VsPzel11hit = std::vector<TH2I*> (mNumParticles);
	fHistPzel2VsPzel11hitsym = std::vector<TH2I*> (mNumParticles);
	
	fHistPxVsOther = std::vector<TH2I*> (mNumParticles);
	fHistPyVsOther = std::vector<TH2I*> (mNumParticles);
	fHistPzVsOther = std::vector<TH2I*> (mNumParticles);
	fHistDeltaPhi = std::vector<TH2I*> (mNumParticles);
	fHistKerVsPx = std::vector<TH2I*> (mNumParticles);
	fHistKerVsPy = std::vector<TH2I*> (mNumParticles);
	fHistKerVsPz = std::vector<TH2I*> (mNumParticles);
	fHistMutualAngle = std::vector< std::vector<TH1I*> > (mNumParticles);
	fHistEnergy2Particle = std::vector< std::vector<TH2I*> > (mNumParticles);
	fHistEnergy2ParticleUC = std::vector< std::vector<TH2I*> > (mNumParticles);
	
//-------------------------------------------------BW_20140521----------------------------------------------------
//-----------------------------creating a PtransPlong along polarization direction--------------------------------

	fHistPlongPtransPol = std::vector<TH2I*> (mNumParticles);
	fHistThetaPol = std::vector<TH1I*> (mNumParticles);
//----------------------------------------------------------------------------------------------------------------	
	
	for (UInt_t i=0; i<mNumParticles; i++)
	{
		// decide if we need spectra for electrons or ions
		if (fMomentumCalculators[i]->GetMassAu() == 1.)
			Particle = "electrons";
		else 
			Particle = "ions";
		
		fieldname = basename + Particle + "_hist_phi_bins";
		Int_t HistPhiBins = fConfigFile->read(fieldname.Data(), 360);
		fieldname = basename + Particle + "_hist_theta_bins";
		Int_t HistThetaBins = fConfigFile->read(fieldname.Data(), 180);
		
		MomBinsName = basename + Particle + "_hist_mom_bins";
		Int_t HistMomBins = fConfigFile->read(MomBinsName.Data(), 100);
		//Int_t HistMomBins = 1500;	//this is selected so that all momentum plots have a bin number of 1500.
		MomMinName = basename + Particle + "_hist_mom_min";
		Float_t HistMomMin = fConfigFile->read(MomMinName.Data(), -50.);
		MomMaxName = basename + Particle + "_hist_mom_max";
		Float_t HistMomMax = fConfigFile->read(MomMaxName.Data(), 50.);
		
		EnergyBinsName = basename + Particle + "_hist_energy_bins";
		Int_t HistEnergyBins = fConfigFile->read(EnergyBinsName.Data(), 100);
		EnergyMinName = basename + Particle + "_hist_energy_min";
		Float_t HistEnergyMin = fConfigFile->read(EnergyMinName.Data(), 0.);
		EnergyMaxName = basename + Particle + "_hist_energy_max";
		Float_t HistEnergyMax = fConfigFile->read(EnergyMaxName.Data(), 100.);
		
		fieldname = basename + Particle + "_hist_tof_min";
		Double_t HistTofMin = CalcConf->read (fieldname.Data(), 0.);
		fieldname = basename + Particle + "_hist_tof_max";
		Double_t HistTofMax = CalcConf->read (fieldname.Data(), 1.);
		fieldname = basename + Particle + "_hist_tof_bins";
		Int_t HistTofBins = CalcConf->read (fieldname.Data(), 100);
		
		fieldname = basename + Particle + "_hist_xy_min";
		Double_t HistXyMin = CalcConf->read (fieldname.Data(), -1.);
		fieldname = basename + Particle + "_hist_xy_max";
		Double_t HistXyMax = CalcConf->read (fieldname.Data(), 1.);
		fieldname = basename + Particle + "_hist_xy_bins";
		Int_t HistXyBins = CalcConf->read (fieldname.Data(), 100);
		
		folder = basefolder + "/Coinc/" + mShortName + "/" + mParticleNames[i] + "/";
		
		// Momenta of each particle
		hname = "Px_" + mParticleNames[i] + "_" + mShortName;
		htitle = "X momentum " + mParticleNames[i] + " for " + mLongName + " coincidence";
		hxtitle = "Px " + mParticleNames[i] + " (a.u.)";
		fHistPx[i] = MakeH1<TH1I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, folder, hxtitle);
		
		hname = "Py_" + mParticleNames[i] + "_" + mShortName;
		htitle = "Y momentum " + mParticleNames[i] + " for " + mLongName + " coincidence";
		hxtitle = "Py " + mParticleNames[i] + " (a.u.)";
		fHistPy[i] = MakeH1<TH1I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, folder, hxtitle);
		
		hname = "Pz_" + mParticleNames[i] + "_" + mShortName;
		htitle = "Z momentum " + mParticleNames[i] + " for " + mLongName + " coincidence";
		hxtitle = "Pz " + mParticleNames[i] + " (a.u.)";
		fHistPz[i] = MakeH1<TH1I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, folder, hxtitle);
		
		hname = "Pyx_" + mParticleNames[i] + "_" + mShortName;
		htitle = "Y vs. X momentum " + mParticleNames[i] + " for " + mLongName + " coincidence";
		hxtitle = "Px " + mParticleNames[i] + " (a.u.)";
		hytitle = "Py " + mParticleNames[i] + " (a.u.)";
		fHistPxy[i] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, hxtitle, hytitle);
		
		hname = "Pxz_" + mParticleNames[i] + "_" + mShortName;
		htitle = "X vs. Z momentum " + mParticleNames[i] + " for " + mLongName + " coincidence";
		hxtitle = "Pz " + mParticleNames[i] + " (a.u.)";
		hytitle = "Px " + mParticleNames[i] + " (a.u.)";
		fHistPxz[i] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, hxtitle, hytitle);
		
		hname = "Pyz_" + mParticleNames[i] + "_" + mShortName;
		htitle = "Y vs. Z momentum " + mParticleNames[i] + " for " + mLongName + " coincidence";
		hxtitle = "Pz " + mParticleNames[i] + " (a.u.)";
		hytitle = "Py " + mParticleNames[i] + " (a.u.)";
		fHistPyz[i] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, hxtitle, hytitle);
		
		hname = "RadTof_" + mParticleNames[i] + "_" + mShortName;
		htitle = "Radius vs. Tof " + mParticleNames[i] + " for " + mLongName + " coincidence";
		hxtitle = "Tof_" + mParticleNames[i] + " (ns)";
		hytitle = "Radius " + mParticleNames[i] + " (mm)";
		fHistRadTof[i] = MakeH2<TH2I>(hname, htitle, HistTofBins, HistTofMin, HistTofMax, HistXyBins/2, 0., HistXyMax, folder, hxtitle, hytitle);
		
		hname = "X_Tof_" + mParticleNames[i] + "_" + mShortName;
		htitle = "X vs. Tof " + mParticleNames[i] + " for " + mLongName + " coincidence";
		hxtitle = "Tof_" + mParticleNames[i] + " (ns)";
		hytitle = "X " + mParticleNames[i] + " (mm)";
		fHistXTof[i] = MakeH2<TH2I>(hname, htitle, HistTofBins, HistTofMin, HistTofMax, HistXyBins, HistXyMin, HistXyMax, folder, hxtitle, hytitle);
		
		hname = "Y_Tof_" + mParticleNames[i] + "_" + mShortName;
		htitle = "Y vs. Tof " + mParticleNames[i] + " for " + mLongName + " coincidence";
		hxtitle = "Tof_" + mParticleNames[i] + " (ns)";
		hytitle = "Y " + mParticleNames[i] + " (mm)";
		fHistYTof[i] = MakeH2<TH2I>(hname, htitle, HistTofBins, HistTofMin, HistTofMax, HistXyBins, HistXyMin, HistXyMax, folder, hxtitle, hytitle);
		
		// Angles and energy
		folder = basefolder + "/Coinc/" + mShortName + "/" + mParticleNames[i] + "/energy";
		
		hname = "Energy_" + mParticleNames[i] + "_" + mShortName;
		htitle = "Kin. energy " + mParticleNames[i] + " for " + mLongName + " coincidence";
		fHistEnergy[i] = MakeH1<TH1I>(hname, htitle, HistEnergyBins, HistEnergyMin, HistEnergyMax, folder, "Energy (eV)");
		
		hname = "KerVsEnergy_" + mParticleNames[i] + "_" + mShortName;
		htitle = "Kinetic energy relase vs. " + mParticleNames[i] + " Kin. energy for " + mLongName + " coincidence";
		hxtitle = "Energy " + mParticleNames[i] + " (eV)";
		fHistKerVsEnergy[i] = MakeH2<TH2I>(hname, htitle, HistEnergyBins, HistEnergyMin, HistEnergyMax, HistESumBins, HistESumMin, HistESumMax, folder, hxtitle, "KER (eV)");
		
		fHistEnergy2Particle[i] = std::vector<TH2I*> (mNumParticles);
		fHistEnergy2ParticleUC[i] = std::vector<TH2I*> (mNumParticles);
		for (UInt_t j=0; j<mNumParticles; j++)
			if (j != i)
			{
				// decide if we need spectra for electrons or ions
				TString OtherParticle;
				if (fMomentumCalculators[i]->GetMassAu() == 1.)
					OtherParticle = "electrons";
				else 
					OtherParticle = "ions";
				
				fieldname = basename + OtherParticle + "_hist_energy_bins";
				Int_t HistOtherEnergyBins = fConfigFile->read(fieldname.Data(), 100);
				fieldname = basename + OtherParticle + "_hist_energy_min";
				Float_t HistOtherEnergyMin = fConfigFile->read(fieldname.Data(), 0.);
				fieldname = basename + OtherParticle + "_hist_energy_max";
				Float_t HistOtherEnergyMax = fConfigFile->read(fieldname.Data(), 100.);

				hname = "EnergyCorr_" + mParticleNames[i] + mParticleNames[j] + "_" + mShortName;
				htitle  = "Energy correlation between " + mParticleNames[i] + " and " + mParticleNames[j] + " in " + mShortName + " coincidence";
				hxtitle = "Energy " + mParticleNames[j] + " (eV)";
				hytitle = "Energy " + mParticleNames[i] + " (eV)";
				fHistEnergy2Particle[i][j] = MakeH2<TH2I>(hname, htitle, HistOtherEnergyBins, HistOtherEnergyMin, HistOtherEnergyMax, HistEnergyBins, HistEnergyMin, HistEnergyMax, folder, hxtitle, hytitle);
				
				hname = "EnergyUnCorr_" + mParticleNames[i] + mParticleNames[j] + "_" + mShortName;
				htitle  = "Energy un-correlation between " + mParticleNames[i] + " and " + mParticleNames[j] + " in " + mShortName + " coincidence";
				hxtitle = "Energy " + mParticleNames[j] + " (eV)";
				hytitle = "Energy " + mParticleNames[i] + " (eV)";
				fHistEnergy2ParticleUC[i][j] = MakeH2<TH2I>(hname, htitle, HistOtherEnergyBins, HistOtherEnergyMin, HistOtherEnergyMax, HistEnergyBins, HistEnergyMin, HistEnergyMax, folder, hxtitle, hytitle);
				
				//NOTE: Here you can add momentum=momentum correlation plots between two particles in a n-particle coincide, just analoguous to fHistEnergy2Particle
			}
			
		folder = basefolder + "/Coinc/" + mShortName + "/" + mParticleNames[i] + "/angles";
		
		hname = "Phi_" + mParticleNames[i] + "_" + mShortName;
		htitle = "Azimuthal angle " + mParticleNames[i] + " for " + mLongName + " coincidence";
		fHistPhi[i] = MakeH1<TH1I>(hname, htitle, HistPhiBins, 0, 360, folder, "Phi (degrees)");
		
		hname = "Theta_" + mParticleNames[i] + "_" + mShortName;
		htitle = "Polar angle " + mParticleNames[i] + " for " + mLongName + " coincidence";
		fHistTheta[i] = MakeSinusoidalH1<TH1I>(hname, htitle, HistThetaBins, 0, 180, folder, "Theta (degrees)");
		
		hname = "Spherical_" + mParticleNames[i] + "_" + mShortName;
		htitle = "Solid angle emission pattern " + mParticleNames[i] + " for " + mLongName + " coincidence";
		fHistShperical[i] = MakeSphericalH2<TH2I>(hname, htitle, HistPhiBins/4, 0, 360, HistThetaBins/4, 0, 180, folder, "Phi (degrees)", "Theta (degrees)");
		
		hname = "Ptrans_Vs_Plong" + mParticleNames[i] + "_" + mShortName;
		htitle = "Pattern of Ptrans VS Plong" + mParticleNames[i] + " for " + mLongName + " coincidence";
		hxtitle = "Plong " + mParticleNames[i] + " (a.u.)";
		hytitle = "Ptrans " + mParticleNames[i] + " (a.u.)";
		fHist3Dmom[i] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, 0, HistMomMax, folder, hxtitle, hytitle);
		
		hname = "radius_Vs_Plong" + mParticleNames[i] + "_" + mShortName;
		htitle = "Pattern of Ptrans VS Plong" + mParticleNames[i] + " for " + mLongName + " coincidence";
		hxtitle = "Plong " + mParticleNames[i] + " (a.u.)";
		hytitle = "radius " + mParticleNames[i] + " (mm)";
		fHistradiusmom[i] = MakeH2<TH2I>(hname, htitle, 1000, -1, 1, 1000, 0, 40, folder, hxtitle, hytitle);
		


		// Mutual angles
		fHistMutualAngle[i] = std::vector<TH1I*> (mNumParticles);
		for (UInt_t j=0; j<mNumParticles; j++)
			if (j != i)
			{
				hname = "Angle_" + mParticleNames[i] + mParticleNames[j] + "_" + mShortName;
				htitle  = "Angle between " + mParticleNames[i] + " and " + mParticleNames[j] + " in " + mShortName + " coincidence";
				fHistMutualAngle[i][j] = MakeSinusoidalH1<TH1I>(hname, htitle, HistThetaBins, 0, 180, folder);
			}
			
//-------------------------------------------------BW_20140521----------------------------------------------------
//-----------------------------creating a PtransPlong along polarization direction--------------------------------

		folder = basefolder + "/Coinc/" + mShortName + "/" + mParticleNames[i] + "/polarization_frame";
		
		hname = "Ptrans_Plong_Pol_" + mParticleNames[i] + "_" + mShortName;
		htitle = "polarization frame: Transverse (radial) momentum vs. longitudinal momentum" + mParticleNames[i] + " for " + mLongName + " coincidence";
		hxtitle = "Plong " + mParticleNames[i] + " (a.u.)";
		hytitle = "Ptrans " + mParticleNames[i] + " (a.u.)";
		fHistPlongPtransPol[i] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, 0, HistMomMax, folder, hxtitle, hytitle);
		
		hname = "Theta_Pol_" + mParticleNames[i] + "_" + mShortName;
		htitle = "Polar angle pol " + mParticleNames[i] + " for " + mLongName + " coincidence";
		fHistThetaPol[i] = MakeSinusoidalH1<TH1I>(hname, htitle, HistThetaBins, 0, 180, folder, "Theta (degrees)");

//----------------------------------------------------------------------------------------------------------------	
		
		// Spectra showing individual momentum components vs. sum
		folder = basefolder + "/Coinc/" + mShortName + "/" + mParticleNames[i] + "/VsSum";
		
		hname = "PxSum_" + mShortName + "VsPx_" + mParticleNames[i];
		htitle = "X Momentum sum " + mLongName + " vs X momentum " + mParticleNames[i];
		hxtitle = "Px " + mParticleNames[i] + " (a.u.)";
		fHistPxSumVsPx[i] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistSumBins, HistSumMin, HistSumMax, folder, hxtitle, "PxSum (a.u.)");
		
		hname = "PySum_" + mShortName + "VsPy_" + mParticleNames[i];
		htitle = "Y Momentum sum " + mLongName + " vs Y momentum " + mParticleNames[i];
		hxtitle = "Py " + mParticleNames[i] + " (a.u.)";
		fHistPySumVsPy[i] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistSumBins, HistSumMin, HistSumMax, folder, hxtitle, "PySum (a.u.)");
		
		hname = "PzSum_" + mShortName + "VsPz_" + mParticleNames[i];
		htitle = "Z Momentum sum " + mLongName + " vs Z momentum " + mParticleNames[i];
		hxtitle = "Pz " + mParticleNames[i] + " (a.u.)";
		fHistPzSumVsPz[i] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistSumBins, HistSumMin, HistSumMax, folder, hxtitle, "PzSum (a.u.)");
		
		//graph showing the px momentum of on electron vs the -Sum of the other particles (correlation plot)
		hname = "X_Correlation_Graph_" + mShortName + "_case_of_" + mParticleNames[i];
		htitle = "Correlation plot : Reconstructed Px of electron 2 vs Px electron 1 for NSDI of " + mParticleNames[i];
		//hxtitle = "Px " + mParticleNames[i] + " (a.u.)";
		fHistPxel2VsPxel1[i] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, "Px el 1 (a.u.)", "Px el 2 (a.u.)");

		//graph showing the px momentum of on electron vs the -Sum of the other particles (correlation plot) but only when 1 electron is detected
		hname = "X_Correlation_Graph_1_Hit_" + mShortName + "_case_of_" + mParticleNames[i];
		htitle = "Correlation plot (1 Hit) : Reconstructed Px of electron 2 vs Px electron 1 for NSDI of " + mParticleNames[i];
		//hxtitle = "Px " + mParticleNames[i] + " (a.u.)";
		fHistPxel2VsPxel11hit[i] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, "Px el 1 (a.u.)", "Px el 2 (a.u.)");

		//symmetrized graph showing the px momentum of on electron vs the -Sum of the other particles (correlation plot) but only when 1 electron is detected
		hname = "X_Sym_Correlation_Graph_1_Hit_" + mShortName + "case_of_" + mParticleNames[i];
		htitle = "Correlation plot (1 Hit) : Reconstructed Px of electron 2 vs Px electron 1 for NSDI of " + mParticleNames[i];
		//hxtitle = "Px " + mParticleNames[i] + " (a.u.)";
		fHistPxel2VsPxel11hitsym[i] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, "Px el 1 (a.u.)", "Px el 2 (a.u.)");
		
		//graph showing the py momentum of on electron vs the -Sum of the other particles (correlation plot)
		hname = "Y_Correlation_Graph_" + mShortName + "_case_of_" + mParticleNames[i];
		htitle = "Correlation plot : Reconstructed Py of electron 2 vs Py electron 1 for NSDI of " + mParticleNames[i];
		//hxtitle = "Py " + mParticleNames[i] + " (a.u.)";
		fHistPyel2VsPyel1[i] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, "Py el 1 (a.u.)", "Py el 2 (a.u.)");

		//graph showing the py momentum of on electron vs the -Sum of the other particles (correlation plot) but only when 1 electron is detected
		hname = "Y_Correlation_Graph_1_Hit_" + mShortName + "_case_of_" + mParticleNames[i];
		htitle = "Correlation plot (1 Hit) : Reconstructed Py of electron 2 vs Py electron 1 for NSDI of " + mParticleNames[i];
		//hxtitle = "Py " + mParticleNames[i] + " (a.u.)";
		fHistPyel2VsPyel11hit[i] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, "Py el 1 (a.u.)", "Py el 2 (a.u.)");

		//symmetrized graph showing the py momentum of on electron vs the -Sum of the other particles (correlation plot) but only when 1 electron is detected
		hname = "Y_Sym_Correlation_Graph_1_Hit_" + mShortName + "case_of_" + mParticleNames[i];
		htitle = "Correlation plot (1 Hit) : Reconstructed Py of electron 2 vs Py electron 1 for NSDI of " + mParticleNames[i];
		//hxtitle = "Py " + mParticleNames[i] + " (a.u.)";
		fHistPyel2VsPyel11hitsym[i] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, "Py el 1 (a.u.)", "Py el 2 (a.u.)");
		
		//graph showing the pz momentum of on electron vs the -Sum of the other particles (correlation plot)
		hname = "Z_Correlation_Graph_" + mShortName + "_case_of_" + mParticleNames[i];
		htitle = "Correlation plot : Reconstructed Pz of electron 2 vs Pz electron 1 for NSDI of " + mParticleNames[i];
		//hxtitle = "Pz " + mParticleNames[i] + " (a.u.)";
		fHistPzel2VsPzel1[i] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, "Pz el 1 (a.u.)", "Pz el 2 (a.u.)");

		//graph showing the pz momentum of on electron vs the -Sum of the other particles (correlation plot) but only when 1 electron is detected
		hname = "Z_Correlation_Graph_1_Hit_" + mShortName + "_case_of_" + mParticleNames[i];
		htitle = "Correlation plot (1 Hit) : Reconstructed Pz of electron 2 vs Pz electron 1 for NSDI of " + mParticleNames[i];
		//hxtitle = "Pz " + mParticleNames[i] + " (a.u.)";
		fHistPzel2VsPzel11hit[i] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, "Pz el 1 (a.u.)", "Pz el 2 (a.u.)");

		//symmetrized graph showing the pz momentum of on electron vs the -Sum of the other particles (correlation plot) but only when 1 electron is detected
		hname = "Z_Sym_Correlation_Graph_1_Hit_" + mShortName + "case_of_" + mParticleNames[i];
		htitle = "Correlation plot (1 Hit) : Reconstructed Pz of electron 2 vs Pz electron 1 for NSDI of " + mParticleNames[i];
		//hxtitle = "Pz " + mParticleNames[i] + " (a.u.)";
		fHistPzel2VsPzel11hitsym[i] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, "Pz el 1 (a.u.)", "Pz el 2 (a.u.)");



		hname = "Px_" + mParticleNames[i] + "VsPxOther_" + mShortName;
		htitle = "X momentum " + mParticleNames[i] + " vs. sum of other X momenta in " + mLongName + " coincidence";
		hxtitle = "PxSum - Px " + mParticleNames[i] + " (a.u.)";
		hytitle = "Px " + mParticleNames[i] + " (a.u.)";
		fHistPxVsOther[i] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, hxtitle, hytitle);
		
		hname = "Py_" + mParticleNames[i] + "VsPyOther_" + mShortName;
		htitle = "Y momentum " + mParticleNames[i] + " vs. sum of other Y momenta in " + mLongName + " coincidence";
		hxtitle = "PySum - Py " + mParticleNames[i] + " (a.u.)";
		hytitle = "Py " + mParticleNames[i] + " (a.u.)";
		fHistPyVsOther[i] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, hxtitle, hytitle);
		
		hname = "Pz_" + mParticleNames[i] + "VsPzOther_" + mShortName;
		htitle = "Z momentum " + mParticleNames[i] + " vs. sum of other Z momenta in " + mLongName + " coincidence";
		hxtitle = "PzSum - Pz " + mParticleNames[i] + " (a.u.)";
		hytitle = "Pz " + mParticleNames[i] + " (a.u.)";
		fHistPzVsOther[i] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, hxtitle, hytitle);
		
		hname = "DeltaPhi_" + mParticleNames[i] + mShortName;
		htitle = "DeltaPhi vs. longitudinal momentum for " + mParticleNames[i] + " in " + mLongName + " conincidence";
		fHistDeltaPhi[i] = MakeH2<TH2I>(hname, htitle, 200, 30, 130, 1360, -360, 720, folder, "Tof [ns]" , "DeltaPhi [degree]");
		
		// Spectra showing Kinetic energy release vs. individual particles' momenta
		hytitle = "KER (eV)";
		hname = "Ker_" + mShortName + "VsPx_" + mParticleNames[i];
		htitle = "Kinetic energie release of " + mLongName + " vs X momentum " + mParticleNames[i];
		hxtitle = "Px " + mParticleNames[i] + " (a.u.)";
		fHistKerVsPx[i] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistESumBins, HistESumMin, HistESumMax, folder, hxtitle, hytitle);
		
		hname = "Ker_" + mShortName + "VsPy_" + mParticleNames[i];
		htitle = "Kinetic energie release of " + mLongName + " vs Y momentum " + mParticleNames[i];
		hxtitle = "Py " + mParticleNames[i] + " (a.u.)";
		fHistKerVsPy[i] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistESumBins, HistESumMin, HistESumMax, folder, hxtitle, hytitle);
		
		hname = "Ker_" + mShortName + "VsPz_" + mParticleNames[i];
		htitle = "Kinetic energie release of " + mLongName + " vs Z momentum " + mParticleNames[i];
		hxtitle = "Pz " + mParticleNames[i] + " (a.u.)";
		fHistKerVsPz[i] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistESumBins, HistESumMin, HistESumMax, folder, hxtitle, hytitle);
		
		
	}

	folder = basefolder + "/Coinc/" + mShortName;

//------------------------------------------------------------------------------------------------------------------------------------------------------
// 	hname = "Plong_ele1_vs_ele2_" + mShortName;
// 	htitle = "Longtitudinal momentum ele1_vs_ele2" +mLongName;
// 	fPlong_e1_vs_e2_Hist = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, "Plong_ele1 (a.u.)", "Plong_ele2 (a.u.)");
// 	
// 	hname = "Ptrans_ele1_vs_ele2_" + mShortName;
// 	htitle = "Transverse momentum ele1_vs_ele2" +mLongName;
// 	fPtrans_e1_vs_e2_Hist = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, "Ptrans_ele1 (a.u.)", "Ptrans_ele2 (a.u.)");
//----------------------------------------------------------------------------------------------------------------------------------kkaleris, 14-05-2013
	//NOTE: See line 331, asenft 2013-09-06
	
	hname = "NumCoinc_" + mShortName;
	htitle = "No. of " + mLongName + " coincicendences per event";
	fHistNumCoincidences = MakeH1<TH1I>(hname, htitle, HistNumBins, -0.5, static_cast<Double_t>(HistNumBins)-0.5, folder );


	//-------------------//
	// Create conditions //
	//-------------------//
	folder = basefolder + "/Coinc/" + mShortName;
	
	cname = "c_PxSum_" + mShortName;
	ctitle = "Condition for X momentum conservation for " + mLongName;
	hname = "PxSum_" + mShortName;
	fConPxSum = MakeWinCon(cname, ctitle, hname, folder);
	
	cname = "c_PySum_" + mShortName;
	ctitle = "Condition for Y momentum conservation for " + mLongName;
	hname = "PySum_" + mShortName;
	fConPySum = MakeWinCon(cname, ctitle, hname, folder);
	
	cname = "c_PzSum_" + mShortName;
	ctitle = "Condition for Z momentum conservation for " + mLongName;
	hname = "PzSum_" + mShortName;
	fConPzSum = MakeWinCon(cname, ctitle, hname, folder);
	
	cname = "c_Ker_" + mShortName;
	ctitle = "Condition on kinetic energy release for " + mLongName;
	hname = fHistKer->GetName();
	fConKer = MakeWinCon(cname, ctitle, hname, folder);
	
	//-----------------//
	// Create Pictures //
	//-----------------//
	
	folder = basefolder + "/Coinc/" + mShortName;
	
	pname = "PicSums_" + mShortName;
	ptitle = "Momentum sums for " + mLongName;
	fPicSums = MakePicture(pname, ptitle, folder, 1, 3);
	AddCondToPicture(fConPxSum, fPicSums, 0, 0);
	AddCondToPicture(fConPySum, fPicSums, 0, 1);
	AddCondToPicture(fConPzSum, fPicSums, 0, 2);
	
	pname = "PicPxVsSum_" + mShortName;
	ptitle = "Calibration check for X momentum using momentum sum for " + mLongName;
	fPicPxSum = MakePicture(pname, ptitle, folder, (mNumParticles-1)/2+1, 2);
	
	pname = "PicPyVsSum_" + mShortName;
	ptitle = "Calibration check for Y momentum using momentum sum for " + mLongName;
	fPicPySum = MakePicture(pname, ptitle, folder, (mNumParticles-1)/2+1, 2);
	
	pname = "PicPzVsSum_" + mShortName;
	ptitle = "Calibration check for Z momentum using momentum sum for " + mLongName;
	fPicPzSum = MakePicture(pname, ptitle, folder, (mNumParticles-1)/2+1, 2);
	
	pname = "PicPxVsOther_" + mShortName;
	ptitle = "Calibration check for X momentum using momenta for " + mLongName;
	fPicPxVsOther = MakePicture(pname, ptitle, folder, (mNumParticles-1)/2+1, 2);
	
	pname = "PicPyVsOther_" + mShortName;
	ptitle = "Calibration check for Y momentum using momenta sum for " + mLongName;
	fPicPyVsOther = MakePicture(pname, ptitle, folder, (mNumParticles-1)/2+1, 2);
	
	pname = "PicPzvsOther_" + mShortName;
	ptitle = "Calibration check for Z momentum using momenta sum for " + mLongName;
	fPicPzVsOther = MakePicture(pname, ptitle, folder, (mNumParticles-1)/2+1, 2);
	
	fPicPartMom = std::vector<TGo4Picture*> (mNumParticles);
	fPicPartSumX = std::vector<TGo4Picture*> (mNumParticles);
	fPicPartSumY = std::vector<TGo4Picture*> (mNumParticles);
	fPicPartSumZ = std::vector<TGo4Picture*> (mNumParticles);
	fPicKerVsMomenta = std::vector<TGo4Picture*> (mNumParticles);
	for (UShort_t i=0; i<mNumParticles; i++)
	{
		// decide if we need spectra for electrons or ions
		if (fMomentumCalculators[i]->GetMassAu() == 1.)
			Particle = "electrons";
		else 
			Particle = "ions";
		
		MomMinName = basename + Particle + "_hist_mom_min";
		Float_t HistMomMin = fConfigFile->read(MomMinName.Data(), -50.);
		MomMaxName = basename + Particle + "_hist_mom_max";
		Float_t HistMomMax = fConfigFile->read(MomMaxName.Data(), 50.);
		
		AddHistToPicture(fHistPxSumVsPx[i], fPicPxSum, i/2, i%2);
		AddLineToPicture(HistMomMin, 0, HistMomMax, 0, fPicPxSum, i/2, i%2);
		AddHistToPicture(fHistPySumVsPy[i], fPicPySum, i/2, i%2);
		AddLineToPicture(HistMomMin, 0, HistMomMax, 0, fPicPySum, i/2, i%2);
		AddHistToPicture(fHistPzSumVsPz[i], fPicPzSum, i/2, i%2);
		AddLineToPicture(HistMomMin, 0, HistMomMax, 0, fPicPzSum, i/2, i%2);
		
		AddHistToPicture(fHistPxVsOther[i], fPicPxVsOther, i/2, i%2);
		AddLineToPicture(HistMomMin, HistMomMax, HistMomMax, HistMomMin, fPicPxVsOther, i/2, i%2);
		AddHistToPicture(fHistPyVsOther[i], fPicPyVsOther, i/2, i%2);
		AddLineToPicture(HistMomMin, HistMomMax, HistMomMax, HistMomMin, fPicPyVsOther, i/2, i%2);
		AddHistToPicture(fHistPzVsOther[i], fPicPzVsOther, i/2, i%2);
		AddLineToPicture(HistMomMin, HistMomMax, HistMomMax, HistMomMin, fPicPzVsOther, i/2, i%2);
		
		folder = basefolder + "/Coinc/" + mShortName + "/" + mParticleNames[i];
		
		pname = "PicMom_" + mParticleNames[i] + "_" + mShortName;
		ptitle = "Momentum overview for " + mParticleNames[i] + " in " + mLongName + " coincidence";
		fPicPartMom[i] = MakePicture(pname, ptitle, folder, 2, 3);
		AddHistToPicture(fHistPx[i], fPicPartMom[i], 0, 0);
		AddHistToPicture(fHistPy[i], fPicPartMom[i], 0, 1);
		AddHistToPicture(fHistPz[i], fPicPartMom[i], 0, 2);
		AddHistToPicture(fHistPxy[i], fPicPartMom[i], 1, 0);
		AddHistToPicture(fHistPxz[i], fPicPartMom[i], 1, 1);
		AddHistToPicture(fHistPyz[i], fPicPartMom[i], 1, 2);
		
		pname = "PicXsum_" + mParticleNames[i] + "_" + mShortName;
		ptitle = "X momentum (sum) overview for  " + mParticleNames[i] + " in " + mLongName + " coincidence";
		fPicPartSumX[i] = MakePicture(pname, ptitle, folder, 2, 2);
		AddHistToPicture(fHistPxSumVsPx[i], fPicPartSumX[i], 0, 0);
		AddLineToPicture(HistMomMin, 0, HistMomMax, 0, fPicPartSumX[i], 0, 0);
		AddHistToPicture(fHistPxVsOther[i], fPicPartSumX[i], 0, 1);
		AddLineToPicture(HistMomMin, HistMomMax, HistMomMax, HistMomMin, fPicPartSumX[i], 0, 1);
		AddCondToPicture(fConPxSum, fPicPartSumX[i], 1, 0);
		AddHistToPicture(fHistPx[i], fPicPartSumX[i], 1, 1);
		
		pname = "PicYsum_" + mParticleNames[i] + "_" + mShortName;
		ptitle = "Y momentum (sum) overview for  " + mParticleNames[i] + " in " + mLongName + " coincidence";
		fPicPartSumY[i] = MakePicture(pname, ptitle, folder, 2, 2);
		AddHistToPicture(fHistPySumVsPy[i], fPicPartSumY[i], 0, 0);
		AddLineToPicture(HistMomMin, 0, HistMomMax, 0, fPicPartSumY[i], 0, 0);
		AddHistToPicture(fHistPyVsOther[i], fPicPartSumY[i], 0, 1);
		AddLineToPicture(HistMomMin, HistMomMax, HistMomMax, HistMomMin, fPicPartSumY[i], 0, 1);
		AddCondToPicture(fConPySum, fPicPartSumY[i], 1, 0);
		AddHistToPicture(fHistPy[i], fPicPartSumY[i], 1, 1);
		
		pname = "PicZsum_" + mParticleNames[i] + "_" + mShortName;
		ptitle = "Z momentum (sum) overview for  " + mParticleNames[i] + " in " + mLongName + " coincidence";
		fPicPartSumZ[i] = MakePicture(pname, ptitle, folder, 2, 2);
		AddHistToPicture(fHistPzSumVsPz[i], fPicPartSumZ[i], 0, 0);
		AddTF1LineToPicture(HistMomMin, 0, HistMomMax, 0, fPicPartSumZ[i], 0, 0);
		AddHistToPicture(fHistPzVsOther[i], fPicPartSumZ[i], 0, 1);
		AddTF1LineToPicture(HistMomMin, HistMomMax, HistMomMax, HistMomMin, fPicPartSumZ[i], 0, 1);
		AddCondToPicture(fConPzSum, fPicPartSumZ[i], 1, 0);
		AddHistToPicture(fHistPz[i], fPicPartSumZ[i], 1, 1);
		
		pname = "PicKer_" + mShortName + "VsMom_" + mParticleNames[i];
		ptitle = "KER vs individual momentum components of " + mParticleNames[i] + " in " + mLongName + " coincidence";
		fPicKerVsMomenta[i] = MakePicture(pname, ptitle, folder, 1, 3);
		AddHistToPicture(fHistKerVsPx[i], fPicKerVsMomenta[i], 0, 0);
		AddHistToPicture(fHistKerVsPy[i], fPicKerVsMomenta[i], 0, 1);
		AddHistToPicture(fHistKerVsPz[i], fPicKerVsMomenta[i], 0, 2);
	}

	// False coincidence object
	FalseParticle.SetXYZ(0,0,0);
	// Init Newton plots if necessary
	if (mNumParticles == 3)
		InitNewtonPlots(CalcConf);
}

/**
 * \brief Clear internal values for next event
 */
void TRemiCalcProcCoincidences::Clear()
{	
	mFoundCoincidences.clear();
}

/** 
 * \brief Finds coincidences in the momentum data
 * \param Coincidences Reference to the vector of coincidences owned by the TRemiCalcProc processor
 */
void TRemiCalcProcCoincidences::FindCoincidences(vector< TRemiCoincidence >& Coincidences)
{
	// Set all iterators to their respective particle list
	for (UInt_t i=0; i<mNumParticles; i++)
	{
		fPartBegins[i] = fMomentumCalculators[i]->GetCalculatedParticles().begin();
		fPartIts[i] = fPartBegins[i];
		fPartEnds[i] = fMomentumCalculators[i]->GetCalculatedParticles().end();
	}	

	if (mNumParticles)
		while (GetNextParticle(fPartIts, 0)) // This now loops automatically through all possible combinations of particle coincidences
		{
			// Calculate momentum sum and KER
			mMomentumSum.Null();
			Float_t Ker = 0;
			for (UInt_t i=0; i<mNumParticles; i++)
			{
				mMomentumSum += (*fPartIts[i])->Mom();
				Ker += (*fPartIts[i])->Energy();
			}
			
			// Check momentum sum conditions
			if ( fConPxSum->Test(mMomentumSum.X()) && fConPySum->Test(mMomentumSum.Y()) && fConPzSum->Test(mMomentumSum.Z()) && fConKer->Test(Ker) )
			{
				TRemiCoincidence NewCoincidence (mIdentifier, mNumParticles);
				for (UInt_t i=0; i<mNumParticles; i++)
					NewCoincidence.SetParticle(i, *(*fPartIts[i]));
				NewCoincidence.SetMomentumSum(mMomentumSum);
				NewCoincidence.CalculateKer();
				
				// If we have a species more than once in the definition of this coincidence handler we have to check if we have created a duplicate coincidence and discard this one
				if (mHaveSameSpecies)
				{
					Bool_t IsIdentical = kFALSE;
					for (std::vector<TRemiCoincidence>::iterator CoinIt = Coincidences.begin(); CoinIt != Coincidences.end(); CoinIt++)
						if (*CoinIt == NewCoincidence)
						{
							IsIdentical = kTRUE;
							break;
						}
					if (!IsIdentical)
					{
						Coincidences.push_back(NewCoincidence);
						mFoundCoincidences.push_back(&Coincidences.back());
					}
					// Note: If IsIdentical is true, nothing will be done!
				}
				else	// This handler is defined with distinct species
				{
					Coincidences.push_back(NewCoincidence);
					mFoundCoincidences.push_back(&Coincidences.back());
				}
			}
			
			++(fPartIts.back()); // Only the iterator of the deepest recursion level is incremented and the surch continues...
		}
}

/**
 * \brief Recursively searches the momentum vector for coincidences
 * \param PartIts Reference to vector of iterators on the particle vector
 * \param Particles Reference to the vector of particles
 * \param Level Level of recursion
 */
Bool_t TRemiCalcProcCoincidences::GetNextParticle(std::vector< std::vector<TRemiParticle*>::iterator > &PartIts, UInt_t Level)
{
	while (PartIts[Level] != fPartEnds[Level])
	{
		if ( (Level==0) || CheckUnique(PartIts, Level) ) 
		{	// We have found a particle of the species we are looking for. 
			if (Level == mNumParticles-1)
				return kTRUE; // Have reached deepest level of recursion, e.g. all particles have been found!
			else
			{
				if (GetNextParticle(PartIts, Level+1))
					return kTRUE; // Going back the whole recursion chain if a coincidence was found
				else 
					PartIts[Level+1] = fPartBegins[Level+1]; // have to reset next level iterator because we will now continue searching with the next particle on the current level
			}
		}
		// when we get to this point, no return has been made, so we have to increment current iterator
		++(PartIts[Level]);
	}
	// At this point, no particle was found in this level
	return kFALSE;
}

/**
 * \brief Checks uniqueness of a particle in a coincidence
 * \return False if the Particle at Level is already accessed by an iterator of smaller index
 */
Bool_t TRemiCalcProcCoincidences::CheckUnique(std::vector< __gnu_cxx::__normal_iterator< TRemiParticle**, std::vector< TRemiParticle* > > >& PartIts, UInt_t Level)
{
	for (UInt_t i=0; i<Level; i++)
		if ((*PartIts[Level])->GetTof() == (*PartIts[i])->GetTof())
			return kFALSE;
	return kTRUE;
}


void TRemiCalcProcCoincidences::FillCoincidenceHistograms(Float_t CEP, Int_t counter)
{
	Int_t NumCoincidences = 0; // Count number of coincidences for the current channel
	Float_t a= 0.0;  // variable for plotting the correlation plot
	Float_t b= 0.0;  // variable for plotting the correlation plot
    	Float_t c= 0.0;  // variable for plotting the correlation plot
	Float_t d= 0.0;  // variable for plotting the correlation plot
    	Float_t e= 0.0;  // variable for plotting the correlation plot
	Float_t f= 0.0;  // variable for plotting the correlation plot
    
	TRemiPxyz MomOther; // Temporary object to store the momentum of all other particles in the coincidence
	for (std::vector<TRemiCoincidence*>::iterator CoinIt = mFoundCoincidences.begin(); CoinIt != mFoundCoincidences.end(); ++CoinIt) // iterate through all coincidences recently found by this handler
	{
		// Momentum sums
		fHistPxSum->Fill((*CoinIt)->GetMomentumSum().X());
		fHistPySum->Fill((*CoinIt)->GetMomentumSum().Y());
		fHistPzSum->Fill((*CoinIt)->GetMomentumSum().Z());
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------
		//fPlong_e1_vs_e2_Hist->Fill((*CoinIt)->GetParticle(1).Mom().Z(),(*CoinIt)->GetParticle(2).Mom().Z());
		//fPtrans_e1_vs_e2_Hist->Fill((*CoinIt)->GetParticle(1).Mom().Rho(),(*CoinIt)->GetParticle(2).Mom().Rho());
//----------------------------------------------------------------------------------------------------------------------------------------------kkaleris 14-05-2013		

		for (UInt_t i=0; i<mNumParticles; i++)
		{
			// Individual particles' momenta
			fHistPx[i]->Fill((*CoinIt)->GetParticle(i).Mom().X());
			fHistPy[i]->Fill((*CoinIt)->GetParticle(i).Mom().Y());
			fHistPz[i]->Fill((*CoinIt)->GetParticle(i).Mom().Z());
			fHistPxy[i]->Fill((*CoinIt)->GetParticle(i).Mom().X(), (*CoinIt)->GetParticle(i).Mom().Y());
			fHistPxz[i]->Fill((*CoinIt)->GetParticle(i).Mom().Z(), (*CoinIt)->GetParticle(i).Mom().X());
			fHistPyz[i]->Fill((*CoinIt)->GetParticle(i).Mom().Z(), (*CoinIt)->GetParticle(i).Mom().Y());
			fHistRadTof[i]->Fill( (*CoinIt)->GetParticle(i).Tof(), (*CoinIt)->GetParticle(i).Length());
			fHistXTof[i]->Fill( (*CoinIt)->GetParticle(i).Tof(), (*CoinIt)->GetParticle(i).X());
			fHistYTof[i]->Fill( (*CoinIt)->GetParticle(i).Tof(), (*CoinIt)->GetParticle(i).Y());
			fHistEnergy[i]->Fill((*CoinIt)->GetParticle(i).Energy());
			fHistPhi[i]->Fill((*CoinIt)->GetParticle(i).Mom().Phi());
			fHistTheta[i]->Fill((*CoinIt)->GetParticle(i).Mom().Theta());
			fHistShperical[i]->Fill((*CoinIt)->GetParticle(i).Mom().Phi(), (*CoinIt)->GetParticle(i).Mom().Theta());
			fHist3Dmom[i]->Fill((*CoinIt)->GetParticle(i).Mom().Z(), (*CoinIt)->GetParticle(i).Mom().Rho());
			fHistradiusmom[i]->Fill((*CoinIt)->GetParticle(i).Mom().Z(), sqrt((*CoinIt)->GetParticle(i).X()*(*CoinIt)->GetParticle(i).X()+(*CoinIt)->GetParticle(i).Y()*(*CoinIt)->GetParticle(i).Y()));
			
//-------------------------------------------------BW_20140521----------------------------------------------------
//-----------------------------creating a PtransPlong along polarization direction--------------------------------
		
			//rotating into polarization frame
			(*CoinIt)->GetParticle(i).Mom().RotateZ(-mPolarizationAxis.Phi());
			(*CoinIt)->GetParticle(i).Mom().RotateY(-mPolarizationAxis.Theta());

			fHistPlongPtransPol[i]->Fill((*CoinIt)->GetParticle(i).Mom().Z(), (*CoinIt)->GetParticle(i).Mom().Rho());
			fHistThetaPol[i]->Fill((*CoinIt)->GetParticle(i).Mom().Theta());
			
			//rotating back into spectrometer frame
			(*CoinIt)->GetParticle(i).Mom().RotateY(mPolarizationAxis.Theta());
			(*CoinIt)->GetParticle(i).Mom().RotateZ(mPolarizationAxis.Phi());

//----------------------------------------------------------------------------------------------------------------
			
			// Momentum sum vs. individual particle
			fHistPxSumVsPx[i]->Fill((*CoinIt)->GetParticle(i).Mom().X(), (*CoinIt)->GetMomentumSum().X());
			fHistPySumVsPy[i]->Fill((*CoinIt)->GetParticle(i).Mom().Y(), (*CoinIt)->GetMomentumSum().Y());
			fHistPzSumVsPz[i]->Fill((*CoinIt)->GetParticle(i).Mom().Z(), (*CoinIt)->GetMomentumSum().Z());
			fHistPxel2VsPxel1[i]->Fill((*CoinIt)->GetParticle(i).Mom().X(), -(*CoinIt)->GetMomentumSum().X());
			fHistPyel2VsPyel1[i]->Fill((*CoinIt)->GetParticle(i).Mom().Y(), -(*CoinIt)->GetMomentumSum().Y());
			fHistPzel2VsPzel1[i]->Fill((*CoinIt)->GetParticle(i).Mom().Z(), -(*CoinIt)->GetMomentumSum().Z());		
			
			MomOther = (*CoinIt)->GetMomentumSum() - (*CoinIt)->GetParticle(i).Mom();
			fHistPxVsOther[i]->Fill(MomOther.X(), (*CoinIt)->GetParticle(i).Mom().X());
			fHistPyVsOther[i]->Fill(MomOther.Y(), (*CoinIt)->GetParticle(i).Mom().Y());
			fHistPzVsOther[i]->Fill(MomOther.Z(), (*CoinIt)->GetParticle(i).Mom().Z());
			
			fHistDeltaPhi[i]->Fill((*CoinIt)->GetParticle(i).Tof(), (*CoinIt)->GetParticle(i).Phi() + MomOther.Phi());
			
			fHistKerVsEnergy[i]->Fill((*CoinIt)->GetParticle(i).Energy(), (*CoinIt)->GetKer());
			fHistKerVsPx[i]->Fill((*CoinIt)->GetParticle(i).Mom().X(), (*CoinIt)->GetKer());
			fHistKerVsPy[i]->Fill((*CoinIt)->GetParticle(i).Mom().Y(), (*CoinIt)->GetKer());
			fHistKerVsPz[i]->Fill((*CoinIt)->GetParticle(i).Mom().Z(), (*CoinIt)->GetKer());


			
			// Correlation spectra
			for (UInt_t j=0; j<mNumParticles; j++)
				if (i != j)
				{
					// fHistMutualAngle[i][j]->Fill( (*CoinIt)->GetParticle(i).Mom().Angle( (*CoinIt)->GetParticle(j).Mom() ) );
					// fHistEnergy2Particle[i][j]->Fill( (*CoinIt)->GetParticle(j).Energy(), (*CoinIt)->GetParticle(i).Energy() );
					// fHistEnergy2ParticleUC[i][j]->Fill( FalseParticle.Energy(), (*CoinIt)->GetParticle(i).Energy() );
				}
		}
		// set object to current 1st particle momentum
		FalseParticle = (*CoinIt)->GetParticle(0).Mom();
//fprintf(pFile,"%.3f	%.3f	%.3f	%i	\n",(*CoinIt)->GetParticle(1).Mom().Z(),(*CoinIt)->GetParticle(1).Mom().Y(), (*CoinIt)->GetParticle(1).Mom().X(), counter);
			//fprintf(pFile,"%.2f	%.2f	%.2f	%i  \n", (*CoinIt)->GetParticle(0).Mom().Z(), (*CoinIt)->GetParticle(1).Mom().Z(), CEP, counter);
//			fprintf(pFile,"%.3f	%.3f	%.3f	\n", (*CoinIt)->GetParticle(1).Mom().Z(),sqrt((*CoinIt)->GetParticle(1).Mom().X()*(*CoinIt)->GetParticle(1).Mom().X()+(*CoinIt)->GetParticle(1).Mom().Y()*(*CoinIt)->GetParticle(1).Mom().Y()), CEP);


		// Kinetic energy release spectrum
		fHistKer->Fill((*CoinIt)->GetKer());
		NumCoincidences++;
		a= (*CoinIt)->GetParticle(1).Mom().Z();
		b= -(*CoinIt)->GetMomentumSum().Z();
		
		// To look at Correlations in X and Y direction
		c= (*CoinIt)->GetParticle(1).Mom().Y();
		d= -(*CoinIt)->GetMomentumSum().Y();
		
		e= (*CoinIt)->GetParticle(1).Mom().X();
		f= -(*CoinIt)->GetMomentumSum().X();
		
		
		if (mNumParticles == 3)
			FillCoincidenceNewtonPlots(*(*CoinIt));
	}
	fHistNumCoincidences->Fill(NumCoincidences);

	if (NumCoincidences==1)
	{
	fHistPzel2VsPzel11hit[1]->Fill(a, b);
	fHistPzel2VsPzel11hitsym[1]->Fill(a, b);
	fHistPzel2VsPzel11hitsym[1]->Fill(b, a);	//or after kostas: fHistPzel2VsPzel11hitsym[1]->Fill(-a, -b);
	
	fHistPyel2VsPyel11hit[1]->Fill(c, d);
	fHistPyel2VsPyel11hitsym[1]->Fill(c, d);
	fHistPyel2VsPyel11hitsym[1]->Fill(d, c);	//or after kostas: fHistPyel2VsPyel11hitsym[1]->Fill(-c, -d);
	
	fHistPxel2VsPxel11hit[1]->Fill(e, f);
	fHistPxel2VsPxel11hitsym[1]->Fill(e, f);
	fHistPxel2VsPxel11hitsym[1]->Fill(f, e);	//or after kostas: fHistPxel2VsPxel11hitsym[1]->Fill(-e, -f);
	}
}


/**
* \brief Init Histograms for Newton Plots of three-particle coincidences
*/
void TRemiCalcProcCoincidences::InitNewtonPlots(ConfigFile* CalcConf)
{
	Double_t HistNewtonMin = CalcConf->read("calc_coinc_hist_newton_min", -2.);
	Double_t HistNewtonMax = CalcConf->read("calc_coinc_hist_newton_max", 2.);
	Int_t HistNewtonBins = CalcConf->read("calc_coinc_hist_newton_bins", 100);
	
	TString hname, htitle, hxtitle, hytitle, folder = "Calc/Coinc/" + mShortName + "/Newton", Particle, MomBinsName, MomMinName, MomMaxName, basename = "calc_";
	for (UInt_t i=0; i<mNumParticles; i++)
	{
		// Decide if we want electron or ion spectra
		if ( (fMomentumCalculators[(i+1)%mNumParticles]->GetMassAu() == 1.) || (fMomentumCalculators[(i+2)%mNumParticles]->GetMassAu() == 1.) )
			Particle = "electrons";
		else 
			Particle = "ions";
		
		MomBinsName = basename + Particle + "_hist_mom_bins";
		Int_t HistMomBins = fConfigFile->read(MomBinsName.Data(), 100);
		MomMinName = basename + Particle + "_hist_mom_min";
		Float_t HistMomMin = fConfigFile->read(MomMinName.Data(), -50.);
		MomMaxName = basename + Particle + "_hist_mom_max";
		Float_t HistMomMax = fConfigFile->read(MomMaxName.Data(), 50.);
		
		hname = "Newton_" + mParticleNames[i] + "_" + mShortName;
		htitle = "Newton plot referenced to " + mParticleNames[i] + " in " + mLongName + " coincidence";
		hxtitle = mParticleNames[i] + " direction";
		hytitle = "Down: " + mParticleNames[(i+2)%mNumParticles] + ", Up: " + mParticleNames[(i+1)%mNumParticles];
		fHistNewton[i] = MakeH2<TH2I> (hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, hxtitle, hytitle);
		
		hname = "NewtonN_" + mParticleNames[i] + "_" + mShortName;
		htitle = "Normalised Newton plot referenced to " + mParticleNames[i] + " in " + mLongName + " coincidence";
		fHistNewtonN[i] = MakeH2<TH2I> (hname, htitle, HistNewtonBins, HistNewtonMin, HistNewtonMax, HistNewtonBins, HistNewtonMin, HistNewtonMax, folder, hxtitle, hytitle);
		
		hname = "NewtonS_" + mParticleNames[i] + "_" + mShortName;
		htitle = "Shifted Newton plot referenced to " + mParticleNames[i] + " in " + mLongName + " coincidence";
		fHistNewtonS[i] = MakeH2<TH2I> (hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, hxtitle, hytitle);
		
		hname = "NewtonNS_" + mParticleNames[i] + "_" + mShortName;
		htitle = "Normalised and shifted Newton plot referenced to " + mParticleNames[i] + " in " + mLongName + " coincidence";
		fHistNewtonNS[i] = MakeH2<TH2I> (hname, htitle, HistNewtonBins, HistNewtonMin, HistNewtonMax, HistNewtonBins, HistNewtonMin, HistNewtonMax, folder, hxtitle, hytitle);
		
	}
}


/**
* \brief Fill Newton plots for the complete coincidence
*/
void TRemiCalcProcCoincidences::FillCoincidenceNewtonPlots(TRemiCoincidence& ThreeParticles)
{
	for (UInt_t i=0; i<mNumParticles; i++)
		FillParticleNewtonPlots(i, ThreeParticles.GetParticle(i), ThreeParticles.GetParticle((i+1)%mNumParticles), ThreeParticles.GetParticle((i+2)%mNumParticles));
}


/**
* \brief Fill Newton Plots referenced to one particle in a three-body coincidence
* \param Index Running No. of reference particle
* \param Fixed Reference particle, will be rotated onto the z-axis
* \param Plotted1 Particle which momentum will be plotted to upper half
* \param Plotted1 Particle which momentum will be plotted to lower half
*/
void TRemiCalcProcCoincidences::FillParticleNewtonPlots(Int_t Index, TRemiParticle Fixed, TRemiParticle Plotted1, TRemiParticle Plotted2)
{
	// We want to rotate the reaction plane into the xz plane
	// First of all make momentum of 1st particle coincide with z axis
	Float_t thetaF = Fixed.Mom().Theta();
	Float_t phiF = Fixed.Mom().Phi();
	
	Fixed.Mom().RotateZ(-phiF);
	Plotted1.Mom().RotateZ(-phiF);
	Plotted2.Mom().RotateZ(-phiF);
	
	Fixed.Mom().RotateY(-thetaF);
	Plotted1.Mom().RotateY(-thetaF);
	Plotted2.Mom().RotateY(-thetaF);
	
	// Now rotate the remaining two particles' momenta into the xz plane
	Float_t phi1 = Plotted1.Mom().Phi();
	Plotted1.Mom().RotateZ(-phi1);
	Plotted2.Mom().RotateZ(-phi1);
	
	// Fill unnormalised and unshifted plots
	fHistNewton[Index]->Fill(Plotted1.Mom().Z(), Plotted1.Mom().X());
	fHistNewton[Index]->Fill(Plotted2.Mom().Z(), Plotted2.Mom().X());
	
	// Subtract 1st particle's recoil momentum from the other twos'
	Float_t mass1 = Plotted1.GetMass();
	Float_t mass2 = Plotted2.GetMass() ;
	TRemiPxyz Shifted1 = Plotted1.Mom() + Fixed.Mom() * ( mass1 / (mass1+mass2) ) ;
	TRemiPxyz Shifted2 = Plotted2.Mom() + Fixed.Mom() * ( mass2 / (mass1+mass2) );
	
	// Fill shifted plots
	fHistNewtonS[Index]->Fill(Shifted1.Z(), Shifted1.X());
	fHistNewtonS[Index]->Fill(Shifted2.Z(), Shifted2.X());
	
	// Normalise vectors to Length of 1st particle momentum
	Float_t scale = Fixed.Mom().Length();
	Plotted1.Mom() /= scale;
	Plotted2.Mom() /= scale;
	Shifted1 /= scale;
	Shifted2 /= scale;
	
	// Fill normalised plots
	fHistNewtonN[Index]->Fill(Plotted1.Mom().Z(), Plotted1.Mom().X());
	fHistNewtonN[Index]->Fill(Plotted2.Mom().Z(), Plotted2.Mom().X());
	
	// Fill shifted and normalised plots
	fHistNewtonNS[Index]->Fill(Shifted1.Z(), Shifted1.X());
	fHistNewtonNS[Index]->Fill(Shifted2.Z(), Shifted2.X());
	
}



