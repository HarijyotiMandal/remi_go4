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


#include "TClass.h"

#include "TRandom3.h"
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
	TString basefolder = "Unpack", folder, hname, htitle, cname, ctitle, fieldname, basename, paraname;


	//-----------------------------------//
	// Read information from config file //
	//-----------------------------------//

	ConfigFile *UnpackConf = new ConfigFile("Unpack.conf");
	basename = "unp_";

	mNumIon = UnpackConf->read ("num_ions", 1);
	mNumElec = UnpackConf->read ("num_electrons", 1);

	mDetIon = UnpackConf->read<TString> ("unp_ions_dettype", "wedgeandstrip");
	mDetElec = UnpackConf->read<TString> ("unp_electrons_dettype", "delayline");

	Bool_t use_conpar_online = UnpackConf->read ("read_conpar_online", false);
	
	TString parname_global = UnpackConf->read<std::string> ("unp_parname_global", "Par unpack global");
	TString condname_tstart = UnpackConf->read<std::string> ("unp_condname_tdc", "c_tstart");

	TString e_shortname = UnpackConf->read<TString> ("unp_electrons_shortname", "e");
	TString e_longname = UnpackConf->read<std::string> ("unp_electrons_longname", "Electron");

	TString r_shortname = UnpackConf->read<TString> ("unp_ions_shortname", "r");
	TString r_longname = UnpackConf->read<std::string> ("unp_ions_longname", "Recoil ion");

	Double_t r_hist_tof_min = UnpackConf->read ("unp_ions_hist_tof_min", 0.);
	Double_t r_hist_tof_max = UnpackConf->read ("unp_ions_hist_tof_max", 200.);
	Int_t r_hist_tof_bins = UnpackConf->read ("unp_ions_hist_tof_bins", 1000);
	
	Double_t e_hist_tof_min = UnpackConf->read ("unp_electrons_hist_tof_min", 0.);
	Double_t e_hist_tof_max = UnpackConf->read ("unp_electrons_hist_tof_max", 200.);
	Int_t e_hist_tof_bins = UnpackConf->read ("unp_electrons_hist_tof_bins", 1000);

	fieldname = basename + "electrons_hist_zoom_tof_half_range";
	Double_t e_hist_zoom_tof_min = -1*UnpackConf->read (fieldname.Data(), 0.);
	Double_t e_hist_zoom_tof_max = UnpackConf->read (fieldname.Data(), 1000.);
	fieldname = basename + "ions_hist_zoom_tof_half_range";
	Double_t r_hist_zoom_tof_min = -1*UnpackConf->read (fieldname.Data(), 0.);
	Double_t r_hist_zoom_tof_max = UnpackConf->read (fieldname.Data(), 1000.);
	fieldname = basename + "electrons_hist_zoom_tof_bins";
	Int_t e_hist_zoom_tof_bins = UnpackConf->read (fieldname.Data(), 1000);
	fieldname = basename + "ions_hist_zoom_tof_bins";
	Int_t r_hist_zoom_tof_bins = UnpackConf->read (fieldname.Data(), 1000);
	
	Double_t e_hist_xy_min = UnpackConf->read ("unp_electrons_hist_xy_min", -50.);
	Double_t e_hist_xy_max = UnpackConf->read ("unp_electrons_hist_xy_max", 50.);
	Int_t e_hist_xy_bins = UnpackConf->read ("unp_electrons_hist_xy_bins", 100);

	mUseTac = UnpackConf->read ("unp_ions_use_tac", false);

	adc_chan_opticaldelay = UnpackConf->read("adc_chan_opticaldelay",1);    
	adc_chan_opticaldelay_ref1 = UnpackConf->read("adc_chan_opticaldelay_ref1",1);   
	adc_chan_opticaldelay_ref2 = UnpackConf->read("adc_chan_opticaldelay_ref2",2);
	adc_chan_opticaldelay_ref3 = UnpackConf->read("adc_chan_opticaldelay_ref3",3);
	adc_chan_opticaldelay_ref4 = UnpackConf->read("adc_chan_opticaldelay_ref4",4);   
	adc_chan_opticaldelay_ref5 = UnpackConf->read("adc_chan_opticaldelay_ref5",5);
	adc_chan_opticaldelay_ref6 = UnpackConf->read("adc_chan_opticaldelay_ref6",6);
	adc_chan_opticaldelay_ref7 = UnpackConf->read("adc_chan_opticaldelay_ref7",7);   
	adc_chan_opticaldelay_ref8 = UnpackConf->read("adc_chan_opticaldelay_ref8",8);
	adc_chan_opticaldelay_ref9 = UnpackConf->read("adc_chan_opticaldelay_ref9",9);
	adc_chan_opticaldelay_ref10 = UnpackConf->read("adc_chan_opticaldelay_ref10",10);   
	adc_chan_opticaldelay_ref11 = UnpackConf->read("adc_chan_opticaldelay_ref11",11);
	adc_chan_opticaldelay_ref12 = UnpackConf->read("adc_chan_opticaldelay_ref12",12);

	fieldname = "unp_hist_raw_adc_min";
	Int_t unp_hist_raw_adc_min = UnpackConf->read(fieldname.Data(), 0);	
	fieldname = "unp_hist_raw_adc_max";
	Int_t unp_hist_raw_adc_max = UnpackConf->read(fieldname.Data(), 4095); 	
	fieldname = "unp_hist_raw_adc_bins";
	Int_t unp_hist_raw_adc_bins = UnpackConf->read(fieldname.Data(), 4096); 	


	cout << "**** TRemiUnpackProc: Read information from Config File" << endl;
	

	//------------------------//
	// Creation of parameters //
	//------------------------//

	fParaGlobal = MakeParam<TRemiUnpackParameter>(parname_global, basefolder);

