//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		This is the main processing file for the Calculate step
//----------------------------------------------------------------

#include "TRemiCalcProc.h"

#include "Parameters/TRemiCalcParameter.h"
#include "../EventElement/TRemiCalcEvent.h"
#include "../EventElement/TRemiUnpackEvent.h"

#include "../Core/Extern/ConfigFile.h"
#include <bits/mathdef.h>



#include "TClass.h"
#include "Riostream.h"
#include "TMath.h"
#include "TRandom3.h"
#include "TH1.h"
#include "TH2.h"

#include "TGo4PolyCond.h"
#include "TGo4WinCond.h"

using namespace std;

/**
* \brief Principal constructor, used by TRemiCalcFact
*/
TRemiCalcProc::TRemiCalcProc(const char* name)
		:TGo4EventProcessor(name), 
		TRemiIncludeFunctions(CALCCONFIG),
		tofOld(0)
{ 
	TString basefolder = "Calc", folder, hname, htitle, hxtitle, hytitle, basename, fieldname, paraname, cname, ctitle;

	cout << "**** TRemiCalcProc: Create" << endl;

	//----------------------------------------------------//
	// Load options and constants from configuration file //
	//----------------------------------------------------//
	
	mNumCoincidenceChannels = fConfigFile->read ("calc_num_coincidences", 1);

	TString parname_global = fConfigFile->read<std::string> ("calc_parname_global", "Par analysis global");
	
	Int_t HistNumBins = fConfigFile->read("calc_hist_num_bins", 20);

	
	// Constants for ions
	basename = "calc_ions_";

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
	
	
	//Constants for ADC channels (does not work for some reason)
	fieldname = "calc_hist_adc_min";
// 	Double_t calc_hist_raw_adc_min = fConfigFile->read(fieldname.Data(), 0);
	fieldname = "calc_hist_adc_max";
// 	Double_t calc_hist_raw_adc_max = fConfigFile->read(fieldname.Data(), 4096);
	fieldname = "calc_hist_adc_bins";
// 	Int_t calc_hist_raw_adc_bins = fConfigFile->read(fieldname.Data(), 1024);
	
	
	// Constants for Output objects
	ExportMomToFile = fConfigFile->read ("create_momentum_output", false);
	UInt_t NumOutputPart = fConfigFile->read("calc_output_num_species", 0);
	UInt_t NumOutputCoinc = fConfigFile->read("calc_output_num_coincidences", 0);
	
	


	//-------------------------------//
	// Create input histograms first //
	//-------------------------------//
	
	folder = basefolder + "/Input";
	
	hname = "Tof" + ion_short + "_input";
	htitle = ion_long + " time-of-flight as come from Unpack step";
	fTr_input = MakeH1<TH1I> (hname, htitle, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof [ns]");
	
	hname = "XY" + ion_short + "_input";
	htitle = ion_long + " position as come from Unpack step";
	fXYr_input = MakeH2<TH2I> (hname, htitle, ion_hist_xy_bins, ion_hist_xy_min, ion_hist_xy_max, ion_hist_xy_bins, ion_hist_xy_min, ion_hist_xy_max, folder, "X [mm]", "Y [mm]");
	
	hname = "Tof" + electron_short + "_input";
	htitle = electron_long + " time-of-flight as come from Unpack step";
	fTe_input = MakeH1<TH1I> (hname, htitle, electron_hist_tof_bins, electron_hist_tof_min, electron_hist_tof_max, folder, "Tof [ns]");
	
	hname = "XY" + electron_short + "_input";
	htitle = electron_long + " position as come from Unpack step";
	fXYe_input = MakeH2<TH2I> (hname, htitle, electron_hist_xy_bins, electron_hist_xy_min, electron_hist_xy_max, electron_hist_xy_bins, electron_hist_xy_min, electron_hist_xy_max, folder, "X [mm]", "Y [mm]");
	
	
	//-------------------------//
	// Create member objects //
	//-------------------------//
	
	
	
	mParticles = std::vector<TRemiParticle> ();
	
	fMomCalc = std::vector<TRemiCalcProcMomentum> (mNumElec+mNumIonSpecies);
	for (UShort_t i=0; i<mNumElec; i++)
		fMomCalc[i] = TRemiCalcProcMomentum (fConfigFile, "electrons", i, fTe_input);
	for (UShort_t i=mNumElec; i<mNumElec+mNumIonSpecies; i++)
		fMomCalc[i] = TRemiCalcProcMomentum (fConfigFile, "ions", i-mNumElec, fTr_input);
	
	mCoincidences = std::vector<TRemiCoincidence> ();
	fCoincidenceHandler = std::vector<TRemiCalcProcCoincidences> (mNumCoincidenceChannels);
	for (UShort_t i=0; i<mNumCoincidenceChannels; i++)
		fCoincidenceHandler[i] = TRemiCalcProcCoincidences(fConfigFile, fMomCalc, i);
	
	// Output objects
	TString SpeciesShortName, CoincChannelShortName;
	UInt_t SpeciesIdendifier, CoincChannelIdentifier;
	for (UInt_t i=0; i<NumOutputPart; i++)
	{
		fieldname.Form("calc_output_species_%i_shortname", i);
		SpeciesShortName = fConfigFile->read<TString>(fieldname.Data(), "");
		SpeciesIdendifier = SpeciesShortName.Hash();
		std::vector<TRemiCalcProcMomentum>::iterator MomCalcIt;
		for (MomCalcIt=fMomCalc.begin(); MomCalcIt!=fMomCalc.end(); ++MomCalcIt)
			if (MomCalcIt->GetIdentifier() == SpeciesIdendifier)
			{
				fOutputMomCalc.push_back(&(*MomCalcIt));
				break;
			}
		if (MomCalcIt == fMomCalc.end())
			std::cout << "**** " << __FILE__ << ": Could not locate species " << SpeciesShortName << " to use for Calc step output" << std::endl;
	}
	
	for (UInt_t i=0; i<NumOutputCoinc; i++)
	{
		fieldname.Form("calc_output_coincidence_%i_shortname", i);
		CoincChannelShortName = fConfigFile->read<TString>(fieldname.Data(), "");
		CoincChannelIdentifier = CoincChannelShortName.Hash();
		std::vector<TRemiCalcProcCoincidences>::iterator CoincFinderIt;
		for (CoincFinderIt=fCoincidenceHandler.begin(); CoincFinderIt!=fCoincidenceHandler.end(); ++CoincFinderIt)
			if (CoincFinderIt->GetIdentifier() == CoincChannelIdentifier)
			{
				fOutputCoincHandler.push_back(&(*CoincFinderIt));
				break;
			}
		if (CoincFinderIt == fCoincidenceHandler.end())
			std::cout << "**** " << __FILE__ << ": Could not locate coincidence " << CoincChannelShortName << " to use for Calc step output" << std::endl;
	}
	
	
	

	
	
	
	
	
	
	
	//-----------------------------------------------------------------//
	// Creation of parameters (check if restored from auto save file): //
	//-----------------------------------------------------------------//



//	folder = basefolder;			
//	fParaCalc = MakeParam<TRemiCalcParameter> (parname_global, folder);  //not useful yet



	//-------------------//
	// Create histograms //
	//-------------------//
	
	// Interferometer histograms
	
	folder = basefolder + "/Interferometer";
	hname = "HeNeInterf1_vs_delay_calc";
	htitle = "PI Interf vs Delay"; 
	fHeNeInterf1_delay = MakeH2<TH2I> (hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_hist_adc_bins" , "calc_hist_adc_min", "calc_hist_adc_max", folder, "delay [fs]", "bits");

	hname = "HeNEInterf2_vs_delay_calc";
	htitle = "PI Interf vs Delay"; 
	fHeNeInterf2_delay = MakeH2<TH2I> (hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_hist_adc_bins" , "calc_hist_adc_min", "calc_hist_adc_max", folder, "delay [fs]", "bits");

	hname = "testInterf_vs_delay_calc";
	htitle = "In Chamber interferometer vs Delay"; 
	fTestInterf_delay = MakeH2<TH2I> (hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_hist_adc_bins" , "calc_hist_adc_min", "calc_hist_adc_max", folder, "delay [fs]", "bits");


	// Ion-Ion Coincidence histograms
	folder = basefolder + "/P" + ion_short + "P" + ion_short;
	hname = "P" + ion_short + "P" + ion_short + "Co";
	htitle = ion_long + " Tof 2 vs. Tof 1";
	fPiPiCo = MakeH2<TH2I>(hname, htitle, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof 1 [ns]", "Tof 2 [ns]");
	
	hname = "P" + electron_short + "P" + electron_short + "Co";
	htitle = electron_short + " Tof 2 vs. Tof 1";
	fPePeCo = MakeH2<TH2I>(hname, htitle, electron_hist_tof_bins/4, electron_hist_tof_min, electron_hist_tof_max, electron_hist_tof_bins/4, electron_hist_tof_min, electron_hist_tof_max, folder, "Tof 1 [ns]", "Tof 2 [ns]");
	

// 	hname = "P" + ion_short + "P" + ion_short + "UnCo";
// 	htitle = "Non-Correlated " + ion_long + " Tof 2 vs. Tof 1";
// 	fPiPiUnCo = MakeH2<TH2I>(hname, htitle, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof 1 [ns]", "Tof 2 [ns]");
// 	

	htitle = "PePiCo of all particles";
	hname = "PePiCoAllParticles";
	fPePiCo = MakeH2<TH2I>(hname, htitle, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof 1 [ns]", "Tof 2 [ns]");
	

	hname = "P" + ion_short + "P" + ion_short + "+P" + ion_short + "Co";
	htitle = ion_long + " Tof 1 vs. Tof 2 + Tof 3";
	fPiPiPiCo = MakeH2<TH2I>(hname, htitle, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_bins/4, ion_hist_tof_min, 2*ion_hist_tof_max, folder, "Tof 1 [ns]", "Tof 2 [ns] + Tof 3 [ns]");
	
	hname = "T" + ion_short + "+T" + ion_short + "Co";
	htitle = ion_long + " Tof 1 + Tof 2";
	fTTCo = MakeH1<TH1I>(hname, htitle, 2*ion_hist_tof_bins, ion_hist_tof_min, 2*ion_hist_tof_max, folder, "Tof 1 [ns] + Tof 2 [ns] + Tof 3 [ns]");
	

	
	hname = "T" + ion_short + "+T" + ion_short + "+T" + ion_short + "Co";
	htitle = ion_long + " Tof 1 + Tof 2 + Tof 3";
	fTTTCo = MakeH1<TH1I>(hname, htitle, 3*ion_hist_tof_bins, ion_hist_tof_min, 3*ion_hist_tof_max, folder, "Tof 1 [ns] + Tof 2 [ns] + Tof 3 [ns]");
	
	
	hname = "DelayP" + ion_short + "P" + ion_short + "Coin";
	htitle = "Delay with " + ion_long + " Tof-Tof coincidence condition";
	fDelayPiPiCo = MakeH1<TH1I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", folder, "Delay [fs]");
	
// 	hname = "ToFiP" + ion_short + "P" + ion_short + "Co";;
// 	htitle = "Tof Ion i with Tof-Tof coincidence condition";
// 	fToFiPiPiCo = MakeH1<TH1I>(hname, htitle, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof 1 [ns]");
// 	
// 	hname = "ToFjP" + ion_short + "P" + ion_short + "Co";;
// 	htitle = "Tof Ion j with Tof-Tof coincidence condition";
// 	fToFjPiPiCo = MakeH1<TH1I>(hname, htitle, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof 2 [ns]");
// 	
// 	hname = "TauiP" + ion_short + "P" + ion_short + "Co";;
// 	htitle = "Decay time ion i with Tof-Tof coincidence condition";
// 	fTauiPiPiCo = MakeH1<TH1I>(hname, htitle, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof 1 [ns]");
// 	
// 	hname = "TaujP" + ion_short + "P" + ion_short + "Co";;
// 	htitle = "Decay time ion j with Tof-Tof coincidence condition";
// 	fTaujPiPiCo = MakeH1<TH1I>(hname, htitle, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof 2 [ns]");
// 	
// 	hname = "ToFiP" + ion_short + "P" + ion_short + "UnCo";;
// 	htitle = "Non-Correlated Tof ion i with Tof-Tof coincidence condition";
// 	fToFiPiPiUnCo = MakeH1<TH1I>(hname, htitle, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof 1 [ns]");
// 	
// 	hname = "ToFjP" + ion_short + "P" + ion_short + "UnCo";;
// 	htitle = "Non-Correlated Tof ion j with Tof-Tof coincidence condition";
// 	fToFjPiPiUnCo = MakeH1<TH1I>(hname, htitle, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof 2 [ns]");
// 	
// 	hname = "TauiP" + ion_short + "P" + ion_short + "UnCo";;
// 	htitle = "Non-Correlated decay time ion i with Tof-Tof coincidence condition";
// 	fTauiPiPiUnCo = MakeH1<TH1I>(hname, htitle, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof 1 [ns]");
// 	
// 	hname = "TaujP" + ion_short + "P" + ion_short + "UnCo";;
// 	htitle = "Non-Correlated decay time ion j with Tof-Tof coincidence condition";
// 	fTaujPiPiUnCo = MakeH1<TH1I>(hname, htitle, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof 2 [ns]");
// 	
	
	folder = basefolder + "/Counts";
	
	hname = "TotalNum_Part";

	htitle = "Total number of particles per event";
	fNumTotalParticles = MakeH1<TH1I>(hname, htitle, HistNumBins, -0.5, static_cast<Double_t>(HistNumBins)-0.5, folder);
	
	hname = "TotalNum_Coinc";
	htitle = "Total number of coincidences per event";
	fNumTotalCoincidences = MakeH1<TH1I>(hname, htitle, HistNumBins, -0.5, static_cast<Double_t>(HistNumBins)-0.5, folder);
	
	
	//------------------------------------------------------//
	// Creation of delay histograms in coincidence channels //
	//------------------------------------------------------//
	
	
	// counts vs delay
	fCtsVsDelay = std::vector<TH1I*>(mNumCoincidenceChannels);
	for (int i=0; i<mNumCoincidenceChannels; i++)
	{
		folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/Delay";
		hname = (TString)"Cts_" + (TString)"_vs_Delay_in_" + (TString)fCoincidenceHandler[i].GetShortName() + (TString)"_coincidence";
		htitle = (TString)"Counts vs. pump-probe delay in " + (TString)fCoincidenceHandler[i].GetLongName() + (TString)" coincidence ";
		fCtsVsDelay[i] = MakeH1<TH1I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", folder, "Delay (fs)");
	}
	
	fConCtsVsDelay = std::vector<TGo4WinCond*>(mNumCoincidenceChannels);

	for (int i=0; i<mNumCoincidenceChannels; i++)
	{
		folder = basefolder + "/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/Delay";
		cname = (TString)"c_Cts_" + (TString)"_vs_Delay_in_" + (TString)fCoincidenceHandler[i].GetShortName() + (TString)"_coincidence";
		ctitle = (TString)"Condition Counts vs. pump-probe delay in " + (TString)fCoincidenceHandler[i].GetLongName() + (TString)" coincidence ";
		fConCtsVsDelay[i] = MakeWinCon(cname, ctitle, fCtsVsDelay[i]->GetName(), folder);
	}
	
	
	// KER (total energy) vs Delay
	fKerVsPpDelay = std::vector<TH2I*>(mNumCoincidenceChannels);
	
	for (int i=0; i<mNumCoincidenceChannels; i++)
	{
		folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/Delay/Energy";


		hname = (TString)"KER" + (TString)"_vs_Delay_in_" + (TString)fCoincidenceHandler[i].GetShortName() + (TString)"_coincidence";
		htitle = (TString)"KER (total Energy) vs. pump-probe delay in " + (TString)fCoincidenceHandler[i].GetLongName() + (TString)" coincidence ";
		
		
		fKerVsPpDelay[i] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_hist_esum_bins", "calc_hist_esum_min", "calc_hist_esum_max", folder, "Delay (fs)", "KER (eV)");
	}
	
	

	fPz_Delay = std::vector< std::vector<TH2I*> >(mNumCoincidenceChannels);

	for (int i=0; i<mNumCoincidenceChannels; i++)
	{
		folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/Delay/Momentum";

		fPz_Delay[i] = std::vector<TH2I*>(fCoincidenceHandler[i].GetNumParticles());
		for(unsigned int j = 0; j < fCoincidenceHandler[i].GetNumParticles(); j++)
		{
			hname = "Pz_" + fCoincidenceHandler[i].GetParticleName(j) + "_vs_Delay_of_" + fCoincidenceHandler[i].GetShortName();
			htitle = "Z momentum " + fCoincidenceHandler[i].GetParticleName(j) + " vs. pump-probe delay of " +  fCoincidenceHandler[i].GetLongName() + " coincidence";
			
			if(fCoincidenceHandler[i].GetParticleName(j) == (TString)"ele")
			{
				fPz_Delay[i][j] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_electrons_hist_mom_bins", "calc_electrons_hist_mom_min", "calc_electrons_hist_mom_max", folder, "Delay (fs)", "Pz (a.u.)");
			}
			else
			{
				fPz_Delay[i][j] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_ions_hist_mom_bins", "calc_ions_hist_mom_min", "calc_ions_hist_mom_max", folder, "Delay (fs)", "Pz (a.u.)");
			}
		}
	}
	
	
	// Px vs Delay
	fPx_Delay = std::vector< std::vector<TH2I*> >(mNumCoincidenceChannels);

	for (int i=0; i<mNumCoincidenceChannels; i++)
	{
		folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/Delay/Momentum";

		fPx_Delay[i] = std::vector<TH2I*>(fCoincidenceHandler[i].GetNumParticles());
		for(unsigned int j = 0; j < fCoincidenceHandler[i].GetNumParticles(); j++)
		{
			hname = "Px_" + fCoincidenceHandler[i].GetParticleName(j) + "_vs_Delay_of_" + fCoincidenceHandler[i].GetShortName();
			htitle = "X momentum " + fCoincidenceHandler[i].GetParticleName(j) + " vs. pump-probe delay of " +  fCoincidenceHandler[i].GetLongName() + " coincidence";
			
				if(fCoincidenceHandler[i].GetParticleName(j) == (TString)"ele")
			{
				fPx_Delay[i][j] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_electrons_hist_mom_bins", "calc_electrons_hist_mom_min", "calc_electrons_hist_mom_max", folder, "Delay (fs)", "Px (a.u.)");
			}
			else
			{
				fPx_Delay[i][j] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_ions_hist_mom_bins", "calc_ions_hist_mom_min", "calc_ions_hist_mom_max", folder, "Delay (fs)", "Px (a.u.)");
			}
		}
	}
	
	
	// Py vs Delay
	fPy_Delay = std::vector< std::vector<TH2I*> >(mNumCoincidenceChannels);
	
	for (int i=0; i<mNumCoincidenceChannels; i++)
	{
		folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/Delay/Momentum";

		fPy_Delay[i] = std::vector<TH2I*>(fCoincidenceHandler[i].GetNumParticles());
		for(unsigned int j = 0; j < fCoincidenceHandler[i].GetNumParticles(); j++)
		{
			hname = "Py_" + fCoincidenceHandler[i].GetParticleName(j) + "_vs_Delay_of_" + fCoincidenceHandler[i].GetShortName();
			htitle = "Y momentum " + fCoincidenceHandler[i].GetParticleName(j) + " vs. pump-probe delay of " +  fCoincidenceHandler[i].GetLongName() + " coincidence";
			
			if(fCoincidenceHandler[i].GetParticleName(j) == (TString)"ele")
			{
				fPy_Delay[i][j] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_electrons_hist_mom_bins", "calc_electrons_hist_mom_min", "calc_electrons_hist_mom_max", folder, "Delay (fs)", "Py (a.u.)");
			}
			else
			{
				fPy_Delay[i][j] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_ions_hist_mom_bins", "calc_ions_hist_mom_min", "calc_ions_hist_mom_max", folder, "Delay (fs)", "Py (a.u.)");
			}
		}
	}
	
	// Pr vs Delay
	fPr_Delay = std::vector< std::vector<TH2I*> >(mNumCoincidenceChannels);
	
	for (int i=0; i<mNumCoincidenceChannels; i++)
	{
		folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/Delay/Momentum";

		fPr_Delay[i] = std::vector<TH2I*>(fCoincidenceHandler[i].GetNumParticles());
		for(unsigned int j = 0; j < fCoincidenceHandler[i].GetNumParticles(); j++)
		{
			hname = "Pr_" + fCoincidenceHandler[i].GetParticleName(j) + "_vs_Delay_of_" + fCoincidenceHandler[i].GetShortName();
			htitle = "R momentum " + fCoincidenceHandler[i].GetParticleName(j) + " vs. pump-probe delay of " +  fCoincidenceHandler[i].GetLongName() + " coincidence";
			
			if(fCoincidenceHandler[i].GetParticleName(j) == (TString)"ele")
			{
				fPr_Delay[i][j] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_electrons_hist_mom_bins", "calc_electrons_hist_mom_min", "calc_electrons_hist_mom_max", folder, "Delay (fs)", "Pr (a.u.)");
			}
			else
			{
				fPr_Delay[i][j] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_ions_hist_mom_bins", "calc_ions_hist_mom_min", "calc_ions_hist_mom_max", folder, "Delay (fs)", "Pr (a.u.)");
			}
		}
	}
	
	
	// PzSum vs Delay
	fPz_Sum_Delay = std::vector<TH2I*>(mNumCoincidenceChannels);
	for (int i=0; i<mNumCoincidenceChannels; i++)
	{
		folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/Delay/MomentumSum";

		hname = "Pz_Sum" + fCoincidenceHandler[i].GetShortName() + "_vs_Delay";
		htitle = "Z momentum sum " + fCoincidenceHandler[i].GetShortName() + " vs. pump-probe delay";
		
		fPz_Sum_Delay[i] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_hist_psum_bins", "calc_hist_psum_min", "calc_hist_psum_max", folder, "Delay (fs)", "PzSum (a.u.)");
	}
	
	// PxSum vs Delay
	fPx_Sum_Delay = std::vector<TH2I*>(mNumCoincidenceChannels);
	for (int i=0; i<mNumCoincidenceChannels; i++)
	{
		folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/Delay/MomentumSum";

		hname = "Px_Sum" + fCoincidenceHandler[i].GetShortName() + "_vs_Delay";
		htitle = "X momentum sum " + fCoincidenceHandler[i].GetShortName() + " vs. pump-probe delay";
		
		fPx_Sum_Delay[i] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_hist_psum_bins", "calc_hist_psum_min", "calc_hist_psum_max", folder, "Delay (fs)", "PxSum (a.u.)");
	}
	
	// PySum vs Delay
	fPy_Sum_Delay = std::vector<TH2I*>(mNumCoincidenceChannels);
	for (int i=0; i<mNumCoincidenceChannels; i++)
	{
		folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/Delay/MomentumSum";

		hname = "Py_Sum" + fCoincidenceHandler[i].GetShortName() + "_vs_Delay";
		htitle = "Y momentum sum " + fCoincidenceHandler[i].GetShortName() + " vs. pump-probe delay";
		
		fPy_Sum_Delay[i] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_hist_psum_bins", "calc_hist_psum_min", "calc_hist_psum_max", folder, "Delay (fs)", "PySum (a.u.)");
	}
	
	// En vs Delay
	fEn_Delay = std::vector< std::vector<TH2I*> >(mNumCoincidenceChannels);
	fAsym_En_Delay = std::vector< std::vector<TH2D*> >(mNumCoincidenceChannels);
	
	for (int i=0; i<mNumCoincidenceChannels; i++)
	{
		

		fEn_Delay[i] = std::vector<TH2I*>(fCoincidenceHandler[i].GetNumParticles());
		fAsym_En_Delay[i] = std::vector<TH2D*>(fCoincidenceHandler[i].GetNumParticles());
		for(unsigned int j = 0; j < fCoincidenceHandler[i].GetNumParticles(); j++)
		{
			if(fCoincidenceHandler[i].GetParticleName(j) == (TString)"ele")
			{
				folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/Delay/Energy";
				hname = "En_" + fCoincidenceHandler[i].GetParticleName(j) + "_vs_Delay_of_" + fCoincidenceHandler[i].GetShortName();
				htitle = "KER of " + fCoincidenceHandler[i].GetParticleName(j) + " vs. pump-probe delay of " + fCoincidenceHandler[i].GetLongName() + " coincidence ";
				fEn_Delay[i][j] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_electrons_hist_energy_bins", "calc_electrons_hist_energy_min", "calc_electrons_hist_energy_max", folder, "Delay (fs)", "En electron (eV)");
				
				folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/Asym/Delay";
				hname = "Asym_En_" + fCoincidenceHandler[i].GetParticleName(j) + "_vs_Delay_of_" + fCoincidenceHandler[i].GetShortName();
				htitle = "Asymmetry KER of " + fCoincidenceHandler[i].GetParticleName(j) + " vs. pump-probe delay of " + fCoincidenceHandler[i].GetLongName() + " coincidence ";
				fAsym_En_Delay[i][j] = MakeH2<TH2D>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_electrons_hist_energy_bins", "calc_electrons_hist_energy_min", "calc_electrons_hist_energy_max", folder, "Delay (fs)", "En electron (eV)");
			}
			else
			{
				folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/Delay/Energy";
				hname = "En_" + fCoincidenceHandler[i].GetParticleName(j) + "_vs_Delay_of_" + fCoincidenceHandler[i].GetShortName();
				htitle = "KER of " + fCoincidenceHandler[i].GetParticleName(j) + " vs. pump-probe delay of " + fCoincidenceHandler[i].GetLongName() + " coincidence ";
				fEn_Delay[i][j] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_ions_hist_energy_bins", "calc_ions_hist_energy_min", "calc_ions_hist_energy_max", folder, "Delay (fs)", "KER (eV)");
				
				folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/Asym/Delay";
				hname = "Asym_En_" + fCoincidenceHandler[i].GetParticleName(j) + "_vs_Delay_of_" + fCoincidenceHandler[i].GetShortName();
				htitle = "Asymmetry KER of " + fCoincidenceHandler[i].GetParticleName(j) + " vs. pump-probe delay of " + fCoincidenceHandler[i].GetLongName() + " coincidence ";
				fAsym_En_Delay[i][j] = MakeH2<TH2D>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_ions_hist_energy_bins", "calc_ions_hist_energy_min", "calc_ions_hist_energy_max", folder, "Delay (fs)", "KER (eV)");
			}
		}
	}

	
	// ToF vs Delay
	fToF_Delay = std::vector< std::vector<TH2I*> >(mNumCoincidenceChannels);
	
	for (int i=0; i<mNumCoincidenceChannels; i++)
	{
		folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/Delay/TOF";

		fToF_Delay[i] = std::vector<TH2I*>(fCoincidenceHandler[i].GetNumParticles());
		for(unsigned int j = 0; j < fCoincidenceHandler[i].GetNumParticles(); j++)
		{
			hname = "ToF_" + fCoincidenceHandler[i].GetParticleName(j) + "_vs_Delay_of_" + fCoincidenceHandler[i].GetShortName();
			htitle = "Time-of-Flight of " + fCoincidenceHandler[i].GetParticleName(j) + " vs. pump-probe delay " + fCoincidenceHandler[i].GetLongName() + " coincidence";
			
			if(fCoincidenceHandler[i].GetParticleName(j) == (TString)"ele")
			{
				fToF_Delay[i][j] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_electrons_hist_tof_bins", "calc_electrons_hist_tof_min", "calc_electrons_hist_tof_max", folder, "Delay (fs)", "ToF (ns)");
			}
			else
			{
				fToF_Delay[i][j] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_ions_hist_tof_bins", "calc_ions_hist_tof_min", "calc_ions_hist_tof_max", folder, "Delay (fs)", "ToF (ns)");
			}
		}
	}
	
	// Phi vs Delay
	fPhi_Delay = std::vector< std::vector<TH2I*> >(mNumCoincidenceChannels);
	
	for (int i=0; i<mNumCoincidenceChannels; i++)
	{
		folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/Delay/Angles";

		fPhi_Delay[i] = std::vector<TH2I*>(fCoincidenceHandler[i].GetNumParticles());
		for(unsigned int j = 0; j < fCoincidenceHandler[i].GetNumParticles(); j++)
		{
			hname = "Phi_" + fCoincidenceHandler[i].GetParticleName(j) + "_vs_Delay_of_" + fCoincidenceHandler[i].GetShortName();
			htitle = "Azimuthal anlge " + fCoincidenceHandler[i].GetParticleName(j) + " vs. pump-probe delay of " + fCoincidenceHandler[i].GetLongName() + " coincidence";
			
			fPhi_Delay[i][j] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_electrons_hist_phi_bins", "calc_electrons_hist_phi_min", "calc_electrons_hist_phi_max", folder, "Delay (fs)", "Angle Phi (deg.)");
		}
	}
	
	
	// Theta vs DelayfCtsVsDelay
	fTheta_Delay = std::vector< std::vector<TH2F*> >(mNumCoincidenceChannels);
	
	for (int i=0; i<mNumCoincidenceChannels; i++)
	{
		folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/Delay/Angles";

		fTheta_Delay[i] = std::vector<TH2F*>(fCoincidenceHandler[i].GetNumParticles());
		for(unsigned int j = 0; j < fCoincidenceHandler[i].GetNumParticles(); j++)
		{
			hname = "Theta_" + fCoincidenceHandler[i].GetParticleName(j) + "_vs_Delay_of_" + fCoincidenceHandler[i].GetShortName();
			htitle = "Polar anlge  " + fCoincidenceHandler[i].GetParticleName(j) + " vs. pump-probe delay of " + fCoincidenceHandler[i].GetLongName() + " coincidence";
			
			if(fCoincidenceHandler[i].GetParticleName(j) == (TString)"ele")
			{
			fTheta_Delay[i][j] = MakeH2<TH2F>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_electrons_hist_theta_bins", "calc_electrons_hist_theta_min", "calc_electrons_hist_theta_max", folder, "Delay (fs)", "Cos Angle Theta");
			}
			else
			{
			fTheta_Delay[i][j] = MakeH2<TH2F>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_ions_hist_theta_bins", "calc_ions_hist_theta_min", "calc_ions_hist_theta_max", folder, "Delay (fs)", "Cos Angle Theta");
			}
		}
	}
	
	
	// Relative Momentum Angles vs Delay
	fRelMomentumAngle_Delay = std::vector< std::vector<TH2I*> >(mNumCoincidenceChannels);	
	for (int i=0; i<mNumCoincidenceChannels; i++)
	{
		folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/Delay/RelAng";

		fRelMomentumAngle_Delay[i] = std::vector<TH2I*>(fCoincidenceHandler[i].GetNumParticles()*fCoincidenceHandler[i].GetNumParticles());
		for(unsigned int j = 0; j < fCoincidenceHandler[i].GetNumParticles(); j++)
		{
			for(unsigned int k = 0; k < fCoincidenceHandler[i].GetNumParticles(); k++)
			{	
				if(j==k)
				{
					fRelMomentumAngle_Delay[i][fCoincidenceHandler[i].GetNumParticles()*j+k] = 0;
					continue;
				}
				hname = "relAngle_" + fCoincidenceHandler[i].GetParticleName(j) + "_" + "and_" + fCoincidenceHandler[i].GetParticleName(k) + "_" + "_vs_Delay" + fCoincidenceHandler[i].GetShortName();
				htitle = "Relative momentum anlge  " + fCoincidenceHandler[i].GetParticleName(j) + " and " + fCoincidenceHandler[i].GetParticleName(k) +  " vs. pump-probe delay" + " in " + fCoincidenceHandler[i].GetLongName() + " coincidence";
				
				fRelMomentumAngle_Delay[i][fCoincidenceHandler[i].GetNumParticles()*j+k] = MakeH2<TH2I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_ions_hist_relAng_bins", "calc_ions_hist_relAng_min", "calc_ions_hist_relAng_max", folder, "Delay (fs)", "Cos Relative Momentum Angle"); 
			}
		}
	}
	
	
	// Energy of particle i vs Energy of particle j
	fEni_Enj = std::vector< std::vector<TH2I*> >(mNumCoincidenceChannels);
	fAsym_Eni_Enj =  std::vector< std::vector<TH2F*> >(mNumCoincidenceChannels);
	
	for (int i=0; i<mNumCoincidenceChannels; i++)
	{
		fEni_Enj[i] = std::vector<TH2I*>(fCoincidenceHandler[i].GetNumParticles() * fCoincidenceHandler[i].GetNumParticles());
		fAsym_Eni_Enj[i] = std::vector<TH2F*>(fCoincidenceHandler[i].GetNumParticles() * fCoincidenceHandler[i].GetNumParticles());
		for(unsigned int j = 0; j < fCoincidenceHandler[i].GetNumParticles(); j++)
		{
			for(unsigned int k = 0; k < fCoincidenceHandler[i].GetNumParticles(); k++)
			{	
				if(j==k)
				{
					fEni_Enj[i][fCoincidenceHandler[i].GetNumParticles()*j+k] = 0;
					fAsym_Eni_Enj[i][fCoincidenceHandler[i].GetNumParticles()*j+k] = 0;
					continue;
				}
				if(fCoincidenceHandler[i].GetParticleName(j) == (TString)"ele" && fCoincidenceHandler[i].GetParticleName(k) == (TString)"ele")
				{
					folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/EvsE";
					hname = "E_of_" + fCoincidenceHandler[i].GetParticleName(j) + "_vs_E_of_" + fCoincidenceHandler[i].GetParticleName(k) + "_in_" + fCoincidenceHandler[i].GetShortName() + " coincidence";
					htitle = "Energy of " + fCoincidenceHandler[i].GetParticleName(j) + " vs Energy of " + fCoincidenceHandler[i].GetParticleName(k) + " in " + fCoincidenceHandler[i].GetLongName() + " coincidence";
					fEni_Enj[i][fCoincidenceHandler[i].GetNumParticles()*j+k] = MakeH2<TH2I>(hname, htitle, "calc_electrons_hist_energy_bins", "calc_electrons_hist_energy_min", "calc_electrons_hist_energy_max", "calc_electrons_shist_energy_bins", "calc_electrons_hist_energy_min", "calc_electrons_hist_energy_max", folder, "E" + fCoincidenceHandler[i].GetParticleName(j) + "(eV)", "E" + fCoincidenceHandler[i].GetParticleName(k) + "(eV)");
					
					folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/Asym/EvsE";
					hname = "Asym_E_of_" + fCoincidenceHandler[i].GetParticleName(j) + "_vs_E_of_" + fCoincidenceHandler[i].GetParticleName(k) + "_in_" + fCoincidenceHandler[i].GetShortName() + " coincidence";
					htitle = "Asymmetry in Energy of " + fCoincidenceHandler[i].GetParticleName(j) + " vs Energy of " + fCoincidenceHandler[i].GetParticleName(k) + " in " + fCoincidenceHandler[i].GetLongName() + " coincidence";
					fAsym_Eni_Enj[i][fCoincidenceHandler[i].GetNumParticles()*j+k] = MakeH2<TH2F>(hname, htitle, "calc_electrons_hist_energy_bins", "calc_electrons_hist_energy_min", "calc_electrons_hist_energy_max", "calc_electrons_shist_energy_bins", "calc_electrons_hist_energy_min", "calc_electrons_hist_energy_max", folder, "E" + fCoincidenceHandler[i].GetParticleName(j) + "(eV)", "E" + fCoincidenceHandler[i].GetParticleName(k) + "(eV)");
					
					continue;
				}
				if(fCoincidenceHandler[i].GetParticleName(j) == (TString)"ele")
				{	
					folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/EvsE";
					hname = "E_of_" + fCoincidenceHandler[i].GetParticleName(j) + "_vs_E_of_" + fCoincidenceHandler[i].GetParticleName(k) + "_in_" + fCoincidenceHandler[i].GetShortName() + " coincidence";
					htitle = "Energy of " + fCoincidenceHandler[i].GetParticleName(j) + " vs Energy of " + fCoincidenceHandler[i].GetParticleName(k) + " in " + fCoincidenceHandler[i].GetLongName() + " coincidence";
					fEni_Enj[i][fCoincidenceHandler[i].GetNumParticles()*j+k] = MakeH2<TH2I>(hname, htitle, "calc_electrons_hist_energy_bins", "calc_electrons_hist_energy_min", "calc_electrons_hist_energy_max", "calc_ions_hist_energy_bins", "calc_ions_hist_energy_min", "calc_ions_hist_energy_max", folder, "E" + fCoincidenceHandler[i].GetParticleName(j) + "(eV)", "E" + fCoincidenceHandler[i].GetParticleName(k) + "(eV)");
					
					folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/Asym/EvsE";
					hname = "Asym_E_of_" + fCoincidenceHandler[i].GetParticleName(j) + "_vs_E_of_" + fCoincidenceHandler[i].GetParticleName(k) + "_in_" + fCoincidenceHandler[i].GetShortName() + " coincidence";
					htitle = "Asymmetry in Energy of " + fCoincidenceHandler[i].GetParticleName(j) + " vs Energy of " + fCoincidenceHandler[i].GetParticleName(k) + " in " + fCoincidenceHandler[i].GetLongName() + " coincidence";
					fAsym_Eni_Enj[i][fCoincidenceHandler[i].GetNumParticles()*j+k] = MakeH2<TH2F>(hname, htitle, "calc_electrons_hist_energy_bins", "calc_electrons_hist_energy_min", "calc_electrons_hist_energy_max", "calc_ions_hist_energy_bins", "calc_ions_hist_energy_min", "calc_ions_hist_energy_max", folder, "E" + fCoincidenceHandler[i].GetParticleName(j) + "(eV)", "E" + fCoincidenceHandler[i].GetParticleName(k) + "(eV)");
					
					continue;
				}
				if(fCoincidenceHandler[i].GetParticleName(k) == (TString)"ele")
				{
					folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/EvsE";
					hname = "E_of_" + fCoincidenceHandler[i].GetParticleName(j) + "_vs_E_of_" + fCoincidenceHandler[i].GetParticleName(k) + "_in_" + fCoincidenceHandler[i].GetShortName() + " coincidence";
					htitle = "Energy of " + fCoincidenceHandler[i].GetParticleName(j) + " vs Energy of " + fCoincidenceHandler[i].GetParticleName(k) + " in " + fCoincidenceHandler[i].GetLongName() + " coincidence";
					fEni_Enj[i][fCoincidenceHandler[i].GetNumParticles()*j+k] = MakeH2<TH2I>(hname, htitle, "calc_ions_hist_energy_bins", "calc_ions_hist_energy_min", "calc_ions_hist_energy_max", "calc_electrons_shist_energy_bins", "calc_electrons_hist_energy_min", "calc_electrons_hist_energy_max", folder, "E" + fCoincidenceHandler[i].GetParticleName(j) + "(eV)", "E" + fCoincidenceHandler[i].GetParticleName(k) + "(eV)");
					
					folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/Asym/EvsE";
					hname = "Asym_E_of_" + fCoincidenceHandler[i].GetParticleName(j) + "_vs_E_of_" + fCoincidenceHandler[i].GetParticleName(k) + "_in_" + fCoincidenceHandler[i].GetShortName() + " coincidence";
					htitle = "Asymmetry in Energy of " + fCoincidenceHandler[i].GetParticleName(j) + " vs Energy of " + fCoincidenceHandler[i].GetParticleName(k) + " in " + fCoincidenceHandler[i].GetLongName() + " coincidence";
					fAsym_Eni_Enj[i][fCoincidenceHandler[i].GetNumParticles()*j+k] = MakeH2<TH2F>(hname, htitle, "calc_ions_hist_energy_bins", "calc_ions_hist_energy_min", "calc_ions_hist_energy_max", "calc_electrons_shist_energy_bins", "calc_electrons_hist_energy_min", "calc_electrons_hist_energy_max", folder, "E" + fCoincidenceHandler[i].GetParticleName(j) + "(eV)", "E" + fCoincidenceHandler[i].GetParticleName(k) + "(eV)");
				
					continue;
				}
				folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/EvsE";
				hname = "E_of_" + fCoincidenceHandler[i].GetParticleName(j) + "_vs_E_of_" + fCoincidenceHandler[i].GetParticleName(k) + "_in_" + fCoincidenceHandler[i].GetShortName() + " coincidence";
				htitle = "Energy of " + fCoincidenceHandler[i].GetParticleName(j) + " vs Energy of " + fCoincidenceHandler[i].GetParticleName(k) + " in " + fCoincidenceHandler[i].GetLongName() + " coincidence";
				fEni_Enj[i][fCoincidenceHandler[i].GetNumParticles()*j+k] = MakeH2<TH2I>(hname, htitle, "calc_ions_hist_energy_bins", "calc_ions_hist_energy_min", "calc_ions_hist_energy_max", "calc_ions_shist_energy_bins", "calc_ions_hist_energy_min", "calc_ions_hist_energy_max", folder, "E" + fCoincidenceHandler[i].GetParticleName(j) + "(a.u.)", "E" + fCoincidenceHandler[i].GetParticleName(k) + "(a.u.)");
				
				folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/Asym/EvsE";
				hname = "Asym_E_of_" + fCoincidenceHandler[i].GetParticleName(j) + "_vs_E_of_" + fCoincidenceHandler[i].GetParticleName(k) + "_in_" + fCoincidenceHandler[i].GetShortName() + " coincidence";
				htitle = "Asymmetry in Energy of " + fCoincidenceHandler[i].GetParticleName(j) + " vs Energy of " + fCoincidenceHandler[i].GetParticleName(k) + " in " + fCoincidenceHandler[i].GetLongName() + " coincidence";
				fAsym_Eni_Enj[i][fCoincidenceHandler[i].GetNumParticles()*j+k] = MakeH2<TH2F>(hname, htitle, "calc_ions_hist_energy_bins", "calc_ions_hist_energy_min", "calc_ions_hist_energy_max", "calc_ions_shist_energy_bins", "calc_ions_hist_energy_min", "calc_ions_hist_energy_max", folder, "E" + fCoincidenceHandler[i].GetParticleName(j) + "(a.u.)", "E" + fCoincidenceHandler[i].GetParticleName(k) + "(a.u.)");
				
				
				folder = "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName() + "/Asym/EvsE";
				hname = "Asym_E_of_" + fCoincidenceHandler[i].GetParticleName(j) + "_vs_E_of_" + fCoincidenceHandler[i].GetParticleName(k) + "_in_" + fCoincidenceHandler[i].GetShortName() + " coincidence";
				htitle = "Asymmetry in Energy of " + fCoincidenceHandler[i].GetParticleName(j) + " vs Energy of " + fCoincidenceHandler[i].GetParticleName(k) + " in " + fCoincidenceHandler[i].GetLongName() + " coincidence";
				if(fCoincidenceHandler[i].GetParticleName(j) == (TString)"ele" && fCoincidenceHandler[i].GetParticleName(k) == (TString)"ele")
				{
					fAsym_Eni_Enj[i][fCoincidenceHandler[i].GetNumParticles()*j+k] = MakeH2<TH2F>(hname, htitle, "calc_electrons_hist_energy_bins", "calc_electrons_hist_energy_min", "calc_electrons_hist_energy_max", "calc_electrons_shist_energy_bins", "calc_electrons_hist_energy_min", "calc_electrons_hist_energy_max", folder, "E" + fCoincidenceHandler[i].GetParticleName(j) + "(eV)", "E" + fCoincidenceHandler[i].GetParticleName(k) + "(eV)");
					continue;
				}
				if(fCoincidenceHandler[i].GetParticleName(j) == (TString)"ele")
				{
					fAsym_Eni_Enj[i][fCoincidenceHandler[i].GetNumParticles()*j+k] = MakeH2<TH2F>(hname, htitle, "calc_electrons_hist_energy_bins", "calc_electrons_hist_energy_min", "calc_electrons_hist_energy_max", "calc_ions_hist_energy_bins", "calc_ions_hist_energy_min", "calc_ions_hist_energy_max", folder, "E" + fCoincidenceHandler[i].GetParticleName(j) + "(eV)", "E" + fCoincidenceHandler[i].GetParticleName(k) + "(eV)");
					continue;
				}
				if(fCoincidenceHandler[i].GetParticleName(k) == (TString)"ele")
				{
					fAsym_Eni_Enj[i][fCoincidenceHandler[i].GetNumParticles()*j+k] = MakeH2<TH2F>(hname, htitle, "calc_ions_hist_energy_bins", "calc_ions_hist_energy_min", "calc_ions_hist_energy_max", "calc_electrons_shist_energy_bins", "calc_electrons_hist_energy_min", "calc_electrons_hist_energy_max", folder, "E" + fCoincidenceHandler[i].GetParticleName(j) + "(eV)", "E" + fCoincidenceHandler[i].GetParticleName(k) + "(eV)");
					continue;
				}
				else
				{
					fAsym_Eni_Enj[i][fCoincidenceHandler[i].GetNumParticles()*j+k] = MakeH2<TH2F>(hname, htitle, "calc_ions_hist_energy_bins", "calc_ions_hist_energy_min", "calc_ions_hist_energy_max", "calc_ions_shist_energy_bins", "calc_ions_hist_energy_min", "calc_ions_hist_energy_max", folder, "E" + fCoincidenceHandler[i].GetParticleName(j) + "(a.u.)", "E" + fCoincidenceHandler[i].GetParticleName(k) + "(a.u.)");
				}
			}
		}
	}
	
	
	cout << "**** TRemiCalcProc: Created histograms" << endl;


	//------------------------//
	// Creation of conditions //
	//------------------------//
	folder = basefolder + "/P" + ion_short + "P" + ion_short + "Co";

	
	cname = "c_P" + ion_short + "P" + ion_short + "Co";
	ctitle = ion_long + " Tof-Tof-Coincidence condition";
	//hname = "P" + ion_short + "P" + ion_short + "Co";
	hname = fPiPiCo->GetName();
	//cout << "**** PiPiCo Cond name: "<< hname << endl;
	Double_t xvalues[5] = {ion_hist_tof_min, ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_max, ion_hist_tof_min};
	Double_t yvalues[5] = {ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_max, ion_hist_tof_min, ion_hist_tof_min};
	fConPiPiCo = MakePolyCon(cname, ctitle, 5, xvalues, yvalues, hname, folder);

	cout << "**** TRemiCalcProc: Created conditions" << endl;

	// Enable rescaling of Fill 'n' Go histograms
	EnableRescaleFillToHist();
	
	
	if(ExportMomToFile == true)
	{
	    CoincFilestr = new ofstream[fOutputCoincHandler.size()];
	    headerWritten = new bool[fOutputCoincHandler.size()];
	    // Noew Loop through all coincidence channels selected for output to initilize the output files of the coinc channels
	    for (UInt_t i=0; i<fOutputCoincHandler.size(); i++)
	    { 
		headerWritten[i] = false;
		
		CoincFilestr[i].open( fOutputCoincHandler[i]->GetShortName() + ".dat" );
		CoincFilestr[i] << "# Coinc Long Name: " << fOutputCoincHandler[i]->GetLongName() << endl;
		CoincFilestr[i] << "# Coinc Short Name: " << fOutputCoincHandler[i]->GetShortName() << endl;
		CoincFilestr[i] << "# Number of Particles in Coinc: " << fOutputCoincHandler[i]->GetNumParticles() << endl;
		
	    }
	}

 

}
//***********************************************************
TRemiCalcProc::TRemiCalcProc()
		: TGo4EventProcessor("RemiCalcProc"),fInput(0)
{
}
//***********************************************************
TRemiCalcProc::~TRemiCalcProc()
{
  if(tofOld != 0)
    delete tofOld;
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
	fInput  = (TRemiUnpackEvent*) GetInputEvent();
	
	fOutput = dynamic_cast<TRemiCalcEvent*> (dest);

	Bool_t valid = 0; // Have a valid output event?

	if (fInput->IsValid())
	{	
		
		mParticles.clear();
		mCoincidences.clear();

		//-----------------//
		// Read input data //
		//-----------------//

		mNumElecHits = fInput->fiElectronHits.size();
		mNumIonHits = fInput->fiIonHits.size();
		mDelayPP = fInput->fiDelayPP;
		
		// make sure enough memory is allocated for particles and coincidences
		if ((int)(mNumIonHits*mNumIonSpecies*2 + mNumElecHits*mNumElec) > (int)mParticles.capacity())
			mParticles.reserve(mNumIonHits*mNumIonSpecies*2 + mNumElecHits*mNumElec);
		
// 		Original Code (14. Jun 2016) -- Does not give right amount of combinations and leads to seg. fault in some cases with many electron hits and species
// 		if ((int)(mNumCoincidenceChannels * (mNumElecHits + mNumIonHits)) > (int)mCoincidences.capacity())  
// 		{
// 			mCoincidences.reserve(mNumCoincidenceChannels * (mNumElecHits + mNumIonHits));
// 		}
		// As we have not the slightest idea how many real coincidences there are, but obviously more than we can support, we just allocate a redicously large amount of memory.
 		if ((int)(mNumCoincidenceChannels * (mNumElecHits + mNumIonHits)) > (int)mCoincidences.capacity()) 
		{
			mCoincidences.reserve(10000000);
		}	
		
		// Input histograms
		for (UShort_t i=0; i<mNumIonHits; i++)
		{
			fTr_input->Fill(fInput->fiIonHits[i].Tof());
			fXYr_input->Fill(fInput->fiIonHits[i].X(), fInput->fiIonHits[i].Y());
		}
		
		for (UShort_t i=0; i<mNumElecHits; i++)
		{
			fTe_input->Fill(fInput->fiElectronHits[i].Tof());
			fXYe_input->Fill(fInput->fiElectronHits[i].X(), fInput->fiElectronHits[i].Y());
			for (UShort_t j=i+1; j<mNumElecHits; j++)
			{
			  fPePeCo->Fill(fInput->fiElectronHits[i].Tof(), fInput->fiElectronHits[j].Tof());
			}
			
			
		}
		
		// Interferometer histograms
		
		fHeNeInterf1_delay->Fill(mDelayPP, fInput->fiHeNeInterf1);
		fHeNeInterf2_delay->Fill(mDelayPP, fInput->fiHeNeInterf2);
		fTestInterf_delay->Fill(mDelayPP, fInput->fiTestInterf);
		
		
		// Coincidence histograms
		for (UShort_t i=0; i<mNumIonHits; i++)
			for (UShort_t j=i+1; j<mNumIonHits; j++)
		{
			fPiPiCo->Fill(fInput->fiIonHits[i].Tof(), fInput->fiIonHits[j].Tof());
			fTTCo->Fill(fInput->fiIonHits[i].Tof() + fInput->fiIonHits[j].Tof() );
				
				for (UShort_t k=i+j+1; k<mNumIonHits; k++)
				{
				  fPiPiPiCo->Fill(fInput->fiIonHits[i].Tof(), fInput->fiIonHits[j].Tof()+fInput->fiIonHits[k].Tof() );
				  fPiPiPiCo->Fill(fInput->fiIonHits[j].Tof(), fInput->fiIonHits[k].Tof()+fInput->fiIonHits[i].Tof() );
				  fPiPiPiCo->Fill(fInput->fiIonHits[k].Tof(), fInput->fiIonHits[i].Tof()+fInput->fiIonHits[j].Tof() );
				  fTTTCo->Fill(fInput->fiIonHits[i].Tof() + fInput->fiIonHits[j].Tof()+fInput->fiIonHits[k].Tof() );
				
				}
			if (fConPiPiCo->Test(fInput->fiIonHits[i].Tof(), fInput->fiIonHits[j].Tof()))
			{
				fDelayPiPiCo->Fill(mDelayPP);
			
			}
		}
		

		// Electron-ion coincidence
		for (UShort_t i=0; i<mNumIonHits; i++)
			for (UShort_t j=0; j<mNumElecHits; j++)
			{
				fPePiCo->Fill(fInput->fiIonHits[i].Tof(), fInput->fiElectronHits[j].Tof());
			}
		

		//------------------------//
		// calculation of momenta //
		//------------------------//

		for (UShort_t i=0; i<mNumElec; i++)
		{
			fMomCalc[i].Clear();
			fMomCalc[i].CalculateMomentum(mParticles, fInput->fiElectronHits);
			fMomCalc[i].FillMomentumHistograms();
		}

		for (UShort_t i=mNumElec; i<mNumElec+mNumIonSpecies; i++)
		{
			fMomCalc[i].Clear();
			fMomCalc[i].CalculateMomentum(mParticles, fInput->fiIonHits);
			fMomCalc[i].FillMomentumHistograms();
			
			// Here one can loop through all momenta calculated for a given species in order to fill histograms
			for (std::vector<TRemiParticle*>::iterator ThisParticle = fMomCalc[i].GetCalculatedParticles().begin(), End = fMomCalc[i].GetCalculatedParticles().end(); ThisParticle != End; ++ThisParticle)
			{
				FillTo1DHist(mDelayPP, "ExampleDel" + fMomCalc[i].GetShortName(), "Example of a plot for " + fMomCalc[i].GetLongName(), "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "Calc/Examples");
			}
		}


		//-------------------------------------------//
		// spectra with coincidences and sum spectra //
		//-------------------------------------------//
		
		for (UShort_t i=0; i<mNumCoincidenceChannels; i++)
		{
			fCoincidenceHandler[i].Clear();
			Bool_t conditionFlag = fConCtsVsDelay[i]->Test(mDelayPP);
			//if(fConCtsVsDelay[i]->Test(mDelayPP) == false && mDelayPP < -800 && i == 1)
			//{
			//  cout << "Delay: " <<  mDelayPP << endl;
			//}
			
			if(conditionFlag)
			{
				
				fCoincidenceHandler[i].FindCoincidences(mCoincidences);
				fCoincidenceHandler[i].FillCoincidenceHistograms();
				
				// Showing two ways to loop through coincidences to create spectra
				// 1st
	/*			for (UInt_t j=0; j<fCoincidenceHandler[i].GetFoundCoincidences().size(); j++)
				{
					FillTo1DHist(fCoincidenceHandler[i].GetFoundCoincidences()[j]->GetKer(), "Example_" + fCoincidenceHandler[i].GetShortName() , "This is a very dirty example to plot KER of " + fCoincidenceHandler[i].GetLongName(), "calc_ions_hist_energy_bins", "calc_ions_hist_energy_min", "calc_ions_hist_energy_max", "Calc/Examples");
				}*/
				// 2nd
	/*			for (std::vector<TRemiCoincidence*>::iterator ThisCoincidence = fCoincidenceHandler[i].GetFoundCoincidences().begin(); ThisCoincidence != fCoincidenceHandler[i].GetFoundCoincidences().end(); ++ThisCoincidence)
				{
					FillTo1DHist((*ThisCoincidence)->GetKer(), "Example2_" + fCoincidenceHandler[i].GetShortName() , "This is a very dirty example to plot KER of " + fCoincidenceHandler[i].GetLongName(), "calc_ions_hist_energy_bins", "calc_ions_hist_energy_min", "calc_ions_hist_energy_max", "Calc/Examples");
				}*/
				for (std::vector<TRemiCoincidence*>::iterator ThisCoincidence = fCoincidenceHandler[i].GetFoundCoincidences().begin(); ThisCoincidence != fCoincidenceHandler[i].GetFoundCoincidences().end(); ++ThisCoincidence)
				{
					fCtsVsDelay[i]->Fill(mDelayPP);
					fKerVsPpDelay[i]->Fill(mDelayPP, (*ThisCoincidence)->GetKer());
					fPz_Sum_Delay[i]->Fill(mDelayPP,(*ThisCoincidence)->GetMomentumSum().Z());
					fPx_Sum_Delay[i]->Fill(mDelayPP,(*ThisCoincidence)->GetMomentumSum().X());
					fPy_Sum_Delay[i]->Fill(mDelayPP,(*ThisCoincidence)->GetMomentumSum().Y());
					
					// Fill Pz, Px, Py, Pr, En, ToF vs Delay histogram for each particle
					for(unsigned int j = 0; j < fCoincidenceHandler[i].GetNumParticles(); j++)
					{
						fPz_Delay[i][j]->Fill(mDelayPP, (*ThisCoincidence)->GetParticle(j).GetMomentum().Z());
						fPx_Delay[i][j]->Fill(mDelayPP, (*ThisCoincidence)->GetParticle(j).GetMomentum().X());
						fPy_Delay[i][j]->Fill(mDelayPP, (*ThisCoincidence)->GetParticle(j).GetMomentum().Y());
						fPr_Delay[i][j]->Fill(mDelayPP, sqrt((*ThisCoincidence)->GetParticle(j).GetMomentum().Y()*(*ThisCoincidence)->GetParticle(j).GetMomentum().Y()+(*ThisCoincidence)->GetParticle(j).GetMomentum().X()*(*ThisCoincidence)->GetParticle(j).GetMomentum().X()) );
						
						fToF_Delay[i][j]->Fill(mDelayPP, (*ThisCoincidence)->GetParticle(j).Tof());
						fPhi_Delay[i][j]->Fill(mDelayPP, (*ThisCoincidence)->GetParticle(j).GetMomentum().Phi());
						fTheta_Delay[i][j]->Fill(mDelayPP, TMath::Cos( (*ThisCoincidence)->GetParticle(j).GetMomentum().Theta()  /180*TMath::Pi() ) );
						
						fEn_Delay[i][j]->Fill(mDelayPP, (*ThisCoincidence)->GetParticle(j).GetEnergy());

						for(unsigned int k  = 0; k < fCoincidenceHandler[i].GetNumParticles(); k++)
						{
							if(k==j)
								continue;
							fRelMomentumAngle_Delay[i][fCoincidenceHandler[i].GetNumParticles()*j+k]->Fill(mDelayPP, TMath::Cos(((*ThisCoincidence)->GetParticle(j).GetMomentum().Angle((*ThisCoincidence)->GetParticle(k).GetMomentum()))*TMath::Pi()/180)); 
	// 						fEni_Enj[i][fCoincidenceHandler[i].GetNumParticles()*j+k]->Fill((*ThisCoincidence)->GetParticle(j).Energy(), (*ThisCoincidence)->GetParticle(k).Energy());
	 						fAsym_Eni_Enj[i][fCoincidenceHandler[i].GetNumParticles()*j+k]->Fill((*ThisCoincidence)->GetParticle(j).Energy(), (*ThisCoincidence)->GetParticle(k).Energy(), ((*ThisCoincidence)->GetParticle(j).GetMomentum().Z()*(*ThisCoincidence)->GetParticle(k).GetMomentum().Z() > 0) ? 1 : -1);
							
							double_t angle = (*ThisCoincidence)->GetParticle(j).GetMomentum().Angle((*ThisCoincidence)->GetParticle(k).GetMomentum());
							
// 							Int_t bin = fAsym_Eni_Enj[i][fCoincidenceHandler[i].GetNumParticles()*j+k]->FindBin((*ThisCoincidence)->GetParticle(j).Energy(), (*ThisCoincidence)->GetParticle(k).Energy());
// 							double_t val = fAsym_Eni_Enj[i][fCoincidenceHandler[i].GetNumParticles()*j+k]->GetBinContent(bin)*fEni_Enj[i][fCoincidenceHandler[i].GetNumParticles()*j+k]->GetBinContent( bin );
// 							val += ((*ThisCoincidence)->GetParticle(j).GetMomentum().X()*(*ThisCoincidence)->GetParticle(k).GetMomentum().Y() > 0) ? 1 : -1;
// 							val += (angle < 90) ? 1 : -1;
// 							val /= (fEni_Enj[i][fCoincidenceHandler[i].GetNumParticles()*j+k]->GetBinContent( bin ) + 1);
// 							fAsym_Eni_Enj[i][fCoincidenceHandler[i].GetNumParticles()*j+k]->SetBinContent(bin,val);
							
							fEni_Enj[i][fCoincidenceHandler[i].GetNumParticles()*j+k]->Fill((*ThisCoincidence)->GetParticle(j).Energy(), (*ThisCoincidence)->GetParticle(k).Energy());
							
							
// 							bin = fAsym_En_Delay[i][j]->FindBin(mDelayPP, (*ThisCoincidence)->GetParticle(j).GetEnergy());
// 							val = fAsym_En_Delay[i][j]->GetBinContent(bin) * fEn_Delay[i][j]->GetBinContent(bin);
// 							val += (angle < 90) ? 1 : -1;
// 							val /= (fEn_Delay[i][j]->GetBinContent(bin) + 1);
// 							fAsym_En_Delay[i][j]->SetBinContent(bin, val);
							fAsym_En_Delay[i][j]->Fill(mDelayPP, (*ThisCoincidence)->GetParticle(j).GetEnergy(), (angle < 90) ? 1 : -1);
						}
					}
				}
			}
		}
	
		
		  
		// Beispiel von Arne um nur einige Teilchen einer Koinzidenz auszuwählen.
// 		for (std::vector<TRemiCoincidence*>::iterator ThisCoincidence = fCoincidenceHandler[1].GetFoundCoincidences().begin(); ThisCoincidence != fCoincidenceHandler[i].GetFoundCoincidences().end(); ++ThisCoincidence)
// 		{
// 		  (*ThisCoincidence)->GetParticle(2).GetEnergy()
// 		}
		
		// Fill number spectra
		fNumTotalParticles->Fill(mParticles.size());
		fNumTotalCoincidences->Fill(mCoincidences.size());


		//----------------------------//
		// Write data to output event //
		//----------------------------//
		UInt_t OutputCounter = 0;
		
		//Assign delay to output event
		fOutput->fDelayValue = mDelayPP;
		
		// Loop through all momentum species selected for output
		for (UInt_t i=0; i<fOutputMomCalc.size(); i++)
		{
			// Now loop through all calculated particles for the given species
			for (UInt_t j=0; j<fOutputMomCalc[i]->GetCalculatedParticles().size(); j++)
			{
				fOutput->AddParticle(*(fOutputMomCalc[i]->GetCalculatedParticles()[j]));
				
				
				
				
				
				OutputCounter++;
			}
		}
		
		// Loop through all coincidence channels selected for output
		for (UInt_t i=0; i<fOutputCoincHandler.size(); i++)
		{ 
			// Now loop through all actual events for the gicen channel
			for (UInt_t j=0; j<fOutputCoincHandler[i]->GetFoundCoincidences().size(); j++)
			{
			      
			  
				fOutput->AddCoincidence(*(fOutputCoincHandler[i]->GetFoundCoincidences()[j]));
				
				
				
				// This part is used to export momenta to ascii files
				
				if(ExportMomToFile == true)
				{
				    if(headerWritten[i] == false)
				    {
				      for(UInt_t k= 0; k < fOutputCoincHandler[i]->GetFoundCoincidences()[j]->GetSize(); k++)
				      {
					if(headerWritten[i] == false)
					{
					  CoincFilestr[i] << "Particle Name: " << fOutputCoincHandler[i]->GetParticleName(k) << "\t" << "Particle Mass: " << fOutputCoincHandler[i]->GetFoundCoincidences()[j]->GetParticle(k).GetMass() << "\t" << "Particle Momenta (Px Py Pz) Cols " << k*3+1 << "-" << (k+1)*3  << endl;
					}
				      }
				      CoincFilestr[i] << "Delay for Coincidence: Col 0" << endl;
				      CoincFilestr[i] << "=================================================================================================" << endl;
				      headerWritten[i] = true;
				    }
				    
				    CoincFilestr[i] << mDelayPP << "  ";
				    
				    for(UInt_t k= 0; k < fOutputCoincHandler[i]->GetFoundCoincidences()[j]->GetSize(); k++)
				    {
				      CoincFilestr[i] << fOutputCoincHandler[i]->GetFoundCoincidences()[j]->GetParticle(k).GetMomentum().X() << "   " << fOutputCoincHandler[i]->GetFoundCoincidences()[j]->GetParticle(k).GetMomentum().Y() << "   " << fOutputCoincHandler[i]->GetFoundCoincidences()[j]->GetParticle(k).GetMomentum().Z() << "   " ;
				    }
				    CoincFilestr[i] << endl;
				}
			      
				
				OutputCounter++;
				
			}
			
		}

		if (OutputCounter)
			valid = kTRUE;       // events are not stored until kTRUE is set
			
	} //  if (inputevt->IsValid())
	fOutput->SetValid(valid);
	// Disable rescaling of Fill 'n' Go histograms
	DisableRescaleFillToHist();
	
	
	
	for (UShort_t i=0; i<mNumCoincidenceChannels; i++)
	{
		fCoincidenceHandler[i].Clear();
	}
	return valid;
} // Calc Event Processor

//----------------------------END OF GO4 SOURCE FILE ---------------------



