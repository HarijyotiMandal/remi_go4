//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//		
//		This is the main processing file for the Unpack step
//----------------------------------------------------------------

#include "TRemiUnpackProc.h"

#include "TRemiUnpackProcHexAnode.h"
#include "TRemiUnpackProcWaSAnode.h"
#include "TRemiUnpackProcDelayline.h"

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
   TGo4EventProcessor(name), TRemiIncludeFunctions("Unpack.conf")
{
	TGo4Log::LogfileEnable(kTRUE);
	cout << "**** TRemiUnpackProc: Create" << endl;
	
	// Definitions
	Long_t j;
	TString basefolder = "Unpack", folder, hname, htitle, cname, ctitle;

	
	//-----------------------------------//
	// Read information from config file //
	//-----------------------------------//
	
	ConfigFile *UnpackConf = new ConfigFile("Unpack.conf");
	
	mNumIon = UnpackConf->read ("num_ions", 1);
	mNumElec = UnpackConf->read ("num_electrons", 1);
	
	mDetIon = UnpackConf->read<TString> ("unp_ions_dettype", "wedgeandstrip");
	mDetElec = UnpackConf->read<TString> ("unp_electrons_dettype", "delayline");
	
	TString parname_global = UnpackConf->read<std::string> ("unp_parname_global", "Par unpack global");
	TString condname_tstart = UnpackConf->read<std::string> ("unp_condname_tdc", "c_tstart");
	
	TString e_shortname = UnpackConf->read<TString> ("unp_electrons_shortname", "e");
	TString e_longname = UnpackConf->read<std::string> ("unp_electrons_longname", "Electron");
	
	TString r_shortname = UnpackConf->read<TString> ("unp_ions_shortname", "r");
	TString r_longname = UnpackConf->read<std::string> ("unp_ions_longname", "Recoil ion");
	
	Double_t e_hist_tof_min = UnpackConf->read ("unp_electrons_hist_tof_min", 0.);
	Double_t e_hist_tof_max = UnpackConf->read ("unp_electrons_hist_tof_max", 200.);
	Int_t e_hist_tof_bins = UnpackConf->read ("unp_electrons_hist_tof_bins", 1000);
	
	Double_t e_hist_xy_min = UnpackConf->read ("unp_electrons_hist_xy_min", -50.);
	Double_t e_hist_xy_max = UnpackConf->read ("unp_electrons_hist_xy_max", 50.);
	Int_t e_hist_xy_bins = UnpackConf->read ("unp_electrons_hist_xy_bins", 100);
	
	Double_t e_hist_phi_min = UnpackConf->read ("unp_electrons_hist_phi_min", 0.);
	Double_t e_hist_phi_max = UnpackConf->read ("unp_electrons_hist_phi_max", 360.);
	Double_t e_hist_phi_bins = UnpackConf->read ("unp_electrons_hist_phi_bins", 180);
	
	Double_t r_hist_tof_min = UnpackConf->read ("unp_ions_hist_tof_min", 0.);
	Double_t r_hist_tof_max = UnpackConf->read ("unp_ions_hist_tof_max", 5000.);
	Int_t r_hist_tof_bins = UnpackConf->read ("unp_ions_hist_tof_bins", 1000);
	
	Double_t r_hist_xy_min = UnpackConf->read ("unp_ions_hist_xy_min", -50.);
	Double_t r_hist_xy_max = UnpackConf->read ("unp_ions_hist_xy_max", 50.);
	Int_t r_hist_xy_bins = UnpackConf->read ("unp_ions_hist_xy_bins", 100);
	
	mUseTac = UnpackConf->read ("unp_ions_use_tac", false);
	
	Double_t hist_raw_adc_min = UnpackConf->read ("unp_hist_raw_adc_min", 1);
	Double_t hist_raw_adc_max = UnpackConf->read ("unp_hist_raw_adc_max", 1<<21);
	Int_t hist_raw_adc_bins = UnpackConf->read ("unp_hist_raw_adc_bins", 1<<12);
	
	mAdcChanPhaseX = UnpackConf->read ("unp_phase_adc_x", 0);
	mAdcChanPhaseY = UnpackConf->read ("unp_phase_adc_y", 1);
	
	
	//------------------------//
	// Creation of parameters //
	//------------------------//
	
	fParaUnpack = MakeParam<TRemiUnpackParameter>(parname_global, basefolder);

	
	//--------------------------------//
	// Initialise objects and vectors //
	//--------------------------------//
	
	fExtractor = new TRemiUnpackProcExtract (UnpackConf);
	fExtractedEvent = new TRemiExtracted (UnpackConf);
	
	// Electron detector object
	if (mDetElec == "hexanode")
	{
		TRemiUnpackProcHexAnode* ElectronHex = new TRemiUnpackProcHexAnode (UnpackConf, "electrons");
		fElectron = ElectronHex;
	}
	else if (mDetElec == "delayline")
	{
		TRemiUnpackProcDelayline* ElectronDel = new TRemiUnpackProcDelayline (UnpackConf, "electrons");
		fElectron = ElectronDel;
	}
	else if (mDetElec == "wedgeandstrip")
	{
		TRemiUnpackProcWaSAnode* ElectronWaS = new TRemiUnpackProcWaSAnode (UnpackConf, "electrons");
		fElectron = ElectronWaS;
	}
	
	// Ion detector object
	if (mDetIon == "hexanode")
	{
		TRemiUnpackProcHexAnode* IonHex = new TRemiUnpackProcHexAnode (UnpackConf, "ions");
		fRecoil = IonHex;
	}
	else if (mDetIon == "delayline")
	{
		TRemiUnpackProcDelayline* IonDel = new TRemiUnpackProcDelayline (UnpackConf, "ions");
		fRecoil = IonDel;
	}
	else if (mDetIon == "wedgeandstrip")
	{
		TRemiUnpackProcWaSAnode* IonWaS = new TRemiUnpackProcWaSAnode (UnpackConf, "ions");
		fRecoil = IonWaS;
	}
	
	// Electron vectors
	mPos_e = std::vector<TRemiXY*> (mNumElec);
	for (j=0; j<mNumElec; j++)
		mPos_e[j] = new TRemiXY (kFALSE);
	mTof_e = std::vector<Double_t> (mNumElec);
	mCondPos_e = std::vector<Bool_t> (mNumElec);
	mCondTof_e = std::vector<Bool_t> (mNumElec);
	mFlagGood_e = std::vector<Bool_t> (mNumElec);
	
	// Recoil ion vectors
	mPos_r = std::vector<TRemiXY*> (mNumIon);
	for (j=0; j<mNumIon; j++)
		mPos_r[j] = new TRemiXY (kFALSE);
	mTof_r = std::vector<Double_t> (mNumIon);
	mCondPos_r = std::vector<Bool_t> (mNumIon);
	mCondTof_r = std::vector<Bool_t> (mNumIon);
	if (mUseTac)
		fTac = new TRemiUnpackProcTac (UnpackConf, "ions", 0);
	

	// ------------------------//
	// Creation of histograms  //
	// ------------------------//
	// Here special histograms for the unpack step can be created
	
	// ---- histograms for the electrons ----- //
	fXYe_ctr = std::vector<TH2I*> (mNumElec);
	fRadet = std::vector<TH2I*> (mNumElec);
	fRade = std::vector<TH1I*> (mNumElec);
	fXye_check_c = std::vector<TH2I*> (mNumElec);
	fPhixy_e = std::vector<TH1I*> (mNumElec);
	for(j = 0; j<mNumElec; j++)  // loop through all electron hits
	{   
		folder = basefolder + "/" + e_shortname + (j+1); // make a folder for each electron
		
		hname = "XY"; hname = hname + e_shortname + (j+1) + "_ct" + r_shortname;
		htitle = e_longname + " position hit " + (j+1) + " with ion Tof condition";
		fXYe_ctr[j] = MakeH2<TH2I> (hname, htitle, e_hist_xy_bins, e_hist_xy_min, e_hist_xy_max, e_hist_xy_bins, e_hist_xy_min, e_hist_xy_max, folder, "X [mm]", "Y [mm]");

		hname = "Rad_Tof_" + e_shortname + (j+1); 
		htitle = e_longname + " radius vs. TOF hit " + (j+1);
		fRadet[j] = MakeH2<TH2I> (hname, htitle, e_hist_tof_bins/2, e_hist_tof_min, e_hist_tof_max, e_hist_xy_bins/2, 0, e_hist_xy_max, folder, "TOF [ns]", "Radius [mm]");
		
		hname = "Rad_" + e_shortname + (j+1); 
		htitle = e_longname + " radius hit " + (j+1);
		fRade[j] = MakeH1<TH1I> (hname, htitle, e_hist_xy_bins, 0, e_hist_xy_max, folder);
		
		hname = "xy_center_" + e_shortname + (j+1); 
		htitle = "Checking " + e_longname + " hit " + (j+1) + " center, radius condition applies";
		fXye_check_c[j] = MakeH2<TH2I> (hname , htitle , 1, -3, 3, 1, -3, 3, folder);
		
		hname = "Phixy_" + e_shortname + (j+1); 
		htitle = "Azimuthal angle " + e_longname + " hit " + (j+1) +", radius condition applies";
		fPhixy_e[j] = MakeH1<TH1I> (hname, htitle, e_hist_phi_bins, e_hist_phi_min, e_hist_phi_max, folder);
		
	}


	//---- Histograms for the recoil ion ----//
	fXYr_e = std::vector<TH2I*> (mNumIon);
	for (j=0; j<mNumIon; j++) // loop through all ion hits
	{
		folder = basefolder + "/" + r_shortname + (j+1); // make a folder for each ion
		
		hname = "XY"; hname = hname + r_shortname + (j+1) + "_ct" + e_shortname;
		htitle = r_longname + " position with " + e_longname + " time-of-flight condition";
		fXYr_e[j] = MakeH2<TH2I> (hname, htitle, r_hist_xy_bins, r_hist_xy_min, r_hist_xy_max, r_hist_xy_bins, r_hist_xy_min, r_hist_xy_max, folder);
	}
	

	// Histograms combing electron and recoil ion
	fTr1_Te1 = MakeH2<TH2I> ("Tr_Te1", "electron 1 ToF vs. recoil ion ToF", r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, e_hist_tof_bins/2, e_hist_tof_min, e_hist_tof_max, "Unpack/coin", "ToF recoil ion [ns]", "ToF e1 [ns]" );
	fTr1_Te2 = MakeH2<TH2I> ("Tr_Te2", "ToF electron 2 vs. ion ToF recoil minus electron 1", r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, e_hist_tof_bins/2, e_hist_tof_min, e_hist_tof_max, "Unpack/coin", "ToF recoil ion [ns]", "ToF e2 [ns]");
	
	
	// histograms related to CE-Phase
	fPhasePotato = MakeH2<TH2I>("PhasePotato", "Phase Potato plot", hist_raw_adc_bins, hist_raw_adc_min, hist_raw_adc_max, hist_raw_adc_bins, hist_raw_adc_min, hist_raw_adc_max, "Unpack/phase", "X", "Y");
	
	
	// other Histograms
	fOutputValid = MakeH1<TH1I>("OutputValid", "Output events set to valid", 2, 0, 2, "Unpack");

	cout << "**** TRemiUnpackProc: Created histograms" << endl;

	
//---------------------//
// Create conditions   //
//---------------------//

	fcon_rade = std::vector<TGo4WinCond*> (mNumElec);
	for (j=0; j<mNumElec; j++) // loop over electron hits
	{
	// Electron radius conditions
		cname = "c_Rad_" + e_shortname + (j+1);
		ctitle = "Condition on " + e_longname + " " + (j+1) + " radius";
		hname = hname = "Rad_" + e_shortname + (j+1);
		folder = basefolder + "/" + e_shortname + "/" + (j+1);
		fcon_rade[j]= MakeWinCon(cname, ctitle, 10, 20, hname, folder);
	}
	
	cout << "**** TRemiUnpackProc: Created conditions" << endl;
	
// The following line can be uncommented to execute the parameter and condition setting macro conpar_example.C
	gROOT->ProcessLine(".x conpar_example.C()");

} // end of constructor

