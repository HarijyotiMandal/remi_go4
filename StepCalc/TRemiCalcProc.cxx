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
#include "../Core/TRemiBasicParameter.h"

#include "../Core/Extern/ConfigFile.h"

#include "TGo4PolyCond.h"
#include "TGo4CondArray.h"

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
	TString basefolder = "Calc", folder, hname, htitle, hxtitle, hytitle, basename, fieldname, paraname, cname, ctitle, binsname, minname, maxname;

	cout << "**** TRemiCalcProc: Create" << endl;

	counter = 0;
	counterslow = 0;
	pCounter = 0;
	ecount = 0;
	mcount = 0;
	icount = 0;
	scount = 0;
	pXcount = pYcount = 0;
	ionPos = 1.;
	elePos = 1.;
	sumPos = 1.;
	flag0 = 0;
	flag1 = 0;
	flag2 = 0;
	flag3 = 0;
	flag4 = 0;
	flag5 = 0;
	index = 0;

	fParaCalc = MakeParam<TRemiCalcParameter> ("Automatic Analysis", "Analysis");

	//----------------------------------------------------//
	// Load options and constants from configuration file //
	//----------------------------------------------------//

	mNumCoincidenceChannels = fConfigFile->read ("calc_num_coincidences", 1);

	TString parname_global = fConfigFile->read<std::string> ("calc_parname_global", "Par analysis global");

	Int_t HistNumBins = fConfigFile->read("calc_hist_num_bins", 20);
	Int_t HistMbIndexBins = fConfigFile->read("calc_hist_mbindex_bins", 30);

	mUseDelay = fConfigFile->read("calc_use_delay", false);
	mSymmetricDelay = fConfigFile->read ("calc_delay_symmetric", false);
	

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


	// Constants for number of counts

	ion_step = fConfigFile->read("calc_number_counts", 500);

	basename = "calc_";
	fieldname = basename + "hist_counts_min";
	Double_t counts_hist_min = fConfigFile->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_counts_max";
	Double_t counts_hist_max = fConfigFile->read(fieldname.Data(), 5000.);
	fieldname = basename + "hist_counts_bins";
	Int_t counts_hist_bins = fConfigFile->read(fieldname.Data(), 1000);

	basename = "windowion1_counts_";
	fieldname = basename + "min";
	Double_t windowion1_counts_min = fConfigFile->read(fieldname.Data(), 0.);
	fieldname = basename + "max";
	Double_t windowion1_counts_max = fConfigFile->read(fieldname.Data(), 5000.);
	fieldname = basename + "bins";
	Int_t windowion1_counts_bins = fConfigFile->read(fieldname.Data(), 1000);


	basename = "windowion2_counts_";
	fieldname = basename + "min";
	Double_t windowion2_counts_min = fConfigFile->read(fieldname.Data(), 0.);
	fieldname = basename + "max";
	Double_t windowion2_counts_max = fConfigFile->read(fieldname.Data(), 5000.);
	fieldname = basename + "bins";
	Int_t windowion2_counts_bins = fConfigFile->read(fieldname.Data(), 1000);


	basename = "windowelectron1_counts_";
	fieldname = basename + "min";
	Double_t windowelectron1_counts_min = fConfigFile->read(fieldname.Data(), 0.);
	fieldname = basename + "max";
	Double_t windowelectron1_counts_max = fConfigFile->read(fieldname.Data(), 5000.);
	fieldname = basename + "bins";
	Int_t windowelectron1_counts_bins = fConfigFile->read(fieldname.Data(), 1000);


	basename = "windowelectron2_counts_";
	fieldname = basename + "min";
	Double_t windowelectron2_counts_min = fConfigFile->read(fieldname.Data(), 0.);
	fieldname = basename + "max";
	Double_t windowelectron2_counts_max = fConfigFile->read(fieldname.Data(), 5000.);
	fieldname = basename + "bins";
	Int_t windowelectron2_counts_bins = fConfigFile->read(fieldname.Data(), 1000);

	// Constants for Output objects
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

	folder = basefolder + "/Input/Intensity";
	


	//-------------------------//
	// Create member objects //
	//-------------------------//

	mParticles = std::vector<TRemiParticle> ();
	fIonStore = std::vector<Double_t> (mNumIonHits);

	fMomCalc = std::vector<TRemiCalcProcMomentum> (mNumElec+mNumIonSpecies);
	for (UShort_t i=0; i<mNumElec; i++)
		fMomCalc[i] = TRemiCalcProcMomentum (fConfigFile, "electrons", i, fTe_input);
	for (UShort_t i=mNumElec; i<mNumElec+mNumIonSpecies; i++)
		fMomCalc[i] = TRemiCalcProcMomentum (fConfigFile, "ions", i-mNumElec, fTr_input);

	mCoincidences = std::vector<TRemiCoincidence> ();
	fCoincidenceHandler = std::vector<TRemiCalcProcCoincidences> (mNumCoincidenceChannels);
	for (UShort_t i=0; i<mNumCoincidenceChannels; i++)
		fCoincidenceHandler[i] = TRemiCalcProcCoincidences(fConfigFile, fMomCalc, i);

