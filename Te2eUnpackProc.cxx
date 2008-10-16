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

#include "Te2eUnpackProc.h"

#include "Riostream.h"
#include <time.h>

#include "TH1.h"
#include "TH2.h"
#include "TCutG.h"
#include "TRandom3.h"
#include "snprintf.h"

#include "s_filhe_swap.h"
#include "s_bufhe_swap.h"

#include "TGo4MbsEvent.h"
#include "TGo4WinCond.h"
#include "TGo4PolyCond.h"
#include "TGo4CondArray.h"
#include "TGo4Picture.h"

#include "Te2eParameter.h"
#include "Te2eDelaylineParameter.h"
#include "Te2eRecoDParameter.h"
#include "Te2eRecoRParameter.h"
#include "Te2eWaSParameter.h"
#include "Te2eTaCParameter.h"
#include "Te2eUnpackEvent.h"

#include "reconstruct.h"
#include "UserFunction.h"

//***********************************************************
Te2eUnpackProc::Te2eUnpackProc() :
  TGo4EventProcessor()
 {
}
//***********************************************************
// this one is used in Te2eUnpackFact.cxx
Te2eUnpackProc::Te2eUnpackProc(const char* name) :
   TGo4EventProcessor(name)
{
	
	TGo4Log::LogfileEnable(kTRUE);
	
	cout << "**** Te2eUnpackProc: Create" << endl;
	
	// Definitions
	
	Text_t cname[64];
	Text_t chis[64];
	Text_t chead[128];
	Text_t cdir[32];
	Int_t i,j;

  
  // Creation of pointer to UserFunctions
	fFunction = new UserFunction();

//------------------------//
// Creation of parameters //
//------------------------//


	if(GetParameter("Par elec")==0)
	{// no auto save, create new
	    
	// electron detector parameter
		fParame = new Te2eDelaylineParameter("Par elec");
		AddParameter(fParame);
      
	// parameters for electron reconstruction
		fParamDuerr = new Te2eRecoDParameter("Par Duerr reconst");
		AddParameter(fParamDuerr);
		fParamRen = new Te2eRecoRParameter("Par Ren reconst");
		AddParameter(fParamRen);
      
#ifdef HEX_ION_DETECTOR
	// ion detector parameter for the case of a delayline detector
		fParamr = new Te2eDelaylineParameter("Par rec");
		AddParameter(fParamr);
      
#else
	// ion detector parameter for the case of a wedge-and-strip detector (also allowing for Tac)
		fParamt = new Te2eTaCParameter("Par tac");
		AddParameter(fParamt);
		fParamr = new Te2eWaSParameter("Par rec");
		AddParameter(fParamr);
#endif

		cout << "**** Te2eUnpackProc: Created parameters" << endl;
	}
	else // got them from autosave file, restore pointers
	{
		fParame=(Te2eDelaylineParameter *)GetParameter("Par elec");
		fParamDuerr=(Te2eRecoDParameter *)GetParameter("Par Duerr reconst");
		fParamRen=(Te2eRecoRParameter *)GetParameter("Par Ren reconst");
		
#ifdef HEX_ION_DETECTOR
		fParamr=(Te2eDelaylineParameter *)GetParameter("Par rec");
#else
		fParamt=(Te2eTaCParameter *)GetParameter("Par tac");
		fParamr=(Te2eWaSParameter *)GetParameter("Par rec");
#endif
		cout << "**** Te2eUnpackProc: Restored parameter from autosave" << endl;
	}
	

// -----------------------------------------------------------------//
// Creation of histograms (check if restored from auto save file):  //
// -----------------------------------------------------------------//

// ---- histograms for RAW data ----- //
    
	for(j = 0; j<num_hit; j++)  // loop through all TDC hits
	{
		for(i =0;i<num_chan;i++) // loop through all TDC channels for raw histograms
		{
			sprintf(chis,"RawTdc%02d%1d",i,j+1);  sprintf(chead,"TDC channel %1d Hit %1d",i,j+1);
			sprintf(cdir,"raw/TDC/Hit%1d",j+1);
			fRawTdc[i][j] = fFunction->MakeH1I (chis,chead,1<<12,1,1<<21,cdir);
		}
	}
        
	for(j=0; j<num_adc_chan; j++)
	{
		sprintf(chis, "ADC%1d", j+1); sprintf(chead, "ADC channel %1d", j+1);
		fAdc[j] = fFunction->MakeH1I (chis, chead, 1000,1,5000,"raw/ADC");
	}
        

// ---- histograms for the electrons ----- //

	for(j = 0; j<NUM_ELEC; j++)  // loop through all electron hits
	{
		sprintf(cdir, "Unpack/e%1d", j+1); // make a folder for each electron
		
		sprintf(chis,"XYe%1d",j+1); sprintf(chead,"electron position hit %d",j+1);
		fXYe[j] = fFunction->MakeH2I(chis, chead, 250, -50, 50, 250, -50, 50, cdir);
		sprintf(chis,"XYe%1d_ctr",j+1); sprintf(chead,"electron position hit %d, tr and rade conditions apply",j+1);
		fXYe_ctr[j] = fFunction->MakeH2I(chis, chead, 250, -50, 50, 250, -50, 50, cdir);
		sprintf(chis,"te%1d",j+1); sprintf(chead,"electron Time of Flight%1d in ns",j+1);
		fTe[j] = fFunction->MakeH1I (chis,chead,2000,1,1000, cdir);
		sprintf(chis,"RadET%1d",j+1); sprintf(chead,"electron radius vs. TOF hit %d",j+1);
		fRadet[j] = fFunction->MakeH2I (chis,chead,5000,0,1250,250,0,50, cdir);
		sprintf(chis,"Rade%1d",j+1); sprintf(chead,"electron radius hit %d",j+1);
		fRade[j] = fFunction->MakeH1I (chis,chead,250, 0, 50, cdir);
		sprintf(chis,"pat_e%1d",j+1); sprintf(chead,"electron pattern Hit %1d",j+1);
		fPate[j] = fFunction->MakeH1I (chis,chead,64,0,64, cdir);
		sprintf(chis,"lXYe%1d",j+1); sprintf(chead,"reconstructed lost electron position hit %d",j+1);
		flXYe[j] = fFunction->MakeH2I(chis, chead, 250, -50, 50, 250, -50, 50, cdir);
		sprintf(chis,"xy_e%1d_center_c",j+1); sprintf(chead,"checking center, radius condition applies e%d",j+1);
		fXye_check_c[j] = fFunction->MakeH2I (chis,chead,1,-3,3,1,-3,3, cdir);
		sprintf(chis,"Phixy_e%1d",j+1); sprintf(chead,"Azimuthal angle %d, radius condition applies",j+1);
		fPhixy_e[j] = fFunction->MakeH1I (chis, chead, 180, 0, 360, cdir);

	// make a subfolder for each electron containing the information on the three delay-line layers
 		sprintf(cdir,"Unpack/e%1d/uvw",j+1); 

	// histograms containing xy-pictures generated from either two layers
		sprintf(chis,"uv%1d",j+1); sprintf(chead,"electron position uv-layer %1d",j+1);
		fUv[j] = fFunction->MakeH2I (chis, chead, 500, -50, 50, 500, -50, 50, cdir);
		sprintf(chis,"uw%1d",j+1); sprintf(chead,"electron position uw-layer %1d",j+1);
		fUw[j] = fFunction->MakeH2I (chis, chead, 500, -50, 50, 500, -50, 50, cdir);
		sprintf(chis,"vw%1d",j+1); sprintf(chead,"electron position vw-layer %1d",j+1);
		fVw[j] = fFunction->MakeH2I (chis, chead, 500, -50, 50, 500, -50, 50, cdir);

	// Histograms with additional raw data for electrons
		sprintf(chis, "U%1d", j+1); sprintf(chead, "U - Layer hit %1d", j+1);
		fU[j] = fFunction->MakeH1I (chis, chead, 500, -50, 50, cdir);
		sprintf(chis, "V%1d", j+1); sprintf(chead, "V - Layer hit %1d", j+1);
		fV[j] = fFunction->MakeH1I (chis, chead, 500, -50, 50, cdir);
		sprintf(chis, "W%1d", j+1); sprintf(chead, "W - Layer hit %1d", j+1);
		fW[j] = fFunction->MakeH1I (chis, chead, 500, -50, 50, cdir);
	
	// make a subfolder for each electron containing the information on the time sums
 		sprintf(cdir,"Unpack/e%1d/uvw/sum",j+1); 
		
	// Histograms containing information on the signal time sums for the electrons
		sprintf(chis,"tu_sum%1d",j+1); sprintf(chead,"TU_SUM Hit %1d",j+1);
		fTusum[j] = fFunction->MakeH1F (chis,chead,10000,1,20000, cdir);
		sprintf(chis,"tv_sum%1d",j+1); sprintf(chead,"TV_SUM Hit %1d",j+1);
		fTvsum[j] = fFunction->MakeH1F (chis,chead,10000,1,20000, cdir);
		sprintf(chis,"tw_sum%1d",j+1); sprintf(chead,"TW_SUM Hit %1d",j+1);
		fTwsum[j] = fFunction->MakeH1F (chis,chead,10000,1,20000, cdir);
		sprintf(chis,"UTusum%1d",j+1); sprintf(chead,"Time sum vs. Koord  U-Layer Hit %1d",j+1);
		fUTusum[j] = fFunction->MakeH2I (chis, chead, 250, -50, 50, 500, 5000, 20000, cdir);
		sprintf(chis,"VTvsum%1d",j+1); sprintf(chead,"Time sum vs. Koord  V-Layer Hit %1d",j+1);
		fVTvsum[j] = fFunction->MakeH2I (chis, chead, 250, -50, 50, 500, 5000, 20000, cdir);
		sprintf(chis,"WTwsum%1d",j+1); sprintf(chead,"Time sum vs. Koord  W-Layer Hit %1d",j+1);
		fWTwsum[j] = fFunction->MakeH2I (chis, chead, 250, -50, 50, 500, 5000, 20000, cdir);
	}

	// Histograms to check behaviour of the delay line anode for electrons
	fYuv_yuw = fFunction->MakeH2I ("Yuv_Yuw","y(uv) - y(uw) vs y(uv)",100, -5, 5, 250, -50, 50, "Unpack/e_check");
	fYuv_yvw = fFunction->MakeH2I ("Yuv_Yvw","y(uv) - y(vw) vs y(uv)",100, -5, 5, 250, -50, 50, "Unpack/e_check");
	fYuw_yvw = fFunction->MakeH2I ("Yuw_Yvw","y(uw) - y(vw) vs y(vw)",100, -5, 5, 250, -50, 50, "Unpack/e_check");
	fDuDt = fFunction->MakeH2I ("DuDt","Koordinate Difference vs ToF Difference",200,0,200,1000,-50,50, "Unpack/e_check");
	fDvDt = fFunction->MakeH2I ("DvDt","Koordinate Difference vs ToF Difference",200,0,200,1000,-50,50, "Unpack/e_check");
	fDwDt = fFunction->MakeH2I ("DwDt","Koordinate Difference vs ToF Difference",200,0,200,1000,-50,50, "Unpack/e_check");

//---- Histograms for the recoil ion ----//

	for (j=0; j<NUM_ION; j++) // loop over all ion hits
	{
#ifdef HEX_ION_DETECTOR
	// make a subfolder for each ion containing the information on the three delay-line layers 
		sprintf(cdir, "Unpack/recoil%1d/abc", j+1);
	
	// histograms containing xy-pictures generated from either two layers for ions
		sprintf(chis,"AB%1d",j+1); sprintf(chead,"electron position ab-layer %1d",j+1);
		fAb[j] = fFunction->MakeH2I (chis, chead, 500, -50, 50, 500, -50, 50, cdir);
		sprintf(chis,"AC%1d",j+1); sprintf(chead,"electron position ac-layer %1d",j+1);
		fAc[j] = fFunction->MakeH2I (chis, chead, 500, -50, 50, 500, -50, 50, cdir);
		sprintf(chis,"BC%1d",j+1); sprintf(chead,"electron position bc-layer %1d",j+1);
		fBc[j] = fFunction->MakeH2I (chis, chead, 500, -50, 50, 500, -50, 50, cdir);
	
	// Histograms with additional raw data for ions (Hex Anode)
		sprintf(chis, "A%1d", j+1); sprintf(chead, "A - Layer hit %1d", j+1);
		fA[j] = fFunction->MakeH1I (chis, chead, 500, -50, 50, cdir);
		sprintf(chis, "B%1d", j+1); sprintf(chead, "B - Layer hit %1d", j+1);
		fB[j] = fFunction->MakeH1I (chis, chead, 500, -50, 50, cdir);
		sprintf(chis, "C%1d", j+1); sprintf(chead, "C - Layer hit %1d", j+1);
		fC[j] = fFunction->MakeH1I (chis, chead, 500, -50, 50, cdir);
		sprintf(chis, "pat_r%1d", j+1); sprintf(chead, "recoil pattern hit %1d", j+1);
		fPatr[j] = fFunction->MakeH1I (chis, chead, 64,0,64, cdir);

	// make a subfolder for each ion containing the information on the time sums of the three delay-line layers 
		sprintf(cdir, "Unpack/recoil%1d/abc/sum", j+1);
	
    	// histograms containing delay-line time sums
  	   	sprintf(chis,"ta_sum%1d",j+1); sprintf(chead,"TA_SUM Hit %1d",j+1);
		fTasum[j] = fFunction->MakeH1F (chis,chead,10000,1,20000, cdir);
		sprintf(chis,"tb_sum%1d",j+1); sprintf(chead,"TB_SUM Hit %1d",j+1);
		fTbsum[j] = fFunction->MakeH1F (chis,chead,10000,1,20000, cdir);
		sprintf(chis,"tc_sum%1d",j+1); sprintf(chead,"TC_SUM Hit %1d",j+1);
		fTcsum[j] = fFunction->MakeH1F (chis,chead,10000,1,20000, cdir);
		sprintf(chis,"ATasum%1d",j+1); sprintf(chead,"Time sum vs. Koord  A-Layer Hit %1d",j+1);
		fATasum[j] = fFunction->MakeH2I (chis, chead, 250, -50, 50, 500, 0, 10000, cdir);
		sprintf(chis,"BTbsum%1d",j+1); sprintf(chead,"Time sum vs. Koord  B-Layer Hit %1d",j+1);
		fBTbsum[j] = fFunction->MakeH2I (chis, chead, 250, -50, 50, 500, 0, 10000, cdir);
		sprintf(chis,"CTcsum%1d",j+1); sprintf(chead,"Time sum vs. Koord  C-Layer Hit %1d",j+1);
		fCTcsum[j] = fFunction->MakeH2I (chis, chead, 250, -50, 50, 500, 0, 10000, cdir);
		
		// position spectra with Hexion
		sprintf(cdir, "Unpack/recoil%1d", j+1);
		sprintf(chis, "XYr%1d", j+1); sprintf(chead, "recoil ion position hit %1d", j+1);
		fXYr[j] = fFunction->MakeH2I (chis, chead, 500, -50, 50, 500, -50, 50, cdir);
		sprintf(chis, "XYr_ctr%1d", j+1); sprintf(chead, "recoil ion position with time condition hit %1d", j+1);
		fXYr_ctr[j] = fFunction->MakeH2I (chis, chead, 500, -50, 50, 500, -50, 50, cdir);
		sprintf(chis, "Xr%1d", j+1); sprintf(chead, "recoil ion x-position hit %1d", j+1);
		fXr[j] = fFunction->MakeH1I (chis, chead, 500, -50, 50, cdir);
		sprintf(chis, "Yr%1d", j+1); sprintf(chead, "recoil ion y-position hit %1d", j+1);
		fYr[j] = fFunction->MakeH1I (chis, chead, 500, -50, 50, cdir);
		sprintf(chis, "Xr_Tr%1d", j+1); sprintf(chead, "recoil ion x-position vs. ToF hit %1d", j+1);
		fXr_Tr[j] = fFunction->MakeH2I (chis, chead, 500, 0, 5000, 250, -50, 50, cdir);
		sprintf(chis, "Yr_Tr%1d", j+1); sprintf(chead, "recoil ion y-position vs. ToF hit %1d", j+1);
		fYr_Tr[j] = fFunction->MakeH2I (chis, chead, 500, 0, 5000, 250, -50, 50, cdir);
#else
		// position spectra with Wedge and Strip anode
		sprintf(cdir, "Unpack/recoil%1d", j+1);
		sprintf(chis, "XYr%1d", j+1); sprintf(chead, "recoil ion position hit %1d", j+1);
		fXYr[j] = fFunction->MakeH2I (chis, chead, 500,1,1000,500,1,1000, cdir);
		sprintf(chis, "XYr_ctr%1d", j+1); sprintf(chead, "recoil ion position with time condition hit %1d", j+1);
		fXYr_ctr[j] = fFunction->MakeH2I (chis, chead, 500,1,1000,500,1,1000, cdir);
		sprintf(chis, "Xr%1d", j+1); sprintf(chead, "recoil ion x-position hit %1d", j+1);
		fXr[j] = fFunction->MakeH1I (chis, chead, 500,1,1000, cdir);
		sprintf(chis, "Yr%1d", j+1); sprintf(chead, "recoil ion y-position hit %1d", j+1);
		fYr[j] = fFunction->MakeH1I (chis, chead, 500,1,1000,, cdir);
	
		// pattern histogram for Wedge and Strip
		sprintf(chis, "pat_r%1d", j+1); sprintf(chead, "recoil pattern hit %1d", j+1);
		fPatr[j] = fFunction->MakeH1I (chis, chead, 8,1,8, cdir);
#endif 
		// ion time spectrum	
		sprintf(chis, "Tr%1d", j+1); sprintf(chead, "recoil ion Time of flight hit %1d", j+1);
		fTr[j] = fFunction->MakeH1I (chis, chead, 5000,1,5000, cdir);
		
	} // ends loop over all ion hits
	
#ifdef HEX_ION_DETECTOR
	
	// Histograms to check behaviour of the delay line anode for ions
	fYab_yac = fFunction->MakeH2I ("Yab_Yac","y(ab) - y(ac) vs y(ac)",100, -5, 5, 250, -50, 50, "Unpack/r_check");
	fYbc_yab = fFunction->MakeH2I ("Ybc_Yab","y(bc) - y(ab) vs y(ab)",100, -5, 5, 250, -50, 50, "Unpack/r_check");
	fYac_ybc = fFunction->MakeH2I ("Yac_Ybc","y(ac) - y(bc) vs y(bc)",100, -5, 5, 250, -50, 50, "Unpack/r_check");
	fXab_xac = fFunction->MakeH2I ("Xab_Xac","x(ab) - x(ac) vs x(ac)",100, -5, 5, 250, -50, 50, "Unpack/r_check");
	fXbc_xab = fFunction->MakeH2I ("Xbc_Xab","x(bc) - x(ab) vs x(ab)",100, -5, 5, 250, -50, 50, "Unpack/r_check");
	fXac_xbc = fFunction->MakeH2I ("Xac_Xbc","x(ac) - x(bc) vs x(bc)",100, -5, 5, 250, -50, 50, "Unpack/r_check");
	
#else
	// Histograms related to the ADC
	fAdc[0]->SetXtitle("Wedge");
	fAdc[1]->SetYtitle("Strip");
	fAdc[2]->SetZtitle("Maeander");
	fTr_TAC = fFunction->MakeH2F ("Tr_TAC","Tr vs. TAC",300,0,10000,300,0,10000,"raw/ADC");
#endif
	
	fTr1_Te1 = fFunction->MakeH2I ("Tr_Te1","recoil ion ToF vs. electron 1 ToF",1000,1,50000,1250,1,1250, "Unpack/coin");
	fTe1Tr1_Te1 = fFunction->MakeH2I ("Te1Tr_Te1","ToF recoil minus electron 1 vs ToF electron 1",1000,1,50000,6250,1,1250, "Unpack/coin");
	fTe1Tr1_Te = fFunction->MakeH2I ("Te1Tr_Te","ToF recoil minus electron 1 vs ToF electron 1 and 2",1000,1,50000,1250,1,25000, "Unpack/coin");
	fXYr_triple = fFunction->MakeH2I ("XYr_triple", "XY recoil ion with triple coincidence", 500, -50, 50, 500, -50, 50, "Unpack/coin");
	fXr_Tr_triple = fFunction->MakeH2I ("Xr_Tr_triple", "Xr vs. Tr with triple coincidence", 500, 0, 5000, 250, -50, 50, "Unpack/coin");
	fYr_Tr_triple = fFunction->MakeH2I ("Yr_Tr_triple", "Yr vs. Tr with triple coincidence", 500, 0, 5000, 250, -50, 50, "Unpack/coin");
	fTr_triple = fFunction->MakeH1I ("Tr_triple", "Tr with triple coincidence", 5000,1,5000, "Unpack/coin");
	
	// other Histograms
	fReconstruct = fFunction->MakeH1I ("Reconstruct","Reconstruct Event Counter",2001, -1000,1000, "Unpack");
	fCounter=fFunction->MakeH1I("Counter","Occurences",500,1,500, "Unpack");
  	fCounter=fFunction->MakeH1I("Counter","Occurences",500,1,500, "Unpack");
	
	fDisabledr = fFunction->MakeH2I("XYdisabled", "Disabled XY-hits recoil ion 1", 500, -50, 50, 500, -50, 50, "Unpack/recoil1");
	fOutputValid = fFunction->MakeH1I("OutputValid", "Output events set to valid", 2, 0, 2, "Unpack");

      	cout << "**** Te2eUnpackProc: Created histograms" << endl;

//---------------------//
// Create conditions   //
//---------------------//

	// Condition to allow Analysis for an event
	fcon_tstart= fFunction->MakeWinCond("c_tstart", "Condition t_start", 0, 2200000, "RawTdc11", "Unpack/TDC");
	
	// Time-sum conditions for electrons
	fcon_tusum= fFunction->MakeWinCond("c_tusum", "Condition Time sum U-Layer", 11792, 12232, "tu_sum1", "Unpack/TDC" );
	fcon_tvsum= fFunction->MakeWinCond("c_tvsum", "Condition Time sum V-Layer", 11123, 11334, "tv_sum1", "Unpack/TDC" );
	fcon_twsum= fFunction->MakeWinCond("c_twsum", "Condition Time sum W-Layer", 11368, 11658, "tw_sum1", "Unpack/TDC" );
	
	for (j=0; j<NUM_ELEC; j++) // loop over electron hits
	{
	// Electron Time of Flight conditions
		sprintf(cname, "c_te%1d", j+1); sprintf(chead, "Condition electron %1d ToF", j+1); sprintf(chis, "te%1d", j+1);
		fcon_te[j]= fFunction->MakeWinCond(cname, chead, 38, 68, chis, "Unpack");
	
	// Electron radius conditions
		sprintf(cname, "c_rade%1d", j+1); sprintf(chead, "Condition electron %1d radius", j+1); sprintf(chis, "Rade%1d", j+1);
		fcon_rade[j]= fFunction->MakeWinCond(cname, chead, 38, 68, chis, "Unpack");
	}
	
	// Polygon conditions for electron
	Double_t xvalues[5]={360,360,650,650,360}; // X values for polygon points
	Double_t yvalues[5]={100,680,680,100,100}; // Y values for polygon points
	fPolyCone= fFunction->MakePolyCond("Poly_e", "Polygon condition electrons", 5, xvalues, yvalues, "XYe1", "Unpack");
	
	// Time-sum conditions for ions
	fcon_tasum= fFunction->MakeWinCond("c_tasum", "Condition Time sum A-Layer", 11792, 12232, "ta_sum1", "Unpack/TDC" );
	fcon_tbsum= fFunction->MakeWinCond("c_tbsum", "Condition Time sum B-Layer", 11123, 11334, "tb_sum1", "Unpack/TDC" );
	fcon_tcsum= fFunction->MakeWinCond("c_tcsum", "Condition Time sum C-Layer", 11368, 11658, "tc_sum1", "Unpack/TDC" );

	for (j=0; j<NUM_ION; j++) // loop over all ion hits
	{
	// Polygon conditions for ions
		sprintf(cname, "Poly_r%1d", j+1); sprintf(chead, "Polygon condition recoil ion %1d", j+1); sprintf(chis, "XYr_ctr%1d", j+1);
		fPolyConr[j]= fFunction->MakePolyCond("Poly_r", "Polygon condition recoil ion", 5, xvalues, yvalues, "XYr_ctr", "Unpack");

	// Recoil ion Time of Flight conditions
		sprintf(cname, "c_tr%1d", j+1); sprintf(chead, "Condition recoil ion %1d ToF", j+1); sprintf(chis, "Tr%1d", j+1);
		fcon_tr[j]= fFunction->MakeWinCond(cname, chead, 15946, 16219, chis, "Unpack");
	}
	

	cout << "**** Te2eUnpackProc: Created conditions" << endl;

	//--------------------------//
	// Initialise other objects //
	//--------------------------//
	fHole = new Te2eUnpackDelaylineHole ("r", "recoil ion", 1, "A", "B", "C", "Unpack");
	XY_ab = new Te2eXY (0, 0, kFALSE);
	XY_ac = new Te2eXY (0, 0, kFALSE);
	XY_bc = new Te2eXY (0, 0, kFALSE);
	
	//----------------------//
	// Initialise constants //
	//----------------------//
	e_det_pixel2mm = fParame->SIZE_MM / fParame->SIZE_PIXEL;
	r_det_pixel2mm = fParamr->SIZE_MM / fParamr->SIZE_PIXEL;

} // end of constructor
//***********************************************************
Te2eUnpackProc::~Te2eUnpackProc()
{
}
//***********************************************************

