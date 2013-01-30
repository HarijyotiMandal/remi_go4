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
	// This is not necessary if Fill & Go is used for all histograms filled here
	

	// other Histograms
	fOutputValid = MakeH1<TH1I>("OutputValid", "Output events set to valid", 2, 0, 2, "Unpack");
	
	
	
	
	//Time dependence histograms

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
		mDelayPP = fDelay->GetDelayPP();
	}
	
	//-------------------------------//
	// Get information for electrons //
	//-------------------------------//
	
	fElectron->SetInput(fInput);
	if (mUseDelay)
	{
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
	
	
		
/// EXAMPLE: How to include tof and position conditions:
/// if ( fRecoil->TestTofCondition(Hit_r[j]) )
/// if ( fRecoil->TestPosCondition(Hit_r[j]) )


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                  write data to output event                       //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

	Bool_t valid=kTRUE;
	
	// Here set condition for event to be transferred to next step
	// Current setting is: at least one ion hit has to be found in this event 

	if (mHit_r.size())
		valid = kTRUE;
	
	std::vector<Bool_t> CondTof(fRecoil->GetNumTofHits());
	fRecoil->GetCondTof(CondTof);
	
	for(int i = 0; i < fRecoil->GetNumTofHits(); i++)
	{
		valid *= CondTof[i];
	}

	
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
		fOutput->fiDelayPP = mDelayPP;

	}
	
	fOutput->SetValid(valid);
	fOutputValid->Fill(valid);
	
	// Disable rescaling of Fill 'n' Go histograms
	DisableRescaleFillToHist();

  return valid;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------
