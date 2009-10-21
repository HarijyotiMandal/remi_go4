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
	mNumElec2 = UnpackConf->read ("num_electrons2", 1); 
	mNumElec1 = UnpackConf->read ("num_electrons1", 1);
	
	mDetIon = UnpackConf->read<TString> ("unp_ions_dettype", "wedgeandstrip");
	mDetElec2 = UnpackConf->read<TString> ("unp_electrons2_dettype", "hexanode");
	mDetElec1 = UnpackConf->read<TString> ("unp_electrons1_dettype", "hexanode");
	
	TString parname_global = UnpackConf->read<std::string> ("unp_parname_global", "Par unpack global");
	TString condname_tstart = UnpackConf->read<std::string> ("unp_condname_tdc", "c_tstart");
	
	//--------------------
	
	TString e2_shortname = UnpackConf->read<TString> ("unp_electrons2_shortname", "e2");
	TString e2_longname = UnpackConf->read<std::string> ("unp_electrons2_longname", "slowElectron");
	
	TString r_shortname = UnpackConf->read<TString> ("unp_ions_shortname", "r");
	TString r_longname = UnpackConf->read<std::string> ("unp_ions_longname", "Recoil ion");
	
	TString e1_shortname = UnpackConf->read<TString> ("unp_electrons1_shortname", "e1");
	TString e1_longname = UnpackConf->read<std::string> ("unp_electrons1_longname", "1stElectron");
	
	//--------------------
	
	Double_t e2_hist_tof_min = UnpackConf->read ("unp_electrons2_hist_tof_min", 0.);
	Double_t e2_hist_tof_max = UnpackConf->read ("unp_electrons2_hist_tof_max", 200.);
	Int_t e2_hist_tof_bins = UnpackConf->read ("unp_electrons2_hist_tof_bins", 1000);
	
	Double_t e2_hist_xy_min = UnpackConf->read ("unp_electrons2_hist_xy_min", -50.);
	Double_t e2_hist_xy_max = UnpackConf->read ("unp_electrons2_hist_xy_max", 50.);
	Int_t e2_hist_xy_bins = UnpackConf->read ("unp_electrons2_hist_xy_bins", 100);
	
	Double_t e2_hist_phi_min = UnpackConf->read ("unp_electrons2_hist_phi_min", 0.);
	Double_t e2_hist_phi_max = UnpackConf->read ("unp_electrons2_hist_phi_max", 360.);
	Double_t e2_hist_phi_bins = UnpackConf->read ("unp_electrons2_hist_phi_bins", 180);
	
	//--------------------
	
	Double_t e1_hist_tof_min = UnpackConf->read ("unp_electrons1_hist_tof_min", 0.);
	Double_t e1_hist_tof_max = UnpackConf->read ("unp_electrons1_hist_tof_max", 200.);
	Int_t e1_hist_tof_bins = UnpackConf->read ("unp_electrons1_hist_tof_bins", 1000);
	
	Double_t e1_hist_xy_min = UnpackConf->read ("unp_electrons1_hist_xy_min", -50.);
	Double_t e1_hist_xy_max = UnpackConf->read ("unp_electrons1_hist_xy_max", 50.);
	Int_t e1_hist_xy_bins = UnpackConf->read ("unp_electrons1_hist_xy_bins", 100);
	
	Double_t e1_hist_phi_min = UnpackConf->read ("unp_electrons1_hist_phi_min", 0.);
	Double_t e1_hist_phi_max = UnpackConf->read ("unp_electrons1_hist_phi_max", 360.);
	Double_t e1_hist_phi_bins = UnpackConf->read ("unp_electrons1_hist_phi_bins", 180);
	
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
	
	// Slow Electron detector object
	if (mDetElec2 == "hexanode")
	{
		TRemiUnpackProcHexAnode* Electron2Hex = new TRemiUnpackProcHexAnode (UnpackConf, "electrons2");
		fElectron2 = Electron2Hex;
	}
	else if (mDetElec2 == "wedgeandstrip")
	{
		TRemiUnpackProcWaSAnode* Electron2WaS = new TRemiUnpackProcWaSAnode (UnpackConf, "electrons2");
		fElectron2 = Electron2WaS;
	}
	
	// Fast electron detector object
	if (mDetElec1 == "hexanode")
	{
		TRemiUnpackProcHexAnode* Electron1Hex = new TRemiUnpackProcHexAnode (UnpackConf, "electrons1");
		fElectron1 = Electron1Hex;
	}
	else if (mDetElec1 == "wedgeandstrip")
	{
		TRemiUnpackProcWaSAnode* Electron1WaS = new TRemiUnpackProcWaSAnode (UnpackConf, "electrons1");
		fElectron1 = Electron1WaS;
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
	
	// Slow Electron vectors
	mPos_e2 = std::vector<TRemiXY*> (mNumElec2);
	for (j=0; j<mNumElec2; j++)
		mPos_e2[j] = new TRemiXY (kFALSE);
	mTof_e2 = std::vector<Double_t> (mNumElec2);
	mCondPos_e2 = std::vector<Bool_t> (mNumElec2);
	mCondTof_e2 = std::vector<Bool_t> (mNumElec2);
	mFlagGood_e2 = std::vector<Bool_t> (mNumElec2);
	
	// Fast Electron vectors
	mPos_e1 = std::vector<TRemiXY*> (mNumElec1);
	for (j=0; j<mNumElec1; j++)
		mPos_e1[j] = new TRemiXY (kFALSE);
	mTof_e1 = std::vector<Double_t> (mNumElec1);
	mCondPos_e1 = std::vector<Bool_t> (mNumElec1);
	mCondTof_e1 = std::vector<Bool_t> (mNumElec1);
	mFlagGood_e1 = std::vector<Bool_t> (mNumElec1);
	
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
	fXYe2_ctr= std::vector<TH2I*> (mNumElec2);
	fRade2t = std::vector<TH2I*> (mNumElec2);
	fRade2 = std::vector<TH1I*> (mNumElec2);
	fXye2_check_c = std::vector<TH2I*> (mNumElec2);
	fPhixy_e2 = std::vector<TH1I*> (mNumElec2);
	for(j = 0; j<mNumElec2; j++)  // loop through all electron hits
	{
		folder = basefolder + "/" + e2_shortname + (j+1); // make a folder for each electron
		
		hname = "XYe2"; hname = hname + (j+1) + "_ctr";
		htitle = "Slow Electron position hit "; htitle = htitle + (j+1) + " with ion Tof condition";
		fXYe2_ctr[j] = MakeH2<TH2I> (hname, htitle, e2_hist_xy_bins, e2_hist_xy_min, e2_hist_xy_max, e2_hist_xy_bins, e2_hist_xy_min, e2_hist_xy_max, folder, "X [mm]", "Y [mm]");

		hname = "Rad_Tof_" + e2_shortname + (j+1); 
		htitle = e2_longname + " radius vs. TOF hit " + (j+1);
		fRade2t[j] = MakeH2<TH2I> (hname, htitle, e2_hist_tof_bins/2, e2_hist_tof_min, e2_hist_tof_max, e2_hist_xy_bins/2, 0, e2_hist_xy_max, folder, "TOF [ns]", "Radius [mm]");
		
		hname = "Rad_" + e2_shortname + (j+1); 
		htitle = e2_longname + " radius hit " + (j+1);
		fRade2[j] = MakeH1<TH1I> (hname, htitle, e2_hist_xy_bins, 0, e2_hist_xy_max, folder);
		
		hname = "xy_center_" + e2_shortname + (j+1); 
		htitle = "Checking " + e2_longname + " hit " + (j+1) + " center, radius condition applies";
		fXye2_check_c[j] = MakeH2<TH2I> (hname , htitle , 1, -3, 3, 1, -3, 3, folder);
		
		hname = "Phixy_" + e2_shortname + (j+1); 
		htitle = "Azimuthal angle " + e2_longname + " hit " + (j+1) +", radius condition applies";
		fPhixy_e2[j] = MakeH1<TH1I> (hname, htitle, e2_hist_phi_bins, e2_hist_phi_min, e2_hist_phi_max, folder);
		
	}
	
	// ---- histograms for the positrons ----- //
	fXYe1_ctr= std::vector<TH2I*> (mNumElec1);
	fRade1t = std::vector<TH2I*> (mNumElec1);
	fRade1 = std::vector<TH1I*> (mNumElec1);
	fXye1_check_c = std::vector<TH2I*> (mNumElec1);
	fPhixy_e1 = std::vector<TH1I*> (mNumElec1);
	for(j = 0; j<mNumElec1; j++)  // loop through all positron hits
	{
		folder = basefolder + "/" + e1_shortname + (j+1); // make a folder for each positron
		
		hname = "XYe1"; hname = hname + (j+1) + "_ctr";
		htitle = "Fast Electron position hit "; htitle = htitle + (j+1) + " with ion Tof condition";
		fXYe1_ctr[j] = MakeH2<TH2I> (hname, htitle, e1_hist_xy_bins, e1_hist_xy_min, e1_hist_xy_max, e1_hist_xy_bins, e1_hist_xy_min, e1_hist_xy_max, folder, "X [mm]", "Y [mm]");

		hname = "Rad_Tof_" + e1_shortname + (j+1); 
		htitle = e1_longname + " radius vs. TOF hit " + (j+1);
		fRade1t[j] = MakeH2<TH2I> (hname, htitle, e1_hist_tof_bins/2, e1_hist_tof_min, e1_hist_tof_max, e1_hist_xy_bins/2, 0, e1_hist_xy_max, folder, "TOF [ns]", "Radius [mm]");
		
		hname = "Rad_" + e1_shortname + (j+1); 
		htitle = e1_longname + " radius hit " + (j+1);
		fRade1[j] = MakeH1<TH1I> (hname, htitle, e1_hist_xy_bins, 0, e1_hist_xy_max, folder);
		
		hname = "xy_center_" + e1_shortname + (j+1); 
		htitle = "Checking " + e1_longname + " hit " + (j+1) + " center, radius condition applies";
		fXye1_check_c[j] = MakeH2<TH2I> (hname , htitle , 1, -3, 3, 1, -3, 3, folder);
		
		hname = "Phixy_" + e1_shortname + (j+1); 
		htitle = "Azimuthal angle " + e1_longname + " hit " + (j+1) +", radius condition applies";
		fPhixy_e1[j] = MakeH1<TH1I> (hname, htitle, e1_hist_phi_bins, e1_hist_phi_min, e1_hist_phi_max, folder);
		
	}

	//---- Histograms for the recoil ion ----//
	if (mUseTac)
	{
		folder = basefolder + "/" + r_shortname + "1";
		fTr_TAC = MakeH2<TH2I> ("Tof_Tac_r", "Tof vs. TAC for the recoil ion", r_hist_tac_bins, r_hist_tac_min, r_hist_tac_max, r_hist_tac_bins, r_hist_tac_min, r_hist_tac_max, folder, "TAC value (scaled)", "Tof - offsetTAC");
	}


	// Histograms combing electron and recoil ion
	fTr1_Te2 = MakeH2<TH2I> ("Tr_Te2", "electron 2 ToF vs. recoil ion ToF", r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, e2_hist_tof_bins/2, e2_hist_tof_min, e2_hist_tof_max, "Unpack/coin", "ToF recoil ion", "ToF e2" );
	fTe2Tr1_Te2 = MakeH2<TH2I> ("Te2Tr_Te2", "ToF electron 2 vs. ToF recoil ion minus electron 2", r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, e2_hist_tof_bins/2, e2_hist_tof_min, e2_hist_tof_max, "Unpack/coin", "ToF recoil ion - ToF e2", "ToF e2");
	
	// Histograms combing first electron and recoil ion
	fTr1_Te1 = MakeH2<TH2I> ("Tr_Te1", "electron 1 ToF vs. recoil ion ToF", r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, e1_hist_tof_bins/2, e1_hist_tof_min, e1_hist_tof_max, "Unpack/coin", "ToF recoil ion", "ToF e1" );
	fTe1Tr1_Te1 = MakeH2<TH2I> ("Te1Tr_Te1", "ToF electron 1 vs. ToF recoil ion minus electron 1", r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, e1_hist_tof_bins/2, e1_hist_tof_min, e1_hist_tof_max, "Unpack/coin", "ToF recoil ion - ToF e1", "ToF e1");

	// Histograms combing positron, electron and recoil ion 
	fTe1Tr1_Te1e2 = MakeH2<TH2I> ("Te1Tr_Te1e2", "ToF electron 1 and electron 2 vs. ToF recoil minus electron 1", r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, e1_hist_tof_bins/2, e1_hist_tof_min, e1_hist_tof_max, "Unpack/coin", "ToF recoil ion - ToF p1", "ToF e1");
	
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

	fcon_rade2 = std::vector<TGo4WinCond*> (mNumElec2	);
	for (j=0; j<mNumElec2; j++) // loop over second electron hits
	{
	// Electron radius conditions
		cname = "c_Rad_" + e2_shortname + (j+1);
		ctitle = "Condition on " + e2_longname + " " + (j+1) + " radius";
		hname  = "Rad_" + e2_shortname + (j+1);
		folder = basefolder + "/" + e2_shortname + "/" + (j+1);
		fcon_rade2[j]= MakeWinCond(cname, ctitle, 10, 20, hname, folder);
	}
	
	fcon_rade1 = std::vector<TGo4WinCond*> (mNumElec1);
	for (j=0; j<mNumElec1; j++) // loop over positron hits
	{
	// Positron radius conditions
		cname = "c_Rad_" + e1_shortname + (j+1);
		ctitle = "Condition on " + e1_longname + " " + (j+1) + " radius";
		hname  = "Rad_" + e1_shortname + (j+1);
		folder = basefolder + "/" + e1_shortname + "/" + (j+1);
		fcon_rade1[j]= MakeWinCond(cname, ctitle, 10, 20, hname, folder);
	}
	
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
	fElectron2->SetInput(fExtractedEvent);
	
	// Time of flight
	fElectron2->CalculateTof();
	fElectron2->FillTofHistograms();
	fElectron2->TestTofCond();
	mTof_e2 = fElectron2->GetTof();
	mCondTof_e2 = fElectron2->GetCondTof();
	
	// Position
	fElectron2->CalculatePosition();
	fElectron2->FillPosHistograms();
	mPos_e2 = fElectron2->GetPosition();
	mCondPos_e2 = fElectron2->GetCondPos();
	
	//-------------------------------//
	// Get information for positrons //
	//-------------------------------//
	fElectron1->SetInput(fExtractedEvent);
	
	// Time of flight
	fElectron1->CalculateTof();
	fElectron1->FillTofHistograms();
	fElectron1->TestTofCond();
	mTof_e1 = fElectron1->GetTof();
	mCondTof_e1 = fElectron1->GetCondTof();
	
	// Position
	fElectron1->CalculatePosition();
	fElectron1->FillPosHistograms();
	mPos_e1 = fElectron1->GetPosition();
	mCondPos_e1 = fElectron1->GetCondPos();
	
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
		Double_t tactr= mTof_e1[0] + fExtractedEvent->ADC[mAdcChanTac] * fParaTac->scaleTAC;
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

	// Here flag for good second electron (time + pos + correct ion) is set !!
    for(i=0; i<mNumElec2; i++)
	{
 		if(mCondTof_e2[i] && mCondPos_e2[i] && mPos_r[0]->Enabled() )
 		{
			mFlagGood_e2[i] = kTRUE;
			
			// Fill histograms to check center of positron distirbution
			if ( fcon_rade2[i]->Test(mPos_e2[i]->R()) ) 
			{
				fXye2_check_c[i]->Fill(mPos_e2[i]->X(), mPos_e2[i]->Y());
				fPhixy_e2[i]->Fill(mPos_e2[i]->Phi());
			}
			// Fill Radius histograms
			fRade2t[i]->Fill(mTof_e2[i], mPos_e2[i]->R());
			fRade2[i]->Fill(mPos_e2[i]->R());
			
			// Fill electron position spectrum with Ion ToF consition
			if (mCondTof_r[0])
				fXYe2_ctr[i]->Fill(mPos_e2[i]->X(), mPos_e2[i]->Y());
		}
		else 
			mFlagGood_e2[i] = kFALSE;
	}
		
	// Here flag for good first electron (time + pos + correct ion) is set !!
    for(i=0; i<mNumElec1; i++)
	{
 		if(mCondTof_e1[i] && mCondPos_e1[i] && mPos_r[0]->Enabled())
 		{
			mFlagGood_e1[i] = kTRUE;
			
			// Fill histograms to check center of positron distirbution
			if ( fcon_rade1[i]->Test(mPos_e1[i]->R()) ) 
			{
				fXye1_check_c[i]->Fill(mPos_e1[i]->X(), mPos_e1[i]->Y());
				fPhixy_e1[i]->Fill(mPos_e1[i]->Phi());
			}
			// Fill Radius histograms
			fRade1t[i]->Fill(mTof_e1[i], mPos_e1[i]->R());
			fRade1[i]->Fill(mPos_e1[i]->R());
			
			// Fill electron position spectrum with Ion ToF consition
			if (mCondTof_r[0])
				fXYe1_ctr[i]->Fill(mPos_e1[i]->X(), mPos_e1[i]->Y());
		}
		else 
			mFlagGood_e1[i] = kFALSE;
	}
	
	
	// Fill Histograms to relate electron and ion time of flights
	if (mFlagGood_e2[0])
	{
		fTr1_Te2->Fill(mTof_r[0], mTof_e2[0]);
		fTe2Tr1_Te2->Fill(mTof_r[0] - mTof_e2[0], mTof_e2[0]);
	
	}
	
	// Fill Histograms to relate positron and ion time of flights
	if (mFlagGood_e1[0])
	{
		fTr1_Te1->Fill(mTof_r[0], mTof_e1[0]);
		fTe1Tr1_Te1->Fill(mTof_r[0] - mTof_e1[0], mTof_e1[0]);
	}
	
	// Fill Histograms to relate positron, elcetron and ion time of flights
	if (mFlagGood_e1[0] && mFlagGood_e2[0] )
	{
		fTe1Tr1_Te1e2->Fill(mTof_r[0]-mTof_e1[0], mTof_e1[0]);	
	}
	
	// Triple coincidences
	if (mFlagGood_e1[0] && mFlagGood_e2[0])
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
	
	if (mFlagGood_e1[0] && mFlagGood_e2[0] && mCondPos_r[0] && mCondTof_r[0] )  // only write true coincidences to event
	{

		for(i=0; i<mNumElec1; i++)
		{
			poutevt->fiFlage1[i] = mFlagGood_e1[i];
			poutevt->fiXe1[i] = mPos_e1[i]->X();
			poutevt->fiYe1[i] = mPos_e1[i]->Y();
			poutevt->fiTe1[i] = mTof_e1[i];
		}
		for(j=0; j<mNumIon; j++)
		{
			poutevt->fiFlagr[j] = mPos_r[j]->Enabled();
			poutevt->fiXr[j] = mPos_r[j]->X();
			poutevt->fiYr[j] = mPos_r[j]->Y();
			poutevt->fiTr[j] = mTof_r[j];
		}
		
		for(k=0; k<mNumElec2; k++)
		{
			poutevt->fiFlage2[k] = mPos_e2[k]->Enabled();
			poutevt->fiXe2[k] = mPos_e2[k]->X();
			poutevt->fiYe2[k] = mPos_e2[k]->Y();
			poutevt->fiTe2[k] = mTof_e2[k];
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