//--------------------------//
// Start of event processor //
//--------------------------//

void Te2eUnpackProc::e2eUnpack(Te2eUnpackEvent* poutevt)
{
  
  TGo4MbsSubEvent* psubevt;

  Int_t value=0, channel=0;
  Int_t lwords,i,j,k;
  Int_t *pdata;
  Int_t hit[num_chan];
  Int_t tdc[num_chan][num_hit];
  Int_t adc[num_adc_chan];
  Int_t test, temp, choice;
  Int_t last_pulser_hit;

  Int_t rtdc[16][3];              /////////reconstruct tdc////////////

  // ****** VME-Module declarations ******
  Int_t adc_c=0,tdc_c=0, adc_reg[num_adc_chan]={-1};
  Int_t TDCEvent[num_hit*num_chan]={-1},ADCEvent[20]={-1};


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


//---------------------//
// Get the Event Input //
//---------------------//

	fInput = (TGo4MbsEvent* ) GetInputEvent();


	if(fInput == 0)
	{
		cout << "AnlProc: no input event !"<< endl;
		return;
	}
	if(fInput->GetTrigger() > num_hit+1)
	{
		cout << "**** Te2eUnpackProc: Skip trigger event"<<endl;
		return;
	}

	fInput->ResetIterator();

	while((psubevt = fInput->NextSubEvent()) != 0) 				// loop over subevents
	{
		pdata=psubevt->GetDataField();					// get datafield

		lwords= (psubevt->GetDlen()-2) * sizeof(Short_t)/sizeof(Int_t);	// get databuffer length

		if(psubevt->GetSubcrate() == 0)
		{
			adc_c=0;
			tdc_c=0;
			i = 0;

			for(i=0; i< lwords; i++)
				switch(*pdata >> 27) 		// sorting via GEO-adress
				{
					case 0: TDCEvent[tdc_c] = *pdata;
						tdc_c++;
						pdata++;
					break;

					case 1:	ADCEvent[adc_c] = *pdata;
						adc_c++;
						pdata++;
					break;

					default: cout << "no valid data " << endl;
						pdata++;
					break;
				} // switch(*pdata >> 27)
			
		} // if(psubevt->GetSubcrate() == 0)
	} // while((psubevt = fInput->NextSubEvent()) != 0)
  
	for(i = 0; i<adc_c; i++)
	{
		value	=  ADCEvent[i]&0xfff;   		// first 12 bit are data
		channel = (ADCEvent[i]>>17)&0xf; 		//  this 5 bits are channelnumber

		if( ADCEvent[i]&0x00001000 ) 	value = 0xffffffff; // ADC overflow p. 41
		if( value < 200 )		value = 0xffffffff;

		adc_reg[channel]=value;				// ADC values are written in adc_reg[]
		// corresponding to the ADC frontend
	}

  /***** Sorting of ADC-Data**********/
	for (i=0; i<num_adc_chan;i++)
		adc[i]=adc_reg[i];

  /***** Sorting of TDC Multihit-Data**********/
	for(i=0; i<num_chan; i++)
	{
		for(j=0; j<num_hit; j++) 
			tdc[i][j] = (-1);
		
		hit[i]=0;
	}

	for(i = 0; i<tdc_c; i++)
	{
		value	=  TDCEvent[i]&0x1fffff;   		// first 21 bit are data
		channel = (TDCEvent[i]>>21)&0x1f; 		// next 5 bit are channelnumber

		if((channel < num_chan) && (value < (1<<21)) && (value >= 0))
		{
			tdc[channel][hit[channel]]=value;
			hit[channel]++;
		}
		if (hit[channel]>num_hit) hit[channel]=num_hit;
	} // for(i = 0; i<tdc_c; i++)
  
	for(i=0; i<num_chan; i++)
	{
		k=0;
		while(k<(hit[i]-1))
		{
			test=tdc[i][k];
			for(j=k+1; j<hit[i]; j++)
				if(test>tdc[i][j])
				{
					temp=test;
					test=tdc[i][j];
					tdc[i][j]=temp;
				}
			tdc[i][k]=test;
			k++;
		}
	}
	
//************Find the proper time of the pulser ************\n";
   i=0;
   while(i<num_hit && fcon_tstart->Test(tdc[tdc_pulser][i]))
       	i++;
   last_pulser_hit=i-1;
   fCounter->Fill((last_pulser_hit+1)*10);

//********** Fill ADC-spectra *********\n";
  for(i=0;i<num_adc_chan;i++)
	if(adc[i]>0 && adc[i] < 3840)  
		fAdc[i]->Fill(adc[i]);


  // now fill tdc histograms
  for(i=0;i<num_chan;i++)
      	for(j=0;j<num_hit;j++)
      	{
		fRawTdc[i][j]->Fill(tdc[i][j]);
		rtdc[i][j]=tdc[i][j];      ////////////for reconstruction
	}
  b_tstart=(fcon_tstart->Test(tdc[tdc_e_mcp][0]));

  if(b_tstart)  //Zeitsignal 1.Hit vorhanden
  {

    //////////////////////Reconstruct Events method M. Duerr///////////////////////

    if((fParamDuerr->useDuerrReconst))
    {
         fReconstruct->Fill(reconstr(rtdc,1,2,3,4,5,6,7,
         		fParamDuerr->median_tusum, (Int_t) fcon_tusum->GetXLow(), (Int_t) fcon_tusum->GetXUp(),
    			fParamDuerr->median_tvsum, (Int_t) fcon_tvsum->GetXLow(), (Int_t) fcon_tvsum->GetXUp(),
    			fParamDuerr->median_twsum, (Int_t) fcon_twsum->GetXLow(), (Int_t) fcon_twsum->GetXUp()));

    	  for(i=0;i<num_chan;i++)
    	      for(j=0;j<NUM_ELEC;j++)
    		  tdc[i][j]=rtdc[i][j];
    }
    //////////////////////Reconstruct Events method M. Duerr END///////////////////////


// Create electron pattern (contains information, which layer has a valid electron count)\n";

      for(i=0;i<NUM_ELEC;i++)
      {

	miss_u[i]=0;
	miss_v[i]=0;
	miss_w[i]=0;

  	pat_e[i]=0;
	flag_e[i]=kFALSE;
	flag_uv[i]=kFALSE;
	flag_uw[i]=kFALSE;
	flag_vw[i]=kFALSE;
	pat_e[i]=
		(fcon_tstart->Test(tdc[tdc_u1][i]) ? 0x1  : 0) +
		(fcon_tstart->Test(tdc[tdc_u2][i]) ? 0x2  : 0) +
		(fcon_tstart->Test(tdc[tdc_v1][i]) ? 0x4  : 0) +
		(fcon_tstart->Test(tdc[tdc_v2][i]) ? 0x8  : 0) +
		(fcon_tstart->Test(tdc[tdc_w1][i]) ? 0x10 : 0) +
		(fcon_tstart->Test(tdc[tdc_w2][i]) ? 0x20 : 0);
		if(pat_e[i]==63) flag_e[i]=kTRUE;
		else if (pat_e[i]==15 || pat_e[i]==31 || pat_e[i]==47)
		  {flag_uv[i]=kTRUE; miss_w[i]=1;}
		else if (pat_e[i]==51 || pat_e[i]==55 || pat_e[i]==59)
		  {flag_uw[i]=kTRUE; miss_v[i]=1;}
		else if (pat_e[i]==60 || pat_e[i]==61 || pat_e[i]==62)
		  {flag_vw[i]=kTRUE; miss_u[i]=1;}
		else 
		  {miss_w[i]=1; miss_v[i]=1; miss_u[i]=1;}
		fPate[i]->Fill(pat_e[i]);
      } //for(i=0;i<NUM_ELEC;i++)


//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                   calculate electron positions                   //\n";
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
// checking time sum for each layer
	for(i=0;i<NUM_ELEC;i++)
	{
	    	if(flag_e[i] || flag_uv[i]|| flag_uw[i]|| flag_vw[i])
	    	{
			flag_e[i]=kFALSE;
			flag_uv[i]=kFALSE;
			flag_uw[i]=kFALSE;
			flag_vw[i]=kFALSE;
			tusum[i] = tdc[tdc_u1][i] + tdc[tdc_u2][i] - (2*tdc[tdc_e_mcp][i]);
			tvsum[i] = tdc[tdc_v1][i] + tdc[tdc_v2][i] - (2*tdc[tdc_e_mcp][i]);
			twsum[i] = tdc[tdc_w1][i] + tdc[tdc_w2][i] - (2*tdc[tdc_e_mcp][i]);

		   	fTusum[i]->Fill(tusum[i]);
			fTvsum[i]->Fill(tvsum[i]);
			fTwsum[i]->Fill(twsum[i]);

			b_tusum[i]=fcon_tusum->Test(tusum[i]);
			b_tvsum[i]=fcon_tvsum->Test(tvsum[i]);
			b_twsum[i]=fcon_twsum->Test(twsum[i]);


			u[i] = e_det_pixel2mm * fParame->scaleU * ((Float_t)(tdc[tdc_u1][i]-tdc[tdc_u2][i]) + (Float_t)gRandom->Rndm()-0.5);
			v[i] = e_det_pixel2mm * fParame->scaleV * ((Float_t)(tdc[tdc_v1][i]-tdc[tdc_v2][i]) + (Float_t)gRandom->Rndm()-0.5);
			w[i] = e_det_pixel2mm * fParame->scaleW * ((Float_t)(tdc[tdc_w1][i]-tdc[tdc_w2][i]) + (Float_t)gRandom->Rndm()-0.5) + fParame->shiftW;
			fU[i]->Fill(u[i]);
			fV[i]->Fill(v[i]);
			fW[i]->Fill(w[i]);
			fUTusum[i]->Fill(u[i],tusum[i]);
			fVTvsum[i]->Fill(v[i],tvsum[i]);
			fWTwsum[i]->Fill(w[i],twsum[i]);

			if(b_tusum[i] && b_tvsum[i])	//positions from uv - layer
			{
				xuv[i]= u[i]-fParame->xo[i];
				yuv[i]= (0.57735 * u[i] + 1.1547 * v[i])-fParame->yo[i];
				fFunction->RotateXY(0, 0, fParame->phi, xuv[i], yuv[i]);
				fUv[i]->Fill(xuv[i],yuv[i]);
				flag_uv[i]=kTRUE;
			}

			if(b_tusum[i] && b_twsum[i])	//positions from uw - layer
			{
				xuw[i]= u[i]-fParame->xo[i];
				yuw[i]= (-0.57735 * u[i] + 1.1547 * w[i])-fParame->yo[i];
				fFunction->RotateXY(0, 0, fParame->phi, xuw[i], yuw[i]);
				fUw[i]->Fill(xuw[i],yuw[i]);
				flag_uw[i]=kTRUE;
			}

			if(b_tvsum[i] && b_twsum[i])	//positions from vw - layer
			{
				xvw[i]= -v[i] + w[i]-fParame->xo[i];
				yvw[i]= (0.57735 * v[i] + 0.57735 * w[i])-fParame->yo[i];
			       	fFunction->RotateXY(0, 0, fParame->phi, xvw[i], yvw[i]);
				fVw[i]->Fill(xvw[i],yvw[i]);
				flag_vw[i]=kTRUE;
			}
		}  //END if(flag_e[i] || flag_uv[i]|| flag_uw[i]|| flag_vw[i])


		if(flag_uv[i] && flag_uw[i] && flag_vw[i])
		{
		    fFunction->GetXYwithUVWlayer(xuv[i], yuv[i], xuw[i], yuw[i], xvw[i], yvw[i],
						 xe[i], ye[i],fParame->distancemax); // the function tries to locate the electron position from as many layer information as possible, hereby the distancemax parameter defines the maximum tolerance for information from different layers
		    if(fabs(xe[i])>0 || fabs(ye[i])>0)
			flag_e[i]=kTRUE;
		    else
		    {
		    // if no position was alocated randomly choose one layer to produce the position
			choice=(Int_t)(3.*gRandom->Rndm());
			switch (choice) 
			{
				case 0 :
					xe[i]=xuv[i];
					ye[i]=yuv[i];
					break;
				case 1 :
					xe[i]=xuw[i];
					ye[i]=yuw[i];
					break;
				case 2 :
					xe[i]=xvw[i];
					ye[i]=yvw[i];
					break;
				default : break;
			}
			flag_e[i]=kTRUE;			
		    } 
		} // if(flag_uv[i] && flag_uw[i] && flag_vw[i])
		else if(flag_vw[i])
		{
			xe[i]=xvw[i];
			ye[i]=yvw[i];
			flag_e[i]=kTRUE;
		}
		else if(flag_uw[i])
		{
			xe[i]=xuw[i];
			ye[i]=yuw[i];
			flag_e[i]=kTRUE;
		}
		else if(flag_uv[i])
		{
			xe[i]=xuv[i];
			ye[i]=yuv[i];
			flag_e[i]=kTRUE;
		}
		
		// Fill XY histogram for electrons
		
		if (flag_e[i])
			fXYe[i]->Fill(xe[i],ye[i]);

		////////////////////reconstruct xy method X.G. Ren begin////////////////////
		
		if ( (fParamRen->useRenReconst) && !flag_e[i] && ((miss_w[i]+miss_v[i]+miss_u[i])==3) )
		{
			
			fFunction->ReconstructXYuv(tdc[1][i], tdc[2][i], tdc[3][i], tdc[4][i], tdc[7][i],
					fParamRen->median_tusum, fParamRen->width_tusum, 
					fParamRen->median_tvsum, fParamRen->width_tvsum,
					fParamRen->tdc_min, fParamRen->tdc_max, fParamRen->tdcMCP_min, fParamRen->tdcMCP_max, 
					fParame->scaleU, fParame->scaleV, fParame->shiftW, lxuv[i], lyuv[i]);

		    	fFunction->ReconstructXYuw(tdc[1][i], tdc[2][i], tdc[5][i], tdc[6][i], tdc[7][i],
					fParamRen->median_tusum, fParamRen->width_tusum, 
					fParamRen->median_twsum, fParamRen->width_twsum,
					fParamRen->tdc_min, fParamRen->tdc_max, fParamRen->tdcMCP_min, fParamRen->tdcMCP_max, 
					fParame->scaleU, fParame->scaleW, fParame->shiftW, lxuw[i], lyuw[i]);

		    	fFunction->ReconstructXYvw(tdc[3][i], tdc[4][i], tdc[5][i], tdc[6][i], tdc[7][i],
					fParamRen->median_tvsum, fParamRen->width_tvsum, 
					fParamRen->median_twsum, fParamRen->width_twsum,
					fParamRen->tdc_min, fParamRen->tdc_max, fParamRen->tdcMCP_min, fParamRen->tdcMCP_max, 
					fParame->scaleV, fParame->scaleW, fParame->shiftW, lxvw[i], lyvw[i]);


			if ( (fabs(lxuv[i])>0 || fabs(lyuv[i])>0) && (fabs(lxuw[i])>0 || fabs(lyuw[i])>0) && (fabs(lxvw[i])>0 || fabs(lyvw[i])>0) )
			{
				fFunction->GetXYwithUVWlayer(lxuv[i],lyuv[i],lxuw[i],lyuw[i],lxvw[i],lyvw[i],
							     lxe[i],lye[i],fParame->distancemax);
				if(fabs(lxe[i])>0 || fabs(lye[i])>0)
					flag_le[i]=kTRUE;
				else 
					flag_le[i]=kFALSE;
			}
		    	else if (fabs(lxuv[i])>0 || fabs(lyuv[i])>0)
		      	{
				lxe[i]=lxuv[i];
				lye[i]=lyuv[i];
				flag_le[i]=kTRUE;
			}
		    	else if (fabs(lxuw[i])>0 || fabs(lyuw[i])>0)
			{
				lxe[i]=lxuw[i];
				lye[i]=lyuw[i];
				flag_le[i]=kTRUE;
			}
			else if (fabs(lxvw[i])>0 || fabs(lyvw[i])>0)
			{
				lxe[i]=lxvw[i];
				lye[i]=lyvw[i];
				flag_le[i]=kTRUE;
			}
		    	else 
				flag_le[i]=kFALSE;
			if(flag_le[i])
			{
				flag_le[i]=kFALSE;
				rr=sqrt(pow(lxe[i],2)+pow(lye[i],2));
				if(rr>0 && rr<5500)
				{
					fFunction->RotateXY(0,0,fParame->phi,lxe[i],lye[i]);
					flXYe[i]->Fill(lxe[i],lye[i]);
					flag_le[i]=kTRUE;
				}
			}

		    ///////////////////Add reconstructed XY to next step calculations///////
			if(flag_le[i])
			{
		    		xe[i]=lxe[i];
		    		ye[i]=lye[i];
		    		flag_e[i]=flag_le[i];
		    	}
		    ///////////////////Add reconstruct XY to next step calculations END///////

		}
		////////////////////reconstruct method X.G. Ren xy End////////////////////


	} //END for(i=0;i<NUM_ELEC;i++)

// consistency check of electron positions

	if(flag_uv[0] && flag_uw[0])
		fYuv_yuw->Fill((yuv[0]-yuw[0]),yuv[0]);
	if(flag_uv[0] && flag_vw[0])
		fYuv_yvw->Fill((yuv[0]-yvw[0]),yuv[0]);
	if(flag_uw[0] && flag_vw[0])
		fYuw_yvw->Fill((yuw[0]-yvw[0]),yuw[0]);


//--------------------------------//
// ToF of the electrons in [ns]   //
//--------------------------------//

	for (i=0; i<NUM_ELEC; i++)
	{
		Tofe[i]=fParame->TDC_CHAN2NS * (Float_t)(tdc[tdc_e_mcp][i] - tdc[tdc_pulser][last_pulser_hit]) - fParame->to;
		fTe[i]->Fill(Tofe[i]);
		b_te[i] = fcon_te[i]->Test(Tofe[i]);
	}
	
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
//                  calculate recoil ion position                    //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

	for (i=0; i<NUM_ION; i++) // loop through all ion hits
	{
#ifdef HEX_ION_DETECTOR
		
	// recoil pattern (for delayline hex anode)
		miss_a[i]=0;
		miss_b[i]=0;
		miss_c[i]=0;

		pat_r[i]=0;
		flag_r[i]=kFALSE;
		flag_ab[i]=kFALSE;
		flag_ac[i]=kFALSE;
		flag_bc[i]=kFALSE;
		pat_r[i]=
			(fcon_tstart->Test(tdc[tdc_a1][i]) ? 0x1  : 0) +
			(fcon_tstart->Test(tdc[tdc_a2][i]) ? 0x2  : 0) +
			(fcon_tstart->Test(tdc[tdc_b1][i]) ? 0x4  : 0) +
			(fcon_tstart->Test(tdc[tdc_b2][i]) ? 0x8  : 0) +
			(fcon_tstart->Test(tdc[tdc_c1][i]) ? 0x10 : 0) +
			(fcon_tstart->Test(tdc[tdc_c2][i]) ? 0x20 : 0);
		if(pat_r[i]==63) flag_r[i]=kTRUE;
		else if (pat_r[i]==15 || pat_r[i]==31 || pat_r[i]==47)
			{flag_ab[i]=kTRUE; miss_c[i]=1;}
		else if (pat_r[i]==51 || pat_r[i]==55 || pat_r[i]==59)
			{flag_ac[i]=kTRUE; miss_b[i]=1;}
		else if (pat_r[i]==60 || pat_r[i]==61 || pat_r[i]==62)
			{flag_bc[i]=kTRUE; miss_a[i]=1;}
		else 
			{miss_c[i]=1; miss_b[i]=1; miss_a[i]=1;}

		if(flag_r[i] || flag_ab[i]|| flag_ac[i]|| flag_bc[i])
		{
			flag_r[i]=kFALSE;
			flag_ab[i]=kFALSE;
			flag_ac[i]=kFALSE;
			flag_bc[i]=kFALSE;
			XY_ab->Disable();
			XY_ac->Disable();
			XY_bc->Disable();
			
		// Calculate time sum and fill spectra 
			tasum[i] = tdc[tdc_a1][i] + tdc[tdc_a2][i] - (2*tdc[tdc_r_mcp][i]);
			tbsum[i] = tdc[tdc_b1][i] + tdc[tdc_b2][i] - (2*tdc[tdc_r_mcp][i]);
			tcsum[i] = tdc[tdc_c1][i] + tdc[tdc_c2][i] - (2*tdc[tdc_r_mcp][i]);

		   	fTasum[i]->Fill(tasum[i]);
			fTbsum[i]->Fill(tbsum[i]);
			fTcsum[i]->Fill(tcsum[i]);

			b_tasum[i]=fcon_tasum->Test(tasum[i]);
			b_tbsum[i]=fcon_tbsum->Test(tbsum[i]);
			b_tcsum[i]=fcon_tcsum->Test(tcsum[i]);

		// calculate layer coordinates
			a[i] = r_det_pixel2mm * fParamr->scaleU * ((Float_t)(tdc[tdc_a1][i]-tdc[tdc_a2][i]) + (Float_t)gRandom->Rndm()-0.5);
			b[i] = r_det_pixel2mm * fParamr->scaleV * ((Float_t)(tdc[tdc_b1][i]-tdc[tdc_b2][i]) + (Float_t)gRandom->Rndm()-0.5);
			c[i] = r_det_pixel2mm * fParamr->scaleW * ((Float_t)(tdc[tdc_c1][i]-tdc[tdc_c2][i]) + (Float_t)gRandom->Rndm()-0.5) + fParamr->shiftW;
			
		// correct for gap in layers
			a[i] = fHole->CorrectUvalue(a[i]);
			b[i] = fHole->CorrectVvalue(b[i]);
			c[i] = fHole->CorrectWvalue(c[i]);
			
			fA[i]->Fill(a[i]);
			fB[i]->Fill(b[i]);
			fC[i]->Fill(c[i]);
			fATasum[i]->Fill(a[i],tasum[i]);
			fBTbsum[i]->Fill(b[i],tbsum[i]);
			fCTcsum[i]->Fill(c[i],tcsum[i]);

			if(b_tasum[i] && b_tbsum[i] && (a[i]!=NAN) && (b[i]!=NAN))	//positions from ab - layer
			{
				xab[i]= -a[i] - fParamr->xo[i];
				yab[i]= (-0.57735 * a[i] + 1.1547 * b[i]) - fParamr->yo[i];
				fFunction->RotateXY(0, 0, fParamr->phi, xab[i], yab[i]);
				fAb[i]->Fill(xab[i],yab[i]);
				flag_ab[i]=kTRUE;
				XY_ab->SetX (xab[i]); XY_ab->SetY (yab[i]); XY_ab->Enable();
			}

			if(b_tasum[i] && b_tcsum[i] && (a[i]!=NAN) && (c[i]!=NAN))	//positions from ac - layer
			{
				xac[i]= -a[i] - fParamr->xo[i];
				yac[i]= (0.57735 * a[i] + 1.1547 * c[i]) - fParamr->yo[i];
				fFunction->RotateXY(0, 0, fParamr->phi, xac[i], yac[i]);
				fAc[i]->Fill(xac[i],yac[i]);
				flag_ac[i]=kTRUE;
				XY_ac->SetX (xac[i]); XY_ac->SetY (yac[i]); XY_ac->Enable();
			}

			if(b_tbsum[i] && b_tcsum[i] && (b[i]!=NAN) && (c[i]!=NAN))	//positions from bc - layer
			{
				xbc[i]= -b[i] + c[i] - fParamr->xo[i];
				ybc[i]= (0.57735 * b[i] + 0.57735 * c[i]) - fParamr->yo[i];
				fFunction->RotateXY(0, 0, fParamr->phi, xbc[i], ybc[i]);
				fBc[i]->Fill(xbc[i],ybc[i]);
				flag_bc[i]=kTRUE;
				XY_bc->SetX (xbc[i]); XY_bc->SetY (ybc[i]); XY_bc->Enable();
			}
		}  //END if(flag_r[i] || flag_ab[i]|| flag_ac[i]|| flag_bc[i])

		// Combine information of the three layers
		XYr = fHole->GetXYwithHole(XY_ab, XY_ac, XY_bc, i);
		if (XYr->Enabled())
		{
			xr[i] = XYr->X();
			yr[i] = XYr->Y();
			flag_r[i] = kTRUE;
		}
		else 
			fDisabledr->Fill(XYr->X(), XYr->Y());
		
		
#else
	// recoil pattern (for Wedge and Strip)
		flag_r[i]=kFALSE;
		pat_r[i]=
			(adc[0]>0 && adc[0]<3840 ? 0x1 : 0) +
			(adc[1]>0 && adc[1]<3840 ? 0x2 : 0) +
			(adc[2]>0 && adc[2]<3840 ? 0x4 : 0);
		if( pat_r[i]==7 ) flag_r[i]=kTRUE;

	// recoil position (for Wedge and Strip)
		if ( flag_r[i] )
		{
			for(j=0;j<3;j++) q[j]=fParamr->ADCscale[j]*((Float_t)adc[j]+gRandom->Rndm()-.5);
			qsum=q[0]+q[1]+q[2];
			xr[i] = q[0]*fParamr->scalex/qsum + fParamr->shiftx;
			yr[i] = q[1]*fParamr->scaley/qsum + fParamr->shifty;
			fFunction->RotateXY(fParamr->xo[i],fParamr->yo[i],fParamr->phi,xr[i],yr[i]);
		}
#endif	
	// fill histograms
		fPatr[i]->Fill(pat_r[i]);
		if (flag_r[i])
		{
			fXYr[i]->Fill(xr[i],yr[i]);
			fXr[i]->Fill(xr[i]);
			fYr[i]->Fill(yr[i]);
			fXr_Tr[i]->Fill(tr[i],xr[i]);
			fYr_Tr[i]->Fill(tr[i],yr[i]);
			b_poly_r[i]=fPolyConr[i]->Test(xr[i],yr[i]);
			
			if(b_tr[i])
				fXYr_ctr[i]->Fill(xr[i],yr[i]); // position histogram with ToF condition
		}
	} // end ion loop

#ifdef HEX_ION_DETECTOR
// consistency check of ion positions
	if(flag_ab[0] && flag_ac[0])
	{
		fXab_xac->Fill((xab[0]-xac[0]),xac[0]);
		fYab_yac->Fill((yab[0]-yac[0]),yac[0]);
	}
	if(flag_ab[0] && flag_bc[0])
	{
		fXbc_xab->Fill((xbc[0]-xab[0]),xab[0]);
		fYbc_yab->Fill((ybc[0]-yab[0]),yab[0]);
	}
	if(flag_ac[0] && flag_bc[0])
	{
		fXac_xbc->Fill((xac[0]-xbc[0]),xbc[0]);
		fYac_ybc->Fill((yac[0]-ybc[0]),ybc[0]);
	}
#endif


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
	

  } //if(b_tstart)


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

	if (b_tr[0] && b_poly_r[0] && flag_e[0] && flag_e[1]) 
	{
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
