//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.0
//
//		This is the main processing file for the Unpack step
//----------------------------------------------------------------

#include "TRemiUnpackProc.h"

#include "Parameters/TRemiUnpackParameter.h"
#include "TRemiUnpackProcHexAnode.h"
#include "TRemiUnpackProcDelayline.h"
#include "TRemiUnpackProcWaSAnode.h"
#include "TRemiUnpackProcDelay.h"
#include "TRemiUnpackProcPos.h"
#include "TRemiUnpackProcTof.h"
#include "../EventElement/TRemiUnpackEvent.h"
#include "../EventElement/TRemiExtractEvent.h"

#include "TGo4Log.h"

#include "TH1.h"
#include "TH2.h"
#include "TClass.h"
#include "TROOT.h"

/**
 * \brief Default constructor, not used
 */
TRemiUnpackProc::TRemiUnpackProc() :
  TGo4EventProcessor()
{
}

/**
 * \brief Principal constructor, used in TRemiUnpackFact.cxx
 */
TRemiUnpackProc::TRemiUnpackProc(const char* name) :
TGo4EventProcessor(name), TRemiIncludeFunctions(UNPACKCONFIG)
{
	TGo4Log::LogfileEnable(kTRUE);
	cout << "**** TRemiUnpackProc: Create" << endl;

	// Definitions
	TString basefolder = "Unpack", folder, hname, htitle, cname, ctitle;


	//-----------------------------------//
	// Read information from config file //
	//-----------------------------------//

	mDetIon = fConfigFile->read<TString> ("unp_ions_dettype", "delayline");
	mDetElec = fConfigFile->read<TString> ("unp_electrons_dettype", "delayline");

	Bool_t use_conpar_online = fConfigFile->read ("read_conpar_online", false);
	
	TString parname_global = fConfigFile->read<std::string> ("unp_parname_global", "Par unpack global");

	TString e_shortname = fConfigFile->read<TString> ("unp_electrons_shortname", "e");
	TString e_longname = fConfigFile->read<std::string> ("unp_electrons_longname", "Electron");

	TString r_shortname = fConfigFile->read<TString> ("unp_ions_shortname", "r");
	TString r_longname = fConfigFile->read<std::string> ("unp_ions_longname", "Recoil ion");

	mUseDelay = fConfigFile->read ("unp_use_delay", false);
	
	//Minibunch Channel
	
	mAdcChanMbIndex = fConfigFile->read("unp_adc_chan_mbindex", 0);
	
	//IR/FEL-Corrections
	
	mAdcChanStreakCam = fConfigFile->read("unp_adc_chan_streakcam", 0);
	mAdcChanCrossCorr = fConfigFile->read("unp_adc_chan_crosscorr", 0);
	mAdcChanBam = fConfigFile->read("unp_adc_chan_bam", 0);
	mAdcChanStreakCamFast = fConfigFile->read("unp_adc_chan_streakcamfast", 0);			
	
	// Intensity
	mUseIntensity = fConfigFile->read("unp_use_intensity", false);
	mAdcChanIntensity = fConfigFile->read("unp_adc_chan_intensity", -1);

	
	cout << "**** TRemiUnpackProc: Read information from Config File" << endl;
	
	//------------------------//
	// Creation of parameters //
	//------------------------//

	fParaUnpack = MakeParam<TRemiUnpackParameter>(parname_global, basefolder);

	cout << "**** TRemiUnpackProc: Created Parameter" << endl;
	
	//--------------------------------//
	// Initialise objects and vectors //
	//--------------------------------//
	
	// Electron hit vector
	mHit_e = std::vector<TRemiDetectorHit> ();

	// Electron detector object
	if (mDetElec == "hexanode")
	{
		TRemiUnpackProcHexAnode* ElectronHex = new TRemiUnpackProcHexAnode (fConfigFile, "electrons");
		fElectron = ElectronHex;
	}
	else if (mDetElec == "delayline")
	{
		TRemiUnpackProcDelayline* ElectronDel = new TRemiUnpackProcDelayline (fConfigFile, "electrons");
		fElectron = ElectronDel;
	}
	else if (mDetElec == "wedgeandstrip")
	{
		TRemiUnpackProcWaSAnode* ElectronWaS = new TRemiUnpackProcWaSAnode (fConfigFile, "electrons");
		fElectron = ElectronWaS;
	}
	
	cout << "**** TRemiUnpackProc: Created Electron objects" << endl;
	
	
	// Recoil ion hit vector
	mHit_r = std::vector<TRemiDetectorHit> ();
	
	// Ion detector object
	if (mDetIon == "hexanode")
	{
		TRemiUnpackProcHexAnode* IonHex = new TRemiUnpackProcHexAnode (fConfigFile, "ions");
		fRecoil = IonHex;
	}
	else if (mDetIon == "delayline")
	{
		TRemiUnpackProcDelayline* IonDel = new TRemiUnpackProcDelayline (fConfigFile, "ions");
		fRecoil = IonDel;
	}
	else if (mDetIon == "wedgeandstrip")
	{
		TRemiUnpackProcWaSAnode* IonWaS = new TRemiUnpackProcWaSAnode (fConfigFile, "ions");
		fElectron = IonWaS;
	}
	cout << "**** TRemiUnpackProc: Created ion objects" << endl;
	
	// Delay stage objects
	if (mUseDelay)
		fDelay = new TRemiUnpackProcDelay(fConfigFile);

	// ------------------------//
	// Creation of histograms  //
	// ------------------------//
	// Here special histograms for the unpack step can be created
	// This is not necessary if Fill & Go is used for all histograms filled here
	

	// other Histograms
	fOutputValid = MakeH1<TH1I>("OutputValid", "Output events set to valid", 2, 0, 2, "Unpack");
	
	//Minibunches
	fHistMbIndex = MakeH1<TH1I>("MbIndexValue", "Mb-Index of single shot event", "unp_hist_mbindex_bins", "unp_hist_mbindex_min", "unp_hist_mbindex_max", "Unpack/Minibunch", "Mb-index");
	fHistMbIndex_eins = MakeH1<TH1I>("MbIndexValue_eins", "Mb-Index_eins of single shot event", "unp_hist_mbindex_bins", "unp_hist_mbindex_min", "unp_hist_mbindex_max", "Unpack/Minibunch", "Mb-index_eins");

	//IR/FEL-Corrections
	fHistStreakCam = MakeH1<TH1F>("StreakCamValue", "Streak Camera after calibration", "unp_hist_streakcam_bins", "unp_hist_streakcam_min", "unp_hist_streakcam_max", "Unpack/Correction", "Streak Camera [?]");
	fHistCrossCorr = MakeH1<TH1F>("CrossCorrValue", "Cross Correlator after calibration", "unp_hist_crosscorr_bins", "unp_hist_crosscorr_min", "unp_hist_crosscorr_max", "Unpack/Correction", "Cross Correlator [?]");
	fHistBam = MakeH1<TH1F>("BamValue", "Bam after calibration", "unp_hist_bam_bins", "unp_hist_bam_min", "unp_hist_bam_max", "Unpack/Correction", "Bam [?]");
	fHistStreakCamFast = MakeH1<TH1F>("StreakCamFastValue", "Streak Camera Fast after calibration", "unp_hist_streakcamfast_bins", "unp_hist_streakcamfast_min", "unp_hist_streakcamfast_max", "Unpack/Correction", "Streak Camera Fast [?]");
	fHistDelayvsDelayPP = MakeH2<TH2F>("DelayvsDelayPP", "AC-Delay vs IR-Delay", "unp_hist_delay_bins", "unp_hist_delay_min", "unp_hist_delay_max", "unp_hist_delay_pp_bins", "unp_hist_delay_pp_min", "unp_hist_delay_pp_max", "Unpack/Correction", "AC-Delay [fs]", "IR-Delay [fs]");	
	fHistCrossCorrvsStreakCamFast = MakeH2<TH2F>("CrossCorrvsStreakCamFast", "Cross Correlator vs Streak Cam Fast", "unp_hist_crosscorr_bins", "unp_hist_crosscorr_min", "unp_hist_crosscorr_max", "unp_hist_streakcamfast_bins", "unp_hist_streakcamfast_min", "unp_hist_streakcamfast_max", "Unpack/Correction", "Cross Correlator [?]", "Streak Camera Fast [?]");
	
	
	
	//Time dependence histograms
	

	fTofvsDelayPP_Mb1 = MakeH2<TH2F> ("TofvsDelayPP_Mb1", "Tof vs Pump-Probe (IR) Delay for Mb 1", "unp_ions_hist_tof_bins", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max", "unp_hist_delay_pp_bins", "unp_hist_delay_pp_min", "unp_hist_delay_pp_max", "kirsten", "Tof [ns]", "Delay PP [fs?]");



	fTof_Mb1_early = MakeH1<TH1F> ("Tof_Mb1_early", "Tof for Mb 1 IR early", "unp_ions_hist_tof_bins", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max", "kirsten", "Tof [ns]");
	fTof_Mb1_late = MakeH1<TH1F> ("Tof_Mb1_late", "Tof for Mb 1 IR late", "unp_ions_hist_tof_bins", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max", "kirsten", "Tof [ns]");


	fTofvsX_Mb1 = MakeH2<TH2F> ("TofvsX_Mb1", "Tof vs X for Mb 1", "unp_ions_hist_tof_bins", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max", "unp_ions_hist_xy_bins", "unp_ions_hist_xy_min", "unp_ions_hist_xy_max", "kirsten", "Tof [ns]", "X [mm]");
	fTofvsY_Mb1 = MakeH2<TH2F> ("TofvsY_Mb1", "Tof vs Y for Mb 1", "unp_ions_hist_tof_bins", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max", "unp_ions_hist_xy_bins", "unp_ions_hist_xy_min", "unp_ions_hist_xy_max", "kirsten", "Tof [ns]", "Y [mm]");
	fTofvsX_Mb1_early = MakeH2<TH2F> ("TofvsX_Mb1_early", "Tof vs X for Mb 1 IR early", "unp_ions_hist_tof_bins", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max", "unp_ions_hist_xy_bins", "unp_ions_hist_xy_min", "unp_ions_hist_xy_max", "kirsten", "Tof [ns]", "X [mm]");
	fTofvsY_Mb1_early = MakeH2<TH2F> ("TofvsY_Mb1_early", "Tof vs Y for Mb 1 IR early", "unp_ions_hist_tof_bins", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max", "unp_ions_hist_xy_bins", "unp_ions_hist_xy_min", "unp_ions_hist_xy_max", "kirsten", "Tof [ns]", "Y [mm]");
	fTofvsX_Mb1_late = MakeH2<TH2F> ("TofvsX_Mb1_late", "Tof vs X for Mb 1 IR late", "unp_ions_hist_tof_bins", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max", "unp_ions_hist_xy_bins", "unp_ions_hist_xy_min", "unp_ions_hist_xy_max", "kirsten", "Tof [ns]", "X [mm]");
	fTofvsY_Mb1_late = MakeH2<TH2F> ("TofvsY_Mb1_late", "Tof vs Y for Mb 1 IR late", "unp_ions_hist_tof_bins", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max", "unp_ions_hist_xy_bins", "unp_ions_hist_xy_min", "unp_ions_hist_xy_max", "kirsten", "Tof [ns]", "Y [mm]");



	fTofvsX_Mb4 = MakeH2<TH2F> ("TofvsX_Mb4", "Tof vs X for Mb 4", "unp_ions_hist_tof_bins", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max", "unp_ions_hist_xy_bins", "unp_ions_hist_xy_min", "unp_ions_hist_xy_max", "kirsten", "Tof [ns]", "X [mm]");
	fTofvsY_Mb4 = MakeH2<TH2F> ("TofvsY_Mb4", "Tof vs Y for Mb 4", "unp_ions_hist_tof_bins", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max", "unp_ions_hist_xy_bins", "unp_ions_hist_xy_min", "unp_ions_hist_xy_max", "kirsten", "Tof [ns]", "Y [mm]");
	fTofvsX_Mb4_early = MakeH2<TH2F> ("TofvsX_Mb4_early", "Tof vs X for Mb 4 IR early", "unp_ions_hist_tof_bins", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max", "unp_ions_hist_xy_bins", "unp_ions_hist_xy_min", "unp_ions_hist_xy_max", "kirsten", "Tof [ns]", "X [mm]");
	fTofvsY_Mb4_early = MakeH2<TH2F> ("TofvsY_Mb4_early", "Tof vs Y for Mb 4 IR early", "unp_ions_hist_tof_bins", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max", "unp_ions_hist_xy_bins", "unp_ions_hist_xy_min", "unp_ions_hist_xy_max", "kirsten", "Tof [ns]", "Y [mm]");
	fTofvsX_Mb4_late = MakeH2<TH2F> ("TofvsX_Mb4_late", "Tof vs X for Mb 4 IR late", "unp_ions_hist_tof_bins", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max", "unp_ions_hist_xy_bins", "unp_ions_hist_xy_min", "unp_ions_hist_xy_max", "kirsten", "Tof [ns]", "X [mm]");
	fTofvsY_Mb4_late = MakeH2<TH2F> ("TofvsY_Mb4_late", "Tof vs Y for Mb 4 IR late", "unp_ions_hist_tof_bins", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max", "unp_ions_hist_xy_bins", "unp_ions_hist_xy_min", "unp_ions_hist_xy_max", "kirsten", "Tof [ns]", "Y [mm]");




	cout << "**** TRemiUnpackProc: Created histograms" << endl;




	// To enable or disable the execution of conpar_online.C
	// use the corresponding switch in the Unpack.conf
	if(use_conpar_online)
	{
		gROOT->ProcessLine(".x conpar_online.C()");
		cout << "**** TRemiUnpackProc: conpar_online macro read!" << endl;
	}
	
} // end of constructor

/**
 * \brief Destructor
 */
TRemiUnpackProc::~TRemiUnpackProc()
{
	delete fElectron;
	delete fRecoil;
	if (mUseDelay)
		delete fDelay;
}

/**
 * \brief Check Event Class
 */
Bool_t TRemiUnpackProc::CheckEventClass(TClass* ul)
{
   return ul->InheritsFrom(TRemiUnpackEvent::Class());
}

/**
 * \brief Main event processing routine of the Unpack step
 */
Bool_t TRemiUnpackProc::BuildEvent(TGo4EventElement* dest)
{

	UInt_t j;

	fOutput = dynamic_cast<TRemiUnpackEvent*> (dest);

	// Read input from MBS
	fInput = (TRemiExtractEvent* ) GetInputEvent();

	// Calculate Delay, if used
	if (mUseDelay)
	{
		fDelay->SetInput(fInput);
		fDelay->CalculateDelay();
		mDelay = fDelay->GetDelay();
		mDelayPP = fDelay->GetDelayPP();
	}
	
	//-------------------------------//
	// Get information for electrons //
	//-------------------------------//
	
	fElectron->SetInput(fInput);
	if (mUseDelay)
	{
		fElectron->SetDelay(mDelay);
		fElectron->SetDelayPP(mDelayPP);
	}

	// Time of flight
	fElectron->CalculateTof();
	fElectron->TestTofCond();
	fElectron->FillTofHistograms();

	// Position
	fElectron->CalculatePosition();
	fElectron->FillPosHistograms();
	
	fElectron->GetHits(mHit_e);

	//--------------------------//
	// Get information for ions //
	//--------------------------//

	fRecoil->SetInput(fInput);
	if (mUseDelay)
	{
		fRecoil->SetDelay(mDelay);
		fRecoil->SetDelayPP(mDelayPP);
	}
	
	// Time of flight
	fRecoil->CalculateTof();
	fRecoil->TestTofCond();
	fRecoil->FillTofHistograms();

	// Position
	fRecoil->CalculatePosition();
	fRecoil->FillPosHistograms();
	
	fRecoil->GetHits(mHit_r);
	

	//-----------------------------------------------------------------//
	// NOTE: Here one can start playing around and fill new histograms //
	//-----------------------------------------------------------------//


	//IR/FEL-Corrections
	mStreakCamValue =  fInput->fiADC[mAdcChanStreakCam];
	fHistStreakCam->Fill(mStreakCamValue);
	
	mCrossCorrValue =  fInput->fiADC[mAdcChanCrossCorr];
	fHistCrossCorr->Fill(mCrossCorrValue);
	
	mBamValue =  fInput->fiADC[mAdcChanBam];
	fHistBam->Fill(mBamValue);
	
	mStreakCamFastValue =  fInput->fiADC[mAdcChanStreakCamFast];
	fHistStreakCamFast->Fill(mStreakCamFastValue);
	
	fHistDelayvsDelayPP->Fill(mDelay,mDelayPP);
	
	fHistCrossCorrvsStreakCamFast->Fill(mCrossCorrValue,mStreakCamFastValue);
	
	mMbIndex = fInput->fiADC[mAdcChanMbIndex];
	fHistMbIndex->Fill(mMbIndex);
	


	//Fill time dependence histograms
	
	
	for (j=0; j<mHit_r.size(); j++)
	{
		if (mMbIndex == 0)
		{
			fTofvsX_Mb1->Fill(mHit_r[j].GetTof(), mHit_r[j].X());
			fTofvsY_Mb1->Fill(mHit_r[j].GetTof(), mHit_r[j].Y());
			fTofvsDelayPP_Mb1->Fill(mHit_r[j].GetTof(), mDelayPP);

			if (mDelayPP < -209.5)
			{
				fTof_Mb1_early->Fill(mHit_r[j].GetTof());

				fTofvsX_Mb1_early->Fill(mHit_r[j].GetTof(), mHit_r[j].X());
				fTofvsY_Mb1_early->Fill(mHit_r[j].GetTof(), mHit_r[j].Y());
			}

			if (mDelayPP > -209.5)
			{
				fTof_Mb1_late->Fill(mHit_r[j].GetTof());

				fTofvsX_Mb1_late->Fill(mHit_r[j].GetTof(), mHit_r[j].X());
				fTofvsY_Mb1_late->Fill(mHit_r[j].GetTof(), mHit_r[j].Y());
			}
		}	
	
		
		if (mMbIndex == 3)
		{
			fTofvsX_Mb4->Fill(mHit_r[j].GetTof(), mHit_r[j].X());			
			fTofvsY_Mb4->Fill(mHit_r[j].GetTof(), mHit_r[j].Y());

			if (mDelayPP < -209.5)
			{
				fTofvsX_Mb4_early->Fill(mHit_r[j].GetTof(), mHit_r[j].X());
				fTofvsY_Mb4_early->Fill(mHit_r[j].GetTof(), mHit_r[j].Y());
			}

			if (mDelayPP > -209.5)
			{
				fTofvsX_Mb4_late->Fill(mHit_r[j].GetTof(), mHit_r[j].X());
				fTofvsY_Mb4_late->Fill(mHit_r[j].GetTof(), mHit_r[j].Y());
			}
		}	



	}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                  write data to output event                       //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

	Bool_t valid=kTRUE;

	
	// Here set condition for event to be transferred to next step
	// Current setting is: at least one ion hit has to be found in this event 

	if (mHit_r.size())
		valid = kTRUE;
	
	if (valid)
	{
		for(UInt_t i=0; i<mHit_e.size(); i++)
		{
			fOutput->AddElectron(mHit_e[i]);
		}
		for(UInt_t j=0; j<mHit_r.size(); j++)
		{
			fOutput->AddIon(mHit_r[j]);
		}
		fOutput->fiDelay = mDelay;
		
		if (mUseIntensity)
			fOutput->fiIntensity = fInput->fiADC[mAdcChanIntensity];
	}
	
	fOutput->SetValid(valid);
	fOutputValid->Fill(valid);

  return valid;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------
