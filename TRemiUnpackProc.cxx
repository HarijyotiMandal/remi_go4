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
 * \brief Principal constructor, used in TRemiUnpackFact()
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



	mAdcChanPhaseX = UnpackConf->read ("unp_phase_adc_x", 0);
	mAdcChanPhaseY = UnpackConf->read ("unp_phase_adc_y", 1);
	mAdcChanDelay = UnpackConf->read ("unp_Delay", 2);


	//------------------------//
	// Creation of parameters //
	//------------------------//

	fParaUnpack = MakeParam<TRemiUnpackParameter>(parname_global, basefolder);

	fParaIon = MakeParam<TRemiDelaylineParameter>("Par i delayline", "Unpack/i");


	//--------------------------------//
	// Initialise objects and vectors //
	//--------------------------------//

	fExtractor = new TRemiUnpackProcExtract (UnpackConf);
	fExtractedEvent = new TRemiExtracted (UnpackConf);

	if (mNumElec>0)
	{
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

		// Electron vectors
		mPos_e = std::vector<TRemiXY*> (mNumElec);
		for (j=0; j<mNumElec; j++)
			mPos_e[j] = new TRemiXY (kFALSE);
		mTof_e = std::vector<Double_t> (mNumElec);
		mCondPos_e = std::vector<Bool_t> (mNumElec);
		mCondTof_e = std::vector<Bool_t> (mNumElec);
		mFlagGood_e = std::vector<Bool_t> (mNumElec);
	}

	if (mNumIon>0)
	{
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

		// Recoil ion vectors
		mPos_r = std::vector<TRemiXY*> (mNumIon);
		for (j=0; j<mNumIon; j++)
			mPos_r[j] = new TRemiXY (kFALSE);
		mTof_r = std::vector<Double_t> (mNumIon);
		mCondPos_r = std::vector<Bool_t> (mNumIon);
		mCondTof_r = std::vector<Bool_t> (mNumIon);
	}

	// ------------------------//
	// Creation of histograms  //
	// ------------------------//
	// Here special histograms for the unpack step can be created
	// This is not necessary if Fill & Go is used for all histograms filled here

	// ---- histograms for the electrons ----- //
	fXYe_cti = std::vector<TH2I*> (mNumElec);
	fRadTofe_cti = std::vector<TH2I*> (mNumElec);
	fTofe_cti = std::vector<TH1I*> (mNumElec);
	for(j = 0; j<mNumElec; j++)  // loop through all electron hits
	{
		folder = basefolder + "/" + e_shortname + (j+1) + "/c_tof_i1"; // make a folder for each electron

		hname = "XY"; hname = hname + e_shortname + (j+1) + "_ct" + r_shortname;
		htitle = e_longname + " position hit " + (j+1) + " with ion Tof condition";
		fXYe_cti[j] = MakeH2<TH2I> (hname, htitle, e_hist_xy_bins, e_hist_xy_min, e_hist_xy_max, e_hist_xy_bins, e_hist_xy_min, e_hist_xy_max, folder, "X [mm]", "Y [mm]");

		hname = "Rad_Tof_" + e_shortname + (j+1);
		htitle = e_longname + " radius vs. TOF hit " + (j+1);
		fRadTofe_cti[j] = MakeH2<TH2I> (hname, htitle, e_hist_tof_bins/2, e_hist_tof_min, e_hist_tof_max, e_hist_xy_bins/2, 0, e_hist_xy_max, folder, "TOF [ns]", "Radius [mm]");

		hname = "Tof"; hname = hname + e_shortname + (j+1) + "_ct" + r_shortname;
		htitle = e_longname + " time-of-flight hit " + (j+1) + " with ion Tof condition";
		fTofe_cti[j] = MakeH1<TH1I> (hname, htitle, e_hist_tof_bins, e_hist_tof_min, e_hist_tof_max, folder);


	}



	// other Histograms
	fOutputValid = MakeH1<TH1I>("OutputValid", "Output events set to valid", 2, 0, 2, "Unpack");

	cout << "**** TRemiUnpackProc: Created histograms" << endl;


	//---------------------//
	// Create conditions   //
	//---------------------//


	cout << "**** TRemiUnpackProc: Created conditions" << endl;

