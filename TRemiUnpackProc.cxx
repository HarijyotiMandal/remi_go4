//---------------------------------------------------------------
//        Go4 Release Package v3.00-0 (build 30000)
//                      07-Nov-2005
//---------------------------------------------------------------
//	 The GSI Online Offline Object Oriented (Go4) Project
//	 Experiment Data Processing at EE department, GSI
//---------------------------------------------------------------
//
//Copyright (C) 2000- Gesellschaft f. Schwerionenforschung, GSI
//                    Planckstr. 1, 64291 Darmstadt, Germany
//Contact:            http://go4.gsi.de
//----------------------------------------------------------------
//This software can be used under the license agreements as stated
//in Go4License.txt file which is part of the distribution.
//----------------------------------------------------------------

//   TDC channel inputs :
//   Event Trigger : good ion

//   ch 0 : e-gun pulser -> not used in positron experiment
//   ch 1 : positron/ion-det. DL-signal - u_left
//   ch 2 : positron/ion-det. DL-signal - u_right
//   ch 3 : positron/ion-det. DL-signal - v_left
//   ch 4 : positron/ion-det. DL-signal - v_right
//   ch 5 : positron/ion-det. DL-signal - w_left
//   ch 6 : positron/ion-det. DL-signal - w_right
//   ch 7 : positron/ion-det. MCP-signal

//   ch 8 : e-det. MCP-signal

#include "TRemiUnpackProc.h"

#include "TRandom3.h"

#include "TRemiUnpackProcHexAnode.h"
#include "TRemiUnpackProcWaSAnode.h"


//***********************************************************
TRemiUnpackProc::TRemiUnpackProc() :	
  TGo4EventProcessor()
 {
}
//***********************************************************
/**
 * \brief Principal constructor, used in TRemiUnpackFact.cxx
 */