/**
 * \brief Destructor
 */
TRemiUnpackProc::~TRemiUnpackProc()
{
}

/**
 * \brief Main event processing routine of the Unpack step
 */
void TRemiUnpackProc::UnpackProcessor(TRemiUnpackEvent* poutevt)
{
	Int_t i, j;

	// Read input from MBS
	fInput = (TGo4MbsEvent* ) GetInputEvent();
	
	// Extract MBS data into arrays for TDC and ADC
	fExtractor->Extract(fInput, fExtractedEvent);
	
	//-------------------------------//
	// Get information for electrons //
	//-------------------------------//
	fElectron->SetInput(fExtractedEvent);
	
	// Time of flight
	fElectron->CalculateTof();
	fElectron->FillTofHistograms();
	fElectron->TestTofCond();
	mTof_e = fElectron->GetTof();
	mCondTof_e = fElectron->GetCondTof();
	
	// Position
	fElectron->CalculatePosition();
	fElectron->FillPosHistograms();
	mPos_e = fElectron->GetPosition();
	mCondPos_e = fElectron->GetCondPos();
	
	//--------------------------//
	// Get information for ions //
	//--------------------------//
	
	// Time of flight
	fRecoil->SetInput(fExtractedEvent);
	fRecoil->CalculateTof();
	mTof_r = fRecoil->GetTof();
	
	// Calculate ToF via TAC if necessary
	if (mUseTac)
	{
		mTof_r[0] = fTac->GetTofWithTac(mTof_e[0], mTof_r[0]);
		fRecoil->SetTof(mTof_r);
	}
	
	fRecoil->FillTofHistograms();
	fRecoil->TestTofCond();
	mCondTof_r = fRecoil->GetCondTof();
	
	// Position
	fRecoil->CalculatePosition();
	fRecoil->FillPosHistograms();
	mPos_r = fRecoil->GetPosition();
	mCondPos_r = fRecoil->GetCondPos();
	
	// Test of Fill & Go histograms
	FillToHist<TH1I>(mTof_r[0], "NewTof", "Test of Fill and Go", "unp_ions_hist_tof_bins", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max", "Test");
	
	//----------------------//
	// CE-Phase information //
	//----------------------//
	fPhasePotato->Fill(fExtractedEvent->ADC[mAdcChanPhaseX], fExtractedEvent->ADC[mAdcChanPhaseY]);

	//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
	//                  Handle Coincidences and other stuff              //
	//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

	// Here flag for good electron (time + pos + detected ion) is set !!
    for(i=0; i<mNumElec; i++)
	{
 		if(mCondTof_e[i] && mCondPos_e[i] && mPos_r[0]->Enabled())
 		{
			mFlagGood_e[i] = kTRUE;
			
			// Fill histograms to check center of electron distirbution
			if ( fcon_rade[i]->Test(mPos_e[i]->R()) ) 
			{
				fXye_check_c[i]->Fill(mPos_e[i]->X(), mPos_e[i]->Y());
				fPhixy_e[i]->Fill(mPos_e[i]->Phi());
			}
			// Fill Radius histograms
			fRadet[i]->Fill(mTof_e[i], mPos_e[i]->R());
			fRade[i]->Fill(mPos_e[i]->R());
			
			// Fill electron position spectrum with Ion ToF consition
			if (mCondTof_r[0])
				fXYe_ctr[i]->Fill(mPos_e[i]->X(), mPos_e[i]->Y());
		}
		else 
			mFlagGood_e[i] = kFALSE;
	}
	
	// Fill ion position spectra with electron Tof condition
	for (i=0; i<mNumIon; i++)
		if (mCondTof_e[0])
			fXYe_ctr[i]->Fill(mTof_r[i]);
	
	
	// Fill Histograms to relate electron and ion time of flights
	if (mFlagGood_e[0])
		fTr1_Te1->Fill(mTof_r[0], mTof_e[0]);

	if(mFlagGood_e[1])
		fTr1_Te2->Fill(mTof_r[0], mTof_e[1]);


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                  write data to output event                       //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

	// Here set condition for event to be transferred to next step
	// Current setting is: First electron must be "good" (see above) and first Ion must fulfill a certain time-of-flight window (this selects a certain specie)
	if (mFlagGood_e[0] && mCondTof_r[0])  
	{

		for(i=0; i<mNumElec; i++)
		{
			poutevt->fiFlage[i] = mFlagGood_e[i];
			poutevt->fiXe[i] = mPos_e[i]->X();
			poutevt->fiYe[i] = mPos_e[i]->Y();
			poutevt->fiTe[i] = mTof_e[i];
		}
		for(j=0; j<mNumIon; j++)
		{
			poutevt->fiFlagr[j] = mPos_r[j]->Enabled();
			poutevt->fiXr[j] = mPos_r[j]->X();
			poutevt->fiYr[j] = mPos_r[j]->Y();
			poutevt->fiTr[j] = mTof_r[j];
		}
		
		poutevt->SetValid(kTRUE);
		fOutputValid->Fill(1);
	}
	else 
	{
		poutevt->SetValid(kFALSE);
		fOutputValid->Fill(0);
	}

  return;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------
