//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This is the main processing file for the Unpack step
//----------------------------------------------------------------

#include "TRemiUnpackProc.h"

#include "TRemiUnpackProcHexAnode.h"
#include "TRemiUnpackProcWaSAnode.h"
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
	Long_t j;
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

	Double_t e_hist_tof_min = fConfigFile->read ("unp_electrons_hist_tof_min", 0.);
	Double_t e_hist_tof_max = fConfigFile->read ("unp_electrons_hist_tof_max", 200.);
	Int_t e_hist_tof_bins = fConfigFile->read ("unp_electrons_hist_tof_bins", 1000);

	Double_t e_hist_xy_min = fConfigFile->read ("unp_electrons_hist_xy_min", -50.);
	Double_t e_hist_xy_max = fConfigFile->read ("unp_electrons_hist_xy_max", 50.);
	Int_t e_hist_xy_bins = fConfigFile->read ("unp_electrons_hist_xy_bins", 100);
	
	Double_t r_hist_xy_min = fConfigFile->read ("unp_ions_hist_xy_min", -50.);
	Double_t r_hist_xy_max = fConfigFile->read ("unp_ions_hist_xy_max", 50.);
	Int_t r_hist_xy_bins = fConfigFile->read ("unp_ions_hist_xy_bins", 100);
	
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
	
	if (mNumElec>0)
	{
		// Electron detector object
		if (mDetElec == "hexanode")
		{
			TRemiUnpackProcHexAnode* ElectronHex = new TRemiUnpackProcHexAnode (fConfigFile->getFilename(), "electrons");
			fElectron = ElectronHex;
		}
		else if (mDetElec == "delayline")
		{
			TRemiUnpackProcDelayline* ElectronDel = new TRemiUnpackProcDelayline (fConfigFile->getFilename(), "electrons");
			fElectron = ElectronDel;
		}
		else if (mDetElec == "wedgeandstrip")
		{
			TRemiUnpackProcWaSAnode* ElectronWaS = new TRemiUnpackProcWaSAnode (fConfigFile->getFilename(), "electrons");
			fElectron = ElectronWaS;
		}
		
		// Electron vectors
		mPos_e = std::vector<TRemiXY> (mNumElec);
		for (j=0; j<mNumElec; j++)
			mPos_e[j] = TRemiXY (kFALSE);
		mTof_e = std::vector<Double_t> (mNumElec);
		mCondPos_e = std::vector<Bool_t> (mNumElec);
		mCondTof_e = std::vector<Bool_t> (mNumElec);
		mFlagGood_e = std::vector<Bool_t> (mNumElec);
	}
	
	cout << "**** TRemiUnpackProc: Created Electron objects" << endl;
	
	
	if (mNumIon>0)
	{
		// Ion detector object
		if (mDetIon == "hexanode")
		{
			TRemiUnpackProcHexAnode* IonHex = new TRemiUnpackProcHexAnode (fConfigFile->getFilename(), "ions");
			fRecoil = IonHex;
		}
		else if (mDetIon == "delayline")
		{
			TRemiUnpackProcDelayline* IonDel = new TRemiUnpackProcDelayline (fConfigFile->getFilename(), "ions");
			fRecoil = IonDel;
		}
		else if (mDetIon == "wedgeandstrip")
		{
			TRemiUnpackProcWaSAnode* IonWaS = new TRemiUnpackProcWaSAnode (fConfigFile->getFilename(), "ions");
			fRecoil = IonWaS;
		}
		
		// Recoil ion vectors
		mPos_r = std::vector<TRemiXY> (mNumIon);
		for (j=0; j<mNumIon; j++)
			mPos_r[j] = TRemiXY (kFALSE);
		mTof_r = std::vector<Double_t> (mNumIon);
		mCondPos_r = std::vector<Bool_t> (mNumIon);
		mCondTof_r = std::vector<Bool_t> (mNumIon);
	}
	cout << "**** TRemiUnpackProc: Created ion objects" << endl;
	
	// Delay stage objects
	if (mUseDelay)
		fDelay = new TRemiUnpackProcDelay(fConfigFile->getFilename());

	// ------------------------//
	// Creation of histograms  //
	// ------------------------//
	// Here special histograms for the unpack step can be created
	// This is not necessary if Fill & Go is used for all histograms filled here
	

	// ---- histograms for the electrons ----- //
	fXYe_ctr = std::vector<TH2I*> (mNumElec);
	fTofe_ctr = std::vector<TH1I*> (mNumElec);
	fRadet = std::vector<TH2I*> (mNumElec);
	fRade = std::vector<TH1I*> (mNumElec);
	for(j = 0; j<mNumElec; j++)  // loop through all electron hits
	{
		folder = basefolder + "/" + e_shortname + (j+1); // make a folder for each electron

		hname = "XY"; hname = hname + e_shortname + (j+1) + "_ct" + r_shortname;
		htitle = e_longname + " position hit " + (j+1) + " with ion Tof condition";
		fXYe_ctr[j] = MakeH2<TH2I> (hname, htitle, e_hist_xy_bins, e_hist_xy_min, e_hist_xy_max, e_hist_xy_bins, e_hist_xy_min, e_hist_xy_max, folder, "X [mm]", "Y [mm]");

		hname = "Tof"; hname = hname + e_shortname + (j+1) + "_ct" + r_shortname;
		htitle = e_longname + " time-of-flight hit " + (j+1) + " with ion Tof condition";
		fTofe_ctr[j] = MakeH1<TH1I> (hname, htitle, e_hist_tof_bins/2, e_hist_tof_min, e_hist_tof_max, folder, "Tof [ns]");

		hname = "Rad_Tof_" + e_shortname + (j+1);
		htitle = e_longname + " radius vs. TOF hit " + (j+1);
		fRadet[j] = MakeH2<TH2I> (hname, htitle, e_hist_tof_bins/2, e_hist_tof_min, e_hist_tof_max, e_hist_xy_bins/2, 0, e_hist_xy_max, folder, "TOF [ns]", "Radius [mm]");

		hname = "Rad_" + e_shortname + (j+1);
		htitle = e_longname + " radius hit " + (j+1);
		fRade[j] = MakeH1<TH1I> (hname, htitle, e_hist_xy_bins, 0, e_hist_xy_max, folder);

	}
	
	// Histograms for the ions
	fXYr_e = std::vector<TH2I*> (mNumIon);
	for (j=0; j<mNumIon; j++)
	{
		folder = basefolder + "/" + r_shortname + (j+1); // make a folder for each electron
		
		hname = "XY"; hname = hname + r_shortname + (j+1) + "_ct" + e_shortname;
		htitle = r_longname + " position hit " + (j+1) + " with ion Tof condition";
		fXYr_e[j] = MakeH2<TH2I> (hname, htitle, r_hist_xy_bins, r_hist_xy_min, r_hist_xy_max, r_hist_xy_bins, r_hist_xy_min, r_hist_xy_max, folder, "X [mm]", "Y [mm]");
		
		}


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
	Int_t i, j;
	fOutput = dynamic_cast<TRemiUnpackEvent*> (dest);
	fOutput->CheckSizes(mNumElec, mNumIon);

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
		fElectron->GetPosition(mPos_e);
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
		fRecoil->GetPosition(mPos_r);
		fRecoil->GetCondPos(mCondPos_r);
	}
	

	//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
	//                  Handle Coincidences and other stuff              //
	//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

	// Here flag for good electron (time + pos ) is set !!
    for(i=0; i<mNumElec; i++)
	{
 		if(mCondTof_e[i] && mCondPos_e[i])
 		{
			mFlagGood_e[i] = kTRUE;
		}
		else
			mFlagGood_e[i] = kFALSE;
		
		
		// Fill electron Radius histograms
		fRadet[i]->Fill(mTof_e[i], mPos_e[i].R());
		fRade[i]->Fill(mPos_e[i].R());
		
		// Fill electron position and tof spectrum with Ion ToF consition
		if ( (mNumIon>0) && mCondTof_r[0])
		{
			fXYe_ctr[i]->Fill(mPos_e[i].X(), mPos_e[i].Y());
			fTofe_ctr[i]->Fill(mTof_e[i]);
		}
		
	}

	// Fill ion position spectra with electron Tof condition
	for (i=0; i<mNumIon; i++)
		if ( (mNumElec>0) && mCondTof_e[0])
			fXYr_e[i]->Fill(mPos_r[i].X(), mPos_r[i].Y());



	//-----------------------------------------------------------------//
	// NOTE: Here one can start playing around and fill new histograms //
	//-----------------------------------------------------------------//


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                  write data to output event                       //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

	Bool_t valid=kTRUE;

	
	// Here set condition for event to be transferred to next step
	// Current setting is: Time of flight and position conditions for all electron and ion hits have to fulfilled. 
	for (i=0; i<mNumElec; i++)
	{
		valid *= mCondTof_e[i];
		valid *= mCondPos_e[i];
	}
	for (j=0; j<mNumIon; j++)
	{
		valid *= mCondTof_r[j];
		valid *= mCondPos_r[j];
	}
	
	if (valid)
	{

		for(i=0; i<mNumElec; i++)
		{
			fOutput->fiFlage[i] = mPos_e[i].Enabled();
			fOutput->fiXe[i] = mPos_e[i].X();
			fOutput->fiYe[i] = mPos_e[i].Y();
			fOutput->fiTe[i] = mTof_e[i];
		}
		for(j=0; j<mNumIon; j++)
		{
			fOutput->fiFlagr[j] = mPos_r[j].Enabled();
			fOutput->fiXr[j] = mPos_r[j].X();
			fOutput->fiYr[j] = mPos_r[j].Y();
			fOutput->fiTr[j] = mTof_r[j];
		}

	}
	
	fOutput->SetValid(valid);
	fOutputValid->Fill(valid);

  return valid;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------
