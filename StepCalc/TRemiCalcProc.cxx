//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This is the main processing file for the Calculate step
//----------------------------------------------------------------

#include "TRemiCalcProc.h"

#include "Parameters/TRemiCalcParameter.h"
#include "../EventElement/TRemiCalcEvent.h"
#include "../EventElement/TRemiUnpackEvent.h"

#include "../Core/Extern/ConfigFile.h"

#include "TGo4PolyCond.h"

#include "Riostream.h"
#include "TMath.h"
#include "TRandom3.h"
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
	
	
	//-------------------------//
	// Create member objects //
	//-------------------------//
	
	mHitsElec = std::vector<TRemiDetectorHit> ();
	mHitsIon = std::vector<TRemiDetectorHit> ();
	
	mParticles = std::vector<TRemiParticle> ();
	
	fMomCalcElec = std::vector<TRemiCalcProcMomentum> (mNumElec);
	for (UShort_t i=0; i<mNumElec; i++)
		fMomCalcElec[i] = TRemiCalcProcMomentum (fConfigFile, "electrons", i);
	fMomCalcIon = std::vector<TRemiCalcProcMomentum> (mNumIonSpecies);
	for (UShort_t i=0; i<mNumIonSpecies; i++)
		fMomCalcIon[i] = TRemiCalcProcMomentum (fConfigFile, "ions", i, fTr_input);
	
	mCoincidences = std::vector<TRemiCoincidence> ();
	fCoincidenceHandler = std::vector<TRemiCalcProcCoincidences> (mNumCoincidenceChannels);
	for (UShort_t i=0; i<mNumCoincidenceChannels; i++)
		fCoincidenceHandler[i] = TRemiCalcProcCoincidences(fConfigFile, "ions", fMomCalcIon, i);
	
	//-----------------------------------------------------------------//
	// Creation of parameters (check if restored from auto save file): //
	//-----------------------------------------------------------------//
	folder = basefolder;
	fParaCalc = MakeParam<TRemiCalcParameter> (parname_global, folder);

	//-------------------//
	// Create histograms //
	//-------------------//

	// Ion-Ion Coincidence histograms
	folder = basefolder + "/P" + ion_short + "P" + ion_short + "Co";
	hname = "P" + ion_short + "P" + ion_short + "Co";
	htitle = ion_long + " Tof 2 vs. Tof 1";
	fPiPiCo = MakeH2<TH2I>(hname, htitle, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof 1 [ns]", "Tof 2 [ns]");
	
	hname = "DelayP" + ion_short + "P" + ion_short + "Co";;
	htitle = "Delay with " + ion_long + " Tof-Tof coincidence condition";
	fDelayPiPiCo = MakeH1<TH1I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", folder, "Delay [fs]");
	
	folder = basefolder + "/Counts";
	
	hname = "TotalNum_Part";
	htitle = "Total number of particles per event";
	fNumTotalParticles = MakeH1<TH1I>(hname, htitle, HistNumBins, 0, HistNumBins, folder);
	
	hname = "TotalNum_Coinc";
	htitle = "Total number of coincidences per event";
	fNumTotalCoincidences = MakeH1<TH1I>(hname, htitle, HistNumBins, 0, HistNumBins, folder);
	
	cout << "**** TRemiCalcProc: Created histograms" << endl;


	//------------------------//
	// Creation of conditions //
	//------------------------//
	folder = basefolder + "/P" + ion_short + "P" + ion_short + "Co";

	cname = "c_P" + ion_short + "P" + ion_short + "Co";
	ctitle = ion_long + " Tof-Tof-Coincidence condition";
	hname = "P" + ion_short + "P" + ion_short + "Co";;
	Double_t xvalues[5] = {ion_hist_tof_min, ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_max, ion_hist_tof_min};
	Double_t yvalues[5] = {ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_max, ion_hist_tof_min, ion_hist_tof_min};
	fconPiPiCo = MakePolyCon(cname, ctitle, 5, xvalues, yvalues, hname, folder);
	
	cout << "**** TRemiCalcProc: Created conditions" << endl;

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
	fInput  = (TRemiUnpackEvent*) GetInputEvent();
	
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

		mNumElecHits = fInput->finumElecHits;
		mHitsElec.resize(mNumElecHits);
		for (i=0; i<mNumElecHits; i++)
		{
			mHitsElec[i].SetXY(fInput->fiXe[i], fInput->fiYe[i]);
			mHitsElec[i].SetTof(fInput->fiTe[i]);
			
		}
		mNumIonHits = fInput->finumIonHits;
		mHitsIon.resize(mNumIonHits);
		for (i=0; i<mNumIonHits; i++)
		{
			mHitsIon[i].SetXY(fInput->fiXr[i], fInput->fiYr[i]);
			mHitsIon[i].SetTof(fInput->fiTr[i]);
		}
		mDelay = fInput->fiDelay;
		
		// make sure enough memory is allocated for particles and coincidences
		if (static_cast<UShort_t>(mNumIonHits*mNumIonSpecies + mNumElecHits*mNumElec) > mParticles.capacity())
			mParticles.reserve(mNumIonHits*mNumIonSpecies + mNumElecHits*mNumElec);
		
		if (static_cast<UShort_t>(mNumCoincidenceChannels * (mNumElecHits + mNumIonHits)) > mCoincidences.capacity())
			mCoincidences.reserve(mNumCoincidenceChannels * (mNumElecHits + mNumIonHits));
		
		// Input histograms
		for (i=0; i<mNumIonHits; i++)
		{
			fTr_input->Fill(mHitsIon[i].Tof());
			fXYr_input->Fill(mHitsIon[i].X(), mHitsIon[i].Y());
		}
		
		// Coincidence histograms
		for (i=0; i<mNumIonHits; i++)
			for (UShort_t j=i+1; j<mNumIonHits; j++)
		{
			fPiPiCo->Fill(mHitsIon[i].Tof(), mHitsIon[j].Tof());
			if (fconPiPiCo->Test(mHitsIon[i].Tof(), mHitsIon[j].Tof()))
			{
				fDelayPiPiCo->Fill(mDelay);
			}
		}
		

		//------------------------//
		// calculation of momenta //
		//------------------------//

		for (i=0; i<mNumElec; i++)
		{
			fMomCalcElec[i].Clear();
			fMomCalcElec[i].CalculateMomentum(mParticles, mHitsElec);
			fMomCalcElec[i].FillMomentumHistograms();
		}

		for (i=0; i<mNumIonSpecies; i++)
		{
			fMomCalcIon[i].Clear();
			fMomCalcIon[i].CalculateMomentum(mParticles, mHitsIon);
			fMomCalcIon[i].FillMomentumHistograms();
			
			// Here one can loop through all momenta calculated for a given species in order to fill histograms
			for (std::vector<TRemiParticle*>::iterator ThisParticle = fMomCalcIon[i].GetCalculatedParticles().begin(), End = fMomCalcIon[i].GetCalculatedParticles().end(); ThisParticle != End; ++ThisParticle)
			{
				FillTo1DHist(mDelay, "ExampleDel" + fMomCalcIon[i].GetShortName(), "Example of a plot for " + fMomCalcIon[i].GetLongName(), "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "Calc/Examples");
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
				FillTo1DHist(fCoincidenceHandler[i].GetFoundCoincidences()[j]->GetKer(), "Example_" + fCoincidenceHandler[i].GetShortName() , "This is a very dirty example to plot KER of " + fCoincidenceHandler[i].GetLongName(), "calc_ions_hist_energy_bins", "calc_ions_hist_energy_min", "calc_ions_hist_energy_max", "Calc/Examples");
			}*/
			// 2nd
/*			for (std::vector<TRemiCoincidence*>::iterator ThisCoincidence = fCoincidenceHandler[i].GetFoundCoincidences().begin(); ThisCoincidence != fCoincidenceHandler[i].GetFoundCoincidences().end(); ++ThisCoincidence)
			{
				FillTo1DHist((*ThisCoincidence)->GetKer(), "Example2_" + fCoincidenceHandler[i].GetShortName() , "This is a very dirty example to plot KER of " + fCoincidenceHandler[i].GetLongName(), "calc_ions_hist_energy_bins", "calc_ions_hist_energy_min", "calc_ions_hist_energy_max", "Calc/Examples");
			}*/
			for (std::vector<TRemiCoincidence*>::iterator ThisCoincidence = fCoincidenceHandler[i].GetFoundCoincidences().begin(); ThisCoincidence != fCoincidenceHandler[i].GetFoundCoincidences().end(); ++ThisCoincidence)
			{
				FillTo1DHist(mDelay, "AcDelay_" + fCoincidenceHandler[i].GetShortName(), "Autocorrelator delay for " + fCoincidenceHandler[i].GetLongName() + " coincidence", "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName(), "Delay (fs)");
				FillTo2DHist(mDelay, (*ThisCoincidence)->GetKer(), "KerVsAcDelay_" + fCoincidenceHandler[i].GetShortName(), "KER vs. autocorrelator delay for " + fCoincidenceHandler[i].GetLongName() + " coincidence", "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", "calc_ions_hist_energy_bins", "calc_ions_hist_energy_min", "calc_ions_hist_energy_max", "Calc/Coinc/" + fCoincidenceHandler[i].GetShortName(), "Delay (fs)", "KER (eV)");
			}
		}
		
		// Fill number spectra
		fNumTotalParticles->Fill(mParticles.size());
		fNumTotalCoincidences->Fill(mCoincidences.size());


			//----------------------------//
			// Write data to output event //
			//----------------------------//
			
// 			fOutput->CheckSizes(mNumElecMomenta, mNumIonMomenta);
// 			for (i=0;i<mNumElecMomenta;i++)
// 			{
// 				fOutput->fiFlage[i] = mElectrons[i].Mom().Enabled();
// 				fOutput->fiPxe[i] = mElectrons[i].Mom().X();
// 				fOutput->fiPye[i] = mElectrons[i].Mom().Y();
// 				fOutput->fiPze[i] = mElectrons[i].Mom().Z();
// 			}
// 			for (i=0; i<mNumIonMomenta; i++)
// 			{
// 				fOutput->fiFlagr[i] = mIons[i].Mom().Enabled();
// 				fOutput->fiPxr[i] = mIons[i].Mom().X();
// 				fOutput->fiPyr[i] = mIons[i].Mom().Y();
// 				fOutput->fiPzr[i] = mIons[i].Mom().Z();
// 			}

			if (mParticles.size())
				valid = kTRUE;       // events are not stored until kTRUE is set
			
		 // coincidences
	} //  if (inputevt->IsValid())
	return valid;
} // Calc Event Processor

//----------------------------END OF GO4 SOURCE FILE ---------------------



