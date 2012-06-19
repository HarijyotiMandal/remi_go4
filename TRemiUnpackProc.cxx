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

//   ch 0 : e-gun pulser
//   ch 1 : e-det. DL-signal - u_left
//   ch 2 : e-det. DL-signal - u_right
//   ch 3 : e-det. DL-signal - v_left
//   ch 4 : e-det. DL-signal - v_right
//   ch 5 : e-det. DL-signal - w_left
//   ch 6 : e-det. DL-signal - w_right
//   ch 7 : e-det. MCP-signal

//   ch 8 : ion-det. MCP-signal

#include "TRemiUnpackProc.h"

#include "TRandom3.h"

#include "TRemiUnpackProcHexAnode.h"
#include "TRemiUnpackProcWaSAnode.h"
#include "TRemiUnpackProcDelayline.h"

#include <algorithm>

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
	
	mUseConparOnline = UnpackConf->read ("read_conpar_online", false);
	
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
	mUseCoinc = UnpackConf->read ("unp_ions_coincidence", false);
	
	Double_t r_hist_tac_min, r_hist_tac_max; Int_t r_hist_tac_bins;
	if (mUseTac) 
	{
		mAdcChanTac = UnpackConf->read ("unp_ions_adc_tac", 3);
		
		r_hist_tac_min = UnpackConf->read("unp_ions_hist_tac_min", 0.);
		r_hist_tac_max = UnpackConf->read("unp_ions_hist_tac_max", 10000.);
		mTacRange = r_hist_tac_max - r_hist_tac_min;
		r_hist_tac_bins = UnpackConf->read("unp_ions_hist_tac_bins", 1000);
	}

	
	//------------------------//
	// Creation of parameters //
	//------------------------//
	
	fParaUnpack = MakeParam<TRemiUnpackParameter>(parname_global, basefolder);

	if (mUseTac)
		fParaTac = MakeParam<TRemiTacParameter> ("Par r TAC", "Unpack/r");
	if (mUseCoinc)
		fParaCoinc = MakeParam<TRemiCoincParameter> ("Par r COINC", "Unpack/r");
	cout << "**** TRemiUnpackProc: Created parameters" << endl;

	
	//--------------------------------//
	// Initialise objects and std::vectors //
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
	mTof_prev = std::vector<Double_t> (mNumIon);
	mTof_dump = std::vector<Double_t> (mNumIon);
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
	fXye_check_c = std::vector<TH2I*> (mNumElec);
	fPhixy_e = std::vector<TH1I*> (mNumElec);
	for(j = 0; j<mNumElec; j++)  // loop through all electron hits
	{
		folder = basefolder + "/" + e_shortname + (j+1); // make a folder for each electron
		
		hname = "XYe"; hname = hname + (j+1) + "_ctr";
		htitle = "Electronm position hit "; htitle = htitle + (j+1) + " with ion Tof condition";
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
	if (mUseTac)
	{
		folder = basefolder + "/" + r_shortname + "1";
		fTr_TAC = MakeH2<TH2I> ("Tof_Tac_r", "Tof vs. TAC for the recoil ion", r_hist_tac_bins, r_hist_tac_min, r_hist_tac_max, r_hist_tac_bins, r_hist_tac_min, r_hist_tac_max, folder, "TAC value (scaled)", "Tof - offsetTAC");
	}
	
	//---- Ion-Ion coincidences -----//
	folder = basefolder + "/coin/ion_ion";
	if(mNumIon>1 && mUseCoinc){
		fTr1_Tr2 = MakeH2<TH2I> ("Tr1_Tr2_coinc", "Tr1 Tr2 coincidence", "unp_ions_coinc_bins", "unp_ions_coinc_min", "unp_ions_coinc_max", "unp_ions_coinc_bins", "unp_ions_coinc_min", "unp_ions_coinc_max", folder, "ToF ion_1 [ns]", "ToF ion_2 [ns]");
		fTr1_Tr2_ctd = MakeH2<TH2I> ("Tr1_Tr2_ctd", "Tr1 Tr2 coincidence with TOD diff cond", "unp_ions_coinc_bins", "unp_ions_coinc_min", "unp_ions_coinc_max", "unp_ions_coinc_bins", "unp_ions_coinc_min", "unp_ions_coinc_max", folder, "ToF ion_1 [ns]", "ToF ion_2 [ns]");
		fTr2Tr1 = MakeH1<TH1I> ("Tr2Tr1diff", "Tof ion 2 - Tof ion 1", r_hist_tof_bins/2, -1000, 10000, folder);
		fTr2Tr1sum = MakeH1<TH1I> ("Tr2Tr1sum", "Tof ion 2 + Tof ion 1", r_hist_tof_bins/2, 0, 100000, folder);
		fTr1poly = MakeH1<TH1I> ("Tr1_poly", "Tof ion 1 w poly cond", r_hist_tof_bins, 0, r_hist_tof_max, folder);
		fTr1polycal = MakeH1<TH1I> ("Tr1_poly_cal", "Tof ion 1 calc", r_hist_tof_bins, 0, r_hist_tof_max, folder);
		fTr2Tr1poly = MakeH1<TH1I> ("Tr2Tr1_poly", "Tof ion 2 - Tof ion 1 w poly cond", r_hist_tof_bins/2, -1000, 10000, folder);
		fTr2Tr1polycal = MakeH1<TH1I> ("Tr2Tr1_poly_cal", "Tof ion 2 -  Tof ion 1", r_hist_tof_bins/2, -1000, 10000, folder);
		fXYr_poly_cond = MakeH2<TH2I> ("XYr_poly", "XY recoil ion with triple coincidence", r_hist_xy_bins, r_hist_xy_min, r_hist_xy_max, r_hist_xy_bins, r_hist_xy_min, r_hist_xy_max, folder, "X [mm]", "Y [mm]");
		//---- triple coincidences ----//
		folder = basefolder + "/coin/ion_ion/triple";
		fTr1_Tr2_3 = MakeH2<TH2F> ("Tr1_Tr2_3", "Tr1 Tr2 coincidence - uncorr event", "unp_ions_coinc_bins", "unp_ions_coinc_min", "unp_ions_coinc_max", "unp_ions_coinc_bins", "unp_ions_coinc_min", "unp_ions_coinc_max", folder, "ToF ion_1 [ns]", "ToF ion_2 [ns]");
		fTr12d_Tr3 = MakeH2<TH2I> ("Tr12_Tr3_coinc", "Tr1+Tr2 Tr3 coincidence", "unp_ions_coinc_sum_bins", "unp_ions_coinc_sum_min", "unp_ions_coinc_sum_max", "unp_ions_coinc_bins", "unp_ions_coinc_min", "unp_ions_coinc_max", folder, "ToF ion_2 + ion_1 [ns]", "ToF ion_3 [ns]");
		fTr13d_Tr2 = MakeH2<TH2I> ("Tr13_Tr2_coinc", "Tr1+Tr3 Tr2 coincidence", "unp_ions_coinc_sum_bins", "unp_ions_coinc_sum_min", "unp_ions_coinc_sum_max", "unp_ions_coinc_bins", "unp_ions_coinc_min", "unp_ions_coinc_max", folder, "ToF ion_3 + ion_1 [ns]", "ToF ion_2 [ns]");
		fTr23d_Tr1 = MakeH2<TH2I> ("Tr23_Tr1_coinc", "Tr2+Tr3 Tr1 coincidence", "unp_ions_coinc_sum_bins", "unp_ions_coinc_sum_min", "unp_ions_coinc_sum_max", "unp_ions_coinc_bins", "unp_ions_coinc_min", "unp_ions_coinc_max", folder, "ToF ion_2 + ion_3 [ns]", "ToF ion_2 [ns]");
		fTr1_Tr2w3 = MakeH2<TH2F> ("Tr1_Tr2-w3", "Tr1 Tr2 coincidence", "unp_ions_coinc_bins", "unp_ions_coinc_min", "unp_ions_coinc_max", "unp_ions_coinc_bins", "unp_ions_coinc_min", "unp_ions_coinc_max", folder, "ToF ion_1 [ns]", "ToF ion_2 [ns]");
		fTr1_Tr3w2 = MakeH2<TH2F> ("Tr1_Tr3-w2", "Tr1 Tr3 coincidence", "unp_ions_coinc_bins", "unp_ions_coinc_min", "unp_ions_coinc_max", "unp_ions_coinc_bins", "unp_ions_coinc_min", "unp_ions_coinc_max", folder, "ToF ion_1 [ns]", "ToF ion_2 [ns]");
		fTr2_Tr3w1 = MakeH2<TH2F> ("Tr2_Tr3-w1", "Tr2 Tr3 coincidence", "unp_ions_coinc_bins", "unp_ions_coinc_min", "unp_ions_coinc_max", "unp_ions_coinc_bins", "unp_ions_coinc_min", "unp_ions_coinc_max", folder, "ToF ion_1 [ns]", "ToF ion_2 [ns]");
		fTrdalitz = MakeH2<TH2I> ("Tr1dalitz", "Tr1 Tr2 coincidence", "unp_ions_dalitz_xbins", "unp_ions_dalitz_xmin", "unp_ions_dalitz_xmax", "unp_ions_dalitz_ybins", "unp_ions_dalitz_ymin", "unp_ions_dalitz_ymax", folder, "t1/Q", "(t3-t2)/Q*sqrt(3)");
		fTrdalitz2 = MakeH2<TH2I> ("Tr1dalitz_2", "Tr1 Tr2 coincidence", "unp_ions_dalitz2_xbins", "unp_ions_dalitz2_xmin", "unp_ions_dalitz2_xmax", "unp_ions_dalitz2_ybins", "unp_ions_dalitz2_ymin", "unp_ions_dalitz2_ymax", folder, "(t2-t1)sqrt(3)/Q", "(2t3-t1-t2)/Q");
	}

	// Histograms combing electron and recoil ion
	fTr1_Te1 = MakeH2<TH2I> ("Tr_Te1", "electron 1 ToF vs. recoil ion ToF", r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, e_hist_tof_bins/2, e_hist_tof_min, e_hist_tof_max, "Unpack/coin", "ToF recoil ion", "ToF e1" );
	fTe1Tr1_Te1 = MakeH2<TH2I> ("Te1Tr_Te1", "ToF electron 1 vs. ToF recoil ion minus electron 1", r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, e_hist_tof_bins/2, e_hist_tof_min, e_hist_tof_max, "Unpack/coin", "ToF recoil ion - ToF e1", "ToF e1");
	fTe1Tr1_Te = MakeH2<TH2I> ("Te1Tr_Te", "ToF electron 1 and 2 vs. ToF recoil minus electron 1", r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, e_hist_tof_bins/2, e_hist_tof_min, e_hist_tof_max, "Unpack/coin", "ToF recoil ion - ToF e1", "ToF electrons");
	
	// Histograms with triple coicnidences
	fXYr_triple = MakeH2<TH2I> ("XYr_triple", "XY recoil ion with triple coincidence", r_hist_xy_bins, r_hist_xy_min, r_hist_xy_max, r_hist_xy_bins, r_hist_xy_min, r_hist_xy_max, "Unpack/coin", "X [mm]", "Y [mm]");
	fXr_Tr_triple = MakeH2<TH2I> ("Xr_Tr_triple", "Xr vs. Tr with triple coincidence", r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, r_hist_xy_bins/2, r_hist_xy_min, r_hist_xy_max, "Unpack/coin", "ToF ion [ns]", "X ion [mm]");
	fYr_Tr_triple = MakeH2<TH2I> ("Yr_Tr_triple", "Yr vs. Tr with triple coincidence", r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, r_hist_xy_bins/2, r_hist_xy_min, r_hist_xy_max, "Unpack/coin", "ToF ion [ns]", "Y ion [mm]");
	fTr_triple = MakeH1<TH1I> ("Tr_triple", "Tr with triple coincidence", r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, "Unpack/coin");
	
	// other Histograms
	fOutputValid = MakeH1<TH1I>("OutputValid", "Output events set to valid", 2, 0, 2, "Unpack");
	fThreeEl_IonTOF = MakeH1<TH1I>("ThreeEl_IonTOF", "Ion TOF for 3 electrons", 1000, 0, 10000, "Unpack/coin");
	fXYr_ThreeEl = MakeH2<TH2I> ("XYr_ThreeEl", "XY recoil ion with three electrons coincidence", r_hist_xy_bins, r_hist_xy_min, r_hist_xy_max, r_hist_xy_bins, r_hist_xy_min, r_hist_xy_max, "Unpack/coin", "X [mm]", "Y [mm]");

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
	if(mNumIon>1 && mUseCoinc)
	{
		fcon_tofr = MakeWinCon("c_Tof_coinc", "recoil ion Time of Flight", 0, 50000, "Tof_r1", "Unpack/r");
		fcon_tdiffr = MakeWinCon("c_Tof_diff", "recoil ion TOF difference", 0, 10000, "Tr2Tr1diff", "Unpack/r");
		Double_t xvalues[5] = {0, 55000, 55000, 0, 0};
		Double_t yvalues[5] = {0, 0, 55000, 55000, 0};
		TCutG* cut = new TCutG ("initialcut", 5, xvalues, yvalues);
		fcon_poly_coinc = MakePolyConArray("Poly_coinc", 2, cut, "Tr1_Tr2_coinc", "Unpack/r");
	}
	

	cout << "**** TRemiUnpackProc: Created conditions" << endl;
	
	// The following line can be uncommented to execute the parameter and condition setting macro conpar_online.C
	if(mUseConparOnline)
	{
		gROOT->ProcessLine(".x conpar_online.C()");
		cout << "**** TRemiUnpackProc: conpar_online macro read!" << endl;
	}

} // end of constructor
//***********************************************************