// The following line can be uncommented to execute the parameter and condition setting macro conpar_online.C
	gROOT->ProcessLine(".x conpar_online.C()");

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
	if (mNumElec>0)
	{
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
	}

	//--------------------------//
	// Get information for ions //
	//--------------------------//

	if (mNumIon>0)
	{
		fRecoil->SetInput(fExtractedEvent);

		// Time of flight
		fRecoil->CalculateTof();
		mTof_r = fRecoil->GetTof();
		fRecoil->FillTofHistograms();
		fRecoil->TestTofCond();
		mCondTof_r = fRecoil->GetCondTof();

		// Position
		fRecoil->CalculatePosition();
		fRecoil->FillPosHistograms();
		mPos_r = fRecoil->GetPosition();
		mCondPos_r = fRecoil->GetCondPos();
	}

	//-----------------------------------------------------------------//
	// NOTE: Here one can start playing around and fill new histograms //
	//-----------------------------------------------------------------//


	// CE-Phase information
	FillTo2DHist( fExtractedEvent->ADC[mAdcChanPhaseX], fExtractedEvent->ADC[mAdcChanPhaseY], "PhasePotato", "Phase potato plot for CE-phase determination", "unp_hist_raw_adc_bins", "unp_hist_raw_adc_min", "unp_hist_raw_adc_max", "unp_ions_hist_tof_bins_less", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max", "Unpack/phase", "Phase X", "Phase Y");

	// Ion-Ion coincidence
	FillTo2DHist( mTof_r[0], mTof_r[1], "IonIon12", "ToF first hit vs. Tof second hit", "unp_ions_hist_tof_bins_less", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max", "unp_ions_hist_tof_bins_less", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max", "Unpack/coinc", "ToF first hit [ns]", "Tof second hit [ns]");

//delay vs tof
	FillTo1DHist( fExtractedEvent->ADC[mAdcChanDelay], "delay", "delay", "unp_Delay_bins", "unp_Delay_min", "unp_Delay_max", "Unpack/Delay", "Delay");


	TRemiXY mPos_shifted (kTRUE);

	// Adding hits together for position picture
	for (i=0; i<mNumIon; i++)
	{
		FillTo1DHist(mTof_r[i], "ToF_i_added", "ToF sum over all hits", "unp_ions_hist_tof_bins", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max", "Unpack/isum", "ToF[ns]");

//delay vs tof

	FillTo2DHist( fExtractedEvent->ADC[mAdcChanDelay], mTof_r[i], "delay vs. tof", "delay vs. tof",  "unp_Delay_bins", "unp_Delay_min", "unp_Delay_max", "unp_ions_hist_tof_bins_less", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max", "Unpack/Delay", "Delay", "Tof first hit [ns]");


//position added

		if ((mCondTof_r[i]) && (mPos_r[i]->Enabled()) )
		{
			FillTo2DHist( mPos_r[i]->X(), mPos_r[i]->Y(), "XY_i_added", "Position picture with time sum condition summed over all hits", "unp_ions_hist_xy_bins", "unp_ions_hist_xy_min", "unp_ions_hist_xy_max", "unp_ions_hist_xy_bins", "unp_ions_hist_xy_min", "unp_ions_hist_xy_max", "Unpack/isum", "X [mm]", "Y [mm]");

			mPos_shifted.SetXY(mPos_r[i]->X()-fParaIon->xo[0], mPos_r[i]->Y()-fParaIon->yo[0]);
			FillTo2DHist( mPos_shifted.Length(), mPos_shifted.Phi(), "R_Theta", "Radius of incidence vs. Angle", "unp_ions_hist_r_bins", "unp_ions_hist_r_min", "unp_ions_hist_r_max", "unp_ions_hist_theta_bins", "unp_ions_hist_theta_min", "unp_ions_hist_theta_max", "Unpack/isum", "R [mm]", "Theta [deg]");
		}
	}

	// Histogram showing Tof of first ion vs. Tof of first electrons

	FillTo2DHist(mTof_r[0], mTof_e[0], "Tof_i1_e1", "Tof electron 1 vs Tof ion 1", "unp_ions_hist_tof_bins", "unp_ions_hist_tof_min", "unp_ions_hist_tof_max", "unp_electrons_hist_tof_bins", "unp_electrons_hist_tof_min", "unp_electrons_hist_tof_max", "Unpack/coinc", "Tof ion 1 [ns]", "Tof electron 1 [ns]");


	//----------------------------------------------------------------------//
	// Fill histograms for "good" electrons, with the following conditions: //
	//   - Electron Tof condition must be fulfilled                         //
	//   - Electron position must exist                                     //
	//   - Ion Tof condition must be fulfilled                              //
	//----------------------------------------------------------------------//

	for (i=0; i<mNumElec; i++)
	{
		if ( (mCondTof_e[i]) && (mPos_e[i]->Enabled()) && (mCondTof_r[0]) )
		{
			fXYe_cti[i]->Fill(mPos_e[i]->X(), mPos_e[i]->Y());
			fTofe_cti[i]->Fill(mTof_e[i]);
			fRadTofe_cti[i]->Fill(mTof_e[i], mPos_e[i]->Length());
		}
	}



//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                  write data to output event                       //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

	// Here set condition for event to be transferred to next step
	// Current setting is: First electron must be "good" (see above) and first Ion must fulfill a certain time-of-flight window (this selects a certain specie)
	if ((mPos_r[0]->Enabled()) && ( mCondTof_r[0] ))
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
