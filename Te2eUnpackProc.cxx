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
  cout << "**** Te2eUnpackProc: Create" << endl;


  Text_t chis[64];
  Text_t chead[64];
  Text_t cdir[16];
  Int_t i,j;


  //// init user analysis objects:

//------------------------//
// Creation of parameters //
//------------------------//

  if(GetParameter("Par elec")==0)
    {// no auto save, create new
      fParame = new Te2eDelaylineParameter("Par elec");
      AddParameter(fParame);
      fParame->scaleU=1.00;
      fParame->scaleV=0.97;
      fParame->scaleW=0.95;
      fParame->shiftW=-280;
      fParame->distancemax=50;
      fParame->xo[0]=-150;
      fParame->yo[0]=-20;
      fParame->phi=0;
      fParame->to=144.26;
      
      fParamt = new Te2eTaCParameter("Par tac");
      AddParameter(fParamt);
      fParamt->useTAC=0;
      fParamt->offTAC=0;
      fParamt->scaleTAC=0;

      fParamr = new Te2eDelaylineParameter("Par rec");
      AddParameter(fParamr);
      fParame->scaleU=1.00;
      fParame->scaleV=0.97;
      fParame->scaleW=0.95;
      fParame->shiftW=-280;
      fParame->distancemax=50;
      fParame->xo[0]=-150;
      fParame->yo[0]=-20;
      fParamr->phi=-150;

      fParamDuerr = new Te2eRecoDParameter("Par Duerr reconst");
      AddParameter(fParamDuerr);
      fParamRen = new Te2eRecoRParameter("Par Ren reconst");
      AddParameter(fParamRen);
      
      cout << "**** Te2eUnpackProc: Created parameter" << endl;

    }
  else // got them from autosave file, restore pointers
    {
      fParame=(Te2eDelaylineParameter *)GetParameter("Par elec");
      fParamt=(Te2eTaCParameter *)GetParameter("Par tac");
      fParamr=(Te2eDelaylineParameter *)GetParameter("Par rec");
      fParamDuerr=(Te2eRecoDParameter *)GetParameter("Par Duerr reconst");
      fParamRen=(Te2eRecoRParameter *)GetParameter("Par Ren reconst");
      cout << "**** Te2eUnpackProc: Restored parameter from autosave" << endl;
    }

    // Creation of pointer to UserFunctions
    fFunction = new UserFunction();


// -----------------------------------------------------------------//
// Creation of histograms (check if restored from auto save file):  //
// -----------------------------------------------------------------//

