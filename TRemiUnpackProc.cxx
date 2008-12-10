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

#include "ConfigFile.h"

#include "Riostream.h"

#include "TH1.h"
#include "TH2.h"
#include "TCutG.h"
#include "TRandom3.h"

#include "TGo4MbsEvent.h"
#include "TGo4WinCond.h"
#include "TGo4PolyCond.h"
#include "TGo4CondArray.h"

#include "TRemiUnpackProcHexAnode.h"

#include "reconstruct.h"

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
	
	mNumIon = UnpackConf->read ("num_ion", 1);
	mNumElec = UnpackConf->read ("num_elec", 1);
	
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

	
	//--------------------//
	// Initialise objects //
	//--------------------//
	fExtractor = new TRemiUnpackProcExtract (UnpackConf);
	fExtractedEvent = new TRemiExtracted (UnpackConf);
	
	// Electron detector object
	if (mDetElec == "hexanode")
	{
		TRemiUnpackProcHexAnode* ElectronHex = new TRemiUnpackProcHexAnode (UnpackConf, "electrons");
		fElectron = ElectronHex;
	}
	
	// Ion detector object
	if (mDetIon == "hexanode")
	{
		TRemiUnpackProcHexAnode* IonHex = new TRemiUnpackProcHexAnode (UnpackConf, "ions");
		fRecoil = IonHex;
	}
	

	// ------------------------//
	// Creation of histograms  //
	// ------------------------//
	// Here special histograms for the unpack step can be created
	
	// ---- histograms for the electrons ----- //
	for(j = 0; j<mNumElec; j++)  // loop through all electron hits
	{
		folder = basefolder + "/" + e_shortname + (j+1); // make a folder for each electron
		
		hname = "Rad_Tof_%1d" + e_shortname + (j+1); 
		htitle = e_longname + " radius vs. TOF hit " + (j+1);
		fRadet[j] = MakeH2<TH2I> (hname, htitle, e_hist_tof_bins/2, e_hist_tof_min, e_hist_tof_max, e_hist_xy_bins/2, 0, e_hist_xy_max, folder, "TOF [ns]", "Radius [mm]");
		
		hname = "Rad_e" + (j+1); 
		htitle = e_longname + " radius hit " + (j+1);
		fRade[j] = MakeH1<TH1I> (hname, htitle, e_hist_xy_bins, 0, e_hist_xy_max, folder);
		
		hname = "xy_center_" + e_shortname +(j+1); 
		htitle = "Checking " + e_longname + " hit " + (j+1) + " center, radius condition applies";
		fXye_check_c[j] = MakeH2<TH2I> (hname , htitle , 1, -3, 3, 1, -3, 3, folder);
		
		hname = "Phixy_" + e_shortname + (j+1); 
		htitle = "Azimuthal angle " + e_longname + " hit " + (j+1) +", radius condition applies";
		fPhixy_e[j] = MakeH1<TH1I> (hname, htitle, e_hist_phi_bins, e_hist_phi_min, e_hist_phi_max, folder);
	}

	// Histograms to check behaviour of the delay line anode for electrons
	folder = basefolder + "/e_check";
	fDuDt = MakeH2<TH2I> ("DuDt", "Coordinate Difference vs ToF Difference", e_hist_tof_bins/2, e_hist_tof_min, e_hist_tof_max, e_hist_xy_bins, 2*e_hist_xy_min, 2*e_hist_xy_max, "Unpack/e_check", "ToF e2 - Tof e1 [ns]", "U e2 - U e1 [mm]");
	fDvDt = MakeH2<TH2I> ("DvDt", "Coordinate Difference vs ToF Difference", e_hist_tof_bins/2, e_hist_tof_min, e_hist_tof_max, e_hist_xy_bins, 2*e_hist_xy_min, 2*e_hist_xy_max, "Unpack/e_check", "ToF e2 - Tof e1 [ns]", "V e2 - V e1 [mm]");
	fDwDt = MakeH2<TH2I> ("DwDt", "Coordinate Difference vs ToF Difference", e_hist_tof_bins/2, e_hist_tof_min, e_hist_tof_max, e_hist_xy_bins, 2*e_hist_xy_min, 2*e_hist_xy_max, "Unpack/e_check", "ToF e2 - Tof e1 [ns]", "W e2 - W e1 [mm]");

//---- Histograms for the recoil ion ----//
	
	if (mUseTac)
		fTr_TAC = MakeH2<TH2I> ("Tof_Tac_r", "Tof vs. TAC for the recoil ion", r_hist_tac_bins, r_hist_tac_min, r_hist_tac_max, r_hist_tac_bins, r_hist_tac_min, r_hist_tac_max, folder, "TAC value (scaled)", "Tof - offsetTAC");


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

	cout << "**** TRemiUnpackProc: Created histograms" << endl;