//KS 17.04.2011
	folder = basefolder + "/" + e_shortname + "/" + "DelayDep";
	paraname = "Par "; paraname = paraname + e_shortname + " tof-delay related";
	fParaTofRel_delay_e = MakeParam<TRemiTofRelatedParameter>(paraname, folder);

	folder = basefolder + "/" + r_shortname + "/" + "DelayDep";
	paraname = "Par "; paraname = paraname + r_shortname + " tof-delay related";
	fParaTofRel_delay_r = MakeParam<TRemiTofRelatedParameter>(paraname, folder);
//end

	cout << "**** TRemiUnpackProc: Created Parameter" << endl;
	

	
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
		mPos_r = std::vector<TRemiXY> (mNumIon);
		for (j=0; j<mNumIon; j++)
			mPos_r[j] = TRemiXY (kFALSE);
		mTof_r = std::vector<Double_t> (mNumIon);
		mCondPos_r = std::vector<Bool_t> (mNumIon);
		mCondTof_r = std::vector<Bool_t> (mNumIon);
	}
	cout << "**** TRemiUnpackProc: Created ion objects" << endl;
	

	// ------------------------//
	// Creation of histograms  //
	// ------------------------//
	// Here special histograms for the unpack step can be created
	// This is not necessary if Fill & Go is used for all histograms filled here
	
	
	// ----- histograms for ADC ------ //
	
	///////////// DELAY HISTOGRAM AND ITS CONDITION ///////////////////////////////////////////////////////////////////////////////////////////////////
	folder = basefolder + "/DelayDep/ADC";
	hname = (TString)"ADC_Delay";
	htitle = (TString)"Counts vs. ADC";
 	fADC_delay = MakeH1<TH1I> (hname, htitle, unp_hist_raw_adc_bins, unp_hist_raw_adc_min, unp_hist_raw_adc_max, folder, "Delay [bins]", "Counts");
	
 	folder = basefolder + "/ADC";
	cname = "c_ADC_Delay";
	ctitle = "Counts vs. Delay Condition";
	hname = (TString)"ADC_Delay";
	fcon_ADC_delay	= MakeWinCon(cname, ctitle, (Double_t)unp_hist_raw_adc_min, (Double_t)unp_hist_raw_adc_max, hname, folder);
	
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	
	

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
// KS 16.05.2011
        fTof_delay_e = std::vector<TH2I*> (mNumElec);
        for (j=0; j<mNumElec; j++)
        {
                folder = basefolder + "/" + "DelayDep" + "/" + e_shortname + (j+1);
                hname = "Tof_delay_" + e_shortname + (j+1);
                htitle = e_longname + " time-of-flight vs optical Delay " + (j+1);
                fTof_delay_e[j] = MakeH2<TH2I> (hname, htitle, unp_hist_raw_adc_bins, unp_hist_raw_adc_min, unp_hist_raw_adc_max, e_hist_tof_bins, e_hist_tof_min, e_hist_tof_max, folder, "delay [bits]", "[ns]");
        }

        fZoomTof_delay_e = std::vector<TH2I*> (mNumElec);
        for (j=0; j<mNumElec; j++)
        {
                folder = basefolder + "/" + "DelayDep" + "/" + e_shortname + (j+1);
                hname = "ZoomTof_delay_" + e_shortname + (j+1);
                htitle = e_longname + " zoomed time-of-flight vs optical Delay " + (j+1);
                fZoomTof_delay_e[j] = MakeH2<TH2I> (hname, htitle, unp_hist_raw_adc_bins, unp_hist_raw_adc_min, unp_hist_raw_adc_max, e_hist_zoom_tof_bins, e_hist_zoom_tof_min, e_hist_zoom_tof_max, folder, "delay [bits]", "[ns]");
        }
