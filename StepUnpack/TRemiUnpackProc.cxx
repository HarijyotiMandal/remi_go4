//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This is the main processing file for the Unpack step
//----------------------------------------------------------------

#include "TRemiUnpackProc.h"

#include "TRemiUnpackProcHexAnode.h"
#include "TRemiUnpackProcDelayline.h"

#include "TClass.h"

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

	mNumAdcChan = fConfigFile->read ("num_adc_chan", 16);
	mNumTdcChan = fConfigFile->read ("num_tdc_chan", 16);
	mNumTdcHits = fConfigFile->read ("num_tdc_hits", 10);
	
	mNumIon = fConfigFile->read ("num_ions", 1);
	mNumElec = fConfigFile->read ("num_electrons", 1);

	mDetIon = fConfigFile->read<TString> ("unp_ions_dettype", "wedgeandstrip");
	mDetElec = fConfigFile->read<TString> ("unp_electrons_dettype", "delayline");

	Bool_t use_conpar_online = fConfigFile->read ("read_conpar_online", false);
	
	TString parname_global = fConfigFile->read<std::string> ("unp_parname_global", "Par unpack global");
	TString condname_tstart = fConfigFile->read<std::string> ("unp_condname_tdc", "c_tstart");

	TString e_shortname = fConfigFile->read<TString> ("unp_electrons_shortname", "e");
	TString e_longname = fConfigFile->read<std::string> ("unp_electrons_longname", "Electron");

	TString r_shortname = fConfigFile->read<TString> ("unp_ions_shortname", "r");
	TString r_longname = fConfigFile->read<std::string> ("unp_ions_longname", "Recoil ion");

	mUseTac = fConfigFile->read ("unp_ions_use_tac", false);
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
	
	mHit_e = std::vector<TRemiDetectorHit> ();
	if (mNumElec>0)
	{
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
		
		// Electron vectors
		mTof_e = std::vector<Double_t> (mNumElec);
		mCondPos_e = std::vector<Bool_t> (mNumElec);
		mCondTof_e = std::vector<Bool_t> (mNumElec);
	}
	
	cout << "**** TRemiUnpackProc: Created Electron objects" << endl;
	
	
	mHit_r = std::vector<TRemiDetectorHit> ();
	if (mNumIon>0)
	{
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
		
		// Recoil ion vectors
		mTof_r = std::vector<Double_t> (mNumIon);
		mCondPos_r = std::vector<Bool_t> (mNumIon);
		mCondTof_r = std::vector<Bool_t> (mNumIon);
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
	if (mNumElec > 0)
		delete fElectron;
	if (mNumIon > 0)
		delete fRecoil;
	if (mUseTac)
		delete fTac;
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
	UInt_t i, j;
	fOutput = dynamic_cast<TRemiUnpackEvent*> (dest);

	// Read input from MBS
	fInput = (TRemiExtractEvent* ) GetInputEvent();
	fInput->CheckSizes(mNumAdcChan, mNumTdcChan, mNumTdcHits);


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
	
	if (mNumElec>0)
	{
		fElectron->SetInput(fInput);
		if (mUseDelay)
			fElectron->SetDelay(mDelay);

		// Time of flight
		fElectron->CalculateTof();
		fElectron->TestTofCond();
		fElectron->FillTofHistograms();
		fElectron->GetTof(mTof_e);
		fElectron->GetCondTof(mCondTof_e);

		// Position
		fElectron->CalculatePosition();
		fElectron->FillPosHistograms();
		fElectron->GetHits(mHit_e);
		fElectron->GetCondPos(mCondPos_e);
	}

	//--------------------------//
	// Get information for ions //
	//--------------------------//

	if (mNumIon>0)
	{
		fRecoil->SetInput(fInput);
		if (mUseDelay)
			fRecoil->SetDelay(mDelay);
		
		// Time of flight
		fRecoil->CalculateTof();
		fRecoil->GetTof(mTof_r);

		// Calculate ToF via TAC if necessary
		if (mUseTac)
		{
			mTof_r[0] = fTac->GetTofWithTac(mTof_e[0], mTof_r[0]);
			fRecoil->SetTof(mTof_r);
		}

		fRecoil->FillTofHistograms();
		fRecoil->TestTofCond();
		fRecoil->GetCondTof(mCondTof_r);

		// Position
		fRecoil->CalculatePosition();
		fRecoil->FillPosHistograms();
		fRecoil->GetHits(mHit_r);
		fRecoil->GetCondPos(mCondPos_r);
	}
	

	//-----------------------------------------------------------------//
	// NOTE: Here one can start playing around and fill new histograms //
	//-----------------------------------------------------------------//


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                  write data to output event                       //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

	Bool_t valid=kTRUE;

	
	// Here set condition for event to be transferred to next step
	// Current setting is: Time of flight and position conditions for all electron and ion hits have to fulfilled. 

	if (mHit_r.size())
		valid = kTRUE;
	
	if (valid)
	{
		fOutput->CheckSizes(mHit_e.size(), mHit_r.size());
		for(i=0; i<mHit_e.size(); i++)
		{
			fOutput->fiFlage[i] = mHit_e[i].Enabled();
			fOutput->fiXe[i] = mHit_e[i].X();
			fOutput->fiYe[i] = mHit_e[i].Y();
			fOutput->fiTe[i] = mHit_e[i].Tof();
		}
		for(j=0; j<mHit_r.size(); j++)
		{
			fOutput->fiFlagr[j] = mHit_r[j].Enabled();
			fOutput->fiXr[j] = mHit_r[j].X();
			fOutput->fiYr[j] = mHit_r[j].Y();
			fOutput->fiTr[j] = mHit_r[j].Tof();
		}
		fOutput->fiDelay = mDelay;

	}
	
	fOutput->SetValid(valid);
	fOutputValid->Fill(valid);

  return valid;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------