//---------------------//
// Create conditions   //
//---------------------//

	for (j=0; j<mNumElec; j++) // loop over electron hits
	{
	// Electron radius conditions
		cname = "c_rad_" + e_shortname + (j+1);
		ctitle = "Condition on " + e_longname + " " + (j+1) + " radius";
		hname = hname = "Rad_e" + (j+1);
		folder = basefolder + "/" + e_shortname;
		fcon_rade[j]= MakeWinCond(cname, ctitle, 10, 20, hname, folder);
	}
	

	cout << "**** TRemiUnpackProc: Created conditions" << endl;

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
  

  Int_t i, j;
  Int_t choice;
  Int_t last_pulser_hit;
  Int_t adc[num_adc_chan];
  Int_t tdc[num_chan][num_hit];

  Int_t rtdc[16][3];              /////////reconstruct tdc////////////


  // Electron variables
  Int_t pat_e[NUM_ELEC]={0}, tusum[NUM_ELEC]={0}, tvsum[NUM_ELEC]={0}, twsum[NUM_ELEC]={0};;
  Bool_t b_tstart=kFALSE, b_tusum[NUM_ELEC]={kFALSE}, b_tvsum[NUM_ELEC]={kFALSE}, b_twsum[NUM_ELEC]={kFALSE};
  Bool_t b_te[NUM_ELEC]={kFALSE};
  Bool_t flag_uv[NUM_ELEC]={kFALSE}, flag_uw[NUM_ELEC]={kFALSE}, flag_vw[NUM_ELEC]={kFALSE}, flag_e[NUM_ELEC]={kFALSE};
  Float_t u[NUM_ELEC], v[NUM_ELEC], w[NUM_ELEC], xuv[NUM_ELEC], xuw[NUM_ELEC], xvw[NUM_ELEC], yuv[NUM_ELEC], yuw[NUM_ELEC], yvw[NUM_ELEC], xe[NUM_ELEC], ye[NUM_ELEC], Tofe[NUM_ELEC], rade[NUM_ELEC];
  Int_t miss_u[NUM_ELEC], miss_v[NUM_ELEC], miss_w[NUM_ELEC];
  
  // ion variables
#ifdef HEX_ION_DETECTOR
  // for delayline detector
  Int_t tasum[NUM_ION]={0}, tbsum[NUM_ION]={0}, tcsum[NUM_ION]={0};;
  Bool_t b_tasum[NUM_ION]={kFALSE}, b_tbsum[NUM_ION]={kFALSE}, b_tcsum[NUM_ION]={kFALSE};
  Bool_t flag_ab[NUM_ION]={kFALSE}, flag_ac[NUM_ION]={kFALSE}, flag_bc[NUM_ION]={kFALSE}, flag_r[NUM_ION]={kFALSE};
  Float_t a[NUM_ION], b[NUM_ION], c[NUM_ION], xab[NUM_ION], xac[NUM_ION], xbc[NUM_ION], yab[NUM_ION], yac[NUM_ION], ybc[NUM_ION];
  Int_t miss_a[NUM_ION], miss_b[NUM_ION], miss_c[NUM_ION];
#else
  // for wedge and strip detector
  Float_t q[3],qsum,tactr,rnd;
#endif
  Int_t pat_r[NUM_ION]={0};
  Bool_t b_poly_r[NUM_ION]={kFALSE};
  Bool_t b_tr[NUM_ION]={kFALSE};
  Float_t xr[NUM_ION], yr[NUM_ION], tr[NUM_ION], radr[NUM_ION];

  /////////////////Reconstruct XY method X.G. Ren variables///////////////
  Float_t lxuv[3], lyuv[3], lxuw[3], lyuw[3], lxvw[3], lyvw[3];
  Float_t lxe[3], lye[3], rr;
  Bool_t flag_le[3]={kFALSE,kFALSE,kFALSE};
  /////////////////Reconstruct XY method X.G. Ren variables END ///////////////


	// Read input from MBS
	fInput = (TGo4MbsEvent* ) GetInputEvent();
	
	// Extract MBS data into arrays for TDC and ADC
	fExtractor->Extract(fInput, fExtractedEvent);
	
	//-------------------------------//
	// Get information for electrons //
	//-------------------------------//
	fElectron->SetInput(fExtractedEvent);
	fElectron->CalculateTof();
	mTof_e = fElectron->GetTof();
	fElectron->CalculatePosition();
	fElectron->FillPosHistograms();
	
	//--------------------------//
	// Get information for ions //
	//--------------------------//
	fRecoil->SetInput(fExtractedEvent);
	fRecoil->CalculateTof();
	mTof_r = fRecoil->GetTof();
	
	// Calculate ToF via TAC if necessary
	if (mUseTac)
	{
		Double_t tactr= mTof_e[0] + fExtractedEvent->ADC[mAdcChanTac] * fParaTac->scaleTAC;
		fTr_TAC->Fill(tactr, mTof_r[0] - fParaTac->offsetTAC);
		TRandom3 random(0);
		rnd = ((Float_t)random->Rndm())*(mTacRange);		
		fTr_TAC->Fill(rnd,rnd);
		if((fParaTac->replaceTof)==1) // use TAC for TOF measurement
		{
			mTof_r[0]=tactr;
			fRecoil->SetTof(mTof_r);
		}

	}
	
	fRecoil->CalculatePosition();
	fRecoil->FillPosHistograms();

	
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                  calculate recoil ion Time-of-Flight              //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

	for (j=0; j<NUM_ION; j++)
	{
		tr[j] = (tdc[tdc_r_mcp][j] - tdc[tdc_pulser][last_pulser_hit]) * fParame->TDC_CHAN2NS - fParame->to; // the recoil ion time-of-flight is corrected by the same t0 as the electron, because this defines time of reaction
		fTr[j]->Fill(tr[j]);
		
#ifndef HEX_ION_DETECTOR
// TAC can conly be used without hexion detector
		if((fParamt->useTAC)==1)   // use TAC for TOF measurement
		{
			tactr=Tofe[0]+adc[3]*(fParamt->scaleTAC)+(fParamt->offTAC);
			fTr_TAC->Fill(tactr,tr);
			rnd = ((Float_t)gRandom->Rndm())*10000;		
			fTr_TAC->Fill(rnd,rnd);	
			tr=tactr;
		}
#endif
		b_tr[j]=fcon_tr[j]->Test(tr[j]);
	}