// ---- histograms for the electrons ----- //

	for(j = 0; j<3; j++)  // loop through all electron hits
	{
		for(i =0;i<num_chan;i++) // loop through all TDC channels for raw histograms
		{
			sprintf(chis,"RawTdc%1d%1d",i,j+1);  sprintf(chead,"TDC channel %1d Hit %1d",i,j+1);
			sprintf(cdir,"raw/TDC/Hit%1d",j+1);
			fRawTdc[i][j] = fFunction->MakeH1I (chis,chead,1<<12,1,1<<21,cdir);
		}

        	sprintf(cdir, "Unpack/e%1d", j+1); // make a folder for each electron

        	sprintf(chis,"XYe%1d",j+1); sprintf(chead,"electron position hit %d",j+1);
        	fXYe[j] = fFunction->MakeH2I(chis,chead,300,-6000,6000,300,-6000,6000, cdir);
		sprintf(chis,"XYe%1d_ctr",j+1); sprintf(chead,"electron position hit %d, tr and rade conditions apply",j+1);
		fXYe_ctr[j] = fFunction->MakeH2I(chis,chead,300,-6000,6000,300,-6000,6000, cdir);
		sprintf(chis,"te%1d",j+1); sprintf(chead,"electron Time of Flight%1d in ns",j+1);
		fTe[j] = fFunction->MakeH1I (chis,chead,2000,1,1000, cdir);
		sprintf(chis,"RadET%1d",j+1); sprintf(chead,"electron radius vs. TOF hit %d",j+1);
		fRadet[j] = fFunction->MakeH2I (chis,chead,5000,0,1250,300,1,6000, cdir);
		sprintf(chis,"Rade%1d",j+1); sprintf(chead,"electron radius hit %d",j+1);
		fRade[j] = fFunction->MakeH1I (chis,chead,300,1,6000, cdir);
        	sprintf(chis,"pat_e%1d",j+1); sprintf(chead,"electron pattern Hit %1d",j+1);
		fPate[j] = fFunction->MakeH1I (chis,chead,64,1,64, cdir);
		sprintf(chis,"lXYe%1d",j+1); sprintf(chead,"reconstructed lost electron position hit %d",j+1);
		flXYe[j] = fFunction->MakeH2I(chis,chead,300,-6000,6000,300,-6000,6000, cdir);

 		sprintf(cdir,"Unpack/e%1d/uvw",j+1); // make a subfolder for each electron containing the information on the three delay-line layers

    	// histograms containing delay-line time sums
  	   	sprintf(chis,"tu_sum%1d",j+1); sprintf(chead,"TU_SUM Hit %1d",j+1);
		fTusum[j] = fFunction->MakeH1F (chis,chead,10000,1,20000, cdir);
		sprintf(chis,"tv_sum%1d",j+1); sprintf(chead,"TV_SUM Hit %1d",j+1);
		fTvsum[j] = fFunction->MakeH1F (chis,chead,10000,1,20000, cdir);
		sprintf(chis,"tw_sum%1d",j+1); sprintf(chead,"TW_SUM Hit %1d",j+1);
		fTwsum[j] = fFunction->MakeH1F (chis,chead,10000,1,20000, cdir);

	// histograms containing xy-pictures generated from either two layers
		sprintf(chis,"uv%1d",j+1); sprintf(chead,"electron position uv-layer %1d",j+1);
		fUv[j] = fFunction->MakeH2I (chis,chead,600,-6000,6000,600,-6000,6000, cdir);
		sprintf(chis,"uw%1d",j+1); sprintf(chead,"electron position uw-layer %1d",j+1);
		fUw[j] = fFunction->MakeH2I (chis,chead,600,-6000,6000,600,-6000,6000, cdir);
		sprintf(chis,"vw%1d",j+1); sprintf(chead,"electron position vw-layer %1d",j+1);
		fVw[j] = fFunction->MakeH2I (chis,chead,600,-6000,6000,600,-6000,6000, cdir);
	}

        // histograms for center checking and angular distribution of electrons
	fXy[0] = fFunction->MakeH2I ("xy_e1","checking center, radius condition applies",300,-299,300,300,-299,300, "Unpack/e1");
	fXy[1] = fFunction->MakeH2I ("xy_e2","checking center, radius condition applies",300,-299,300,300,-299,300, "Unpack/e2");
	fPhixy_e[0] = fFunction->MakeH1I ("Phixy_e1","Azimuthal angle 1, radius condition applies",180,1,360, "Unpack/e1");
	fPhixy_e[1] = fFunction->MakeH1I ("Phixy_e2","Azimuthal angle 2, radius condition applies",180,1,360, "Unpack/e2");
	
	// Histograms with additional raw data for electrons
	fU = fFunction->MakeH1I ("U","U - Layer",600,-6000,6000, "Unpack/e_check");
	fV = fFunction->MakeH1I ("V","V - Layer",600,-6000,6000, "Unpack/e_check");
	fW = fFunction->MakeH1I ("W","W - Layer",600,-6000,6000, "Unpack/e_check");

	// Histograms to check behaviour of the delay line anode for electrons
	fYuv_yuw = fFunction->MakeH2I ("Yuv_Yuw","y(uv) - y(uw) vs y(uv)",100,-500,500,250,-5000,5000, "Unpack/e_check");
	fXuv_xvw = fFunction->MakeH2I ("Xuv_Xvw","x(uv) - x(vw) vs x(uv)",100,-500,500,250,-5000,5000, "Unpack/e_check");
	fYuv_yvw = fFunction->MakeH2I ("Yuv_Yvw","y(uv) - y(vw) vs y(uv)",100,-500,500,250,-5000,5000, "Unpack/e_check");
	fYuw_yvw = fFunction->MakeH2I ("Yuw_Yvw","y(uw) - y(vw) vs y(vw)",100,-500,500,250,-5000,5000, "Unpack/e_check");
	fDuDt = fFunction->MakeH2I ("DuDt","Koordinate Difference vs ToF Difference",201,0,200,1001,-5000,5000, "Unpack/e_check");
	fDvDt = fFunction->MakeH2I ("DvDt","Koordinate Difference vs ToF Difference",201,0,200,1001,-5000,5000, "Unpack/e_check");
	fDwDt = fFunction->MakeH2I ("DwDt","Koordinate Difference vs ToF Difference",201,0,200,1001,-5000,5000, "Unpack/e_check");
	fUTusum = fFunction->MakeH2I ("UTusum","Time sum vs. Koord  U-Layer",300,-6000,6000,500,5000,20000, "Unpack/e_check");
	fVTvsum = fFunction->MakeH2I ("VTvsum","Time sum vs. Koord  V-Layer",300,-6000,6000,500,5000,20000, "Unpack/e_check");
	fWTwsum = fFunction->MakeH2I ("WTwsum","Time sum vs. Koord  W-Layer",600,-6000,6000,500,5000,20000, "Unpack/e_check");

	// Histograms related to the ADC
	fAdc[0] = fFunction->MakeH1I ("ADC1","Wedge",1000,1,5000,"raw/ADC");
	fAdc[1] = fFunction->MakeH1I ("ADC2","Strip",1000,1,5000,"raw/ADC");
	fAdc[2] = fFunction->MakeH1I ("ADC3","Maeander",1000,1,5000,"raw/ADC");
	fPatr = fFunction->MakeH1I ("pat_r","recoil pattern",8,1,8,"raw/ADC");
        fTr_TAC = fFunction->MakeH2F ("Tr_TAC","Tr vs. TAC",300,0,10000,300,0,10000,"raw/ADC");