TRemiUnpackProc::TRemiUnpackProc(const char* name) :
   TGo4EventProcessor(name)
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
	mNumPos = UnpackConf->read ("num_positrons", 1);
	
	mDetIon = UnpackConf->read<TString> ("unp_ions_dettype", "delayline");
	mDetElec = UnpackConf->read<TString> ("unp_electrons_dettype", "wedgeandstrip");
	mDetPos = UnpackConf->read<TString> ("unp_positrons_dettype", "delayline");
	
	TString parname_global = UnpackConf->read<std::string> ("unp_parname_global", "Par unpack global");
	TString condname_tstart = UnpackConf->read<std::string> ("unp_condname_tdc", "c_tstart");
	
	//--------------------
	
	TString e_shortname = UnpackConf->read<TString> ("unp_electrons_shortname", "e");
	TString e_longname = UnpackConf->read<std::string> ("unp_electrons_longname", "Electron");
	
	TString r_shortname = UnpackConf->read<TString> ("unp_ions_shortname", "r");
	TString r_longname = UnpackConf->read<std::string> ("unp_ions_longname", "Recoil ion");
	
	TString p_shortname = UnpackConf->read<TString> ("unp_positrons_shortname", "p");
	TString p_longname = UnpackConf->read<std::string> ("unp_positrons_longname", "Positron");
	
	//--------------------
	
	Double_t e_hist_tof_min = UnpackConf->read ("unp_electrons_hist_tof_min", 0.);
	Double_t e_hist_tof_max = UnpackConf->read ("unp_electrons_hist_tof_max", 200.);
	Int_t e_hist_tof_bins = UnpackConf->read ("unp_electrons_hist_tof_bins", 1000);
	
	Double_t e_hist_xy_min = UnpackConf->read ("unp_electrons_hist_xy_min", -50.);
	Double_t e_hist_xy_max = UnpackConf->read ("unp_electrons_hist_xy_max", 50.);
	Int_t e_hist_xy_bins = UnpackConf->read ("unp_electrons_hist_xy_bins", 100);
	
	Double_t e_hist_phi_min = UnpackConf->read ("unp_electrons_hist_phi_min", 0.);
	Double_t e_hist_phi_max = UnpackConf->read ("unp_electrons_hist_phi_max", 360.);
	Double_t e_hist_phi_bins = UnpackConf->read ("unp_electrons_hist_phi_bins", 180);
	
	//--------------------
	
	Double_t p_hist_tof_min = UnpackConf->read ("unp_positrons_hist_tof_min", 0.);
	Double_t p_hist_tof_max = UnpackConf->read ("unp_positrons_hist_tof_max", 200.);
	Int_t p_hist_tof_bins = UnpackConf->read ("unp_positrons_hist_tof_bins", 1000);
	
	Double_t p_hist_xy_min = UnpackConf->read ("unp_positrons_hist_xy_min", -50.);
	Double_t p_hist_xy_max = UnpackConf->read ("unp_positrons_hist_xy_max", 50.);
	Int_t p_hist_xy_bins = UnpackConf->read ("unp_positrons_hist_xy_bins", 100);
	
	Double_t p_hist_phi_min = UnpackConf->read ("unp_positrons_hist_phi_min", 0.);
	Double_t p_hist_phi_max = UnpackConf->read ("unp_positrons_hist_phi_max", 360.);
	Double_t p_hist_phi_bins = UnpackConf->read ("unp_positrons_hist_phi_bins", 180);
	
	//--------------------
	
	Double_t r_hist_tof_min = UnpackConf->read ("unp_ions_hist_tof_min", 0.);
	Double_t r_hist_tof_max = UnpackConf->read ("unp_ions_hist_tof_max", 5000.);
	Int_t r_hist_tof_bins = UnpackConf->read ("unp_ions_hist_tof_bins", 1000);
	
	Double_t r_hist_xy_min = UnpackConf->read ("unp_ions_hist_xy_min", -50.);
	Double_t r_hist_xy_max = UnpackConf->read ("unp_ions_hist_xy_max", 50.);
	Int_t r_hist_xy_bins = UnpackConf->read ("unp_ions_hist_xy_bins", 100);
	
	Double_t r_hist_phi_min = UnpackConf->read ("unp_ions_hist_phi_min", 0.);
	Double_t r_hist_phi_max = UnpackConf->read ("unp_ions_hist_phi_max", 360.);
	Double_t r_hist_phi_bins = UnpackConf->read ("unp_ions_hist_phi_bins", 180);
	
	//--------------------
	
	mUseTac = UnpackConf->read ("unp_ions_use_tac", false);
	
	Double_t r_hist_tac_min, r_hist_tac_max; Int_t r_hist_tac_bins;
	if (mUseTac) 
	{
		mAdcChanTac = UnpackConf->read ("unp_ions_adc_tac", 1);
		
		r_hist_tac_min = UnpackConf->read("unp_ions_hist_tac_min", 0.);
		r_hist_tac_max = UnpackConf->read("unp_ions_hist_tac_max", 10000.);
		mTacRange = r_hist_tac_max - r_hist_tac_min;
		r_hist_tac_bins = UnpackConf->read("unp_ions_hist_tac_bins", 1000);
	}

	
	//------------------------//
	// Creation of parameters //
	//------------------------//
	
	fParaUnpack = MakeParameter<TRemiUnpackParameter>(parname_global, basefolder);

	if (mUseTac)
		fParaTac = MakeParameter<TRemiTacParameter> ("Par r TAC", "Unpack/r");
	
	cout << "**** TRemiUnpackProc: Created parameters" << endl;

	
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
	else if (mDetElec == "wedgeandstrip")
	{
		TRemiUnpackProcWaSAnode* ElectronWaS = new TRemiUnpackProcWaSAnode (UnpackConf, "electrons");
		fElectron = ElectronWaS;
	}
	
	// Positron detector object
	if (mDetPos == "hexanode")
	{
		TRemiUnpackProcHexAnode* PositronHex = new TRemiUnpackProcHexAnode (UnpackConf, "positrons");
		fPositron = PositronHex;
	}
	else if (mDetPos == "wedgeandstrip")
	{
		TRemiUnpackProcWaSAnode* PositronWaS = new TRemiUnpackProcWaSAnode (UnpackConf, "positrons");
		fPositron = PositronWaS;
	}
	
	// Ion detector object
	if (mDetIon == "hexanode")
	{
		TRemiUnpackProcHexAnode* IonHex = new TRemiUnpackProcHexAnode (UnpackConf, "ions");
		fRecoil = IonHex;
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
	
	// Positron vectors
	mPos_p = std::vector<TRemiXY*> (mNumPos);
	for (j=0; j<mNumPos; j++)
		mPos_p[j] = new TRemiXY (kFALSE);
	mTof_p = std::vector<Double_t> (mNumPos);
	mCondPos_p = std::vector<Bool_t> (mNumPos);
	mCondTof_p = std::vector<Bool_t> (mNumPos);
	mFlagGood_p = std::vector<Bool_t> (mNumPos);
	
	// Recoil ion vectors
	mPos_r = std::vector<TRemiXY*> (mNumIon);
	for (j=0; j<mNumIon; j++)
		mPos_r[j] = new TRemiXY (kFALSE);
	mTof_r = std::vector<Double_t> (mNumIon);
	mCondPos_r = std::vector<Bool_t> (mNumIon);
	mCondTof_r = std::vector<Bool_t> (mNumIon);
	

	// ------------------------//
	// Creation of histograms  //
	// ------------------------//
	// Here special histograms for the unpack step can be created
	
	// ---- histograms for the electrons ----- //
	fXYe_ctr = std::vector<TH2I*> (mNumElec);
	fRadet = std::vector<TH2I*> (mNumElec);
	fRade = std::vector<TH1I*> (mNumElec);
	fRade_bdp = std::vector<TH1I*> (mNumElec);
	fXye_check_c = std::vector<TH2I*> (mNumElec);
	fPhixy_e = std::vector<TH1I*> (mNumElec);
	for(j = 0; j<mNumElec; j++)  // loop through all electron hits
	{
		folder = basefolder + "/" + e_shortname + (j+1); // make a folder for each electron
		
		hname = "XYe"; hname = hname + (j+1) + "_ctr";
		htitle = "Electron position hit "; htitle = htitle + (j+1) + " with ToF condition for recoil ion";
		fXYe_ctr[j] = MakeH2<TH2I> (hname, htitle, e_hist_xy_bins, e_hist_xy_min, e_hist_xy_max, e_hist_xy_bins, e_hist_xy_min, e_hist_xy_max, folder, "X [mm]", "Y [mm]");
		
		hname = "Rad_Tof_" + e_shortname + (j+1); 
		htitle = e_longname + " radius vs. TOF hit " + (j+1);
		fRadet[j] = MakeH2<TH2I> (hname, htitle, e_hist_tof_bins/2, e_hist_tof_min, e_hist_tof_max, e_hist_xy_bins/2, 0, e_hist_xy_max, folder, "TOF [ns]", "Radius [mm]");
		
		hname = "Rad_" + e_shortname + (j+1); 
		htitle = e_longname + " radius hit " + (j+1);
		fRade[j] = MakeH1<TH1I> (hname, htitle, e_hist_xy_bins, 0, e_hist_xy_max, folder);

		hname = "Rad_" + e_shortname + (j+1) + "_bdp"; 
		htitle = e_longname + " radius hit " + (j+1) + " but with bad data points";
		fRade_bdp[j] = MakeH1<TH1I> (hname, htitle, e_hist_xy_bins, 0, e_hist_xy_max, folder);
		
		hname = "xy_center_" + e_shortname + (j+1); 
		htitle = "Checking " + e_longname + " hit " + (j+1) + " center, radius condition applies";
		fXye_check_c[j] = MakeH2<TH2I> (hname , htitle , 1, -3, 3, 1, -3, 3, folder);
		
		hname = "Phixy_" + e_shortname + (j+1); 
		htitle = "Azimuthal angle " + e_longname + " hit " + (j+1) +", radius condition applies";
		fPhixy_e[j] = MakeH1<TH1I> (hname, htitle, e_hist_phi_bins, e_hist_phi_min, e_hist_phi_max, folder);
		
	}
	
	// Histogram in order to check if bad data points are selected correctly
	hname = "XYe_PolyCondArray";
	htitle = "Electron position with PolyConArray to sort out bad data points";
	fXYe_conpolyarr = MakeH2<TH2I> (hname, htitle, e_hist_xy_bins, e_hist_xy_min, e_hist_xy_max, e_hist_xy_bins, e_hist_xy_min, e_hist_xy_max, folder, "X [mm]", "Y [mm]"); 

	// ---- histograms for the positrons ----- //
	fXYp_ctr = std::vector<TH2I*> (mNumPos);
	fRadpt = std::vector<TH2I*> (mNumPos);
	fRadp = std::vector<TH1I*> (mNumPos);
	fXyp_check_c = std::vector<TH2I*> (mNumPos);
	fPhixy_p = std::vector<TH1I*> (mNumPos);
	for(j = 0; j<mNumPos; j++)  // loop through all positron hits
	{
		folder = basefolder + "/" + p_shortname + (j+1); // make a folder for each positron
		
		hname = "XYp"; hname = hname + (j+1) + "_ctr";
		htitle = "Positron position hit "; htitle = htitle + (j+1) + " with ToF condition for recoil ion";
		fXYp_ctr[j] = MakeH2<TH2I> (hname, htitle, p_hist_xy_bins, p_hist_xy_min, p_hist_xy_max, p_hist_xy_bins, p_hist_xy_min, p_hist_xy_max, folder, "X [mm]", "Y [mm]");
		
		hname = "Rad_Tof_" + p_shortname + (j+1); 
		htitle = p_longname + " radius vs. TOF hit " + (j+1);
		fRadpt[j] = MakeH2<TH2I> (hname, htitle, p_hist_tof_bins/2, p_hist_tof_min, p_hist_tof_max, p_hist_xy_bins/2, 0, p_hist_xy_max, folder, "TOF [ns]", "Radius [mm]");
		
		hname = "Rad_" + p_shortname + (j+1); 
		htitle = p_longname + " radius hit " + (j+1);
		fRadp[j] = MakeH1<TH1I> (hname, htitle, p_hist_xy_bins, 0, p_hist_xy_max, folder);
		
		hname = "xy_center_" + p_shortname + (j+1); 
		htitle = "Checking " + p_longname + " hit " + (j+1) + " center, radius condition applies";
		fXyp_check_c[j] = MakeH2<TH2I> (hname , htitle , 1, -3, 3, 1, -3, 3, folder);
		
		hname = "Phixy_" + p_shortname + (j+1); 
		htitle = "Azimuthal angle " + p_longname + " hit " + (j+1) +", radius condition applies";
		fPhixy_p[j] = MakeH1<TH1I> (hname, htitle, p_hist_phi_bins, p_hist_phi_min, p_hist_phi_max, folder);
		
	}

	//---- Histograms for the recoil ion ----//
	if (mUseTac)
	{
		folder = basefolder + "/" + r_shortname + "1";
		fTr_TAC = MakeH2<TH2I> ("Tof_Tac_r", "Tof vs. TAC for the recoil ion", r_hist_tac_bins, r_hist_tac_min, r_hist_tac_max, r_hist_tac_bins, r_hist_tac_min, r_hist_tac_max, folder, "TAC value (scaled)", "Tof - offsetTAC");
	}


	// Histograms combing electron and recoil ion
	fTr1_Te1 = MakeH2<TH2I> ("Tr_Te1", "electron 1 ToF vs. recoil ion ToF", r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, e_hist_tof_bins/2, e_hist_tof_min, e_hist_tof_max, "Unpack/coin", "ToF recoil ion", "ToF e1" );
	fTe1Tr1_Te1 = MakeH2<TH2I> ("Te1Tr_Te1", "ToF electron 1 vs. ToF recoil ion minus electron 1", r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, e_hist_tof_bins/2, e_hist_tof_min, e_hist_tof_max, "Unpack/coin", "ToF recoil ion - ToF e1", "ToF e1");
	fTe1Tr1_Te = MakeH2<TH2I> ("Te1Tr_Te", "ToF electron 1 and 2 vs. ToF recoil minus electron 1", r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, e_hist_tof_bins/2, e_hist_tof_min, e_hist_tof_max, "Unpack/coin", "ToF recoil ion - ToF e1", "ToF electrons");
	
	// Histograms combing positrons and recoil ion
	fTr1_Tp1 = MakeH2<TH2I> ("Tr_Tp1", "positron 1 ToF vs. recoil ion ToF", r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, p_hist_tof_bins/2, p_hist_tof_min, p_hist_tof_max, "Unpack/coin", "ToF recoil ion", "ToF p1" );
	fTp1Tr1_Tp1 = MakeH2<TH2I> ("Tp1Tr_Tp1", "ToF positron 1 vs. ToF recoil ion minus positron 1", r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, p_hist_tof_bins/2, p_hist_tof_min, p_hist_tof_max, "Unpack/coin", "ToF recoil ion - ToF p1", "ToF p1");
	
	// Histograms combing positron, electron and recoil ion 
	fTp1Tr1_Tep = MakeH2<TH2I> ("Tp1Tr_Tep", "ToF positron and electron vs. ToF recoil minus positron", r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, p_hist_tof_bins/2, p_hist_tof_min, p_hist_tof_max, "Unpack/coin", "ToF recoil ion - ToF p1", "ToF positrons");
	
	// Histograms with triple coicnidences
	fXYr_triple = MakeH2<TH2I> ("XYr_triple", "XY recoil ion with triple coincidence", r_hist_xy_bins, r_hist_xy_min, r_hist_xy_max, r_hist_xy_bins, r_hist_xy_min, r_hist_xy_max, "Unpack/coin", "X [mm]", "Y [mm]");
	fXr_Tr_triple = MakeH2<TH2I> ("Xr_Tr_triple", "Xr vs. Tr with triple coincidence", r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, r_hist_xy_bins/2, r_hist_xy_min, r_hist_xy_max, "Unpack/coin", "ToF ion [ns]", "X ion [mm]");
	fYr_Tr_triple = MakeH2<TH2I> ("Yr_Tr_triple", "Yr vs. Tr with triple coincidence", r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, r_hist_xy_bins/2, r_hist_xy_min, r_hist_xy_max, "Unpack/coin", "ToF ion [ns]", "Y ion [mm]");
	fTr_triple = MakeH1<TH1I> ("Tr_triple", "Tr with triple coincidence", r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, "Unpack/coin");
	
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
		hname  = "Rad_" + e_shortname + (j+1);
		folder = basefolder + "/" + e_shortname + "/" + (j+1);
		fcon_rade[j]= MakeWinCond(cname, ctitle, 10, 20, hname, folder);
	}
	
	fcon_radp = std::vector<TGo4WinCond*> (mNumPos);
	for (j=0; j<mNumPos; j++) // loop over positron hits
	{
	// Positron radius conditions
		cname = "c_Rad_" + p_shortname + (j+1);
		ctitle = "Condition on " + p_longname + " " + (j+1) + " radius";
		hname  = "Rad_" + p_shortname + (j+1);
		folder = basefolder + "/" + p_shortname + "/" + (j+1);
		fcon_radp[j]= MakeWinCond(cname, ctitle, 10, 20, hname, folder);
	}
	
	// Condition array to exclude "bad data points" !!! Dirty Hack!!!
	folder = basefolder + "/ConArray";	
	Double_t xvalues[4]={11.5,11.5,12.5,12.5};
	Double_t yvalues[4]={0.004,0.5,0.5,0.0};
	TCutG* cut = new TCutG ("initialcut", 4, xvalues, yvalues);
	fconar_poly_bad_bins = MakePolyCondArray("c_poly_bad_bins", 2, cut, "XY_e1", folder);

	cout << "**** TRemiUnpackProc: Created conditions" << endl;
	
	//gROOT->ProcessLine(".x conpar_example.C()"); //<- with gRoot command macros could be executed within code

} // end of constructor
//***********************************************************
TRemiUnpackProc::~TRemiUnpackProc()
{
}
//***********************************************************

