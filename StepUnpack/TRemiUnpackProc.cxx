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
	std::cout << "**** TRemiUnpackProc: Create" << std::endl;

	// Definitions
	TString basefolder = "Unpack", folder, hname, htitle, cname, ctitle;


	//-----------------------------------//
	// Read information from config file //
	//-----------------------------------//

	mDetIon = fConfigFile->read<TString> ("unp_ions_dettype", "delayline");
	mDetElec = fConfigFile->read<TString> ("unp_electrons_dettype", "delayline");

	TString parname_global = fConfigFile->read<std::string> ("unp_parname_global", "Par unpack global");

	TString e_shortname = fConfigFile->read<TString> ("unp_electrons_shortname", "e");
	TString e_longname = fConfigFile->read<std::string> ("unp_electrons_longname", "Electron");

	TString r_shortname = fConfigFile->read<TString> ("unp_ions_shortname", "r");
	TString r_longname = fConfigFile->read<std::string> ("unp_ions_longname", "Recoil ion");

	mUseDelay = fConfigFile->read ("unp_use_delay", false);
	
// // 	Not working, reason unknown
// 	//Read interferometer and delay constants
// 	TString interf_min_name = "unp_hist_interf_min";
// 	Float_t unpack_hist_interf_min = fConfigFile->read(interf_min_name.Data(), 0.);
// 	TString interf_max_name = "unp_hist_interf_max";
// 	Float_t unpack_hist_interf_max = fConfigFile->read(interf_max_name.Data(), 4096.);
// 	TString interf_bins_name = "unp_hist_interf_bins";
// 	Int_t unpack_hist_interf_bins = fConfigFile->read(interf_bins_name.Data(), 1024);
// 	
// 	Double_t unpack_hist_delay_pp_min = fConfigFile->read("unp_hist_delay_pp_min", 0.);
// 	Double_t unpack_hist_delay_pp_max = fConfigFile->read("unp_hist_delay_pp_max", 4096.);
// 	Int_t unpack_hist_delay_pp_bins = fConfigFile->read("unp_hist_delay_pp_bins", 1024);
	
	
	std::cout << "**** TRemiUnpackProc: Read information from Config File" << std::endl;
	
	//------------------------//
	// Creation of parameters //
	//------------------------//

	fParaUnpack = MakeParam<TRemiUnpackParameter>(parname_global, basefolder);

	std::cout << "**** TRemiUnpackProc: Created Parameter" << std::endl;
	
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
	
	std::cout << "**** TRemiUnpackProc: Created Electron objects" << std::endl;
	
	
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
	std::cout << "**** TRemiUnpackProc: Created ion objects" << std::endl;
	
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
	
	// Interferometer Histograms
	folder = basefolder + "/Interferometer/";
	hname = "HeNEInterf1_vs_delay_unpack";
	htitle = "PI Interf vs Delay"; 
	fHeNeInterf1_delay = MakeH2<TH2I> (hname, htitle, "unp_hist_delay_pp_bins", "unp_hist_delay_pp_min", "unp_hist_delay_pp_max", "unp_hist_interf_bins" , "unp_hist_interf_min", "unp_hist_interf_max", folder, "delay [fs]", "bits");

	hname = "HeNeInterf2_vs_delay_unpack";
	htitle = "PI Interf vs Delay"; 
	fHeNeInterf2_delay = MakeH2<TH2I> (hname, htitle, "unp_hist_delay_pp_bins", "unp_hist_delay_pp_min", "unp_hist_delay_pp_max", "unp_hist_interf_bins" , "unp_hist_interf_min", "unp_hist_interf_max", folder, "delay [fs]", "bits");

	hname = "testInterf_vs_delay_unpack";
	htitle = "In Chamber interferometer vs Delay"; 
	fTestInterf_delay = MakeH2<TH2I> (hname, htitle, "unp_hist_delay_pp_bins", "unp_hist_delay_pp_min", "unp_hist_delay_pp_max", "unp_hist_interf_bins" , "unp_hist_interf_min", "unp_hist_interf_max", folder, "delay [fs]", "bits");


	std::cout << "**** TRemiUnpackProc: Created histograms" << std::endl;




	// To enable or disable the execution of conpar_online.C
	// use the corresponding switch in the cUnpack.conf
	if (fConfigFile->read("use_conpar_online", false))
	{
		gROOT->ProcessLine(".x conpar_online.C()");
		std::cout << "**** TRemiUnpackProc: conpar_online macro read!" << std::endl;
	}


	// Enable rescaling of Fill 'n' Go histograms
// 	EnableRescaleFillToHist();

} // end of constructor

/**
 * \brief Destructor
 */
TRemiUnpackProc::~TRemiUnpackProc()
{
	if (fElectron)
		delete fElectron;
	if (fRecoil)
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

// 	UInt_t j;

	fOutput = dynamic_cast<TRemiUnpackEvent*> (dest);

	// Read input from MBS
//	fInput = (TRemiExtractEvent* ) GetInputEvent();
	fInput = dynamic_cast<TRemiExtractEvent*> (GetInputEvent());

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
	
		// Read Interferometer values and write to histograms
	
	mAdcHeNeInterf1 = fConfigFile->read("unp_adc_chan_hene_interf1", 3);
	mHeNeInterf1 =  fInput->fiADC[mAdcHeNeInterf1];	
	mAdcHeNeInterf2 = fConfigFile->read("unp_adc_chan_hene_interf2", 5);
	mHeNeInterf2 =  fInput->fiADC[mAdcHeNeInterf2];	
	mAdcTestInterf = fConfigFile->read("unp_adc_chan_test_interf", 9);
	mTestInterf =  fInput->fiADC[mAdcTestInterf];	
	
	fHeNeInterf1_delay->Fill( mDelayPP , mHeNeInterf1);
	fHeNeInterf2_delay->Fill( mDelayPP , mHeNeInterf2);
	fTestInterf_delay->Fill( mDelayPP , mTestInterf);
		
/// EXAMPLE: How to include tof and position conditions:
/// if ( fRecoil->TestTofCondition(Hit_r[j]) )
/// if ( fRecoil->TestPosCondition(Hit_r[j]) )


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                  write data to output event                       //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

	Bool_t valid=kTRUE;
	
	// Here set condition for event to be transferred to next step
	// Current setting is: at least one ion hit has to be found in this event 

	if (!mHit_r.empty())
		valid = kTRUE;
	
	std::vector<Bool_t> CondTof(fRecoil->GetNumTofHits());
	fRecoil->GetCondTof(CondTof);
	
	for(unsigned int i = 0; i < fRecoil->GetNumTofHits(); i++)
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
		fOutput->fiHeNeInterf1 = mHeNeInterf1;
		fOutput->fiHeNeInterf2 = mHeNeInterf2;
		fOutput->fiTestInterf = mTestInterf;
	}
	
	fOutput->SetValid(valid);
	fOutputValid->Fill(valid);
	
	// Disable rescaling of Fill 'n' Go histograms
	DisableRescaleFillToHist();

  return valid;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------