/**
 * \brief Destructor
 */
TRemiUnpackProc::~TRemiUnpackProc()
{
	delete (fExtractedEvent);
}
//***********************************************************

//--------------------------//
// Start of event processor //
//--------------------------//

void TRemiUnpackProc::UnpackProcessor(TRemiUnpackEvent* poutevt)
{
  
	TRandom3 rnd(0),RND(0);
	Double_t rnd_alpha, rnd_ker;
	Int_t i, j;
	Double_t Tr3sum, Tr3sum2, Tr0;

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
	
	if(mCondTof_e[0] && mCondTof_e[1] && mCondTof_e[2] && mCondTof_r[0])
	{
	  fThreeEl_IonTOF->Fill(mTof_r[0]);
	  fXYr_ThreeEl->Fill(mPos_r[0]->X(), mPos_r[0]->Y());
	}



	//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
	//                  Handle Coincidences and other stuff              //
	//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
		
	// Here flag for good electron (time + pos + correct ion) is set !!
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
	
	// Two ion coincidences
	if(mNumIon>1 && mUseCoinc)
	{	
		Double_t scale = fParaCoinc->ScaleUC;
		Double_t TOFplusD, TOFminusD, TOFplusS, TOFminusS;
		Double_t mean = fParaCoinc->KERmean;
		Double_t sigma = fParaCoinc->KERfwhm/2.3584;
		Double_t AMU = 1.66E-27, CHARGE = 1.602E-19;
		rnd_alpha = (((Double_t)rnd.Rndm())-.5)*2; 
		rnd_ker = ((Double_t)RND.Gaus(mean,sigma));
		TOFplusD = (2*.04*TMath::Sqrt(2*40.*AMU/(2*CHARGE*64.6))+.04*TMath::Sqrt(40.*AMU*rnd_ker*CHARGE)*rnd_alpha/(2*CHARGE*64.6))/1E-9;
		TOFminusD = (2*.04*TMath::Sqrt(2*40.*AMU/(2*CHARGE*64.6))-.04*TMath::Sqrt(40.*AMU*rnd_ker*CHARGE)*rnd_alpha/(2*CHARGE*64.6))/1E-9;
		TOFplusS = (2*.04*TMath::Sqrt(2*40.*AMU/(CHARGE*64.6))+.04*TMath::Sqrt(40.*AMU*rnd_ker*CHARGE)*rnd_alpha/(CHARGE*64.6))/1E-9;
		TOFminusS = (2*.04*TMath::Sqrt(2*40.*AMU/(CHARGE*64.6))-.04*TMath::Sqrt(40.*AMU*rnd_ker*CHARGE)*rnd_alpha/(CHARGE*64.6))/1E-9;
		fTr1polycal->Fill(TOFplusD);
		fTr1polycal->Fill(TOFminusD);
		fTr2Tr1polycal->Fill(TOFplusS-TOFminusD);
		fTr2Tr1polycal->Fill(TOFminusS-TOFplusD);
		if(mCondTof_r[0] && mCondTof_r[1])
		{
			fTr1_Tr2->Fill(mTof_r[0], mTof_r[1]);
			fTr1_Tr2_3->Fill(mTof_r[0], mTof_r[1]);
			if(mTof_prev[0]<mTof_r[0]) fTr1_Tr2_3->Fill(mTof_prev[0], mTof_r[0],scale);
				else fTr1_Tr2_3->Fill(mTof_r[0], mTof_prev[0],scale);
			if(fcon_tdiffr->Test(mTof_r[1]-mTof_r[0]))
				fTr1_Tr2_ctd->Fill(mTof_r[0], mTof_r[1]);
			if(mCondTof_r[2])
			{
				Tr0 = fParaCoinc->TOF0;
				Tr3sum = mTof_r[0] + mTof_r[1] + mTof_r[2];
				Tr3sum2 = (mTof_r[0]-Tr0)*(mTof_r[0]-Tr0) + (mTof_r[1]-Tr0)*(mTof_r[1]-Tr0) + (mTof_r[2]-Tr0)*(mTof_r[2]-Tr0);
				fTr12d_Tr3->Fill(mTof_r[1]+mTof_r[0], mTof_r[2]);
				fTr13d_Tr2->Fill(mTof_r[2]+mTof_r[0], mTof_r[1]);
				fTr23d_Tr1->Fill(mTof_r[1]+mTof_r[2], mTof_r[0]);
				fTr1_Tr2w3->Fill(mTof_r[0], mTof_r[1]);
				if(mTof_prev[0]<mTof_r[0]) fTr1_Tr2w3->Fill(mTof_prev[0], mTof_r[0],scale);
					else fTr1_Tr2w3->Fill(mTof_r[0], mTof_prev[0],scale);
				fTr1_Tr3w2->Fill(mTof_r[0], mTof_r[2]);
				if(mTof_prev[0]<mTof_r[0]) fTr1_Tr3w2->Fill(mTof_prev[0], mTof_r[0],scale);
					else fTr1_Tr3w2->Fill(mTof_r[0], mTof_prev[0],scale);
				fTr2_Tr3w1->Fill(mTof_r[1], mTof_r[2]);
				if(mTof_prev[1]<mTof_r[1]) fTr2_Tr3w1->Fill(mTof_prev[1], mTof_r[1],scale);
					else fTr2_Tr3w1->Fill(mTof_r[1], mTof_prev[1],scale);
				mTof_dump = mTof_r;
				random_shuffle (mTof_dump.begin(),mTof_dump.end());
				fTrdalitz->Fill((2*mTof_r[1]*mTof_r[1] + mTof_r[0]*mTof_r[0])/Tr3sum2/TMath::Sqrt(3) , mTof_r[0]*mTof_r[0]/Tr3sum2);
				fTrdalitz2->Fill((mTof_dump[0]-mTof_dump[1])*TMath::Sqrt(3)/Tr3sum, (2*mTof_dump[2]-mTof_dump[0]-mTof_dump[1])/Tr3sum);
			}
			fTr2Tr1->Fill(mTof_r[1]-mTof_r[0]);
			fTr2Tr1sum->Fill(mTof_r[1]+mTof_r[0]);
		}
		if( fcon_poly_coinc->At(0)->Test(mTof_r[0], mTof_r[1]) || fcon_poly_coinc->At(1)->Test(mTof_r[0], mTof_r[1]))
		{
			fXYr_poly_cond->Fill(mPos_r[0]->X(), mPos_r[0]->Y());
			fTr1poly->Fill(mTof_r[0]);
			fTr2Tr1poly->Fill(mTof_r[1]-mTof_r[0]);
		}
		if(mCondTof_r[0])
			mTof_prev[0] = mTof_r[0];
		if(mCondTof_r[1])
			mTof_prev[1] = mTof_r[1];
		if(mCondTof_r[2])
			mTof_prev[2] = mTof_r[2];
	}
	
	
	// Fill Histograms to relate electron and ion time of flights
	if (mFlagGood_e[0])
	{
		fTr1_Te1->Fill(mTof_r[0], mTof_e[0]);
		fTe1Tr1_Te1->Fill(mTof_r[0] - mTof_e[0], mTof_e[0]);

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
	}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                  write data to output event                       //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
	Bool_t valid=kTRUE;
	
	for (i=0; i<mNumElec; i++)
	{
		valid *= mFlagGood_e[i];
	}
	if(mUseCoinc)
	{
		valid *= (fcon_poly_coinc->At(0)->Test(mTof_r[0], mTof_r[1]) || fcon_poly_coinc->At(1)->Test(mTof_r[0], mTof_r[1]));
	}
	
	if (valid && mCondPos_r[0] && mCondTof_r[0])  // only write true coincidences to event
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
		// validity of current event
		poutevt->SetValid(kTRUE);
		fOutputValid->Fill(1);
	}else{
		poutevt->SetValid(kFALSE);
		fOutputValid->Fill(0);
	}
	
//	delete fFunction;
  return;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------
