//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		This is the main processing file for the Unpack step
//----------------------------------------------------------------

#include "TRemiUnpackProc.h"

#include "Parameters/TRemiUnpackParameter.h"
#include "Parameters/TRemiCEPParameter.h"
#include "TRemiUnpackProcHexAnode.h"
#include "TRemiUnpackProcDelayline.h"
#include "TRemiUnpackProcWaSAnode.h"
#include "TRemiUnpackProcTofOnly.h"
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
	cout << "**** TRemiUnpackProc: Create" << endl;

	// Definitions
	TString basefolder = "Unpack", folder, hname, htitle, cname, ctitle, fieldname, basename;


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


	Double_t e_hist_coinc_min = fConfigFile->read ("unp_coinc_electrons_hist_tof_min", -50.);
	Double_t e_hist_coinc_max = fConfigFile->read ("unp_coinc_electrons_hist_tof_max", 50.);
	Int_t e_hist_coinc_bins = fConfigFile->read ("unp_coinc_electrons_hist_tof_bins", 100);
	Double_t i_hist_coinc_min = fConfigFile->read ("unp_coinc_ions_hist_tof_min", -50.);
	Double_t i_hist_coinc_max = fConfigFile->read ("unp_coinc_ions_hist_tof_max", 50.);
	Int_t i_hist_coinc_bins = fConfigFile->read ("unp_coinc_ions_hist_tof_bins", 100);




	mUseDelay = fConfigFile->read ("unp_use_delay", false);
	
	// CEP
	mAdcChanPhaseX = fConfigFile->read ("unp_phase_adc_x", 0);
	mAdcChanPhaseY = fConfigFile->read ("unp_phase_adc_y", 1);


	
	cout << "**** TRemiUnpackProc: Read information from Config File" << endl;
	
	//------------------------//
	// Creation of parameters //
	//------------------------//

	fParaUnpack = MakeParam<TRemiUnpackParameter>(parname_global, basefolder);

	fParaCEP = MakeParam<TRemiCEPParameter>("Par phase potato", "Unpack/CEP");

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
	else if (mDetElec == "tofonly")
	{
		TRemiUnpackProcTofOnly* ElectronTof = new TRemiUnpackProcTofOnly (fConfigFile, "electrons");
		fElectron = ElectronTof;
	}
	
	cout << "**** TRemiUnpackProc: Created Electron objects" << endl;
	
	
	// Recoil ion hit vector
	mHit_r = std::vector<TRemiDetectorHit> ();
	mTof_r = std::vector<Double_t> ();
	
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
		fRecoil = IonWaS;
	}
	else if (mDetIon == "tofonly")
	{
		TRemiUnpackProcTofOnly* IonTof = new TRemiUnpackProcTofOnly (fConfigFile, "ions");
		fRecoil = IonTof;
	}
	cout << "**** TRemiUnpackProc: Created ion objects" << endl;
	
	// Delay stage objects
	if (mUseDelay)
		fDelay = new TRemiUnpackProcDelay(fConfigFile);

	// ------------------------//
	// Creation of histograms  //
	// ------------------------//
	// Here special histograms for the unpack step can be created
	// This is not necessary if Fill & Go is used for al5l histograms filled here
	

	// other Histograms
	fOutputValid = MakeH1<TH1I>("OutputValid", "Output events set to valid", 2, 0, 2, "Unpack");
	

		// ---- histograms for the ions/electrons coincidence ----- //

		folder = basefolder + "/coincidence";  // make a folder for coincidence
		hname = "coincidence_TOF"; 
		htitle = " coincidence_TOF with ion Tof condition";
		fei_coinc = MakeH2<TH2F> (hname, htitle, i_hist_coinc_bins, i_hist_coinc_min, i_hist_coinc_max, e_hist_coinc_bins, e_hist_coinc_min, e_hist_coinc_max, folder, "ion_TOF [ns]", "electron_TOF");


	
	//CEP Histgramms
	fPhasePotato = MakeH2<TH2F>("PhasePotato", "Phase Potato", 600, -2000, 2000, 600, -2000, 2000, "Unpack/CEP");
	fCEPPhase = MakeH1<TH1F>("CEPPhase", "CEP Phase Distribution", 800, -4, 4,"Unpack/CEP");



	cout << "**** TRemiUnpackProc: Created histograms" << endl;




	// To enable or disable the execution of conpar_online.C
	// use the corresponding switch in the Unpack.conf
	if(use_conpar_online)
	{
		gROOT->ProcessLine(".x conpar_online.C()");
		cout << "**** TRemiUnpackProc: conpar_online macro read!" << endl;
	}
	
	// Enable rescaling of Fill 'n' Go histograms
	EnableRescaleFillToHist();
	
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

	if (fInput->IsValid())
	{

	// Calculate Delay, if used
	if (mUseDelay)
	{
		fDelay->SetInput(fInput);
		fDelay->CalculateDelay();
		mDelay = fDelay->GetDelay();
	}
	
	//-------------------------------//
	// Get information for electrons //
	//-------------------------------//
	
	fElectron->SetInput(fInput);
	if (mUseDelay)
	{
		fElectron->SetDelay(mDelay);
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
	}
	fRecoil->SetMbIndex(mMbIndex);
	
	// Time of flight
	fRecoil->CalculateTof();
	fRecoil->TestTofCond();
	fRecoil->FillTofHistograms();
	fRecoil->GetTof(mTof_r);

	// Position
	fRecoil->CalculatePosition();
	fRecoil->FillPosHistograms();
	
	fRecoil->GetHits(mHit_r);
	

	//-----------------------------------------------------------------//
	// NOTE: Here one can start playing around and fill new histograms //
	//-----------------------------------------------------------------//



	//CE Phase vectors
 
	mPhase_x = fInput->fiADC[mAdcChanPhaseX]-fParaCEP->x_shift;
	mPhase_y = fInput->fiADC[mAdcChanPhaseY]-fParaCEP->y_shift; 
	mPhase_x = mPhase_x*fParaCEP->scaleX;
	mPhase_y = mPhase_y*fParaCEP->scaleY;

	
	CEPphase=atan2(mPhase_x,mPhase_y);
	
	fPhasePotato->Fill(mPhase_x,mPhase_y);
	fCEPPhase->Fill(CEPphase);


		for(UInt_t i=0; i<mHit_e.size(); i++)
			{ 
				for(UInt_t j=0; j<mTof_r.size(); j++)
					{
					fei_coinc->Fill(mTof_r[i],mHit_e[j].Tof());
					}	
			}


		
/// EXAMPLE: How to include tof and position conditions:
/// if ( fRecoil->TestTofCondition(Hit_r[j]) )
/// if ( fRecoil->TestPosCondition(Hit_r[j]) )

		
		
	}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                  write data to output event                       //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

	Bool_t valid=kTRUE;

	
	// Here set condition for event to be transferred to next step
	// Current setting is: at least one ion hit or at least one electron hit has to be found in this event and only those hits fullfilling the time-of-flight condition are passed to the next step 

	if (mHit_r.size() || mHit_e.size())
		valid = kTRUE;
	
	if (valid)
	{
		valid = kFALSE; // valid is reset to false and will stay false in the case that no hit fulfills a Tof condition. then no event is to be saved.
		for(UInt_t i=0; i<mHit_e.size(); i++)
		{
			if (fElectron->TestTofCondition(mHit_e[i]))
			{
				valid = kTRUE;
				fOutput->AddElectron(mHit_e[i]);
			}
		}
		for(UInt_t j=0; j<mHit_r.size(); j++)
		{
			if (fRecoil->TestTofCondition(mHit_r[j]))
			{
				valid = kTRUE;
				fOutput->AddIon(mHit_r[j]);
			}
		}
		fOutput->fiDelay = mDelay;
		fOutput->fiCEP = CEPphase;

	}
	
	fOutput->SetValid(valid);
	fOutputValid->Fill(valid);
	
	// Disable rescaling of Fill 'n' Go histograms
	DisableRescaleFillToHist();

  return valid;

}

//----------------------------END OF GO4 SOURCE FILE ---------------------