//---- Histograms for the recoil ion ----//

	fXYr = fFunction->MakeH2I ("XYr","recoil ion position",500,1,1000,500,1,1000, "Unpack/recoil");
	fXYr_ctr = fFunction->MakeH2I ("XYr_ctr","recoil ion position",500,1,1000,500,1,1000, "Unpack/recoil");
	fXr = fFunction->MakeH1I ("Xr","recoil ion x-position",500,1,1000, "Unpack/recoil");
	fYr = fFunction->MakeH1I ("Yr","recoil ion y-position",500,1,1000, "Unpack/recoil");
	fTr = fFunction->MakeH1I ("Tr","recoil ion Time-of-Flight corrected by electron t0",8000,1,80000, "Unpack/recoil");
	fTr_Te1 = fFunction->MakeH2I ("Tr_Te1","recoil ion ToF vs. electron 1 ToF",1000,1,50000,1250,1,1250, "Unpack/recoil");
	fTe1Tr_Te1 = fFunction->MakeH2I ("Te1Tr_Te1","ToF recoil minus electron 1 vs ToF electron 1",1000,1,50000,6250,1,1250, "Unpack/recoil");
	fTe1Tr_Te = fFunction->MakeH2I ("Te1Tr_Te","ToF recoil minus electron 1 vs ToF electron 1 and 2",1000,1,50000,1250,1,25000, "Unpack/recoil");

	// Histograms with additional raw data for ions (Hex Anode)
	sprintf(cdir, "Unpack/recoil/abc");
	fA = fFunction->MakeH1I ("A","A - Layer",600,-6000,6000, cdir);
	fB = fFunction->MakeH1I ("B","B - Layer",600,-6000,6000, cdir);
	fC = fFunction->MakeH1I ("C","C - Layer",600,-6000,6000, cdir);

    	// histograms containing delay-line time sums for ions
	fTasum = fFunction->MakeH1F ("ta_sum","Time Sum Layer A",10000,1,20000, cdir);
	sprintf(chis,"tb_sum",j+1); sprintf(chead,"TV_SUM Hit %1d",j+1);
	fTbsum = fFunction->MakeH1F (chis,chead,10000,1,20000, cdir);
	sprintf(chis,"tc_sum",j+1); sprintf(chead,"TW_SUM Hit %1d",j+1);
	fTcsum = fFunction->MakeH1F (chis,chead,10000,1,20000, cdir);

	// histograms containing xy-pictures generated from either two layers for ions
	sprintf(chis,"uv%1d",j+1); sprintf(chead,"electron position uv-layer %1d",j+1);
	fUv[j] = fFunction->MakeH2I (chis,chead,600,-6000,6000,600,-6000,6000, cdir);
	sprintf(chis,"uw%1d",j+1); sprintf(chead,"electron position uw-layer %1d",j+1);
	fUw[j] = fFunction->MakeH2I (chis,chead,600,-6000,6000,600,-6000,6000, cdir);
	sprintf(chis,"vw%1d",j+1); sprintf(chead,"electron position vw-layer %1d",j+1);
	fVw[j] = fFunction->MakeH2I (chis,chead,600,-6000,6000,600,-6000,6000, cdir);
	
	// other Histograms
	fReconstruct = fFunction->MakeH1I ("Reconstruct","Reconstruct Event Counter",2001, -1000,1000, "Unpack");
	fCounter=fFunction->MakeH1I("Counter","Occurences",500,1,500, "Unpack");
  	fCounter=fFunction->MakeH1I("Counter","Occurences",500,1,500, "Unpack");

      	cout << "**** Te2eUnpackProc: Created histograms" << endl;