// end
	if(mNumElec > 0)				// Added to treat case mNumElec = 0. A.F. 30.05.11
	{
	  //---- Histograms for the recoil ion ----//
	  fXYr_e = std::vector<TH2I*> (mNumIon);
	  for (j=0; j<mNumIon; j++) // loop through all ion hits
	  {
		  folder = basefolder + "/" + r_shortname + (j+1); // make a folder for each ion
		  
		  hname = "XY"; hname = hname + r_shortname + (j+1) + "_ct" + e_shortname;
		  htitle = r_longname + " position with " + e_longname + " time-of-flight condition";
		  fXYr_e[j] = MakeH2<TH2I> (hname, htitle, "unp_ions_hist_xy_bins", "unp_ions_hist_xy_min", "unp_ions_hist_xy_max", "unp_ions_hist_xy_bins", "unp_ions_hist_xy_min", "unp_ions_hist_xy_max", folder);
	  }
	}


        fTof_delay_r = std::vector<TH2I*> (mNumIon);
        for (j=0; j<mNumIon; j++)
        {
                folder = basefolder + "/" + "DelayDep" + "/" + r_shortname + (j+1);
                hname = "Tof_delay_" + r_shortname + (j+1);
                htitle = r_longname + " time-of-flight vs optical Delay " + (j+1);
                fTof_delay_r[j] = MakeH2<TH2I> (hname, htitle, unp_hist_raw_adc_bins, unp_hist_raw_adc_min, unp_hist_raw_adc_max, r_hist_tof_bins, r_hist_tof_min, r_hist_tof_max, folder, "delay [bits]", "[ns]");
        }

        fZoomTof_delay_r = std::vector<TH2I*> (mNumIon);
        for (j=0; j<mNumIon; j++)
        {
                folder = basefolder + "/" + "DelayDep" + "/" + r_shortname + (j+1);
                hname = "ZoomTof_delay_" + r_shortname + (j+1);
                htitle = r_longname + " zoomed time-of-flight vs optical Delay " + (j+1);
                fZoomTof_delay_r[j] = MakeH2<TH2I> (hname, htitle, unp_hist_raw_adc_bins, unp_hist_raw_adc_min, unp_hist_raw_adc_max, r_hist_zoom_tof_bins, r_hist_zoom_tof_min, r_hist_zoom_tof_max, folder, "delay [bits]", "[ns]");
        }


	if(mNumElec > 0)	// If mNumElec = 0, these plots have to be emty anyway. A.F. 31.05.11
	{
	  // Histograms combing electron and recoil ion
	  hname = "T"; hname = hname + r_shortname + "1_T" + e_shortname + "1";
	  htitle = "ToF "; htitle = htitle + e_longname + "1 vs. ToF " + r_longname + "1";
	  fTr1_Te1 = MakeH2<TH2I> (hname, htitle, r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, e_hist_tof_bins/2, e_hist_tof_min, e_hist_tof_max, "Unpack/coin", "ToF recoil ion [ns]", "ToF e1 [ns]" );
	}

	if(mNumElec > 1)	// Added to resolve problems with mNumElec = 0; Sperl & A.F. 31.05.11
	{
	  hname = "T"; hname = hname + r_shortname + "1_T" + e_shortname + "2";
	  htitle = "ToF "; htitle = htitle + e_longname + "1 vs. ToF " + r_longname + "2";
	  fTr1_Te2 = MakeH2<TH2I> (hname, htitle, r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, e_hist_tof_bins/2, e_hist_tof_min, e_hist_tof_max, "Unpack/coin", "ToF recoil ion [ns]", "ToF e2 [ns]");
	}

	// Histograms combining different hits of the same particle
	if(mNumIon > 1)
	{
	  hname = "T"; hname = hname + r_shortname + "1_T" + r_shortname + "2";
	  htitle = "ToF "; htitle = htitle + r_longname + "2 vs. ToF " + r_longname + "1";
	  fTr1_Tr2 = MakeH2<TH2I> (hname, htitle, r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, r_hist_tof_bins/2, r_hist_tof_min, r_hist_tof_max, "Unpack/coin", "ToF ion #1 [ns]", "ToF ion #2 [ns]");
	}	
	
	
	
	// other Histograms
	fOutputValid = MakeH1<TH1I>("OutputValid", "Output events set to valid", 2, 0, 2, "Unpack");

	cout << "**** TRemiUnpackProc: Created histograms" << endl;





	//------------------------//
	// Creation of conditions //
	//------------------------//
	
	fcon_rade = std::vector<TGo4WinCond*> (mNumElec);
	for (j=0; j<mNumElec; j++) // loop over electron hits
	{
		// Electron radius conditions
		cname = "c_Rad_" + e_shortname + (j+1);
		ctitle = "Condition on " + e_longname + " " + (j+1) + " radius";
		hname = "Rad_" + e_shortname + (j+1);
		folder = basefolder + "/" + e_shortname + "/" + (j+1);
		fcon_rade[j]= MakeWinCon(cname, ctitle, 0, e_hist_xy_max, hname, folder);
	}
	
	
	if(mNumIon > 1)
	{
	  
	  folder = basefolder + "/coin";
	  TString cname = "Poly_"; cname = cname + "ToFr1_ToFr2";
	  TString ctitle = "Polygon condition for "; ctitle = ctitle + r_longname + "2 vs. ToF " + r_longname + "1";
	  Double_t xvalues[5] = {-r_hist_tof_min, -r_hist_tof_min, r_hist_tof_max, r_hist_tof_max, -r_hist_tof_min};
	  Double_t yvalues[5] = {-r_hist_tof_min, r_hist_tof_max, r_hist_tof_max, -r_hist_tof_min, -r_hist_tof_min};
	  TString hname = "T" + r_shortname + "1_T" + r_shortname + "2";
	  fcon_Tr1_Tr2 = MakePolyCon(cname, ctitle, 5, xvalues, yvalues, hname, folder);
	}
	
	cout << "**** TRemiUnpackProc: Created conditions" << endl;
	
	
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
	poutevt = dynamic_cast<TRemiUnpackEvent*> (dest);

	// Read input from MBS
	fInput = (TGo4MbsEvent* ) GetInputEvent();

	// Extract MBS data into arrays for TDC and ADC
	fExtractor->Extract(fInput, fExtractedEvent);

	//-------------------------------//
	// Get information for electrons //
	//-------------------------------//
	if(mNumElec > 0)			// Added to resolve issues using mNumElec = 0. Sperl & A.F. 31.05.11
	{
	  fElectron->SetInput(fExtractedEvent);

	  // Time of flight
	  fElectron->CalculateTof();
	  fElectron->FillTofHistograms();
	  fElectron->TestTofCond();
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

	// Time of flight
	fRecoil->SetInput(fExtractedEvent);
	fRecoil->CalculateTof();
	fRecoil->GetTof(mTof_r);

	// Calculate ToF via TAC if necessary
	if (mUseTac && (mNumElec > 0))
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
		
		// Fill electron position and tof spectrum with Ion ToF condition
		if (mCondTof_r[0])
		{
			fXYe_ctr[i]->Fill(mPos_e[i].X(), mPos_e[i].Y());
			fTofe_ctr[i]->Fill(mTof_e[i]);
		}
		
	}

	// Fill ion position spectra with electron Tof condition
	if(mNumElec > 0)                     // Added to prevent segmentation fault if mNumElec = 0. Sperl & A.F. 31.05.11
	{
		for (i=0; i<mNumIon; i++)
			if (mCondTof_e[0])
				fXYr_e[i]->Fill(mPos_r[i].X(), mPos_r[i].Y());
	}

	// Fill Histograms to relate electron and ion time of flights
	
	if(mNumElec > 0)	// Added to resolve problems with mNumElec = 0; Sperl & A.F. 31.05.11
	{
	  if (mFlagGood_e[0])	
		  fTr1_Te1->Fill(mTof_r[0], mTof_e[0]);
	}
	
	if(mNumElec > 1)
	{
	  if(mFlagGood_e[1])	
		  fTr1_Te2->Fill(mTof_r[0], mTof_e[1]);
	}
	
	// Fill Histograms to relate ion2 and ion1 time of flights	
	if(mNumIon > 1)
	{		
	  fTr1_Tr2->Fill(mTof_r[0], mTof_r[1]);
	}	
		

		
		
		

	//-----------------------------------------------------------------//
	// NOTE: Here one can start playing around and fill new histograms //
	//-----------------------------------------------------------------//

	
	
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                  write data to output event                       //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

	Bool_t valid=kTRUE;
	TRandom3 randomizer(0);
	
	// Here set condition for event to be transferred to next step
	// Current setting is: 
	// - Positions for the first electron and first ion have to be enabled
	// - Time of flight and position conditions for all electron and ion hits have to fulfilled. 
	// - Radius conditions for all electron hits have to be fulfilled
	for (i=0; i<mNumElec; i++)
	{
		valid *= mCondTof_e[i];
		valid *= mCondPos_e[i];
		valid *= fcon_rade[i]->Test(mPos_e[i].R());
		valid *= mPos_e[i].Enabled(); 	// insertion by sperl / fischer 19.6.2011
	}
	for (j=0; j<mNumIon; j++)
	{
		valid *= mCondTof_r[j];
		valid *= mCondPos_r[j];
		valid *= mPos_r[j].Enabled(); 	// insertion by sperl / fischer 19.6.2011
	}
	
	if (mNumIon==2)
		valid *= fcon_Tr1_Tr2->Test(mTof_r[0], mTof_r[1]);
	
	if (valid)
	{

		for(i=0; i<mNumElec; i++)
		{
			poutevt->fiFlage[i] = mPos_e[i].Enabled();
			poutevt->fiXe[i] = mPos_e[i].X();
			poutevt->fiYe[i] = mPos_e[i].Y();
			poutevt->fiTe[i] = mTof_e[i];
		}
		for(j=0; j<mNumIon; j++)
		{
			poutevt->fiFlagr[j] = mPos_r[j].Enabled();
			poutevt->fiXr[j] = mPos_r[j].X();
			poutevt->fiYr[j] = mPos_r[j].Y();
			poutevt->fiTr[j] = mTof_r[j];
		}
		
		poutevt->Delay = static_cast<Double_t>( fExtractedEvent->ADC[adc_chan_opticaldelay] ) + randomizer.Rndm() - 0.5 - fParaGlobal->delay_shift ;
 		poutevt->Delay_ref1 = static_cast<Double_t>( fExtractedEvent->ADC[adc_chan_opticaldelay_ref1] ) + randomizer.Rndm() - 0.5 ;
		poutevt->Delay_ref2 = static_cast<Double_t>( fExtractedEvent->ADC[adc_chan_opticaldelay_ref2] ) + randomizer.Rndm() - 0.5 ;
		poutevt->Delay_ref3 = static_cast<Double_t>( fExtractedEvent->ADC[adc_chan_opticaldelay_ref3] ) + randomizer.Rndm() - 0.5 ;
 		poutevt->Delay_ref4 = static_cast<Double_t>( fExtractedEvent->ADC[adc_chan_opticaldelay_ref4] ) + randomizer.Rndm() - 0.5 ;
		poutevt->Delay_ref5 = static_cast<Double_t>( fExtractedEvent->ADC[adc_chan_opticaldelay_ref5] ) + randomizer.Rndm() - 0.5 ;
		poutevt->Delay_ref6 = static_cast<Double_t>( fExtractedEvent->ADC[adc_chan_opticaldelay_ref6] ) + randomizer.Rndm() - 0.5 ;
 		poutevt->Delay_ref7 = static_cast<Double_t>( fExtractedEvent->ADC[adc_chan_opticaldelay_ref7] ) + randomizer.Rndm() - 0.5 ;
		poutevt->Delay_ref8 = static_cast<Double_t>( fExtractedEvent->ADC[adc_chan_opticaldelay_ref8] ) + randomizer.Rndm() - 0.5 ;
		poutevt->Delay_ref9 = static_cast<Double_t>( fExtractedEvent->ADC[adc_chan_opticaldelay_ref9] ) + randomizer.Rndm() - 0.5 ;
 		poutevt->Delay_ref10 = static_cast<Double_t>( fExtractedEvent->ADC[adc_chan_opticaldelay_ref10] ) + randomizer.Rndm() - 0.5 ;
		poutevt->Delay_ref11 = static_cast<Double_t>( fExtractedEvent->ADC[adc_chan_opticaldelay_ref11] ) + randomizer.Rndm() - 0.5 ;
		poutevt->Delay_ref12 = static_cast<Double_t>( fExtractedEvent->ADC[adc_chan_opticaldelay_ref12] ) + randomizer.Rndm() - 0.5 ;
		  
	}

// KS 16.05.2011
	Double_t Delay_for_Tof = static_cast<Double_t>( fExtractedEvent->ADC[adc_chan_opticaldelay] ) + randomizer.Rndm() - 0.5 - fParaGlobal->delay_shift ;
	for(i=0; i<mNumElec; i++)
	{
                fTof_delay_e[i]->Fill(Delay_for_Tof, mTof_e[i]);
                fZoomTof_delay_e[i]->Fill(Delay_for_Tof, mTof_e[i] - fParaTofRel_delay_e->tof_center[i]);
	}
	for(i=0; i<mNumIon; i++)
	{
		fTof_delay_r[i]->Fill(Delay_for_Tof, mTof_r[i]);
                fZoomTof_delay_r[i]->Fill(Delay_for_Tof, mTof_r[i] - fParaTofRel_delay_r->tof_center[i]);
		poutevt->fiTofIon[i] = mTof_r[i];
	}
// end
	fADC_delay->Fill(Delay_for_Tof);
	valid *= fcon_ADC_delay->Test(Delay_for_Tof);
	poutevt->SetValid(valid);
	fOutputValid->Fill(valid);

  return valid;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------