//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
// //                  Handle Coincidences and other stuff              //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

// Here flag for good electron (time+pos) is set !!
        for(i=0;i<NUM_ELEC;i++)
	{
 		if(flag_e[i] && b_te[i])
 		{
			if (b_tr[0] && (flag_r[0]))
			{
				rade[i]=sqrt( pow(xe[i], 2) + pow(ye[i], 2) );
				if (fcon_rade[i]->Test(rade[i])) 
					fXYe_ctr[i]->Fill(xe[i],ye[i]);
				fRadet[i]->Fill(Tofe[i],rade[i]);
				fRade[i]->Fill(rade[i]);
			}
		}
		else flag_e[i]=kFALSE;
	}
	



// fill check for center histograms for the electrons
  if(b_tr[0] && (flag_r[0]))
      for(i=0;i<NUM_ELEC;i++)
	  if(flag_e[i] && (fcon_rade[i]->Test(rade[i])))
	  {
	      fXye_check_c[i]->Fill(xe[i],ye[i]);
	      // calculate azimuthal angle
	      fPhixy_e[i]->Fill(fFunction->AzimuthalAngle(xe[i],ye[i],0,0)*180/3.14);
	  }
	
// Fill Histograms to relate electron and ion time of flights
     fTr1_Te1->Fill(tr[0],Tofe[0]);
	fTe1Tr1_Te1->Fill(tr[0]-Tofe[0],Tofe[0]);

	if(flag_e[0] && flag_e[1])
	{
	    fTe1Tr1_Te->Fill(tr[0]-Tofe[1],Tofe[0]);
	    fTe1Tr1_Te->Fill(tr[0]-Tofe[1],Tofe[1]);
	}

// Histogram to check for lost electrons
	if((flag_uv[0] && flag_uv[1]) || (flag_uw[0] && flag_uw[1]))
	    fDuDt->Fill(Tofe[1]-Tofe[0],u[1]-u[0]);

	if((flag_uv[0] && flag_uv[1]) || (flag_vw[0] && flag_vw[1]))
	    fDvDt->Fill(Tofe[1]-Tofe[0],v[1]-v[0]);

	if((flag_uw[0] && flag_uw[1]) || (flag_vw[0] && flag_vw[1]))
	    fDwDt->Fill(Tofe[1]-Tofe[0],w[1]-w[0]);

// Show histograms fulfilling triple conicidences
	
	if ( (flag_e[0]) && (flag_e[1]) && (flag_r[0]) )
	{
		if (b_tr[0])
			fXYr_triple->Fill(xr[0],yr[0]);
		fXr_Tr_triple->Fill(tr[0],xr[0]);
		fYr_Tr_triple->Fill(tr[0],yr[0]);
		fTr_triple->Fill(tr[0]);
	}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                  write data to output event                       //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

	if (b_tr[0] && flag_r[0] && b_poly_r[0] && flag_e[0] && flag_e[1])  // only write true coincidences to event
	{

		for(i=0; i<NUM_ELEC; i++)
		{
			poutevt->fiFlage[i]=flag_e[i];
			poutevt->fiXe[i]=xe[i];
			poutevt->fiYe[i]=ye[i];
			poutevt->fiTe[i]=Tofe[i];
		}
		for(j=0; j<NUM_ION; j++)
		{
			poutevt->fiFlagr[j]=flag_r[j];
			poutevt->fiXr[j]=xr[j];
			poutevt->fiYr[j]=yr[j];
			poutevt->fiTr[j]=tr[j];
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
