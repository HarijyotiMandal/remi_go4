//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		This is the main processing file for the Calculate step
//----------------------------------------------------------------

#include "TRemiCalcProc.h"

#include "../EventElement/TRemiCalcEvent.h"
#include "../EventElement/TRemiUnpackEvent.h"
#include "../Core/TRemiBasicParameter.h"

#include "../Core/Extern/ConfigFile.h"

#include "TGo4PolyCond.h"
#include "TGo4CondArray.h"
#include "../Core/Conditions/TRemiWhitelistCond.h"

#include "TROOT.h"
#include "Riostream.h"
#include "TMath.h"
#include "TRandom3.h"
#include "TProfile.h"
#include "TH1.h"
#include "TH2.h"
#include "TClass.h"

/**
* \brief Principal constructor, used by TRemiCalcFact
*/
TRemiCalcProc::TRemiCalcProc(const char* name)
		:TGo4EventProcessor(name),
		TRemiIncludeFunctions(CALCCONFIG)
{
	TString basefolder = "Calc", folder, hname, htitle, hxtitle, hytitle, basename, fieldname, paraname, cname, ctitle, binsname, minname, maxname;

	std::cout << "**** TRemiCalcProc: Create" << std::endl;

	//----------------------------------------------------//
	// Load options and constants from configuration file //
	//----------------------------------------------------//

	mNumCoincidenceChannels = fConfigFile->read ("calc_num_coincidences", 1);

	TString parname_global = fConfigFile->read<std::string> ("calc_parname_global", "Par analysis global");

	Int_t HistNumBins = fConfigFile->read("calc_hist_num_bins", 20);
	Int_t HistMbIndexBins = fConfigFile->read("calc_hist_mbindex_bins", 30);

	mUseDelay = fConfigFile->read("calc_use_delay", false);
	mSymmetricDelay = fConfigFile->read ("calc_delay_symmetric", false);
	
	mNumConIntensity = fConfigFile->read("calc_num_intensity_conditions", 5);

	mUsePhotonEnergy = fConfigFile->read("calc_use_photon_energy", false);

	// Constants for ions
	basename = "calc_ions_";

	fieldname = basename + "massfactor";
	mMassMultiplier = fConfigFile->read(fieldname.Data(), 1.);

	fieldname = basename + "shortname";
	TString ion_short = fConfigFile->read<TString> (fieldname.Data(), "r");
	fieldname = basename + "longname";
	TString ion_long = fConfigFile->read<std::string> (fieldname.Data(), "recoil ion");

	fieldname = basename + "num_species";
	mNumIonSpecies = fConfigFile->read (fieldname.Data(), 1);

	fieldname = basename + "hist_tof_min";
	Double_t ion_hist_tof_min = fConfigFile->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_tof_max";
	Double_t ion_hist_tof_max = fConfigFile->read(fieldname.Data(), 5000.);
	fieldname = basename + "hist_tof_bins";
	Int_t ion_hist_tof_bins = fConfigFile->read(fieldname.Data(), 1000);

	fieldname = basename + "hist_xy_min";
	Double_t ion_hist_xy_min = fConfigFile->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_xy_max";
	Double_t ion_hist_xy_max = fConfigFile->read(fieldname.Data(), 5000.);
	fieldname = basename + "hist_xy_bins";
	Int_t ion_hist_xy_bins = fConfigFile->read(fieldname.Data(), 1000);

	fieldname = basename + "hist_MoQ_bins";
	Int_t ion_hist_MoQ_bins = fConfigFile->read(fieldname.Data(), 1000);
	fieldname = basename + "hist_MoQ_min";
	Double_t ion_hist_MoQ_min = fConfigFile->read(fieldname.Data(), 0);
	fieldname = basename + "hist_MoQ_max";
	Double_t ion_hist_MoQ_max = fConfigFile->read(fieldname.Data(), 1000);

	// Constants for electrons
	basename = "calc_electrons_";

	fieldname = basename + "num_species";
	mNumElec = fConfigFile->read (fieldname.Data(), 1);

	fieldname = basename + "shortname";
	TString electron_short = fConfigFile->read<TString> (fieldname.Data(), "e");
	fieldname = basename + "longname";
	TString electron_long = fConfigFile->read<std::string> (fieldname.Data(), "electron");

	fieldname = basename + "hist_tof_min";
	Double_t electron_hist_tof_min = fConfigFile->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_tof_max";
	Double_t electron_hist_tof_max = fConfigFile->read(fieldname.Data(), 5000.);
	fieldname = basename + "hist_tof_bins";
	Int_t electron_hist_tof_bins = fConfigFile->read(fieldname.Data(), 1000);

	fieldname = basename + "hist_xy_min";
	Double_t electron_hist_xy_min = fConfigFile->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_xy_max";
	Double_t electron_hist_xy_max = fConfigFile->read(fieldname.Data(), 5000.);
	fieldname = basename + "hist_xy_bins";
	Int_t electron_hist_xy_bins = fConfigFile->read(fieldname.Data(), 1000);

	// Constants for Output objects
	UInt_t NumOutputPart = fConfigFile->read("calc_output_num_species", 0);
	UInt_t NumOutputCoinc = fConfigFile->read("calc_output_num_coincidences", 0);


	//-------------------------------//
	// Create input histograms first //
	//-------------------------------//

	folder = basefolder + "/Input";

	hname = "Tof_" + ion_short + "_input";
	htitle = ion_long + " time-of-flight as come from Unpack step";
	fTr_input = MakeH1<TH1I> (hname, htitle, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof [ns]");

	hname = "XY_" + ion_short + "_input";
	htitle = ion_long + " position as come from Unpack step";
	fXYr_input = MakeH2<TH2I> (hname, htitle, ion_hist_xy_bins, ion_hist_xy_min, ion_hist_xy_max, ion_hist_xy_bins, ion_hist_xy_min, ion_hist_xy_max, folder, "X [mm]", "Y [mm]");

	hname = "Tof_" + electron_short + "_input";
	htitle = electron_long + " time-of-flight as come from Unpack step";
	fTe_input = MakeH1<TH1I> (hname, htitle, electron_hist_tof_bins, electron_hist_tof_min, electron_hist_tof_max, folder, "Tof [ns]");

	hname = "XY_" + electron_short + "_input";
	htitle = electron_long + " position as come from Unpack step";
	fXYe_input = MakeH2<TH2I> (hname, htitle, electron_hist_xy_bins, electron_hist_xy_min, electron_hist_xy_max, electron_hist_xy_bins, electron_hist_xy_min, electron_hist_xy_max, folder, "X [mm]", "Y [mm]");

	folder = basefolder + "/Input/Intensity";
	
	fIntensity_input = MakeH1<TH1I> ("Intensity_input", "Intensity value from Unpack step", "calc_hist_intensity_bins", "calc_hist_intensity_min", "calc_hist_intensity_max", folder);
	
	fTr_inputConIntensity = std::vector<TH1I*> (mNumConIntensity);
	for (UShort_t i=0; i<mNumConIntensity; i++)
	{
		hname.Form("Tof_" + ion_short + "_ConIntensity%i", i);
		htitle.Form(ion_long + " position as come from Unpack step with intensity condition %i", i);
		fTr_inputConIntensity[i] = MakeH1<TH1I>(hname, htitle, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, folder);
	}

	folder = basefolder + "/Input/PhotonEnergy";
	if (mUsePhotonEnergy)
	{
		fPhotonEnergy_input = MakeH1<TH1I> ("PhotonEnergy_input", "Photon Energy value from Unpack step", "calc_hist_photon_energy_bins", "calc_hist_photon_energy_min", "calc_hist_photon_energy_max", folder);
	}


	folder = basefolder + "/Input";
	if (mUseDelay)
	{
	    fHistDelay_input = MakeH1<TH1I>("DelayValue_input", "Delay value from Unpack step", "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", folder, "Delay [fs]");
    }
	//-------------------------//
	// Create member objects //
	//-------------------------//

	mParticles = std::map<Int_t, TRemiParticle> ();

	// Fulltrain is always used
	mNumCases = 1;
	mCase_LaserOn_FELOn = -1;
	mCase_LaserOff_FELOn = -1;
	mCase_LaserOn_FELOff = -1;
	mCase_LaserOff_FELOff = -1;

	fieldname = "calc_use_laser_and_fel_only";
	Bool_t use_laserOn_felOn = fConfigFile->read(fieldname.Data(), false);
	if (use_laserOn_felOn)
	{
		mCase_LaserOn_FELOn = mNumCases;
		mNumCases += 1;
	}
	fieldname = "calc_use_fel_only";
	Bool_t use_laserOff_felOn = fConfigFile->read(fieldname.Data(), false);
	if (use_laserOff_felOn)
	{
		mCase_LaserOff_FELOn = mNumCases;
		mNumCases += 1;
	}
	fieldname = "calc_use_laser_only";
	Bool_t use_laserOn_felOff = fConfigFile->read(fieldname.Data(), false);
	if (use_laserOn_felOff)
	{
		mCase_LaserOn_FELOff = mNumCases;
		mNumCases += 1;
	}
	fieldname = "calc_use_no_laser_no_fel";
	Bool_t use_laserOff_felOff = fConfigFile->read(fieldname.Data(), false);
	if (use_laserOff_felOff)
	{
		mCase_LaserOff_FELOff = mNumCases;
		mNumCases += 1;
	}
	
//	fMomCalc = std::vector<TRemiCalcProcMomentum> (mNumElec+mNumIonSpecies);
	fMomCalc = std::vector<TRemiCalcProcMomentum> ((mNumElec+mNumIonSpecies)*mNumCases);
	UShort_t fulltrain_index, LonLon_index, LoffLon_index, LonLoff_index, LoffLoff_index;
	for (UShort_t i=0; i<mNumElec; i++)
	{
//		fMomCalc[i] = TRemiCalcProcMomentum (fConfigFile, electron_long + "s", i, fTe_input, i);

		fulltrain_index = mNumCases*i;
		LonLon_index = mNumCases*i + mCase_LaserOn_FELOn;
		LoffLon_index = mNumCases*i + mCase_LaserOff_FELOn;
		LonLoff_index = mNumCases*i + mCase_LaserOn_FELOff;
		LoffLoff_index = mNumCases*i + mCase_LaserOff_FELOff;

		//Fulltrain
		fMomCalc[fulltrain_index] = TRemiCalcProcMomentum (fConfigFile, electron_long + "s", mNumCases*i, fTe_input, fulltrain_index);

		if (use_laserOn_felOn)// Laser On FEL On
			fMomCalc[LonLon_index] = TRemiCalcProcMomentum (fConfigFile, electron_long + "s", mNumCases*i + mCase_LaserOn_FELOn, fTe_input, LonLon_index);

		if (use_laserOff_felOn)// Laser Off FEL On
			fMomCalc[LoffLon_index] = TRemiCalcProcMomentum (fConfigFile, electron_long + "s", mNumCases*i + mCase_LaserOff_FELOn, fTe_input, LoffLon_index);

		if (use_laserOn_felOff)// Laser On FEL Off
			fMomCalc[LonLoff_index] = TRemiCalcProcMomentum (fConfigFile, electron_long + "s", mNumCases*i + mCase_LaserOn_FELOff, fTe_input, LonLoff_index);

		if (use_laserOff_felOff)// Laser Off FEL Off
			fMomCalc[LoffLoff_index] = TRemiCalcProcMomentum (fConfigFile, electron_long + "s", mNumCases*i + mCase_LaserOff_FELOff, fTe_input, LoffLoff_index);
	}
	for (UShort_t i=mNumElec; i<mNumElec+mNumIonSpecies; i++)
	{
//		fMomCalc[i] = TRemiCalcProcMomentum (fConfigFile, ion_long + "s", i-mNumElec, fTr_input, i);

		fulltrain_index = mNumCases*i;
		LonLon_index = mNumCases*i + mCase_LaserOn_FELOn;
		LoffLon_index = mNumCases*i + mCase_LaserOff_FELOn;
		LonLoff_index = mNumCases*i + mCase_LaserOn_FELOff;
		LoffLoff_index = mNumCases*i + mCase_LaserOff_FELOff;

		//Fulltrain
		fMomCalc[fulltrain_index] = TRemiCalcProcMomentum (fConfigFile, ion_long + "s", mNumCases*(i-mNumElec), fTr_input, fulltrain_index);

		if (use_laserOn_felOn)// Laser On FEL On
			fMomCalc[LonLon_index] = TRemiCalcProcMomentum (fConfigFile, ion_long + "s", mNumCases*(i-mNumElec) + mCase_LaserOn_FELOn, fTr_input, LonLon_index);

		if (use_laserOff_felOn)// Laser Off FEL On
			fMomCalc[LoffLon_index] = TRemiCalcProcMomentum (fConfigFile, ion_long + "s", mNumCases*(i-mNumElec) + mCase_LaserOff_FELOn, fTr_input, LoffLon_index);

		if (use_laserOn_felOff)// Laser On FEL Off
			fMomCalc[LonLoff_index] = TRemiCalcProcMomentum (fConfigFile, ion_long + "s", mNumCases*(i-mNumElec) + mCase_LaserOn_FELOff, fTr_input, LonLoff_index);

		if (use_laserOff_felOff)// Laser Off FEL Off
			fMomCalc[LoffLoff_index] = TRemiCalcProcMomentum (fConfigFile, ion_long + "s", mNumCases*(i-mNumElec) + mCase_LaserOff_FELOff, fTr_input, LoffLoff_index);
	}


	mCoincidences = std::map<Int_t, TRemiCoincidence> ();
//	fCoincidenceHandler = std::vector<TRemiCalcProcCoincidences> (mNumCoincidenceChannels);
	fCoincidenceHandler = std::vector<TRemiCalcProcCoincidences> (mNumCoincidenceChannels * mNumCases);
	for (UShort_t i=0; i<mNumCoincidenceChannels; i++)
	{
//		fCoincidenceHandler[i] = TRemiCalcProcCoincidences(fConfigFile, fMomCalc, i, i);
		fulltrain_index = mNumCases*i;
		LonLon_index = mNumCases*i + mCase_LaserOn_FELOn;
		LoffLon_index = mNumCases*i + mCase_LaserOff_FELOn;
		LonLoff_index = mNumCases*i + mCase_LaserOn_FELOff;
		LoffLoff_index = mNumCases*i + mCase_LaserOff_FELOff;

		//Fulltrain
		fCoincidenceHandler[fulltrain_index] = TRemiCalcProcCoincidences (fConfigFile, fMomCalc, fulltrain_index, fulltrain_index);

		if (use_laserOn_felOn)// Laser On FEL On
			fCoincidenceHandler[LonLon_index] = TRemiCalcProcCoincidences (fConfigFile, fMomCalc, LonLon_index, LonLon_index);

		if (use_laserOff_felOn)// Laser Off FEL On
			fCoincidenceHandler[LoffLon_index] = TRemiCalcProcCoincidences (fConfigFile, fMomCalc, LoffLon_index, LoffLon_index);

		if (use_laserOn_felOff)// Laser On FEL Off
			fCoincidenceHandler[LonLoff_index] = TRemiCalcProcCoincidences (fConfigFile, fMomCalc, LonLoff_index, LonLoff_index);

		if (use_laserOff_felOff)// Laser Off FEL Off
			fCoincidenceHandler[LoffLoff_index] = TRemiCalcProcCoincidences (fConfigFile, fMomCalc, LoffLoff_index, LoffLoff_index);
	}
	mNumElec *= mNumCases; //LaserONLaserOFF
	mNumIonSpecies *= mNumCases; //LaserONLaserOFF
	mNumCoincidenceChannels *= mNumCases; //LaserONLaserOFF


/*	// Minibunch index conditions
	folder = "Unpack/Minibunch";
	fconMbLaserOn  = MakeWhitelistCon("mb_laser_on",  "Minibunch with laser",    0, 100, 2, folder);
	fconMbLaserOff = MakeWhitelistCon("mb_laser_off", "Minibunch without laser", 1, 100, 2, folder);
*/
	// Load Minibunch index conditions from config
	fieldname = "calc_laser_start";
	UInt_t laser_start = fConfigFile->read(fieldname.Data(), 0);
	fieldname = "calc_laser_stop";
	UInt_t laser_stop = fConfigFile->read(fieldname.Data(), 100);
	fieldname = "calc_laser_step";
	UInt_t laser_step = fConfigFile->read(fieldname.Data(), 1);

	fieldname = "calc_fel_start";
	UInt_t fel_start = fConfigFile->read(fieldname.Data(), 0);
	fieldname = "calc_fel_stop";
	UInt_t fel_stop = fConfigFile->read(fieldname.Data(), 100);
	fieldname = "calc_fel_step";
	UInt_t fel_step = fConfigFile->read(fieldname.Data(), 1);

	folder = "Calc/Minibunch";
	fconMbLaserOn  = MakeWhitelistCon("calc_mb_laser_on", "Minibunch with laser", laser_start, laser_stop, laser_step, folder);
	fconMbFELOn  = MakeWhitelistCon("calc_mb_FEL_on",  "Minibunch with FEL", fel_start, fel_stop, fel_step, folder);

	// Output objects
	TString SpeciesShortNameRaw, SpeciesShortName, CoincChannelShortNameRaw, CoincChannelShortName;
	UInt_t SpeciesIdendifier, CoincChannelIdentifier;
	for (UInt_t i=0; i<NumOutputPart; i++)
	{
		fieldname.Form("calc_output_species_%i_shortname", i);
		SpeciesShortNameRaw = fConfigFile->read<TString>(fieldname.Data(), "");

        for (UInt_t j=0; j<mNumCases; j++)
		{
		    if (j == 0) // Fulltrain
				SpeciesShortName = SpeciesShortNameRaw + "Fulltrain";
			else if (j == mCase_LaserOn_FELOn)// Laser On FEL On
				SpeciesShortName = SpeciesShortNameRaw + "LaserOnFELOn";
			else if (j == mCase_LaserOff_FELOn)// Laser Off FEL On
				SpeciesShortName = SpeciesShortNameRaw + "LaserOffFELOn";
			else if (j == mCase_LaserOn_FELOff)// Laser On FEL Off
				SpeciesShortName = SpeciesShortNameRaw + "LaserOnFELOff";
			else if (j == mCase_LaserOff_FELOff)// Laser Off FEL Off
				SpeciesShortName = SpeciesShortNameRaw + "LaserOffFELOff";
			else
				std::cout << "Out of cheese" << std::endl;

			std::vector<TRemiCalcProcMomentum>::iterator MomCalcIt;
			for (MomCalcIt=fMomCalc.begin(); MomCalcIt!=fMomCalc.end(); ++MomCalcIt)
			if (MomCalcIt->GetShortName() == SpeciesShortName)
				{
					fOutputMomCalc.push_back(&(*MomCalcIt));
					break;
				}
			if (MomCalcIt == fMomCalc.end())
				std::cout << "**** " << __FILE__ << ": Could not locate species " << SpeciesShortName << " to use for Calc step output" << std::endl;
		}
	}

	for (UInt_t i=0; i<NumOutputCoinc; i++)
	{
		fieldname.Form("calc_output_coincidence_%i_shortname", i);
		CoincChannelShortNameRaw = fConfigFile->read<TString>(fieldname.Data(), "");

	        for (UInt_t j=0; j<mNumCases; j++)
		{
			if (j == 0) // Fulltrain
				CoincChannelShortName = CoincChannelShortNameRaw + "Fulltrain";
			else if (j == mCase_LaserOn_FELOn)
				CoincChannelShortName = CoincChannelShortNameRaw + "LaserOnFELOn";
			else if (j == mCase_LaserOff_FELOn)
				CoincChannelShortName = CoincChannelShortNameRaw + "LaserOffFELOn";
			else if (j == mCase_LaserOn_FELOff)
				CoincChannelShortName = CoincChannelShortNameRaw + "LaserOnFELOff";
			else if (j == mCase_LaserOff_FELOff)
				CoincChannelShortName = CoincChannelShortNameRaw + "LaserOffFELOff";
			else
				std::cout << "Out of cheese" << std::endl;

			std::vector<TRemiCalcProcCoincidences>::iterator CoincFinderIt;
			for (CoincFinderIt=fCoincidenceHandler.begin(); CoincFinderIt!=fCoincidenceHandler.end(); ++CoincFinderIt)
			if (CoincFinderIt->GetShortName() == CoincChannelShortName)
				{
					fOutputCoincHandler.push_back(&(*CoincFinderIt));
					break;
				}
			if (CoincFinderIt == fCoincidenceHandler.end())
				std::cout << "**** " << __FILE__ << ": Could not locate coincidence " << CoincChannelShortName << " to use for Calc step output" << std::endl;
		}
	}


	//-----------------------------------------------------------------//
	// Creation of parameters (check if restored from auto save file): //
	//-----------------------------------------------------------------//

	folder = basefolder;

	// Delay shift parameter
	if (mUseDelay)
		fParaDelayShift = MakeBasicParam("Par Delay Shift", "Shifts the delay value to correct the zero position", folder);


	//-------------------//
	// Create histograms //
	//-------------------//

/* // moved to unpack step
	// Ion-Ion Coincidence histograms
	folder = basefolder + "/P" + ion_short + "P" + ion_short + "Coin";
	hname = "P" + ion_short + "P" + ion_short + "Co";
	htitle = ion_long + " Tof 2 vs. Tof 1";
	fPiPiCo = MakeH2<TH2I>(hname, htitle, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof 1 [ns]", "Tof 2 [ns]");

	hname = "DelayP" + ion_short + "P" + ion_short + "Co";
	htitle = "Delay with " + ion_long + " Tof-Tof coincidence condition";
	fDelayPiPiCo = MakeH1<TH1I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", folder, "Delay [fs]");

	// Electron-Ion Coincidence histograms
	folder = basefolder + "/P" + electron_short + "P" + ion_short + "Coin";
	hname = "P" + electron_short + "P" + ion_short + "Co";
	htitle = electron_long + " Tof vs. " + ion_long + " Tof";
	fPePiCo = MakeH2<TH2I>(hname, htitle, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, electron_hist_tof_bins, electron_hist_tof_min, electron_hist_tof_max, folder, ion_long + "Tof [ns]", electron_long + "Tof 2 [ns]");

	folder = basefolder + "/P" + electron_short+ "P" + electron_short + "P" + ion_short + "Coin";
	hname = "P" + electron_short + "P" + electron_short + "P" + ion_short + "Co";
	htitle = electron_long + " Tof 1 + Tof 2 vs. " + ion_long + " Tof";
	fPePePiCo = MakeH2<TH2I>(hname, htitle, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, electron_hist_tof_bins, electron_hist_tof_min, electron_hist_tof_max, folder, ion_long + "Tof [ns]", electron_long + "Tof 1 + Tof 2 [ns]");
*/


	// Count histograms
	folder = basefolder + "/Counts";

	hname = "TotalNum_Part";
	htitle = "Total number of particles per event";
	fNumTotalParticles = MakeH1<TH1I>(hname, htitle, HistNumBins, -0.5, static_cast<Double_t>(HistNumBins)-0.5, folder);

	hname = "TotalNum_Coinc";
	htitle = "Total number of coincidences per event";
	fNumTotalCoincidences = MakeH1<TH1I>(hname, htitle, HistNumBins, -0.5, static_cast<Double_t>(HistNumBins)-0.5, folder);

	// Non-coincident particle histograms
	folder = "Calc/Mom/Calib/Pz/";
	hname = "SqrtMoQTofHist";
	htitle = "Sqrt Mass/Charge vs. Tof";
	fHistIonSqrtMoQTof = MakeH2<TH2I>(	hname, htitle,
										ion_hist_MoQ_bins, TMath::Sqrt(ion_hist_MoQ_min), TMath::Sqrt(ion_hist_MoQ_max),
										ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max,
										folder, "sqrt(MoQ)", "Tof [ns]");

	hname = "SqrtMoQTofProfile";
	htitle = "Sqrt Mass/Charge vs. Tof";
	fProfileIonSqrtMoQTof = MakeH1<TProfile>(hname, htitle,
											ion_hist_MoQ_bins, TMath::Sqrt(ion_hist_MoQ_min), TMath::Sqrt(ion_hist_MoQ_max),
											folder, "sqrt(MoQ)", "Tof [ns]");
	hname = "TofPzProfile";
	htitle = "Pz vs. Tof";
	fProfileIonTofPz = MakeH1<TProfile>(hname, htitle,
										ion_hist_tof_bins/50, ion_hist_tof_min, ion_hist_tof_max,
										folder, "Tof [ns]", "Pz (a.u.)");


	folder = "Calc/Mom/Calib/Pxy/";

	hname = "Tof_X_Hist";
	htitle = "X vs. Tof";
	fHistIonTofX = MakeH2<TH2I>(hname, htitle,
								ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max,
								ion_hist_xy_bins, ion_hist_xy_min, ion_hist_xy_max,
								folder, "Tof [ns]", "X [mm]");

	hname = "Tof_X_Profile";
	htitle = "X vs. Tof";
	fProfileTofX = MakeH1<TProfile>(hname, htitle,
									ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max,
									folder, "Tof [ns]", "X [mm]");

	hname = "Tof_Y_Hist";
	htitle = "Y vs. Tof";
	fHistIonTofY = MakeH2<TH2I>(hname, htitle,
								ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max,
								ion_hist_xy_bins, ion_hist_xy_min, ion_hist_xy_max,
								folder, "Tof [ns]", "Y [mm]");

	hname = "Tof_Y_Profile";
	htitle = "Y vs. Tof";
	fProfileTofY = MakeH1<TProfile>(hname, htitle,
									ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max,
									folder, "Tof [ns]", "Y [mm]");

	UShort_t NumParticles = mNumElec + mNumIonSpecies;
	fHistIonDelay = std::vector<TH1I*> (NumParticles);
	fHistIonEnergyDelay = std::vector<TH2I*> (NumParticles);
	fHistIonPxDelay = std::vector<TH2I*> (NumParticles);
	fHistIonPyDelay = std::vector<TH2I*> (NumParticles);
	fHistIonPzDelay = std::vector<TH2I*> (NumParticles);
	fHistIonIntensity = std::vector<TH1I*> (NumParticles);
	fHistIonMinibunch = std::vector<TH1I*> (NumParticles);

	if (mUsePhotonEnergy)
	{
		fHistIonPhotonEnergy = std::vector<TH1I*> (NumParticles);
		fHistIonEnergyPhotonEnergy = std::vector<TH2I*> (NumParticles);
		fHistIonPxPhotonEnergy = std::vector<TH2I*> (NumParticles);
		fHistIonPyPhotonEnergy = std::vector<TH2I*> (NumParticles);
		fHistIonPzPhotonEnergy = std::vector<TH2I*> (NumParticles);
		fHistIonIntensityPhotonEnergy = std::vector<TH2I*> (NumParticles);
	}	
	
	for (UShort_t i=0; i<NumParticles; i++)
	{
		TString this_shortname = fMomCalc[i].GetShortName();
		TString this_longname = fMomCalc[i].GetLongName();
		TString shortname_raw;

		if (this_shortname.EndsWith("Fulltrain"))
			shortname_raw = this_shortname(0, this_shortname.Length() - 9);
		else if (this_shortname.EndsWith("LaserOnFELOn"))
			shortname_raw = this_shortname(0, this_shortname.Length() - 12);
		else if (this_shortname.EndsWith("LaserOffFELOn"))
			shortname_raw = this_shortname(0, this_shortname.Length() - 13);
		else if (this_shortname.EndsWith("LaserOnFELOff"))
			shortname_raw = this_shortname(0, this_shortname.Length() - 13);
		else if (this_shortname.EndsWith("LaserOffFELOff"))
			shortname_raw = this_shortname(0, this_shortname.Length() - 14);
		else
			shortname_raw = this_shortname;
		
		if (mUseDelay)
		{
			folder = "Calc/Mom/" + shortname_raw + "/" + this_shortname + "/Delay/";

			hname = "Delay_" + this_shortname;
			htitle = "Delay dependence for " + this_longname;
			fHistIonDelay[i] = MakeH1<TH1I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", folder, "Delay (fs)");

			hname = "EnergyDelay_" + this_shortname;
			htitle = "Energy vs. Delay for " + this_longname;
			if (fMomCalc[i].GetMassAu()==1.)
			{
				binsname = "calc_electrons_hist_energy_bins";
				minname = "calc_electrons_hist_energy_min";
				maxname = "calc_electrons_hist_energy_max";
			}
			else
			{
				binsname = "calc_ions_hist_energy_bins";
				minname = "calc_ions_hist_energy_min";
				maxname = "calc_ions_hist_energy_max";
			}
			fHistIonEnergyDelay[i] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", binsname, minname, maxname, folder, "Delay (fs)", "Energy (eV)");
			
			if (fMomCalc[i].GetMassAu()==1.)
			{
				binsname = "calc_electrons_hist_mom_bins";
				minname = "calc_electrons_hist_mom_min";
				maxname = "calc_electrons_hist_mom_max";
			}
			else
			{
				binsname = "calc_ions_hist_mom_bins";
				minname = "calc_ions_hist_mom_min";
				maxname = "calc_ions_hist_mom_max";
			}
			hname = "PxDelay_" + this_shortname;
			htitle = "Px vs. Delay for " + this_longname;
			fHistIonPxDelay[i] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", binsname, minname, maxname, folder, "Delay (fs)", "Px (a.u.)");
			hname = "PyDelay_" + this_shortname;
			htitle = "Py vs. Delay for " + this_longname;
			fHistIonPyDelay[i] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", binsname, minname, maxname, folder, "Delay (fs)", "Py (a.u.)");
			hname = "PzDelay_" + this_shortname;
			htitle = "Pz vs. Delay for " + this_longname;
			fHistIonPzDelay[i] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", binsname, minname, maxname, folder, "Delay (fs)", "Pz (a.u.)");
		}

		if (mUsePhotonEnergy)
		{
			folder = "Calc/Mom/" + shortname_raw + "/" + this_shortname + "/PhotonEnergy/";
			
			hname = "PhotonEnergy_" + this_shortname;
			htitle = "Photon energy dependence for " + this_longname;
			fHistIonPhotonEnergy[i] = MakeH1<TH1I>(hname, htitle, "calc_hist_photon_energy_bins", "calc_hist_photon_energy_min", "calc_hist_photon_energy_max", folder, "Photon energy (eV)");

			hname = "Energy_PhotonEnergy_" + this_shortname;
			htitle = "Energy vs. photon energy for " + this_longname;
			if (fMomCalc[i].GetMassAu()==1.)
			{
				binsname = "calc_electrons_hist_energy_bins";
				minname = "calc_electrons_hist_energy_min";
				maxname = "calc_electrons_hist_energy_max";
			}
			else
			{
				binsname = "calc_ions_hist_energy_bins";
				minname = "calc_ions_hist_energy_min";
				maxname = "calc_ions_hist_energy_max";
			}
			fHistIonEnergyPhotonEnergy[i] = MakeH2<TH2I>(hname, htitle, "calc_hist_photon_energy_bins", "calc_hist_photon_energy_min", "calc_hist_photon_energy_max", binsname, minname, maxname, folder, "Photon energy (eV)", "Energy (eV)");
			
			if (fMomCalc[i].GetMassAu()==1.)
			{
				binsname = "calc_electrons_hist_mom_bins";
				minname = "calc_electrons_hist_mom_min";
				maxname = "calc_electrons_hist_mom_max";
			}
			else
			{
				binsname = "calc_ions_hist_mom_bins";
				minname = "calc_ions_hist_mom_min";
				maxname = "calc_ions_hist_mom_max";
			}
			hname = "PxPhotonEnergy_" + this_shortname;
			htitle = "Px vs. photon energy for " + this_longname;
			fHistIonPxPhotonEnergy[i] = MakeH2<TH2I>(hname, htitle, "calc_hist_photon_energy_bins", "calc_hist_photon_energy_min", "calc_hist_photon_energy_max", binsname, minname, maxname, folder, "Photon energy (eV)", "Px (a.u.)");
			hname = "PyPhotonEnergy_" + this_shortname;
			htitle = "Py vs. photon energy for " + this_longname;
			fHistIonPyPhotonEnergy[i] = MakeH2<TH2I>(hname, htitle, "calc_hist_photon_energy_bins", "calc_hist_photon_energy_min", "calc_hist_photon_energy_max", binsname, minname, maxname, folder, "Photon energy (eV)", "Py (a.u.)");
			hname = "PzPhotonEnergy_" + this_shortname;
			htitle = "Pz vs. photon energy for " + this_longname;
			fHistIonPzPhotonEnergy[i] = MakeH2<TH2I>(hname, htitle, "calc_hist_photon_energy_bins", "calc_hist_photon_energy_min", "calc_hist_photon_energy_max", binsname, minname, maxname, folder, "Photon energy (eV)", "Pz (a.u.)");
			
			hname = "IntensityPhotonEnergy_" + this_shortname;
			htitle = "Intensity vs. photon energy for " + this_longname;
			fHistIonIntensityPhotonEnergy[i] = MakeH2<TH2I>(hname, htitle,
															"calc_hist_photon_energy_bins", "calc_hist_photon_energy_min", "calc_hist_photon_energy_max",
															"calc_hist_intensity_bins", "calc_hist_intensity_min", "calc_hist_intensity_max",
															folder, "Photon energy (eV)", "Intensity");
		}

		folder = "Calc/Mom/" + shortname_raw + "/" + this_shortname + "/";

		hname = "Intensity_" + this_shortname;
		htitle = "Intensity dependence for " + this_longname;
		fHistIonIntensity[i] = MakeH1<TH1I>(hname, htitle, "calc_hist_intensity_bins", "calc_hist_intensity_min", "calc_hist_intensity_max", folder, "Intensity (arb. units)");

		hname = "MbIndex_" + this_shortname;
		htitle = "Minibunch index dependence for " + this_longname;
		fHistIonMinibunch[i] = MakeH1<TH1I>(hname, htitle, HistMbIndexBins, -0.5, static_cast<Float_t>(HistMbIndexBins) - 0.5, folder, "Minibunch index");
	}

	// Coincidence channel histograms
	fHistCoinDelay = std::vector<TH1I*> (mNumCoincidenceChannels);
	fHistCoinKerDelay = std::vector<TH2I*> (mNumCoincidenceChannels);
	fHistCoinIntensity = std::vector<TH1I*> (mNumCoincidenceChannels);
	fHistCoinMinibunch = std::vector<TH1I*> (mNumCoincidenceChannels);
	fHistCoinEnergyDelay = std::vector< std::vector <TH2I*> > (mNumCoincidenceChannels);
	fHistCoinAngleDelay = std::vector< std::vector<std::vector <TH2I*> > > (mNumCoincidenceChannels);

	if (mUsePhotonEnergy)
	{
		fHistCoinPhotonEnergy = std::vector<TH1I*> (mNumCoincidenceChannels);
		fHistCoinKerPhotonEnergy = std::vector<TH2I*> (mNumCoincidenceChannels);
		fHistCoinEnergyPhotonEnergy = std::vector< std::vector <TH2I*> > (mNumCoincidenceChannels);
		fHistCoinIntensityPhotonEnergy = std::vector<TH2I*> (mNumCoincidenceChannels);
	}

	for (UInt_t i=0; i<mNumCoincidenceChannels; i++)
	{
		TString this_shortname = fCoincidenceHandler[i].GetShortName();
		TString this_longname = fCoincidenceHandler[i].GetLongName();
		TString shortname_raw;

		if (this_shortname.EndsWith("Fulltrain"))
			shortname_raw = this_shortname(0, this_shortname.Length() - 9);
		else if (this_shortname.EndsWith("LaserOnFELOn"))
			shortname_raw = this_shortname(0, this_shortname.Length() - 12);
		else if (this_shortname.EndsWith("LaserOffFELOn"))
			shortname_raw = this_shortname(0, this_shortname.Length() - 13);
		else if (this_shortname.EndsWith("LaserOnFELOff"))
			shortname_raw = this_shortname(0, this_shortname.Length() - 13);
		else if (this_shortname.EndsWith("LaserOffFELOff"))
			shortname_raw = this_shortname(0, this_shortname.Length() - 14);
		else
			shortname_raw = this_shortname;
		
		if (mUseDelay)
		{
			folder = "Calc/Coinc/" + shortname_raw + "/" + this_shortname + "/Delay/";

			hname = "Delay_" + this_shortname;
			htitle = "Delay dependence for " + this_longname;
			fHistCoinDelay[i] = MakeH1<TH1I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", folder, "Delay (fs)");

			hname = "KerDelay_" + this_shortname;
			htitle = "Kinetic energy Release vs. Delay for " + this_longname;
			fHistCoinKerDelay[i] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_hist_esum_bins", "calc_hist_esum_min", "calc_hist_esum_max", folder, "Delay (fs)", "KER (eV)");
			
			fHistCoinEnergyDelay[i] = std::vector<TH2I*> (fCoincidenceHandler[i].GetNumParticles());
			fHistCoinAngleDelay[i] = std::vector< std::vector<TH2I*> > (fCoincidenceHandler[i].GetNumParticles());
			for (UInt_t j=0; j<fCoincidenceHandler[i].GetNumParticles(); j++)
			{
				folder = "Calc/Coinc/" + shortname_raw + "/" + this_shortname + "/" + fCoincidenceHandler[i].GetParticleName(j) + "/Delay/";
				
				if (fCoincidenceHandler[i].GetMomentumCalculator(j)->GetMassAu()==1.)
				{
					binsname = "calc_electrons_hist_energy_bins";
					minname = "calc_electrons_hist_energy_min";
					maxname = "calc_electrons_hist_energy_max";
				}
				else
				{
					binsname = "calc_ions_hist_energy_bins";
					minname = "calc_ions_hist_energy_min";
					maxname = "calc_ions_hist_energy_max";
				}
				hname = "EnergyDelay_" + fCoincidenceHandler[i].GetParticleName(j) + "_" + this_shortname;
				htitle = "Energy vs. Delay for " + fCoincidenceHandler[i].GetParticleName(j) + " in " + this_shortname + " coincidence";
				fHistCoinEnergyDelay[i][j] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", binsname, minname, maxname, folder, "Delay (fs)", "Energy (eV)" );
				
				fHistCoinAngleDelay[i][j] = std::vector<TH2I*> (fCoincidenceHandler[i].GetNumParticles());
				for (UInt_t k=0; k<fCoincidenceHandler[i].GetNumParticles(); k++)
				{
					if(j!=k)
					{
						hname = "AngleDelay_" + fCoincidenceHandler[i].GetParticleName(j) + fCoincidenceHandler[i].GetParticleName(k) +"_" + this_shortname;
						htitle = "Angle between " + fCoincidenceHandler[i].GetParticleName(j) + fCoincidenceHandler[i].GetParticleName(k) + " in " + this_shortname + " coincidence vs. Delay";
						fHistCoinAngleDelay[i][j][k] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_ions_hist_theta_bins", "calc_ions_hist_theta_min", "calc_ions_hist_theta_max", folder, "Minibunch index", "Angle (deg)" );
					}
				}
				
			}
		}
		
		if (mUsePhotonEnergy)
		{
			folder = "Calc/Coinc/" + shortname_raw + "/" + this_shortname + "/PhotonEnergy/";

			hname = "PhotonEnergy_" + this_shortname;
			htitle = "Photon energy dependence for " + this_longname;
			fHistCoinPhotonEnergy[i] = MakeH1<TH1I>(hname, htitle, "calc_hist_photon_energy_bins", "calc_hist_photon_energy_min", "calc_hist_photon_energy_max", folder, "Photon energy (eV)");

			hname = "KerPhotonEnergy_" + this_shortname;
			htitle = "Kinetic energy Release vs. Photon energy for " + this_longname;
			fHistCoinKerPhotonEnergy[i] = MakeH2<TH2I>(hname, htitle, "calc_hist_photon_energy_bins", "calc_hist_photon_energy_min", "calc_hist_photon_energy_max", "calc_hist_esum_bins", "calc_hist_esum_min", "calc_hist_esum_max", folder, "Photon energy (eV)", "KER (eV)");
			
			hname = "IntensityPhotonEnergy_" + this_shortname;
			htitle = "Intensity vs. photon energy for " + this_longname;
			fHistCoinIntensityPhotonEnergy[i] = MakeH2<TH2I>(hname, htitle, "calc_hist_photon_energy_bins", "calc_hist_photon_energy_min", "calc_hist_photon_energy_max", "calc_hist_intensity_bins", "calc_hist_intensity_min", "calc_hist_intensity_max", folder, "Photon energy (eV)", "Intensity");

			fHistCoinEnergyPhotonEnergy[i] = std::vector<TH2I*> (fCoincidenceHandler[i].GetNumParticles());
			for (UInt_t j=0; j<fCoincidenceHandler[i].GetNumParticles(); j++)
			{
				folder = "Calc/Coinc/" + shortname_raw + "/"+ this_shortname + "/" + fCoincidenceHandler[i].GetParticleName(j) + "/PhotonEnergy/";
				
				if (fCoincidenceHandler[i].GetMomentumCalculator(j)->GetMassAu()==1.)
				{
					binsname = "calc_electrons_hist_energy_bins";
					minname = "calc_electrons_hist_energy_min";
					maxname = "calc_electrons_hist_energy_max";
				}
				else
				{
					binsname = "calc_ions_hist_energy_bins";
					minname = "calc_ions_hist_energy_min";
					maxname = "calc_ions_hist_energy_max";
				}
				hname = "EnergyPhotonEnergy_" + fCoincidenceHandler[i].GetParticleName(j) + "_" + this_shortname;
				htitle = "Energy vs. photon energy for " + fCoincidenceHandler[i].GetParticleName(j) + " in " + this_shortname + " coincidence";
				fHistCoinEnergyPhotonEnergy[i][j] = MakeH2<TH2I>(hname, htitle, "calc_hist_photon_energy_bins", "calc_hist_photon_energy_min", "calc_hist_photon_energy_max", binsname, minname, maxname, folder, "Photon energy (eV)", "Energy (eV)" );
				
			}
		}

		folder = "Calc/Coinc/" + shortname_raw + "/" + this_shortname;

		hname = "Intensity_" + this_shortname;
		htitle = "Intensity dependence for " + this_longname;
		fHistCoinIntensity[i] = MakeH1<TH1I>(hname, htitle, "calc_hist_intensity_bins", "calc_hist_intensity_min", "calc_hist_intensity_max", folder, "Intensity (arb. units)");

		hname = "MbIndex_" + this_shortname;
		htitle = "Minibunch index dependence for " + this_longname;
		fHistCoinMinibunch[i] = MakeH1<TH1I>(hname, htitle, HistMbIndexBins, -0.5, static_cast<Float_t>(HistMbIndexBins) - 0.5, folder, "Delay (fs)");
	}

	std::cout << "**** TRemiCalcProc: Created histograms" << std::endl;


	//------------------------//
	// Creation of conditions //
	//------------------------//

/* // moved to unpack step
	folder = basefolder + "/P" + ion_short + "P" + ion_short + "Coin";
	cname = "c_P" + ion_short + "P" + ion_short + "Co";
	ctitle = ion_long + " Tof-Tof-Coincidence condition";
	hname = "P" + ion_short + "P" + ion_short + "Co";
	fconPiPiCo = MakePolyCon(cname, ctitle, hname, folder);
*/

	folder = basefolder;
	fConArIntensity = MakeWinConArray("c_Intensity", mNumConIntensity, "Intensity_input", folder);

	std::cout << "**** TRemiCalcProc: Created conditions" << std::endl;


	// To enable or disable the execution of conpar_online.C
	// use the corresponding switch in the cCalc.conf
	if (fConfigFile->read("use_conpar_online", false))
	{
		gROOT->ProcessLine(".x conpar_online.C()");
		std::cout << "**** TRemiCalcProc: conpar_online macro read!" << std::endl;
	}


	// Enable rescaling of Fill 'n' Go histograms
	EnableRescaleFillToHist();

}
//***********************************************************
TRemiCalcProc::TRemiCalcProc()
		: TGo4EventProcessor("RemiCalcProc"),fInput(0)
{
}
//***********************************************************
TRemiCalcProc::~TRemiCalcProc()
{
}

/**
* \brief Check Event Class
*/
Bool_t TRemiCalcProc::CheckEventClass(TClass* cl)
{
return cl->InheritsFrom(TRemiCalcEvent::Class());
}

//******************************//
// Start of the Event processor //
//------------------------------//

Bool_t TRemiCalcProc::BuildEvent(TGo4EventElement* dest)
{
//	fInput  = (TRemiUnpackEvent*) GetInputEvent();
	fInput  = dynamic_cast<TRemiUnpackEvent*> (GetInputEvent());

	fOutput = dynamic_cast<TRemiCalcEvent*> (dest);

	Bool_t valid = 0; // Have a valid output event?

	if (fInput->IsValid())
	{
		UShort_t i;
		mParticles.clear();
		mCoincidences.clear();

		//-----------------//
		// Read input data //
		//-----------------//

		mNumElecHits = fInput->fiElectronHits.size();
		mNumIonHits = fInput->fiIonHits.size();

		// Correct the delay value and symmetrize, if necessary
		if (mUseDelay)
		{
			mDelay = fInput->fiDelay - fParaDelayShift->Value;
			if (mSymmetricDelay)
				mDelay = TMath::Abs(mDelay);
			fHistDelay_input->Fill(mDelay);
		}
		else
			mDelay = 0;

		// Input histograms
		for (i=0; i<mNumIonHits; i++)
		{
			fTr_input->Fill(fInput->fiIonHits[i].Tof());
			fXYr_input->Fill(fInput->fiIonHits[i].X(), fInput->fiIonHits[i].Y());
		}

		for (i=0; i<mNumElecHits; i++)
		{
			fTe_input->Fill(fInput->fiElectronHits[i].Tof());
			fXYe_input->Fill(fInput->fiElectronHits[i].X(), fInput->fiElectronHits[i].Y());
		}
		fIntensity_input->Fill(fInput->fiIntensity);
		
		if (mUsePhotonEnergy)
			fPhotonEnergy_input->Fill(fInput->fiPhotonEnergy);


/* // moved to unpack step
		// Coincidence histograms
		for (i=0; i<mNumIonHits; i++)
			for (UShort_t j=i+1; j<mNumIonHits; j++)
		{
			fPiPiCo->Fill(fInput->fiIonHits[i].Tof(), fInput->fiIonHits[j].Tof());
			if (fconPiPiCo->Test(fInput->fiIonHits[i].Tof(), fInput->fiIonHits[j].Tof()))
			{
				fDelayPiPiCo->Fill(mDelay);
			}
		}

		// Electron-ion coincidence
		for (i=0; i<mNumIonHits; i++)
			for (UShort_t j=0; j<mNumElecHits; j++)
			{
				fPePiCo->Fill(fInput->fiIonHits[i].Tof(), fInput->fiElectronHits[j].Tof());
			}

		// Electron-Electron-ion coincidence
		for (i=0; i<mNumIonHits; i++)
			for (UShort_t j=0; j<mNumElecHits; j++)
			{
				for (UShort_t k=j+1; k<mNumElecHits; k++)
				{
					if (fInput->fiElectronHits[j].Tof() > 30 && fInput->fiElectronHits[j].Tof() < 90)
					{
						if(fInput->fiElectronHits[k].Tof() > 30 && fInput->fiElectronHits[k].Tof() < 90)
						{	
							fPePePiCo->Fill(fInput->fiIonHits[i].Tof(), fInput->fiElectronHits[j].Tof() + fInput->fiElectronHits[k].Tof());
						}
					}
				}	
				
			}
*/

		// Intensity conditions
		for (i=0; i<mNumConIntensity; i++)
			if ( fConArIntensity->At(i)->Test(fInput->fiIntensity) )
				for (UShort_t j=0; j<mNumIonHits; j++)
					fTr_inputConIntensity[i]->Fill(fInput->fiIonHits[j].Tof());


		//------------------------//
		// calculation of momenta //
		//------------------------//

		for (i=0; i<mNumElec; i++)
		{
			fMomCalc[i].Clear();

//			std::cout << "Electrons" << std::endl;
//			std::cout << " Modulus: " << i % mNumCases;
//			std::cout << " LaserCon: " << fconMbLaserOn->Test(fInput->fiMinibunchIndex);
//			std::cout << " FELCon: " << fconMbFELOn->Test(fInput->fiMinibunchIndex);

			 // always do Fulltrain
			if ( (i % mNumCases == 0) )
			{}
			// skip LaserOn FELOn if not applicable
			if ( (i % mNumCases == mCase_LaserOn_FELOn) &&
			     !( fconMbLaserOn->Test(fInput->fiMinibunchIndex) && fconMbFELOn->Test(fInput->fiMinibunchIndex) )
			    )
			{
//				std::cout << " skipping!" << std::endl;
				continue;
			}
			// skip LaserOff FELOn if not applicable
			if ( (i % mNumCases == mCase_LaserOff_FELOn) &&
			     !( !fconMbLaserOn->Test(fInput->fiMinibunchIndex) && fconMbFELOn->Test(fInput->fiMinibunchIndex) )
			    )
			{
//				std::cout << " skipping!" << std::endl;
				continue;
			}
			// skip LaserOn FELOff if not applicable
			if ( (i % mNumCases == mCase_LaserOn_FELOff) &&
			     !( fconMbLaserOn->Test(fInput->fiMinibunchIndex) && !fconMbFELOn->Test(fInput->fiMinibunchIndex) )
			    )
			{
//				std::cout << " skipping!" << std::endl;
				continue;
			}
			// skip LaserOff FELOff if not applicable
			if ( (i % mNumCases == mCase_LaserOff_FELOff) &&
			     !( !fconMbLaserOn->Test(fInput->fiMinibunchIndex) && !fconMbFELOn->Test(fInput->fiMinibunchIndex) )
			    )
			{
//				std::cout << " skipping!" << std::endl;
				continue;
			}
//			std::cout << " passed!" << std::endl;
			
			fMomCalc[i].CalculateMomentum(mParticles, fInput->fiElectronHits);
			fMomCalc[i].FillMomentumHistograms();
			
			for (std::vector<TRemiParticle*>::iterator ThisParticle = fMomCalc[i].GetCalculatedParticles().begin(), End = fMomCalc[i].GetCalculatedParticles().end(); ThisParticle != End; ++ThisParticle)
			{
				
				// Fill spectra with Delay
				if (mUseDelay)
				{
					fHistIonDelay[i]->Fill(mDelay);
					fHistIonEnergyDelay[i]->Fill(mDelay, (*ThisParticle)->GetEnergy());
					fHistIonPxDelay[i]->Fill(mDelay, (*ThisParticle)->Mom().X());
					fHistIonPyDelay[i]->Fill(mDelay, (*ThisParticle)->Mom().Y());
					fHistIonPzDelay[i]->Fill(mDelay, (*ThisParticle)->Mom().Z());
				}
				if (mUsePhotonEnergy)
				{
					fHistIonPhotonEnergy[i]->Fill(fInput->fiPhotonEnergy);
					fHistIonEnergyPhotonEnergy[i]->Fill(fInput->fiPhotonEnergy, (*ThisParticle)->GetEnergy());
					fHistIonPxPhotonEnergy[i]->Fill(fInput->fiPhotonEnergy, (*ThisParticle)->Mom().X());
					fHistIonPyPhotonEnergy[i]->Fill(fInput->fiPhotonEnergy, (*ThisParticle)->Mom().Y());
					fHistIonPzPhotonEnergy[i]->Fill(fInput->fiPhotonEnergy, (*ThisParticle)->Mom().Z());
					fHistIonIntensityPhotonEnergy[i]->Fill(fInput->fiPhotonEnergy, fInput->fiIntensity);
				}
			}
			
		}


		for (i=mNumElec; i<mNumElec+mNumIonSpecies; i++)
		{
			fMomCalc[i].Clear();

//			std::cout << "Ions" << std::endl;
//			std::cout << " Modulus: " << i % mNumCases;
//			std::cout << " LaserCon: " << fconMbLaserOn->Test(fInput->fiMinibunchIndex);
//			std::cout << " FELCon: " << fconMbFELOn->Test(fInput->fiMinibunchIndex);

			 // always do Fulltrain
			if ( (i % mNumCases == 0) )
			{}
			// skip LaserOn FELOn if not applicable
			if ( (i % mNumCases == mCase_LaserOn_FELOn) &&
			     !( fconMbLaserOn->Test(fInput->fiMinibunchIndex) && fconMbFELOn->Test(fInput->fiMinibunchIndex) )
			    )
			{
//				std::cout << " skipping!" << std::endl;
				continue;
			}
			// skip LaserOff FELOn if not applicable
			if ( (i % mNumCases == mCase_LaserOff_FELOn) &&
			     !( !fconMbLaserOn->Test(fInput->fiMinibunchIndex) && fconMbFELOn->Test(fInput->fiMinibunchIndex) )
			    )
			{
//				std::cout << " skipping!" << std::endl;
				continue;
			}
			// skip LaserOn FELOff if not applicable
			if ( (i % mNumCases == mCase_LaserOn_FELOff) &&
			     !( fconMbLaserOn->Test(fInput->fiMinibunchIndex) && !fconMbFELOn->Test(fInput->fiMinibunchIndex) )
			    )
			{
//				std::cout << " skipping!" << std::endl;
				continue;
			}
			// skip LaserOff FELOff if not applicable
			if ( (i % mNumCases == mCase_LaserOff_FELOff) &&
			     !( !fconMbLaserOn->Test(fInput->fiMinibunchIndex) && !fconMbFELOn->Test(fInput->fiMinibunchIndex) )
			    )
			{
//				std::cout << " skipping!" << std::endl;
				continue;
			}
//			std::cout << " passed!" << std::endl;

			fMomCalc[i].CalculateMomentum(mParticles, fInput->fiIonHits);
			fMomCalc[i].FillMomentumHistograms();

			// Here one can loop through all momenta calculated for a given species in order to fill histograms
			for (std::vector<TRemiParticle*>::iterator ThisParticle = fMomCalc[i].GetCalculatedParticles().begin(), End = fMomCalc[i].GetCalculatedParticles().end(); ThisParticle != End; ++ThisParticle)
			{

				if ( fMomCalc[i].GetShortName().EndsWith("_at") )
				{
					Double_t this_mass = (*ThisParticle)->GetMass() / mMassMultiplier;
					Double_t this_charge = (*ThisParticle)->GetCharge();
					Double_t MoQ = this_mass / this_charge;
					fHistIonSqrtMoQTof->Fill( TMath::Sqrt(MoQ), (*ThisParticle)->Tof() );
					fProfileIonSqrtMoQTof->Fill( TMath::Sqrt(MoQ), (*ThisParticle)->Tof() );
					fProfileIonTofPz->Fill( (*ThisParticle)->Tof(), (*ThisParticle)->Mom().Z() );

					fHistIonTofX->Fill( (*ThisParticle)->Tof(), (*ThisParticle)->X() );
					fProfileTofX->Fill( (*ThisParticle)->Tof(), (*ThisParticle)->X() );

					fHistIonTofY->Fill( (*ThisParticle)->Tof(), (*ThisParticle)->Y() );
					fProfileTofY->Fill( (*ThisParticle)->Tof(), (*ThisParticle)->Y() );
				}				
				
				// Fill spectra with Delay
				if (mUseDelay)
				{
					fHistIonDelay[i]->Fill(mDelay);
					fHistIonEnergyDelay[i]->Fill(mDelay, (*ThisParticle)->GetEnergy());
					fHistIonPxDelay[i]->Fill(mDelay, (*ThisParticle)->Mom().X());
					fHistIonPyDelay[i]->Fill(mDelay, (*ThisParticle)->Mom().Y());
					fHistIonPzDelay[i]->Fill(mDelay, (*ThisParticle)->Mom().Z());
				}
				if (mUsePhotonEnergy)
				{
					fHistIonPhotonEnergy[i]->Fill(fInput->fiPhotonEnergy);
					fHistIonEnergyPhotonEnergy[i]->Fill(fInput->fiPhotonEnergy, (*ThisParticle)->GetEnergy());
					fHistIonPxPhotonEnergy[i]->Fill(fInput->fiPhotonEnergy, (*ThisParticle)->Mom().X());
					fHistIonPyPhotonEnergy[i]->Fill(fInput->fiPhotonEnergy, (*ThisParticle)->Mom().Y());
					fHistIonPzPhotonEnergy[i]->Fill(fInput->fiPhotonEnergy, (*ThisParticle)->Mom().Z());
					fHistIonIntensityPhotonEnergy[i]->Fill(fInput->fiPhotonEnergy, fInput->fiIntensity);
				}
				fHistIonIntensity[i]->Fill(fInput->fiIntensity);
				fHistIonMinibunch[i]->Fill(fInput->fiMinibunchIndex);
			}
		}


		//-------------------------------------------//
		// spectra with coincidences and sum spectra //
		//-------------------------------------------//
		for (i=0; i<mNumCoincidenceChannels; i++)
		{
			fCoincidenceHandler[i].Clear();
			fCoincidenceHandler[i].FindCoincidences(mCoincidences);
			fCoincidenceHandler[i].FillCoincidenceHistograms();

			// Showing two ways to loop through coincidences to create spectra
			// 1st
/*			for (UInt_t j=0; j<fCoincidenceHandler[i].GetFoundCoincidences().size(); j++)
			{
				FillTo1DHist(fCoincidenceHandler[i].GetFoundCoincidences()[j]->GetKer(), "Example_" + fCoincidenceHandler[i].GetShortName() , "This is a very dirty example to plot KER of " + fCoincidenceHandler[i].GetLongName(), "calc_hist_esum_bins", "calc_hist_esum_min", "calc_hist_esum_max", "Calc/Examples");
			}*/
			// 2nd
/*			for (std::vector<TRemiCoincidence*>::iterator ThisCoincidence = fCoincidenceHandler[i].GetFoundCoincidences().begin(); ThisCoincidence != fCoincidenceHandler[i].GetFoundCoincidences().end(); ++ThisCoincidence)
			{
				FillTo1DHist((*ThisCoincidence)->GetKer(), "Example2_" + fCoincidenceHandler[i].GetShortName() , "This is a very dirty example to plot KER of " + fCoincidenceHandler[i].GetLongName(), "calc_hist_esum_bins", "calc_hist_esum_min", "calc_hist_esum_max", "Calc/Examples");
			}*/
			for (std::vector<TRemiCoincidence*>::iterator ThisCoincidence = fCoincidenceHandler[i].GetFoundCoincidences().begin(); ThisCoincidence != fCoincidenceHandler[i].GetFoundCoincidences().end(); ++ThisCoincidence)
			{
				if (mUseDelay)
				{
					fHistCoinDelay[i]->Fill(mDelay);
					fHistCoinKerDelay[i]->Fill(mDelay, (*ThisCoincidence)->GetKer());
					for (UInt_t j=0; j<(*ThisCoincidence)->GetSize(); j++)
					{
						fHistCoinEnergyDelay[i][j]->Fill(mDelay, (*ThisCoincidence)->GetParticle(j).GetEnergy());
					}
					for (UInt_t j=0; j<(*ThisCoincidence)->GetSize(); j++)
					{
						for (UInt_t k=0; k<(*ThisCoincidence)->GetSize(); k++)
						{
							if(j!=k)
							{
								fHistCoinAngleDelay[i][j][k]->Fill( mDelay, (*ThisCoincidence)->GetParticle(j).Mom().Angle( (*ThisCoincidence)->GetParticle(k).Mom() ) );
							}
						}
					}
				}
				if (mUsePhotonEnergy)
				{
					fHistCoinPhotonEnergy[i]->Fill(fInput->fiPhotonEnergy);
					fHistCoinKerPhotonEnergy[i]->Fill(fInput->fiPhotonEnergy, (*ThisCoincidence)->GetKer());
					for (UInt_t j=0; j<(*ThisCoincidence)->GetSize(); j++)
					{
						fHistCoinEnergyPhotonEnergy[i][j]->Fill(fInput->fiPhotonEnergy, (*ThisCoincidence)->GetParticle(j).GetEnergy());
					}
					fHistCoinIntensityPhotonEnergy[i]->Fill(fInput->fiPhotonEnergy, fInput->fiIntensity);
				}
				fHistCoinIntensity[i]->Fill(fInput->fiIntensity);
				fHistCoinMinibunch[i]->Fill(fInput->fiMinibunchIndex);
			}
		}

		// Fill number spectra
		fNumTotalParticles->Fill(mParticles.size());
		fNumTotalCoincidences->Fill(mCoincidences.size());


		//----------------------------//
		// Write data to output event //
		//----------------------------//
		UInt_t OutputCounter = 0;

		// Loop through all momentum species selected for output
		for (UInt_t i=0; i<fOutputMomCalc.size(); i++)
		{
			// Now loop through all calculated particles for the given species
			for (UInt_t j=0; j<fOutputMomCalc[i]->GetCalculatedParticles().size(); j++)
			{
				fOutput->AddParticle(*(fOutputMomCalc[i]->GetCalculatedParticles()[j]));
				OutputCounter++;
			}
			fOutput->AddParticleVector(fOutputMomCalc[i]);
		}

		// Loop through all coincidence channels selected for output
		for (UInt_t i=0; i<fOutputCoincHandler.size(); i++)
		{
			// Now loop through all actual events for the gicen channel
			for (UInt_t j=0; j<fOutputCoincHandler[i]->GetFoundCoincidences().size(); j++)
			{
				fOutput->AddCoincidence(*(fOutputCoincHandler[i]->GetFoundCoincidences()[j]));
				OutputCounter++;
			}
			fOutput->AddCoincidenceVector(fOutputCoincHandler[i]);
		}

		if (mUseDelay)
			fOutput->fiDelay = mDelay;
		else // forward input delay when not handled separately
			fOutput->fiDelay = fInput->fiDelay;

		fOutput->fiIntensity = fInput->fiIntensity;
		fOutput->fiPhotonEnergy = fInput->fiPhotonEnergy;
		fOutput->fiMinibunchIndex = fInput->fiMinibunchIndex;
		fOutput->fiPulseID = fInput->fiPulseID;
		fOutput->fiPulseIDdirect = fInput->fiPulseIDdirect;
		
		valid = kTRUE;       // always return a event

	} //  if (inputevt->IsValid())

	// Disable rescaling of Fill 'n' Go histograms
	DisableRescaleFillToHist();

	return valid;
} // Calc Event Processor

//----------------------------END OF GO4 SOURCE FILE ---------------------