//--------------------------//
// Start of event processor //
//--------------------------//

void TRemiUnpackProc::UnpackProcessor(TRemiUnpackEvent* poutevt)
{
  

	Int_t i, j, k;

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
	
	//-------------------------------//
	// Get information for positrons //
	//-------------------------------//
	fPositron->SetInput(fExtractedEvent);
	
	// Time of flight
	fPositron->CalculateTof();
	fPositron->FillTofHistograms();
	fPositron->TestTofCond();
	mTof_p = fPositron->GetTof();
	mCondTof_p = fPositron->GetCondTof();
	
	// Position
	fPositron->CalculatePosition();
	fPositron->FillPosHistograms();
	mPos_p = fPositron->GetPosition();
	mCondPos_p = fPositron->GetCondPos();
	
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
		Double_t tactr= mTof_e[0] + fExtractedEvent->ADC[mAdcChanTac] * fParaTac->scaleTAC;
		fTr_TAC->Fill(tactr, mTof_r[0] - fParaTac->offsetTAC);
		TRandom3 random(0);
		Double_t rnd = ((Float_t)random.Rndm())*(mTacRange);		
		fTr_TAC->Fill(rnd,rnd);
		if((fParaTac->replaceTof)==1) // use TAC for TOF measurement
		{
			mTof_r[0]=tactr;
			fRecoil->SetTof(mTof_r);
		}
	}
	
	fRecoil->FillTofHistograms();
	fRecoil->TestTofCond();
	mCondTof_r = fRecoil->GetCondTof();
	
	// Position
	fRecoil->CalculatePosition();
	fRecoil->FillPosHistograms();
	mPos_r = fRecoil->GetPosition();
	mCondPos_r = fRecoil->GetCondPos();	
	
	//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
	//                  Handle Coincidences and other stuff              //
	//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

	// Here flag for good electron (time + pos + correct ion) is set !!
    	for(i=0; i<mNumElec; i++)
	{
 		if(mCondTof_e[i] && mCondPos_e[i] && mPos_r[0]->Enabled() && (!((fconar_poly_bad_bins->At(0))->Test(mPos_e[0]->X(), mPos_e[0]->Y()) || (fconar_poly_bad_bins->At(1))->Test(mPos_e[0]->X(),mPos_e[0]->Y()))) )
 		{
			mFlagGood_e[i] = kTRUE;
			
			// Fill histograms to check center of positron distirbution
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
	
	if (mCondTof_e[0] && mCondPos_e[0] && mPos_r[0]->Enabled())
	{
		fRade_bdp[0]->Fill(mPos_e[0]->R());
	}
	
	// Here flag for good positrons (time + pos + correct ion) is set !!
    	for(i=0; i<mNumPos; i++)
	{
 		if(mCondTof_p[i] && mCondPos_p[i] && mPos_r[0]->Enabled())
 		{
			mFlagGood_p[i] = kTRUE;
			
			// Fill histograms to check center of positron distirbution
			if ( fcon_radp[i]->Test(mPos_p[i]->R()) ) 
			{
				fXyp_check_c[i]->Fill(mPos_p[i]->X(), mPos_p[i]->Y());
				fPhixy_p[i]->Fill(mPos_p[i]->Phi());
			}
			// Fill Radius histograms
			fRadpt[i]->Fill(mTof_p[i], mPos_p[i]->R());
			fRadp[i]->Fill(mPos_p[i]->R());
			
			// Fill positron position spectrum with Ion ToF consition
			if (mCondTof_r[0])
				fXYp_ctr[i]->Fill(mPos_p[i]->X(), mPos_p[i]->Y());
		}
		else 
			mFlagGood_p[i] = kFALSE;
	}
	
	
	// Fill Histograms to relate electron and ion time of flights
	if (mFlagGood_e[0])
	{
		fTr1_Te1->Fill(mTof_r[0], mTof_e[0]);
		fTe1Tr1_Te1->Fill(mTof_r[0] - mTof_e[0], mTof_e[0]);

		/*  not used in positron experiments
		if(mFlagGood_e[1])
		{
			fTe1Tr1_Te->Fill(mTof_r[0]-mTof_e[1], mTof_e[0]);
			fTe1Tr1_Te->Fill(mTof_r[0]-mTof_e[1], mTof_e[1]);
			
			// Triple coincidences
			if (mCondTof_r[0] && mCondPos_r[0])
				fXYr_triple->Fill(mPos_r[0]->X(), mPos_r[0]->Y());
			fXr_Tr_triple->Fill(mTof_r[0], mPos_r[0]->X());
			fYr_Tr_triple->Fill(mTof_r[0], mPos_r[0]->Y());
			fTr_triple->Fill(mTof_r[0]);

		}
		 not used in positron experiments - END*/
	}
	
	// Fill Histograms to relate positron and ion time of flights
	if (mFlagGood_p[0])
	{
		fTr1_Tp1->Fill(mTof_r[0], mTof_p[0]);
		fTp1Tr1_Tp1->Fill(mTof_r[0] - mTof_p[0], mTof_p[0]);
	}
	
	// Fill Histograms to relate positron, elcetron and ion time of flights
	if (mFlagGood_p[0] && mFlagGood_e[0] )
	{
		fTp1Tr1_Tep->Fill(mTof_r[0]-mTof_p[0], mTof_p[0]);
		fTp1Tr1_Tep->Fill(mTof_r[0]-mTof_p[0], mTof_e[0]);
	
	}
	
	// Triple coincidences
	if (mFlagGood_p[0] && mFlagGood_e[0])
	{
		if (mCondTof_r[0] && mCondPos_r[0])
			fXYr_triple->Fill(mPos_r[0]->X(), mPos_r[0]->Y());
		fXr_Tr_triple->Fill(mTof_r[0], mPos_r[0]->X());
		fYr_Tr_triple->Fill(mTof_r[0], mPos_r[0]->Y());
		fTr_triple->Fill(mTof_r[0]);
	}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                  write data to output event                       //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
	
	// Sort out the bad data points !Quit urgly!
	if ((fconar_poly_bad_bins->At(0))->Test(mPos_e[0]->X(), mPos_e[0]->Y()) || (fconar_poly_bad_bins->At(1))->Test(mPos_e[0]->X(),mPos_e[0]->Y()))
	{
		bad_data_point = kTRUE;	
	}
	else 
	{
		bad_data_point = kFALSE;
	}
	
	// Fill Histogram in order to check
	if (bad_data_point)
		fXYe_conpolyarr->Fill(mPos_e[0]->X(), mPos_e[0]->Y());

	if (mFlagGood_p[0] && mFlagGood_e[0] && mCondPos_r[0] && mCondTof_r[0] )  // only write true coincidences to event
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
		
		for(k=0; k<mNumPos; k++)
		{
			poutevt->fiFlagp[k] = mPos_p[k]->Enabled();
			poutevt->fiXp[k] = mPos_p[k]->X();
			poutevt->fiYp[k] = mPos_p[k]->Y();
			poutevt->fiTp[k] = mTof_p[k];
		}
		
		poutevt->SetValid(kTRUE);
		fOutputValid->Fill(1);
	}
	else 
	{
		poutevt->SetValid(kFALSE);
		fOutputValid->Fill(0);
	}

//	delete fFunction;
  return;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------
