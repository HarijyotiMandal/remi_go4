//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		This is the main processing file for the Unpack step
//----------------------------------------------------------------

#include "TRemiUnpackProc.h"

#include "Parameters/TRemiUnpackParameter.h"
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
	TGo4Log::LogfileEnable(kTRUE);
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

	mUseDelay = fConfigFile->read ("unp_use_delay", false);
	
	//Minibunch Channel
	
	mAdcChanMbIndex = fConfigFile->read("unp_adc_chan_mbindex", 0);
	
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
	else if (mDetElec == "tofonly")
	{
		TRemiUnpackProcTofOnly* ElectronTof = new TRemiUnpackProcTofOnly (fConfigFile, "electrons");
		fElectron = ElectronTof;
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
	
	//Minibunches
	fHistMbIndex = MakeH1<TH1I>("MbIndexValue", "Mb-Index of single shot event", "unp_hist_mbindex_bins", "unp_hist_mbindex_min", "unp_hist_mbindex_max", "Unpack/Minibunch", "Mb-index");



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

	// Position
	fRecoil->CalculatePosition();
	fRecoil->FillPosHistograms();
	
	fRecoil->GetHits(mHit_r);
	

	//-----------------------------------------------------------------//
	// NOTE: Here one can start playing around and fill new histograms //
	//-----------------------------------------------------------------//

	mMbIndex = fInput->fiADC[mAdcChanMbIndex];
	fHistMbIndex->Fill(mMbIndex);
	
	FillTo1DHist(mMbIndex, "Test", "Test Test", "unp_hist_mbindex_bins", "unp_hist_mbindex_min", "unp_hist_mbindex_max", "Folder");

	// Fill histograms for all sorted ion hits
	for (j=0; j<mHit_r.size(); j++)
	{


		if (mMbIndex <10)
		{
			FillTo1DHist(mHit_r[j].Tof(), "NewTofMB", "", "unp_ions_hist_tof_bins", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max", "Folder");

//			FillTo2DHist(mHit_r[j].Tof(), mDelay, "NewTofvsDelay", "", "unp_ions_hist_tof_bins", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max","unp_ions_hist_""", "Folder");


		}
		FillTo1DHist(mMbIndex, "MbIndex_i_sort", "Minibunch index for each sorted ion", "unp_hist_mbindex_bins", "unp_hist_mbindex_min", "unp_hist_mbindex_max", "Unpack/Minibunch");
		FillTo2DHist(mHit_r[j].Tof(), mMbIndex, "MbIndexTof_i_sort", "Minibunch index vs. Tof for sorted ions", "unp_ions_hist_tof_bins", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max", "unp_hist_mbindex_bins", "unp_hist_mbindex_min", "unp_hist_mbindex_max", "Unpack/Minibunch");
		
/// EXAMPLE: How to include tof and position conditions:
/// if ( fRecoil->TestTofCondition(Hit_r[j]) )
/// if ( fRecoil->TestPosCondition(Hit_r[j]) )

	}
	
	for (j=0; j<mHit_e.size(); j++)
	{
		FillTo2DHist(mHit_e[j].Tof(), mMbIndex, "MbIndexTof_e_sort", "Minibunch index vs. Tof for sorted electrons", "unp_electrons_hist_tof_bins", "unp_electrons_hist_tof_min", "unp_electrons_hist_tof_max", "unp_hist_mbindex_bins", "unp_hist_mbindex_min", "unp_hist_mbindex_max", "Unpack/Minibunch");
		
		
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
		fOutput->fiMinibunchIndex = mMbIndex;
	}
	
	fOutput->SetValid(valid);
	fOutputValid->Fill(valid);
	
	// Disable rescaling of Fill 'n' Go histograms
	DisableRescaleFillToHist();

  return valid;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------