//---------------------//
// Create conditions   //
//---------------------//

	// Time-sum conditions
	fcon_tusum= fFunction->MakeWinCond("c_tusum", "Condition Time sume U-Layer", 11792, 12232, "Unpack/TDC", "tu_sum1" );
	fcon_tvsum= fFunction->MakeWinCond("c_tvsum", "Condition Time sume V-Layer", 11123, 11334, "Unpack/TDC", "tv_sum1" );
	fcon_twsum= fFunction->MakeWinCond("c_twsum", "Condition Time sume W-Layer", 11368, 11658, "Unpack/TDC", "tw_sum1" );
	
	// Condition to allow Analysis for an event
	fcon_tstart= fFunction->MakeWinCond("c_tstart", "Condition t_start", 0, 2200000, "Unpack", "RawTdc11" );
	
	// Recoil ion Time of Flight condition
	fcon_tr= fFunction->MakeWinCond("c_tr", "Condition recoil ion ToF", 15946, 16219, "Unpack", "Tr" );
	
	// Electron Time of Flight conditions
	fcon_te[0]= fFunction->MakeWinCond("c_te1", "Condition electron 1 ToF", 38, 68, "Unpack", "te1" );
	fcon_te[1]= fFunction->MakeWinCond("c_te2", "Condition electron 2 ToF", 68, 256, "Unpack", "te2" );
	fcon_te[2]= fFunction->MakeWinCond("c_te3", "Condition electron 3 ToF", 88, 256, "Unpack", "te3" );
	
	// Electron radius conditions
	fcon_rade[0]= fFunction->MakeWinCond("c_rade1", "Condition electron 1 radius", 38, 68, "Unpack", "Rade1" );
	fcon_rade[1]= fFunction->MakeWinCond("c_rade2", "Condition electron 2 radius", 68, 256, "Unpack", "Rade2" );
	fcon_rade[2]= fFunction->MakeWinCond("c_rade3", "Condition electron 3 radius", 88, 256, "Unpack", "Rade3" );
	
	// Polygon conditions
	Double_t xvalues[5]={360,360,650,650,360}; // X values for polygon points
	Double_t yvalues[5]={100,680,680,100,100}; // Y values for polygon points
	fPolyCone= fFunction->MakePolyCond("Poly_e", "Polygon condition electrons", 5, xvalues, yvalues, "Unpack", "XYe1");
	fPolyConr= fFunction->MakePolyCond("Poly_r", "Polygon condition recoil ion", 5, xvalues, yvalues, "Unpack", "XYr_ctr");

      	cout << "**** Te2eUnpackProc: Created conditions" << endl;

  if (GetPicture("PicXYr")==0)
  {// no auto save, create new
      // in the upper two pads, the condition limits can be set,
      // in the lower two pads, the resulting histograms are shown
	fpXYr = new TGo4Picture("PicXYr","recoil position picture");
	fpXYr->AddObject(fXYr);
	fpXYr->SetDrawOption("COL");
	AddPicture(fpXYr);

	for(i=0;i<3;i++)
	{
		sprintf(chis,"PicXYe%1d",i+1); sprintf(chead,"electron position picture hit %d",i+1);
		fpXYe[i] = new TGo4Picture(chis,chead);
		fpXYe[i]->AddObject(fXYe[i]);
		fpXYe[i]->SetDrawOption("COL");
		AddPicture(fpXYe[i]);
	}
  }
  else  // got them from autosave file, restore pointers
  {
	fpXYr = GetPicture("PicXYr");
	for(i=0;i<3;i++)
	{
		sprintf(chis,"PicXYe%1d",i+1);
		fpXYe[i] = GetPicture(chis);
	}

      cout << "**** Te2eUnpackProc: Restored pictures from autosave" << endl;
  }

}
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

  Int_t rtdc[16][3];              /////////reconstruct tdc////////////

  // ****** VME-Module declarations ******
  Int_t adc_c=0,tdc_c=0, adc_reg[num_adc_chan]={-1};
  Int_t TDCEvent[num_hit*num_chan]={-1},ADCEvent[20]={-1};


  Int_t pat_e[3]={0,0,0}, tusum[3]={0,0,0}, tvsum[3]={0,0,0}, twsum[3]={0,0,0};;
  Bool_t b_tstart=kFALSE, b_tusum[3]={kFALSE,kFALSE,kFALSE}, b_tvsum[3]={kFALSE,kFALSE,kFALSE}, b_twsum[3]={kFALSE,kFALSE,kFALSE};
  Bool_t b_poly_r=kFALSE;
  Bool_t b_te[3]={kFALSE,kFALSE,kFALSE};
  Bool_t flag_uv[3]={kFALSE,kFALSE,kFALSE}, flag_uw[3]={kFALSE,kFALSE,kFALSE},
          flag_vw[3]={kFALSE,kFALSE,kFALSE}, flag_e[3]={kFALSE,kFALSE,kFALSE};
  Int_t test, temp, choice;
  Int_t last_pulser_hit;
  Float_t u[3], v[3], w[3], xuv[3], xuw[3], xvw[3], yuv[3], yuw[3], yvw[3], xe[3], ye[3], Tofe[3], rade[3];

  Int_t adc[3];
  Bool_t flag_r=kFALSE, b_tr=kFALSE;
  Int_t pat_r=0;
  Float_t q[3],qsum,xr,yr,tr,tactr,rnd;

  Int_t miss_u[3], miss_v[3], miss_w[3];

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
  if(fInput->GetTrigger() > 11)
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
  adc[0]=adc_reg[0];
  adc[1]=adc_reg[1];
  adc[2]=adc_reg[2];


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
//************Find the proper time of the pulser ************
   i=0;
   while(i<num_hit && fcon_tstart->Test(tdc[0][i]))
       	i++;
   last_pulser_hit=i-1;
   fCounter->Fill((last_pulser_hit+1)*10);

  //********** Fill ADC-spectra *********
  for(i=0;i<3;i++)
	if(adc[i]>0 && adc[i] < 3840)  
		fAdc[i]->Fill(adc[i]);


  // now fill tdc histograms
  for(i=0;i<num_chan;i++)
      	for(j=0;j<num_hit;j++)
      	{
		fRawTdc[i][j]->Fill(tdc[i][j]);
		rtdc[i][j]=tdc[i][j];      ////////////for reconstruction
	}
  b_tstart=(fcon_tstart->Test(tdc[7][0]));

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
    	      for(j=0;j<3;j++)
    		  tdc[i][j]=rtdc[i][j];
    }
    //////////////////////Reconstruct Events method M. Duerr END///////////////////////