//----------------------read histo names for auto calibration

	fieldname = "calc_ions_species_0_shortname";
	ion_name = fConfigFile->read<TString> (fieldname.Data(), "r");

	fieldname = "calc_electrons_species_0_shortname";
	ele_name = fConfigFile->read<TString> (fieldname.Data(), "r");

	fieldname = "calc_coinc_0_shortname";
	coinc_name = fConfigFile->read<TString> (fieldname.Data(), "r");

	//-------------------------//
	// Create  of files	   //
	//-------------------------//
	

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



//	fieldname = "/media/HDD July11/to_analyse3/tof.txt";
//	pFile1 = fopen(fieldname.Data(),"w");
	//fprintf(pFile1,"Plong of ion Plong of electron Py of electron Px of electron CEP ; Hit ; event number \n");
	
	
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



	// time evolution 
	folder = basefolder + "/time_evo";
	hname = "ion1 tof vs time evolution" ;
	htitle = " Tof io1 vs. time ";
	fcounts1 = MakeH2<TH2I> (hname, htitle, counts_hist_bins, counts_hist_min, counts_hist_max, windowion1_counts_bins, windowion1_counts_min, windowion1_counts_max, folder, "time (counts)", "TOF [ns]");


	folder = basefolder + "/time_evo";
	hname = "ion2 tof vs time evolution";
	htitle = " Tof io2 vs. time ";
	fcounts2 = MakeH2<TH2I> (hname, htitle, counts_hist_bins, counts_hist_min, counts_hist_max, windowion2_counts_bins, windowion2_counts_min, windowion2_counts_max, folder, "time (counts)", "TOF [ns]");

	folder = basefolder + "/time_evo";
	hname = "electron1 tof vs time evolution" ;
	htitle = " Tof electron1 vs. time ";
	fcounts3 = MakeH2<TH2I> (hname, htitle, counts_hist_bins, counts_hist_min, counts_hist_max, windowelectron1_counts_bins, windowelectron1_counts_min, windowelectron1_counts_max, folder, "time (counts)", "TOF [ns]");


	folder = basefolder + "/time_evo";
	hname = "electron2 tof vs time evolution";
	htitle = " Tof electron2 vs. time ";
	fcounts4 = MakeH2<TH2I> (hname, htitle, counts_hist_bins, counts_hist_min, counts_hist_max, windowelectron2_counts_bins, windowelectron2_counts_min, windowelectron2_counts_max, folder, "time (counts)", "TOF [ns]");


	// Coincidence histograms
	fPiPiUnCo = std::vector<TH2I*> (mNumIonHits);
	fPiPiUnCo_all = std::vector<TH2I*> (mNumIonHits);
	
	folder = basefolder + "/P" + ion_short + "P" + ion_short;
	hname = "P" + ion_short + "P" + ion_short + "Co";
	htitle = ion_long + " Tof 2 vs. Tof 1";
	fPiPiCo = MakeH2<TH2I>(hname, htitle, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof 1 [ns]", "Tof 2 [ns]");
	
	for(Int_t i=0; i<mNumIonHits; i++)
	{
		hname = "P" + ion_short + "P" + ion_short + "UnCo"; hname += i;
		htitle = ion_long + " Tof 2 vs. Tof 1";
		fPiPiUnCo[i] = MakeH2<TH2I>(hname, htitle, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof 1 [ns]", "Tof 2 [ns]");
		
		hname = "P" + ion_short + "P" + ion_short + "UnCo_all"; hname += i;
		htitle = ion_long + " Tof 2 vs. Tof 1";
		fPiPiUnCo_all[i] = MakeH2<TH2I>(hname, htitle, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof 1 [ns]", "Tof 2 [ns]");
	}
   
    hname = "P" + ion_short + "P" + ion_short + "UnCo1";
	htitle = ion_long + " Tof 2 vs. Tof 1";
	fPiPiUnCo1 = MakeH2<TH2I>(hname, htitle, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof 1 [ns]", "Tof 2 [ns]");
 
    hname = "P" + ion_short + "P" + ion_short + "UnCo2";
	htitle = ion_long + " Tof 2 vs. Tof 1";
	fPiPiUnCo2 = MakeH2<TH2I>(hname, htitle, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof 1 [ns]", "Tof 2 [ns]");
    
    hname = "P" + ion_short + "P" + ion_short + "UnCo_all_0";
	htitle = ion_long + " Tof 2 vs. Tof 1";
	fPiPiUnCo_all_0 = MakeH2<TH2I>(hname, htitle, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof 1 [ns]", "Tof 2 [ns]");
    
    hname = "P" + ion_short + "P" + ion_short + "UnCo3";
	htitle = ion_long + " Tof 2 vs. Tof 1";
	fPiPiUnCo3 = MakeH2<TH2I>(hname, htitle, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof 1 [ns]", "Tof 2 [ns]");
    
    hname = "P" + ion_short + "P" + ion_short + "UnCo4";
	htitle = ion_long + " Tof 2 vs. Tof 1";
	fPiPiUnCo4 = MakeH2<TH2I>(hname, htitle, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof 1 [ns]", "Tof 2 [ns]");
    
    hname = "P" + ion_short + "P" + ion_short + "UnCo_all_1";
	htitle = ion_long + " Tof 2 vs. Tof 1";
	fPiPiUnCo_all_1 = MakeH2<TH2I>(hname, htitle, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof 1 [ns]", "Tof 2 [ns]");
	
	folder = basefolder + "/P" + electron_short + "P" + ion_short + "Coin";
	hname = "P" + electron_short + "P" + ion_short + "Co";
	htitle = electron_long + " Tof vs. " + ion_long + " Tof";
	fPePiCo = MakeH2<TH2I>(hname, htitle, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, electron_hist_tof_bins, electron_hist_tof_min, electron_hist_tof_max, folder, ion_long + "Tof [ns]", electron_long + "Tof 2 [ns]");

	folder = basefolder + "/P" + electron_short+ "P" + electron_short + "P" + ion_short + "Coin";
	hname = "P" + electron_short + "P" + electron_short + "P" + ion_short + "Co";
	htitle = electron_long + " Tof e1 +e2 vs. " + ion_long + " Tof";
	fPePePiCo = MakeH2<TH2I>(hname, htitle, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, electron_hist_tof_bins, electron_hist_tof_min, electron_hist_tof_max, folder, ion_long + "Tof [ns]", electron_long + "Tof 1 + Tof 2 [ns]");
	

	// Count histograms
	folder = basefolder + "/Counts";

	hname = "TotalNum_Part";
	htitle = "Total number of particles per event";
	fNumTotalParticles = MakeH1<TH1I>(hname, htitle, HistNumBins, -0.5, static_cast<Double_t>(HistNumBins)-0.5, folder);

	hname = "TotalNum_Coinc";
	htitle = "Total number of coincidences per event";
	fNumTotalCoincidences = MakeH1<TH1I>(hname, htitle, HistNumBins, -0.5, static_cast<Double_t>(HistNumBins)-0.5, folder);


	cout << "**** TRemiCalcProc: Created histograms" << endl;


	//------------------------//
	// Creation of conditions //
	//------------------------//


	cout << "**** TRemiCalcProc: Created conditions" << endl;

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

/*Double_t TRemiCalcProc::EstimateDa(Double_t fionWidth, Double_t fpWidth, Double_t fpDWidth, Double_t fpDa)
{
	
	Double_t fDa;
	Double_t fDWidth = TMath::Abs(fpWidth)-TMath::Abs(fionWidth);
	cout << endl << "old calibration parameter " << fpDa << endl;
	if (fpWidth != 0 && TMath::Abs(fDWidth) > 0.005)
	{
		if (fpDWidth <= fDWidth) {fDa = fpDa; cout << endl << "new calibration parameter 1 " << fDa << endl;}
		else {fDa = 2*fpDa/3; cout << endl << "new calibration parameter 2 " << fDa << endl;}
		if (fpWidth > fionWidth){fDa = -fDa;}

		return fDa;
	}
	else {return 0;}
}
*/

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
	TString fieldname;
	counter=counter+1;
	if (counter>counterslow*ion_step)
		{
		counterslow=counterslow+1;
		}


	if (fInput->IsValid())
	{
		UShort_t i;
		mParticles.clear();
		mCoincidences.clear();

		//-----------------//
		// Read input data //
		//-----------------//

		CEPphase = fInput->fiCEP;
		
		mNumElecHits = fInput->fiElectronHits.size();
		mNumIonHits = fInput->fiIonHits.size();

		// make sure enough memory is allocated for particles and coincidences
		if (static_cast<UShort_t>(mNumIonHits*mNumIonSpecies*2 + mNumElecHits*mNumElec) > mParticles.capacity())
			mParticles.reserve(mNumIonHits*mNumIonSpecies*2 + mNumElecHits*mNumElec);

		if (static_cast<UShort_t>(mNumCoincidenceChannels * (mNumElecHits + mNumIonHits)) > mCoincidences.capacity())
			mCoincidences.reserve(mNumCoincidenceChannels * (mNumElecHits + mNumIonHits));

		// Correct the delay value and symmetrize, if necessary
		if (mUseDelay)
		{
			mDelay = fInput->fiDelay - fParaDelayShift->Value;
			if (mSymmetricDelay)
				mDelay = TMath::Abs(mDelay);
		}
		else
			mDelay = 0;

		// Input histograms
		for (i=0; i<mNumIonHits; i++)
		{
			fTr_input->Fill(fInput->fiIonHits[i].Tof());
			fXYr_input->Fill(fInput->fiIonHits[i].X(), fInput->fiIonHits[i].Y());
			fcounts1->Fill(counterslow, fInput->fiIonHits[i].Tof());
			fcounts2->Fill(counterslow, fInput->fiIonHits[i].Tof());
			//fprintf(pFile1,"%.4f %i  \n", mHitsIon[i].Tof(), counter);
			
		}

		for (i=0; i<mNumElecHits; i++)
		{
			fTe_input->Fill(fInput->fiElectronHits[i].Tof());
			fXYe_input->Fill(fInput->fiElectronHits[i].X(), fInput->fiElectronHits[i].Y());
			fcounts3->Fill(counterslow, fInput->fiElectronHits[i].Tof());
			fcounts4->Fill(counterslow, fInput->fiElectronHits[i].Tof());

		}

		// Coincidence histograms
		for (i=0; i<mNumIonHits; i++)
			for (UShort_t j=i+1; j<mNumIonHits; j++)
			{
				fPiPiCo->Fill(fInput->fiIonHits[i].Tof(), fInput->fiIonHits[j].Tof());

				// PiPiUnCo (false coincidences) plus event order (from Thomas Pflüger 20151130)
				if(fIonStore[i]<fInput->fiIonHits[j-1].Tof())
				{
					fPiPiUnCo[j-1]->Fill(fIonStore[i], fInput->fiIonHits[j-1].Tof());
					fPiPiUnCo_all[i]->Fill(fIonStore[i], fInput->fiIonHits[j-1].Tof());
				}else{
					fPiPiUnCo[j-1]->Fill(fInput->fiIonHits[j-1].Tof(),fIonStore[i]);
					fPiPiUnCo_all[i]->Fill(fInput->fiIonHits[j-1].Tof(),fIonStore[i]);
				}
	//             // fIonStore           
	//             if(fIonStore<fInput->fiIonHits[0].Tof())
	//             {
	//                 fPiPiUnCo1->Fill(fIonStore, fInput->fiIonHits[0].Tof());
	//             }
	//  			else
	//             {
	//  				fPiPiUnCo1->Fill(fInput->fiIonHits[0].Tof(),fIonStore);
	//             }
	//             
	//             if(fIonStore<fInput->fiIonHits[1].Tof())
	//             {
	//                 fPiPiUnCo2->Fill(fIonStore, fInput->fiIonHits[1].Tof());
	//             }
	//  			else
	//             {
	//                 fPiPiUnCo2->Fill(fInput->fiIonHits[1].Tof(),fIonStore);
	//             }
	//             
	//             if(fIonStore<fInput->fiIonHits[i].Tof())
	//             {
	//                 fPiPiUnCo_all_0->Fill(fIonStore, fInput->fiIonHits[i].Tof());
	//             }
	//  			else
	//             {
	//                 fPiPiUnCo_all_0->Fill(fInput->fiIonHits[i].Tof(),fIonStore);
	//             }
	//             
	//             // fIonStore2 
	//             if(fIonStore2<fInput->fiIonHits[0].Tof())
	//             {
	//                 fPiPiUnCo3->Fill(fIonStore2, fInput->fiIonHits[0].Tof());
	//             }
	//  			else
	//             {
	//  				fPiPiUnCo3->Fill(fInput->fiIonHits[0].Tof(),fIonStore2);
	//             }
	//             
	//             if(fIonStore2<fInput->fiIonHits[1].Tof())
	//             {
	//                 fPiPiUnCo4->Fill(fIonStore2, fInput->fiIonHits[1].Tof());
	//             }
	//  			else
	//             {
	//                 fPiPiUnCo4->Fill(fInput->fiIonHits[1].Tof(),fIonStore2);
	//             }
	//             
	//             if(fIonStore2<fInput->fiIonHits[i].Tof())
	//             {
	//                 fPiPiUnCo_all_1->Fill(fIonStore2, fInput->fiIonHits[i].Tof());
	//             }
	//  			else
	//             {
	//                 fPiPiUnCo_all_1->Fill(fInput->fiIonHits[i].Tof(),fIonStore2);
	//             }
		}
		// Electron-ion coincidence
		for (i=0; i<mNumIonHits; i++)
			for (UShort_t j=0; j<mNumElecHits; j++)
			{
				fPePiCo->Fill(fInput->fiIonHits[i].Tof(), fInput->fiElectronHits[j].Tof());
			}
			
		// Electron-Electron-ion coincidence
		for (i=0; i<mNumIonHits; i++)
		{
			// Store ion events
			// (this is done here just to save another loop)
			fIonStore[i] = fInput->fiIonHits[i].Tof();
			// -------------------------------------------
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
		}
			


		//------------------------//
		// calculation of momenta //
		//------------------------//

		for (i=0; i<mNumElec; i++)
		{
			fMomCalc[i].Clear();
			fMomCalc[i].CalculateMomentum(mParticles, fInput->fiElectronHits);
			fMomCalc[i].FillMomentumHistograms();
			
			for (std::vector<TRemiParticle*>::iterator ThisParticle = fMomCalc[i].GetCalculatedParticles().begin(), End = fMomCalc[i].GetCalculatedParticles().end(); ThisParticle != End; ++ThisParticle)
			{
				
				
			}
			
		}

		for (i=mNumElec; i<mNumElec+mNumIonSpecies; i++)
		{
			fMomCalc[i].Clear();
			fMomCalc[i].CalculateMomentum(mParticles, fInput->fiIonHits);
			fMomCalc[i].FillMomentumHistograms2(CEPphase,counter);

//----------------------------------------------------------------------------------------------------
//---------------------------------------Parameter Calibration----------------------------------------

	pCounter++;
	sCounter++;

//------------------------------------------Magnetic Field------------------------------------------//

	if (fParaCalc->magnCalib == true && pCounter == fParaCalc->magnBlockSize && flag0 == 0)
	{
		if (mcount == 0) {cout << endl << "...starting magnetic field calibration" << endl;}

		mcount++;	
		SmaxBinXw1 = 0;
		SmaxValue1 = 0;
		SmaxBinXw2 = 0;
		SmaxValue2 = 0;

		myHisto = (TH2*)GetObject("Rad_alpha_" + ele_name);
//-----------find first node
		myHisto->GetXaxis()->SetRange(0,600);
		myHisto->GetMaximumBin(mX1, mY1, mZ1);
		
		for (Int_t x = mX1-5; x<=mX1+5; x++)
		{
			myHisto->GetXaxis()->SetRange(x,x); // to check if works
			maxValue1[index] = myHisto->GetMaximum();
			myHisto->GetMaximumBin(maxBinX1[index], mY1, mZ1); //to check

			SmaxBinXw1 = SmaxBinXw1 + maxValue1[index]*maxBinX1[index];
			SmaxValue1 = SmaxValue1 + maxValue1[index];
			index++;
		}

		index = 0;	
		mX1avg = (Int_t) SmaxBinXw1/SmaxValue1;
		cout << endl << "first node at " << mX1avg;

//-----------find second node
		myHisto->GetXaxis()->SetRange(mX1+30,600);
		myHisto->GetMaximumBin(mX2, mY2, mZ2);
		
		for (Int_t x = mX2-5; x<=mX2+5; x++)
		{
			myHisto->GetXaxis()->SetRange(x,x); // to check if works
			maxValue2[index] = myHisto->GetMaximum();
			myHisto->GetMaximumBin(maxBinX2[index], mY2, mZ2); //to check
			
			SmaxBinXw2 = SmaxBinXw2 + maxValue2[index]*maxBinX2[index];
			SmaxValue2 = SmaxValue2 + maxValue2[index];
			index++;
		}

		index = 0;
		mX2avg = (Int_t) SmaxBinXw2/SmaxValue2;
		cout << endl << "second node at " << mX2avg;

		DX = mX2avg-mX1avg;
		DDX = DX-100;
		cout << endl << mcount << ": Binning difference = " << DDX << endl;

		if (TMath::Abs(DDX)>0){fMomCalc[0].fParaMom->MagneticField = fMomCalc[0].fParaMom->MagneticField - fParaCalc->nodePosFactor*DDX;}
		else 
		{
//-----------calibrate shiftT
			fMomCalc[0].fParaMom->shiftT = fMomCalc[0].fParaMom->shiftT + (70./86.)*mX1;
			cout << endl << "magnetic field calibration complete!";
			flag0 = 1;
		}

		fMomCalc[0].fRad_alpha->Reset();
		sCounter = 0;
		pCounter = 0;
	}


//----------------------------------------------Voltage-------------------------------------------//	
	if (fParaCalc->momCalib == true && (flag1 == 0||flag2 == 0) && (flag0 == 0||fParaCalc->magnCalib == false) && pCounter == fParaCalc->momBlockSize)
	{
		if (flag1 == 0)
		{	

			if (icount == 0) {cout << endl << "...starting voltage calibrations";}
			icount++;
			
			TGo4Fitter myFitter("Fitter", TGo4Fitter::ff_ML_Poisson, kTRUE);
			TGo4FitModelGauss1 * myModel = new TGo4FitModelGauss1("gauss",0.,4.,0);

			myhisto = GetObject("Plong_" + ion_name);
			myFitter.AddH1("data",(TH1 *)myhisto, kFALSE, iHistMomMin,iHistMomMax);
			myFitter.AddModel("data", (TGo4FitModel *)myModel);
			myFitter.DoActions();

			myModel->GetPosition(0,ionPos);
			myModel->GetWidth(0,ionWidth);
			cout << endl << icount << ": Ion position = " << ionPos;

			if(TMath::Abs(ionPos)>fParaCalc->imomAccuracy){fMomCalc[1].fParaMom->accel = fMomCalc[1].fParaMom->accel - fParaCalc->ionPosFactor*ionPos;}
			else{cout << endl << "ion momentum calibration complete!"; flag1 = 1;}

//			TH1 * fitted = (TH1*)myFitter.CreateDrawObject("Plong_Ar1+_fitted","data",kTRUE);
//			TRemiIncludeFunctions::AddHistogram(fitted,folder,x,y,z);
		
			fMomCalc[1].fPlong->Reset();
			fCoincidenceHandler[0].fHistPzSum->Reset();
			
		}
		
		if (flag2 == 0)
		{
			
			ecount++; 
			
			TGo4Fitter myFitter("Fitter", TGo4Fitter::ff_ML_Poisson,kTRUE);
			TGo4FitModelGauss1 * myModel = new TGo4FitModelGauss1("gauss",0.,4.,0);
			myhisto = GetObject("Plong_" + ele_name);
			myFitter.AddH1("data",(TH1 *)myhisto, kFALSE, -2.0,2.0);
			myFitter.AddModel("data", (TGo4FitModel *)myModel);
			myFitter.DoActions();
			myModel->GetPosition(0,elePos);
			myModel->GetWidth(0,eleWidth);
			cout << endl << ecount << ": Electron position = " << elePos;
			cout << endl << ecount << ": Electron width = " << eleWidth;
			
			
			if(TMath::Abs(elePos)>=fParaCalc->emomAccuracy){fMomCalc[0].fParaMom->accel = fMomCalc[0].fParaMom->accel + fParaCalc->elePosFactor*elePos;}
			else {cout << endl << "electron momentum calibration complete!"; flag2 = 1;}
			
//			TH1 * fitted = (TH1*)myFitter.CreateDrawObject("Plong_ele1_fitted","data",kTRUE);
//			TRemiIncludeFunctions::AddHistogram(fitted,folder,x,y,z);
			
			fMomCalc[0].fPlong->Reset();
			fMomCalc[0].fRad_alpha->Reset();
			fMomCalc[0].fX_Tof->Reset();
			fMomCalc[0].fY_Tof->Reset();
			fCoincidenceHandler[0].fHistPzSum->Reset();

		}
		sCounter = 0;
		pCounter = 0;
	}

	if (fParaCalc->sumCalib == true && flag3 == 0 && (flag1==1 && flag2==1) && sCounter == fParaCalc->sumBlockSize)

	{
		if (scount == 0) {cout << endl << "...starting momentum sum adjustment";}
		scount++;
		
		TGo4Fitter myFitter("Fitter", TGo4Fitter::ff_ML_Poisson,kTRUE);
		TGo4FitModelGauss1 * myModel = new TGo4FitModelGauss1("gauss",0.,0.4,0);
		myhisto = GetObject("PzSum_" + coinc_name);
		myFitter.AddH1("data",(TH1 *)myhisto, kFALSE, -0.5,0.5);
		myFitter.AddModel("data", (TGo4FitModel *)myModel);
		myFitter.DoActions();
		myModel->GetPosition(0,sumPos);
		cout << endl << scount << ": Sum position = " << sumPos;
		cout << endl << scount << ": Sum width = " << sumWidth;

		if(TMath::Abs(sumPos)>fParaCalc->smomAccuracy){fMomCalc[1].fParaMom->accel = fMomCalc[1].fParaMom->accel - fParaCalc->sumPosFactor*sumPos;} //changing ion momentum distribution
		else{cout << endl << "momentum sum calibration complete!" << endl; flag3 = 1;}

//		TH1 * fitted = (TH1*)myFitter.CreateDrawObject("PzSum_fitted","data",kTRUE);
//		TRemiIncludeFunctions::AddHistogram(fitted,folder,x,y,z);
		
		fMomCalc[1].fPlong->Reset();
		fMomCalc[0].fPlong->Reset();
		fMomCalc[0].fRad_alpha->Reset();
		fMomCalc[0].fX_Tof->Reset();
		fMomCalc[0].fY_Tof->Reset();
		fCoincidenceHandler[0].fHistPzSum->Reset();	
		pCounter = 0;
		sCounter = 0;
	}

//-------------------------------------------Position--------------------------------------------//
//-----------------------------------------------X-------------------------------------------------
	if (fParaCalc->posCalib == true &&(flag4 == 0||flag5 == 0) && (flag3==1||fParaCalc->magnCalib==false) && pCounter == fParaCalc->posBlockSize)
	{
		if(flag4 == 0)
		{
			if (pXcount == 0) {cout << endl << "...starting electron position X calibration" << endl;}

			pXcount++;	
			SmaxBinYw1 = 0;
			SmaxValue1 = 0;
			SmaxBinYw2 = 0;
			SmaxValue2 = 0;

			myHisto = (TH2*)GetObject("X_VS_Tof_" + ele_name);
	//-----------find first node
			myHisto->GetXaxis()->SetRange(0,2500);
			myHisto->GetMaximumBin(pX1, pY1, pZ1);

			for (Int_t x = pX1-5; x <= pX1+5; x++)
			{
				myHisto->GetXaxis()->SetRange(x,x); // to check if works
				maxValue1[index] = myHisto->GetMaximum();
				myHisto->GetMaximumBin(X1, maxBinY1[index], pZ1); //to check	

				SmaxBinYw1 = SmaxBinYw1 + maxValue1[index]*maxBinY1[index];
				SmaxValue1 = SmaxValue1 + maxValue1[index];
				index++;
			}

			index = 0;	
			pY1avg = (Int_t) SmaxBinYw1/SmaxValue1;
			cout << endl << "first node at " << pY1avg;

	//-----------find second node
			myHisto->GetXaxis()->SetRange(pX1+10,2500);
			myHisto->GetMaximumBin(pX2, pY2, pZ2);		

			for (Int_t x = pX2-5; x<=pX2+5; x++)
			{
				myHisto->GetXaxis()->SetRange(x,x); // to check if works
				maxValue2[index] = myHisto->GetMaximum();
				myHisto->GetMaximumBin(X2, maxBinY2[index], pZ2); //to check; 

				SmaxBinYw2 = SmaxBinYw2 + maxValue2[index]*maxBinY2[index];
				SmaxValue2 = SmaxValue2 + maxValue2[index];
				index++;
			}
				
			pY2avg = (Int_t) SmaxBinYw2/SmaxValue2;
			cout << endl << "second node at " << pY2avg;
			index = 0;

			DY = pY2avg-pY1avg;
			cout << endl << pXcount << ": X Difference (in bins) = " << DY << endl;

			if (TMath::Abs(DY)>0){fMomCalc[0].fParaMom->lincorshiftX = fMomCalc[0].fParaMom->lincorshiftX - fParaCalc->rotXFactor*DY;}
			else 
			{
	//-----------calibrate shiftT
				fMomCalc[0].fParaMom->shiftX = fMomCalc[0].fParaMom->shiftX + myHisto->GetYaxis()->GetBinCenter(pY1avg)+0.2;
				cout << endl << " X position calibration complete!";
				flag4 = 1;
			}
			fMomCalc[0].fX_Tof->Reset();
		}
//-------------------------------------------Y----------------------------------------------

		if(flag5 == 0)
		{		
			if (pYcount == 0) {cout << endl << "...starting electron position Y calibration" << endl;}

			pYcount++;	
			SmaxBinYw1 = 0;
			SmaxValue1 = 0;
			SmaxBinYw2 = 0;
			SmaxValue2 = 0;

			myHisto = (TH2*)GetObject("Y_VS_Tof_" + ele_name);
	//-----------find first node
			myHisto->GetXaxis()->SetRange(0,2500);
			myHisto->GetMaximumBin(pX1, pY1, pZ1);

			for (Int_t x = pX1-5; x <= pX1+5; x++)
			{
				myHisto->GetXaxis()->SetRange(x,x); // to check if works
				maxValue1[index] = myHisto->GetMaximum();
				myHisto->GetMaximumBin(X1, maxBinY1[index], pZ1); //to check	

				SmaxBinYw1 = SmaxBinYw1 + maxValue1[index]*maxBinY1[index];
				SmaxValue1 = SmaxValue1 + maxValue1[index];
				index++;
			}

			index = 0;	
			pY1avg = (Int_t) SmaxBinYw1/SmaxValue1;
			cout << endl << "first node at " << pY1avg;

	//-----------find second node
			myHisto->GetXaxis()->SetRange(pX1+10,2500);
			myHisto->GetMaximumBin(pX2, pY2, pZ2);		

			for (Int_t x = pX2-5; x<=pX2+5; x++)
			{
				myHisto->GetXaxis()->SetRange(x,x); // to check if works
				maxValue2[index] = myHisto->GetMaximum();
				myHisto->GetMaximumBin(X2, maxBinY2[index], pZ2); //to check; 

				SmaxBinYw2 = SmaxBinYw2 + maxValue2[index]*maxBinY2[index];
				SmaxValue2 = SmaxValue2 + maxValue2[index];
				index++;
			}
				
			pY2avg = (Int_t) SmaxBinYw2/SmaxValue2;
			cout << endl << "second node at " << pY2avg;
			index = 0;

			DY = pY2avg-pY1avg;
			cout << endl << pYcount << ": Y Difference (in bins) = " << DY << endl;

			if (TMath::Abs(DY)>0){fMomCalc[0].fParaMom->lincorshiftY = fMomCalc[0].fParaMom->lincorshiftY - fParaCalc->rotYFactor*DY;}
			else 
			{
	//-----------calibrate shiftT
				fMomCalc[0].fParaMom->shiftY = fMomCalc[0].fParaMom->shiftY + myHisto->GetYaxis()->GetBinCenter(pY1avg)+0.2;
				cout << endl << " Y position calibration complete!";
				flag5 = 1;
			}
			fMomCalc[0].fY_Tof->Reset();
		}
		sCounter = 0;
		pCounter = 0;
	}
		
//searching for suggar man

//---------------------------------------acceleration length---------------------------------------//
//rough calibration of Voltage
/*	if (fParaCalc->momCalib == true && pCounter == 50000)
	{
		if(flag1 == 1)
		{

			cout << "entering accel calibration..." << endl;

			TGo4Fitter myFitter("Fitter", TGo4Fitter::ff_ML_Poisson,kTRUE);
			TGo4FitModelGauss1 * myModel = new TGo4FitModelGauss1("gauss",0.,4.,0);

			myhisto = GetObject("Plong_Ar1+");
			myFitter.AddH1("data",(TH1 *)myhisto, kFALSE, -6,6);
			myFitter.AddModel("data", (TGo4FitModel *)myModel);
			myFitter.DoActions();

			myModel->GetPosition(0,ionPos);
			myModel->GetWidth(0,ionWidth);
			cout << endl << "Ion width = " << ionWidth;

			Da = EstimateDa(ionWidth, pWidth, pDWidth, pDa);
			fMomCalc[1].fParaMom->accel = fMomCalc[1].fParaMom->accel + Da;
			
			fMomCalc[1].fPlong->Reset();
			
			sCounter = 0;
			pCounter = 0;
			flag1 = 0;
			cout << acount++ << endl;

			pDWidth = TMath::Abs(pWidth)-TMath::Abs(ionWidth);
			pWidth = ionWidth;

			if (Da != 0){pDa = Da;}
		}	
		else
		{
			if (flag1 == 0 )	
			{

			
				TGo4Fitter myFitter("Fitter", TGo4Fitter::ff_ML_Poisson,kTRUE);
				TGo4FitModelGauss1 * myModel = new TGo4FitModelGauss1("gauss",0.,4.,0);

				myhisto = GetObject("Plong_Ar1+");
				myFitter.AddH1("data",(TH1 *)myhisto, kFALSE, -6,6);
				myFitter.AddModel("data", (TGo4FitModel *)myModel);
				myFitter.DoActions();

				myModel->GetPosition(0,ionPos);
				cout << endl << "Ion position = " << ionPos;

				if(TMath::Abs(ionPos)>0.01){fMomCalc[1].fParaMom->u = fMomCalc[1].fParaMom->u + ionPos/10.;}
				else
				{
					cout << "...ion momentum calibration complete!" << endl;
					myModel->GetWidth(0,ionWidth);
					cout << endl << "New ion width = " << ionWidth;
					flag1 = 1;
					sCounter = 0;
					pCounter = 0;
				}
	//			TH1 * fitted = (TH1*)myFitter.CreateDrawObject("Plong_Ar1+_fitted","data",kTRUE);
	//			TRemiIncludeFunctions::AddHistogram(fitted,folder,x,y,z);
		
				fCoincidenceHandler[0].fHistPzSum->Reset();
				fMomCalc[1].fPlong->Reset();
				icount++;
				sCounter = 0;
				pCounter = 0;
				cout << endl << icount << endl;
		
			}
			
		}
	}

*/

//-----------------------------------------------------------------------------------------------------

			// Here one can loop through all momenta calculated for a given species in order to fill histograms
			for (std::vector<TRemiParticle*>::iterator ThisParticle = fMomCalc[i].GetCalculatedParticles().begin(), End = fMomCalc[i].GetCalculatedParticles().end(); ThisParticle != End; ++ThisParticle)
			{
				
			FillTo2DHist(CEPphase, (*ThisParticle)->Mom().Z(),  "Momentum_VS_CEP_for" + fMomCalc[i].GetShortName(), "Plot of Long. Momentum vs CEP for " + fMomCalc[i].GetLongName(), "calc_hist_CEP_bins", "calc_hist_CEP_min", "calc_hist_CEP_max", "calc_ions_hist_mom_bins", "calc_ions_hist_mom_min", "calc_ions_hist_mom_max", "Calc/CEP");


			}
		}


		//-------------------------------------------//
		// spectra with coincidences and sum spectra //
		//-------------------------------------------//
		for (i=0; i<mNumCoincidenceChannels; i++)
		{
			fCoincidenceHandler[i].Clear();
			fCoincidenceHandler[i].FindCoincidences(mCoincidences);
			fCoincidenceHandler[i].FillCoincidenceHistograms(CEPphase,counter);

			// Showing two ways to loop through coincidences to create spectra
			// 1st
/*			for (UInt_t j=0; j<fCoincidenceHandler[i].GetFoundCoincidences().size(); j++)
			{
				FillTo1DHist(fCoincidenceHandler[i].GetFoundCoincidences()[j]->GetKer(), "Example_" + fCoincidenceHandler[i].GetShortName() , "This is a very dirty example to plot KER of " + fCoincidenceHandler[i].GetLongName(), "calc_hist_esum_bins", "calc_hist_esum_min", "calc_hist_esum_max", "Calc/Examples");
			}
*/			// 2nd
	
/*		for (std::vector<TRemiCoincidence*>::iterator ThisCoincidence = fCoincidenceHandler[i].GetFoundCoincidences().begin(); ThisCoincidence != fCoincidenceHandler[i].GetFoundCoincidences().end(); ++ThisCoincidence)
			{
				FillTo1DHist((*ThisCoincidence)->GetKer(), "Example2_" + fCoincidenceHandler[i].GetShortName() , "This is a very dirty example to plot KER of " + fCoincidenceHandler[i].GetLongName(), "calc_hist_esum_bins", "calc_hist_esum_min", "calc_hist_esum_max", "Calc/Examples");
			}


			
*/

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
		}

		if (OutputCounter)
			valid = kTRUE;       // events are not stored until kTRUE is set

	} //  if (inputevt->IsValid())

	// Disable rescaling of Fill 'n' Go histograms
	DisableRescaleFillToHist();

	return valid;
} // Calc Event Processor

//----------------------------END OF GO4 SOURCE FILE ---------------------