// Create electron pattern (contains information, which layer has a valid electron count)

      for(i=0;i<3;i++)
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
		(fcon_tstart->Test(tdc[1][i]) ? 0x1  : 0) +
		(fcon_tstart->Test(tdc[2][i]) ? 0x2  : 0) +
		(fcon_tstart->Test(tdc[3][i]) ? 0x4  : 0) +
		(fcon_tstart->Test(tdc[4][i]) ? 0x8  : 0) +
		(fcon_tstart->Test(tdc[5][i]) ? 0x10 : 0) +
		(fcon_tstart->Test(tdc[6][i]) ? 0x20 : 0);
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
      } //for(i=0;i<3;i++)


//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                   calculate electron positions                   //
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
// checking time sum for each layer
	for(i=0;i<3;i++)
	{
	    	if(flag_e[i] || flag_uv[i]|| flag_uw[i]|| flag_vw[i])
	    	{
			flag_e[i]=kFALSE;
			flag_uv[i]=kFALSE;
			flag_uw[i]=kFALSE;
			flag_vw[i]=kFALSE;
			tusum[i] = tdc[1][i] + tdc[2][i] - (2*tdc[7][i]);
			tvsum[i] = tdc[3][i] + tdc[4][i] - (2*tdc[7][i]);
			twsum[i] = tdc[5][i] + tdc[6][i] - (2*tdc[7][i]);

		   	fTusum[i]->Fill(tusum[i]);
			fTvsum[i]->Fill(tvsum[i]);
			fTwsum[i]->Fill(twsum[i]);

			b_tusum[i]=fcon_tusum->Test(tusum[i]);
			b_tvsum[i]=fcon_tvsum->Test(tvsum[i]);
			b_twsum[i]=fcon_twsum->Test(twsum[i]);



			u[i]=fParame->scaleU*((Float_t)(tdc[1][i]-tdc[2][i])+(Float_t)gRandom->Rndm()-0.5);
			v[i]=fParame->scaleV*((Float_t)(tdc[3][i]-tdc[4][i])+(Float_t)gRandom->Rndm()-0.5);
			w[i]=fParame->scaleW*((Float_t)(tdc[5][i]-tdc[6][i])+(Float_t)gRandom->Rndm()-0.5)+fParame->shiftW;
			fU->Fill(u[0]);
			fV->Fill(v[0]);
			fW->Fill(w[0]);
			fUTusum->Fill(u[0],tusum[0]);
			fVTvsum->Fill(v[0],tvsum[0]);
			fWTwsum->Fill(w[0],twsum[0]);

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
		////////////////////reconstruct method X.G. Renxy End////////////////////


	} //END for(i=0;i<3;i++)

//--------------------------------//
// ToF of the electrons in [ns]   //
//--------------------------------//

	// 1st electron
	Tofe[0]=0.025*(Float_t)(tdc[7][0]-tdc[0][last_pulser_hit])-fParame->to;
	fTe[0]->Fill(Tofe[0]);
	//fTe[1]->Fill(tdc[9][0]-tdc[0][0]+25000);
	b_te[0] = fcon_te[0]->Test(Tofe[0]);
	
	// 2nd electron
	if (fcon_tstart->Test(tdc[7][1]))
	{
	  	Tofe[1]=0.025*(Float_t)(tdc[7][1]-tdc[0][last_pulser_hit])-fParame->to;
	        fTe[1]->Fill(Tofe[1]);
		b_te[1] = fcon_te[1]->Test(Tofe[1]);
	}

	// 3rd electron
	if (fcon_tstart->Test(tdc[7][2]))
	{
		Tofe[2]=0.025*(Float_t)(tdc[7][2]-tdc[0][last_pulser_hit])-fParame->to;
		fTe[2]->Fill(Tofe[2]);
		b_te[2] = fcon_te[2]->Test(Tofe[2]);
	}
	
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                  calculate recoil ion Time-of-Flight              //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

// 	if(b_tr && flag_e[0] & flag_e[1])    //needs ToF of the electron
// 	{
	    	tr = (tdc[8][0]-tdc[0][last_pulser_hit])*0.025-fParame->to; // the recoil ion time-of-flight is corrected by the same t0 as the electron, because this defines time of reaction
		fTr->Fill(tr);
                if((fParamt->useTAC)==1)   // use TAC for TOF measurement
		{
                	tactr=Tofe[0]+adc[3]*(fParamt->scaleTAC)+(fParamt->offTAC);
                	fTr_TAC->Fill(tactr,tr);
                	rnd = ((Float_t)gRandom->Rndm())*10000;		
                	fTr_TAC->Fill(rnd,rnd);	
                	tr=tactr;
                }
		b_tr=fcon_tr->Test(tr);
// 	}



// Here flag for good electron (time+pos) is set !!
        for(i=0;i<3;i++)
	{
 		if(flag_e[i] && b_te[i] && b_tr)
 		{
		    rade[i]=sqrt( pow(xe[i], 2) + pow(ye[i], 2) );
		    if (fcon_rade[i]->Test(rade[i])) 
		    	fXYe_ctr[i]->Fill(xe[i],ye[i]);
		    fRadet[i]->Fill(Tofe[i],rade[i]);
		    fRade[i]->Fill(rade[i]);

		    // Fill electron ToF Spectra
//			fTe[i]->Fill(Tofe[i]);
		}
		else flag_e[i]=kFALSE;
	}
// consitency check off postitions

	if(flag_uv[0] && flag_uw[0])
		fYuv_yuw->Fill((yuv[0]-yuw[0]),yuv[0]);
	
	if(flag_uv[0] && flag_vw[0])
	{
		fXuv_xvw->Fill((xuv[0]-xvw[0]),xuv[0]);
		fYuv_yvw->Fill((yuv[0]-yvw[0]),yuv[0]);
	}
	if(flag_uw[0] && flag_vw[0])
		fYuw_yvw->Fill((yuw[0]-yvw[0]),yvw[0]);


  } //if(b_tstart)


// fill check for center histograms for the electrons
  if(b_tr)
      for(i=0;i<2;i++)
	  if(flag_e[i] && (fcon_rade[i]->Test(rade[i])))
	  {
	      fXy[i]->Fill(xe[i],ye[i]);
	      // calculate azimuthal angle
	      fPhixy_e[i]->Fill(fFunction->AzimuthalAngle(xe[i],ye[i],0,0)*180/3.14);
	  }
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                  calculate recoil ion position                    //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

// recoil pattern
	flag_r=kFALSE;
	pat_r=
		(adc[0]>0 && adc[0]<3840 ? 0x1 : 0) +
		(adc[1]>0 && adc[1]<3840 ? 0x2 : 0) +
		(adc[2]>0 && adc[2]<3840 ? 0x4 : 0);
	if( pat_r==7 ) flag_r=kTRUE;
	fPatr->Fill(pat_r);

	if ( flag_r )
	{
		for(i=0;i<3;i++) q[i]=fParamr->ADCscale[i]*((Float_t)adc[i]+gRandom->Rndm()-.5);
		qsum=q[0]+q[1]+q[2];
		xr=q[0]*fParamr->scalex/qsum + fParamr->shiftx;
		yr=q[1]*fParamr->scaley/qsum + fParamr->shifty;
		fFunction->RotateXY(fParamr->xo,fParamr->yo,fParamr->phi,xr,yr);
		fXYr->Fill(xr,yr);
		fXr->Fill(xr);
		fYr->Fill(yr);
		b_poly_r=fPolyConr->Test(xr,yr);
	}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                  Handle Coincidences and other stuff              //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

       	fTr_Te1->Fill(tr,Tofe[0]);
	fTe1Tr_Te1->Fill(tr-Tofe[0],Tofe[0]);

	if(flag_e[0] && flag_e[1])
	{
	    fTe1Tr_Te->Fill(tr-Tofe[1],Tofe[0]);
	    fTe1Tr_Te->Fill(tr-Tofe[1],Tofe[1]);
	}

	//        b_tr=fcon_tr->Test(tr-Tofe[1]);

	if(b_tr)
	{
	    fXYr_ctr->Fill(xr,yr);
	}




	if((flag_uv[0] && flag_uv[1]) || (flag_uw[0] && flag_uw[1]))
	    fDuDt->Fill(Tofe[1]-Tofe[0],u[1]-u[0]);

	if((flag_uv[0] && flag_uv[1]) || (flag_vw[0] && flag_vw[1]))
	    fDvDt->Fill(Tofe[1]-Tofe[0],v[1]-v[0]);

	if((flag_uw[0] && flag_uw[1]) || (flag_vw[0] && flag_vw[1]))
	    fDwDt->Fill(Tofe[1]-Tofe[0],w[1]-w[0]);


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                  write data to output event                       //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//


	for(i=0; i<3; i++)
	{
  		poutevt->fiFlage[i]=flag_e[i];
  		poutevt->fiXe[i]=xe[i];
  		poutevt->fiYe[i]=ye[i];
  		poutevt->fiU[i]=u[i];
	  	poutevt->fiTe[i]=Tofe[i];
  	}
	poutevt->fiFlagr=flag_r;
	poutevt->fiXr=xr;
	poutevt->fiYr=yr;
	poutevt->fiTr=tr;

	if (b_tr && b_poly_r && flag_e[0] && flag_e[1]) poutevt->SetValid(kTRUE);
	else poutevt->SetValid(kFALSE);

//	delete fFunction;
  return;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------
