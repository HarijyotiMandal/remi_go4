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
  Text_t ccon[16];
  Int_t i,j;


  //// init user analysis objects:


  // Creation of parameters (check if restored from auto save file):
  if(GetParameter("Par elec")==0)
    {// no auto save, create new
      fParame = new Te2eParameter("Par elec");
      AddParameter(fParame);
      fParame->scalex=1.00;
      fParame->scaley=0.97;
      fParame->scalez=0.95;
      fParame->shiftx=-280;
      fParame->shifty=1;
      fParame->xo[0]=-150;
      fParame->yo[0]=-20;
      fParame->xo[1]=-150;
      fParame->yo[1]=-20;
      fParame->xo[2]=-150;
      fParame->yo[2]=-20;
      fParame->phi=240;
      fParame->to=-144.26;
      fParame->q[0]=3.84;
      fParame->qoff[0]=780; fParame->qoff[1]=780; fParame->qoff[2]=780;

      fParamr = new Te2eParameter("Par rec");
      AddParameter(fParamr);
      fParamr->scalex=2800;
      fParamr->scaley=2800;
      fParamr->shiftx=-100;
      fParamr->shifty=-300;
      fParamr->xo[0]=580;
      fParamr->yo[0]=450;
      fParamr->phi=-150;
      fParamr->q[0]=1.3; fParamr->q[1]=0.9; fParamr->q[2]=2.3;
      fParamr->qoff[0]=0; fParamr->qoff[1]=0; fParamr->qoff[2]=0;

      cout << "**** Te2eProc: Created parameter" << endl;


    }
  else // got them from autosave file, restore pointers
    {
      fParame=(Te2eParameter *)GetParameter("Par elec");
      fParamr=(Te2eParameter *)GetParameter("Par rec");
      cout << "**** Te2eProc: Restored parameter from autosave" << endl;
    }

    // Creation of pointer to UserFunctions
    fFunction = new UserFunction();



  // Creation of histograms (check if restored from auto save file):
  if(GetHistogram("raw/TDC/Hit1/RawTdc01")==0) // this will be removed once all Histograms are created via the make-functions
    {// no auto save, create new
	for(j = 0; j<3; j++)  // loop through all electron hits
	{
		for(i =0;i<num_chan;i++) // loop through all TDC channels for raw histograms
		{
			sprintf(chis,"RawTdc%1d%1d",i,j+1);  sprintf(chead,"TDC channel %1d Hit %1d",i,j+1);
			sprintf(cdir,"raw/TDC/Hit%1d",j+1);
			fRawTdc[i][j] = fFunction->MakeH1I (chis,chead,1<<12,1,1<<21,cdir);
		}
        sprintf(cdir, "Unpack/electron%1d", j+1); // make a folder for each electron
        sprintf(chis,"XYe%1d",j+1); sprintf(chead,"electron position hit %d",j+1);
        fXYe[j] = fFunction->MakeH2I(chis,chead,300,-6000,6000,300,-6000,6000, cdir);
		sprintf(chis,"XYe%1d_ctr",j+1); sprintf(chead,"electron position hit %d",j+1);
		fXYe_ctr[j] = fFunction->MakeH2I(chis,chead,300,-299,300,300,-299,300, cdir);
		AddHistogram(fXYe_ctr[j],"condition_tr");
		sprintf(chis,"te%1d",j+1); sprintf(chead,"electron Time of Flight%1d in ns",j+1);
		fTe[j] = fFunction->MakeH1I (chis,chead,2000,1,1000, cdir);
		sprintf(chis,"RadET%1d",j+1); sprintf(chead,"electron radius vs. TOF hit %d",j+1);
		fRadet[j] = fFunction->MakeH2I (chis,chead,5000,0,1250,300,1,6000, cdir);
        sprintf(chis,"pat_e%1d",j+1); sprintf(chead,"electron pattern Hit %1d",j+1);
		fPate[j] = fFunction->MakeH1I (chis,chead,64,1,64, cdir);
		sprintf(chis,"lXYe%1d",j+1); sprintf(chead,"reconstructed lost electron position hit %d",j+1);
		flXYe[j] = fFunction->MakeH2I(chis,chead,300,-6000,6000,300,-6000,6000, cdir);

 		sprintf(cdir,"Unpack/electron%1d/uvw",j+1); // make a subfolder for each electron containing the information on the three delay-line layers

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
	fYuv_yuw     = fFunction->MakeH2I ("Yuv_Yuw","y(uv) - y(uw) vs y(uv)",100,-500,500,250,-5000,5000, "Unpack/check");
	fXuv_xvw     = fFunction->MakeH2I ("Xuv_Xvw","x(uv) - x(vw) vs x(uv)",100,-500,500,250,-5000,5000, "Unpack/check");
	fYuv_yvw     = fFunction->MakeH2I ("Yuv_Yvw","y(uv) - y(vw) vs y(uv)",100,-500,500,250,-5000,5000, "Unpack/check");
	fYuw_yvw     = fFunction->MakeH2I ("Yuw_Yvw","y(uw) - y(vw) vs y(vw)",100,-500,500,250,-5000,5000, "Unpack/check");
	fXy[0]       = fFunction->MakeH2I ("xy_e1","checking center",300,-299,300,300,-299,300, "Unpack/check");
	fXy[1]       = fFunction->MakeH2I ("xy_e2","checking center",300,-299,300,300,-299,300, "Unpack/check");
	fPhixy_e[0]  = fFunction->MakeH1I ("Phixy_e1","Azimuthal angle 1",180,1,360, "Unpack/check");
	fPhixy_e[1]  = fFunction->MakeH1I ("Phixy_e2","Azimuthal angle 2",180,1,360, "Unpack/check");
	fTac[0]     = new TH1I ("TAC1","Time-of-flight 1",1000,1,5000);
	AddHistogram(fTac[0],"raw/ADC");
	fTac[1]     = new TH1I ("TAC2","Time-of-flight 2",3840,1,3840);
	AddHistogram(fTac[1],"raw/ADC");
	fAdc[0]     = new TH1I ("ADC1","Wedge",1000,1,5000);
	AddHistogram(fAdc[0],"raw/ADC");
	fAdc[1]     = new TH1I ("ADC2","Strip",1000,1,5000);
	AddHistogram(fAdc[1],"raw/ADC");
	fAdc[2]     = new TH1I ("ADC3","Maeander",1000,1,5000);
	AddHistogram(fAdc[2],"raw/ADC");
	fPatr     = new TH1I ("pat_r","recoil pattern",8,1,8);
	AddHistogram(fPatr,"raw/ADC");
	fXYr     = new TH2I ("XYr","recoil ion position",500,1,1000,500,1,1000);
	AddHistogram(fXYr);
	fXYr_ctr     = new TH2I ("XYr_ctr","recoil ion position",500,1,1000,500,1,1000);
	AddHistogram(fXYr_ctr,"condition_tr");
	fXr     = new TH1I ("Xr","recoil ion x-position",500,1,1000);
	AddHistogram(fXr);
	fYr     = new TH1I ("Yr","recoil ion y-position",500,1,1000);
	AddHistogram(fYr);
	fTacXr     = new TH2I ("TacXr","Tac vs recoil ion x-position",1024,1,1<<21,500,1,1000);
	AddHistogram(fTacXr);
	fTacYr     = new TH2I ("TacYr","Tac vs recoil ion y-position",1024,1,1<<21,500,1,1000);
	AddHistogram(fTacYr);
	fTr     = new TH1I ("Tr","recoil ion Time-of-Flight",5000,1,50000);
	AddHistogram(fTr);
	fTeTr1     = new TH2I ("Te_Tr1","electron 1 TOF vs. tac",1000,1,50000,1250,1,1250);
	AddHistogram(fTeTr1);
	fTeTr2     = new TH2I ("Te_Tr2","electron 2 TOF vs. tac",1000,1,50000,6250,1,1250);
	AddHistogram(fTeTr2);
	fTeTr3     = new TH2I ("Te_Tr3","electron 2 TOF vs. tac1",1000,1,50000,1250,1,25000);
	AddHistogram(fTeTr3);
	fDuDt     = new TH2I ("DuDt","Koordinate Difference vs ToF Difference",201,0,200,1001,-5000,5000);
	AddHistogram(fDuDt);
	fDvDt     = new TH2I ("DvDt","Koordinate Difference vs ToF Difference",201,0,200,1001,-5000,5000);
	AddHistogram(fDvDt);
	fDwDt     = new TH2I ("DwDt","Koordinate Difference vs ToF Difference",201,0,200,1001,-5000,5000);
	AddHistogram(fDwDt);
	fUTusum     = new TH2I ("UTusum","Time sum vs. Koord  U-Layer",300,-6000,6000,500,5000,20000);
	AddHistogram(fUTusum);
	fVTvsum     = new TH2I ("VTvsum","Time sum vs. Koord  V-Layer",300,-6000,6000,500,5000,20000);
	AddHistogram(fVTvsum);
	fWTwsum     = new TH2I ("WTwsum","Time sum vs. Koord  W-Layer",600,-6000,6000,500,5000,20000);
	AddHistogram(fWTwsum);
	fReconstruct = new TH1I ("Reconstruct","Reconstruct Event Counter",2001, -1000,1000);
	AddHistogram(fReconstruct);
	fU   = new TH1I ("U","U - Layer",600,-6000,6000);
	AddHistogram(fU);
	fV   = new TH1I ("V","V - Layer",600,-6000,6000);
	AddHistogram(fV);
	fW   = new TH1I ("W","W - Layer",600,-6000,6000);
	AddHistogram(fW);

      cout << "**** Te2eProc: Created histograms" << endl;
    }
  else // got them from autosave file, restore pointers
    {
	for(j=0;j<3;j++)
	{
		for(i =0;i<num_chan;i++)
		{
		  sprintf(chis,"raw/TDC/Hit%1d/RawTdc%1d%1d",j+1,i,j+1);
		  fRawTdc[i][j] = (TH1I*)GetHistogram(chis);
		}
	sprintf(chis,"raw/TDC/Hit%1d/pat_e%1d",j+1,j+1);
	fPate[j] = (TH1I*)GetHistogram(chis);
	sprintf(chis,"XYe%1d",j+1);
	fXYe[j] = (TH2I*)GetHistogram(chis);
	sprintf(chis,"condition_tr/XYe%1d_ctr",j+1);
	sprintf(chis,"lXYe%1d",j+1);
	flXYe[j] = (TH2I*)GetHistogram(chis);
	fXYe_ctr[j] = (TH2I*)GetHistogram(chis);
	sprintf(chis,"condition_tr/RadET%1d",j+1);
	fRadet[j] = (TH2I*)GetHistogram(chis);
	sprintf(chis,"electron%1d/tu_sum%1d",j+1,j+1);
	fTusum[j] = (TH1F*)GetHistogram(chis);
	sprintf(chis,"electron%1d/tv_sum%1d",j+1,j+1);
	fTvsum[j] = (TH1F*)GetHistogram(chis);
	sprintf(chis,"electron%1d/tw_sum%1d",j+1,j+1);
	fTwsum[j] = (TH1F*)GetHistogram(chis);
	sprintf(chis,"electron%1d/uv%1d",j+1,j+1);
	fUv[j]   = (TH2I*)GetHistogram(chis);
	sprintf(chis,"electron%1d/uw%1d",j+1,j+1);
	fUw[j]   = (TH2I*)GetHistogram(chis);
	sprintf(chis,"electron%1d/vw%1d",j+1,j+1);
	fVw[j]  = (TH2I*)GetHistogram(chis);
	sprintf(chis,"electron%1d/te%1d",j+1,j+1);
	fTe[j]  = (TH1I*)GetHistogram(chis);
	}
	fYuv_yuw    = (TH2I*)GetHistogram("check/Yuv_Yuw");
	fXuv_xvw    = (TH2I*)GetHistogram("check/Xuv_Xvw");
	fYuv_yvw    = (TH2I*)GetHistogram("check/Yuv_Yvw");
	fYuw_yvw    = (TH2I*)GetHistogram("check/Yuw_Yvw");
	fXy[0]      = (TH2I*)GetHistogram("check/xy_e1");
	fXy[1]      = (TH2I*)GetHistogram("check/xy_e2");
	fPhixy_e[0] = (TH1I*)GetHistogram("check/Phixy_e1");
	fPhixy_e[1] = (TH1I*)GetHistogram("check/Phixy_e2");
	fTac[0]     = (TH1I*)GetHistogram("raw/ADC/TAC1");
	fTac[1]     = (TH1I*)GetHistogram("raw/ADC/TAC2");
	fAdc[0]     = (TH1I*)GetHistogram("raw/ADC/ADC1");
	fAdc[1]     = (TH1I*)GetHistogram("raw/ADC/ADC2");
	fAdc[2]     = (TH1I*)GetHistogram("raw/ADC/ADC3");
	fPatr     	= (TH1I*)GetHistogram("raw/ADC/pat_r");
	fXYr     	= (TH2I*)GetHistogram("XYr");
	fXYr_ctr	= (TH2I*)GetHistogram("condition_tr/XYr_ctr");
	fXr     	= (TH1I*)GetHistogram("Xr");
	fYr     	= (TH1I*)GetHistogram("Yr");
	fTacXr   	= (TH2I*)GetHistogram("TacXr");
	fTacYr   	= (TH2I*)GetHistogram("TacYr");
	fTr     	= (TH1I*)GetHistogram("Tr");
	fTeTr1   	= (TH2I*)GetHistogram("Te_Tr1");
	fTeTr2   	= (TH2I*)GetHistogram("Te_Tr2");
	fTeTr3   	= (TH2I*)GetHistogram("Te_Tr3");
	fDuDt   	= (TH2I*)GetHistogram("DuDt");
	fDvDt   	= (TH2I*)GetHistogram("DvDt");
	fDwDt   	= (TH2I*)GetHistogram("DwDt");
	fUTusum   	= (TH2I*)GetHistogram("UTusum");
	fVTvsum   	= (TH2I*)GetHistogram("VTvsum");
	fWTwsum   	= (TH2I*)GetHistogram("WTwsum");
	fReconstruct    = (TH1I*)GetHistogram("Reconstruct");
	fU          	= (TH1I*)GetHistogram("U");
	fV          	= (TH1I*)GetHistogram("V");
	fW          	= (TH1I*)GetHistogram("W");

      cout << "**** Te2eProc: Restored histograms from autosave" << endl;
    }

  fCounter=fFunction->MakeH1I("Counter","Occurences",500,1,500, "Unpack");

  // Creation of conditions (check if restored from auto save file):
  if(GetAnalysisCondition("TDC/c_tstart")==0)
    {// no auto save, create new
		fcon_tstart= new TGo4WinCond("c_tstart");
		fcon_tstart->SetValues(0,2200000);
		AddAnalysisCondition(fcon_tstart,"TDC");

		fcon_tr= new TGo4WinCond("c_tr");
		fcon_tr->SetValues(15946,16219);
		AddAnalysisCondition(fcon_tr);

		Double_t xvalues[5]={360,360,650,650,360};
		Double_t yvalues[5]={100,680,680,100,100};

		TCutG* mycut= new TCutG("initialcut",5,xvalues,yvalues);
		fPolyCone= new TGo4PolyCond("Poly_e");
		fPolyCone->SetValues(mycut); // copies mycat into fPolyCon1
		fPolyCone->Disable(true);
 		AddAnalysisCondition(fPolyCone);

		fPolyConr= new TGo4PolyCond("Poly_r");
		fPolyConr->SetValues(mycut); // copies mycat into fPolyCon1
		fPolyConr->Disable(true);
      		delete mycut; // mycat has been copied into the conditions
		AddAnalysisCondition(fPolyConr);


		fcon_tusum= new TGo4WinCond("c_tusum");
		fcon_tvsum= new TGo4WinCond("c_tvsum");
		fcon_twsum= new TGo4WinCond("c_twsum");

		fcon_tusum->SetValues(11792,12232);
		fcon_tvsum->SetValues(11123,11334);
		fcon_twsum->SetValues(11368,11658);

		AddAnalysisCondition(fcon_tusum,"TDC");
		AddAnalysisCondition(fcon_tvsum,"TDC");
		AddAnalysisCondition(fcon_twsum,"TDC");

		for(i=0;i<3;i++)
		{
			sprintf(ccon,"c_te%1d",i+1);
			fcon_te[i]= new TGo4WinCond(ccon);
			AddAnalysisCondition(fcon_te[i]);
		}
		fcon_te[0]->SetValues(36,68);
		fcon_te[1]->SetValues(68,256);
		fcon_te[2]->SetValues(68,256);


      cout << "**** Te2eProc: Created conditions" << endl;
    }
  else // got them from autosave file, restore pointers
    {
		fcon_tstart  = (TGo4WinCond*)  GetAnalysisCondition("c_tstart");
		fcon_tstart->ResetCounts();
		fcon_tr  = (TGo4WinCond*)  GetAnalysisCondition("c_tr");
		fcon_tr->ResetCounts();

		fPolyCone = (TGo4PolyCond*) GetAnalysisCondition("Poly_e");
		fPolyConr = (TGo4PolyCond*) GetAnalysisCondition("Poly_r");
		fPolyCone->ResetCounts();
		fPolyConr->ResetCounts();

		fcon_tusum  = (TGo4WinCond*)  GetAnalysisCondition("TDC/c_tusum");
		fcon_tvsum  = (TGo4WinCond*)  GetAnalysisCondition("TDC/c_tvsum");
		fcon_twsum  = (TGo4WinCond*)  GetAnalysisCondition("TDC/c_twsum");

		fcon_tusum->ResetCounts();
		fcon_tvsum->ResetCounts();
		fcon_twsum->ResetCounts();

		for(i=0; i<3; i++)
		{

			sprintf(ccon,"c_te%1d",i+1);
			fcon_te[i]  = (TGo4WinCond*)  GetAnalysisCondition(ccon);

			fcon_te[i]->ResetCounts();

		}

      cout << "**** Te2eProc: Restored conditions from autosave" << endl;
    }
  // connect histograms to conditions. will be drawn when condition is edited.
	fcon_tstart->SetHistogram("RawTdc11");
	fcon_tstart->Enable();
	fcon_tr->SetHistogram("Tr");
	fcon_tr->Enable();
	fcon_tusum->SetHistogram("tu_sum1");
	fcon_tvsum->SetHistogram("tv_sum1");
	fcon_twsum->SetHistogram("tw_sum1");
	fcon_tusum->Enable();
	fcon_tvsum->Enable();
	fcon_twsum->Enable();
	fcon_te[0]->SetHistogram("te1");
	fcon_te[1]->SetHistogram("te2");
	fcon_te[2]->SetHistogram("te3");

	for(i=0;i<3;i++)
	{
		fcon_te[i]->Enable();
	}
	fPolyConr->SetHistogram("XYr_ctr");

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

      cout << "**** Te2eProc: Restored pictures from autosave" << endl;
    }

}
//***********************************************************
Te2eUnpackProc::~Te2eUnpackProc()
{
}
//***********************************************************

//-----------------------------------------------------------
void Te2eUnpackProc::e2eUnpack(Te2eUnpackEvent* poutevt)
{
  TGo4MbsSubEvent* psubevt;
//  Int_t index=0;

  Int_t value=0, channel=0;
//  Int_t old_data, l;
  Int_t lwords,i,j,k;
  Int_t *pdata;
//  Int_t Event[60];
  Int_t hit[num_chan];
//  Int_t chan=0;
  Int_t tdc[num_chan][num_hit];

  Int_t rtdc[16][3];              /////////reconstruct tdc////////////

  // ****** VME-Module declarations ******
  Int_t adc_c=0,tdc_c=0, adc_reg[num_adc_chan]={-1};
  Int_t TDCEvent[num_hit*num_chan]={-1},ADCEvent[20]={-1};




  Int_t pat_e[3]={0,0,0}, tusum[3]={0,0,0}, tvsum[3]={0,0,0}, twsum[3]={0,0,0};;
//  Bool_t b_test1=kFALSE, b_test2=kFALSE, b_test3=kFALSE;
  Bool_t b_tstart=kFALSE, b_tusum[3]={kFALSE,kFALSE,kFALSE}, b_tvsum[3]={kFALSE,kFALSE,kFALSE}, b_twsum[3]={kFALSE,kFALSE,kFALSE};
  Bool_t b_poly_r=kFALSE;
  Bool_t b_te[3]={kFALSE,kFALSE,kFALSE};
  Bool_t flag_uv[3]={kFALSE,kFALSE,kFALSE}, flag_uw[3]={kFALSE,kFALSE,kFALSE},
          flag_vw[3]={kFALSE,kFALSE,kFALSE}, flag_e[3]={kFALSE,kFALSE,kFALSE};
//  Float_t test1, test2;
  Int_t test, temp;
  Int_t last_pulser_hit;
  Float_t u[3], v[3], w[3], xuv[3], xuw[3], xvw[3], yuv[3], yuw[3], yvw[3], xe[3], ye[3], Tofe[3], rade[3];

  Int_t tac[2], adc[3];
  Bool_t flag_r=kFALSE, b_tr=kFALSE;
  Int_t pat_r=0;
  Float_t q[3],qsum,xr,yr,tr;

  Int_t miss_u[3], miss_v[3], miss_w[3];

  /////////////////Reconstruct XY variables///////////////
  Float_t lxuv[3], lyuv[3], lxuw[3], lyuw[3], lxvw[3], lyvw[3];
  Int_t lusum_const=10750, lvsum_const=10765, lwsum_const=10969;
  Float_t lusumwidth_fwhm=93.9, lvsumwidth_fwhm=46.2, lwsumwidth_fwhm=118.1;
  Float_t lxe[3], lye[3],distancemax=50.0, rr;
  Bool_t flag_le[3]={kFALSE,kFALSE,kFALSE};
  /////////////////Reconstruct XY variables END ///////////////



  fInput = (TGo4MbsEvent* ) GetInputEvent();


  if(fInput == 0)
    {
    cout << "AnlProc: no input event !"<< endl;
    return;
    }
  if(fInput->GetTrigger() > 11)
    {
      cout << "**** Te2eProc: Skip trigger event"<<endl;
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
	    {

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
		}
	    }
	}
    }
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
		for(j=0; j<num_hit; j++) tdc[i][j] = (-1);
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

//	switch (hit[channel])
//	    {
//	    case 0:
//	      tdc[channel][0]	= value;
//	      break;
//	    case 1:
//	      if(value < tdc[channel][0])
//		{
//		  tdc[channel][1] = tdc[channel][0];
//		  tdc[channel][0] = value;
//		}
//	      else	tdc[channel][1]	= value;
//	      break;
//	    case 2:
//	      if(value < tdc[channel][1])
//		{
//		  if(value < tdc[channel][0])
//		    {
//		      tdc[channel][2] = tdc[channel][1];
//		      tdc[channel][1] = tdc[channel][0];
//		      tdc[channel][0] = value;
//		    }
//		  else
//		    {
//		      tdc[channel][2] = tdc[channel][1];
//		      tdc[channel][1] = value;
//		    }
//		}
//	      else tdc[channel][2] = value;
//	      break;
//	    default:
//	      break;
//	    }
//	  hit[channel]++;
	}
    }
    for(i=0; i<num_chan; i++)
	{
	  k=0;
	  while(k<(hit[i]-1))
	     {
	     	test=tdc[i][k];
		for(j=k+1; j<hit[i]; j++)
		   {
		      if(test>tdc[i][j])
			{
			  temp=test;
			  test=tdc[i][j];
			  tdc[i][j]=temp;
			}
		   }
		tdc[i][k]=test;
		k++;
	     }
	}
//************Find the proper time of the pulser ************
   i=0;
   while(i<num_hit && fcon_tstart->Test(tdc[0][i]))
       {
       	i++;
       }
   last_pulser_hit=i-1;
   fCounter->Fill((last_pulser_hit+1)*10);

  //********** Fill ADC-spectra *********
  for(i=0;i<3;i++)
    {
            if(adc[i]>0 && adc[i] < 3840)fAdc[i]->Fill(adc[i]);
    }

  //  fTac[0]->Fill(adc[3]);


  // now fill tdc histograms


  for(i=0;i<num_chan;i++)
  {
      for(j=0;j<num_hit;j++)
      {

		  fRawTdc[i][j]->Fill(tdc[i][j]);

	  rtdc[i][j]=tdc[i][j];      ////////////for reconstruction

//  	  if(j<2 && (tdc[i][j+1] > tdc[i][j]))
//  	  {
// 	    fDeadTime[i][j]->Fill(tdc[i][j+1]-tdc[i][j]);
// 	  }
      }
//       for(j=num_hit-1;j>0;j--)  // Delete junk signals in Deadtime region
//       {
// 	if((tdc[i][j] - tdc[i][j-1] > 0) && (tdc[i][j] - tdc[i][j-1] < 60)) tdc[i][j]=0;
//       }
  }
   b_tstart=(fcon_tstart->Test(tdc[7][0]));

  if(b_tstart)  //Zeitsignal 1.Hit vorhanden
  {
//  	   fCounter->Fill(reconstr(tdc,2,5,4,1,3,6,7,336,fcon_tusum[0]->GetXLow(),fcon_tusum[0]->GetXUp(),
//  	  			                      342,fcon_tvsum[0]->GetXLow(),fcon_tvsum[0]->GetXUp(),
//  	  			                      352,fcon_twsum[0]->GetXLow(),fcon_twsum[0]->GetXUp()));

    //////////////////////Reconstruct Events///////////////////////

    if((fParame->U)>=1.0)
      {
         fReconstruct->Fill(reconstr(rtdc,1,2,3,4,5,6,7,10751,fcon_tusum->GetXLow(),fcon_tusum->GetXUp(),
    				                  10768,fcon_tvsum->GetXLow(),fcon_tvsum->GetXUp(),
    				                  10956,fcon_twsum->GetXLow(),fcon_twsum->GetXUp()));

    	  for(i=0;i<num_chan;i++)
    	    {
    	      for(j=0;j<3;j++)
    		{
    		  tdc[i][j]=rtdc[i][j];
    		}
    	    }
      }
    //////////////////////Reconstruct Events END///////////////////////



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
		//		else if (pat_e[i]==27 || pat_e[i]==31 || pat_e[i]==59) flag_uv[i]=kTRUE;
		//		else if (pat_e[i]==54 || pat_e[i]==55 || pat_e[i]==62) flag_uw[i]=kTRUE;
		//		else if (pat_e[i]==45 || pat_e[i]==47 || pat_e[i]==61) flag_vw[i]=kTRUE;
		else if (pat_e[i]==15 || pat_e[i]==31 || pat_e[i]==47)
		  {flag_uv[i]=kTRUE;miss_w[i]=1;}
		else if (pat_e[i]==51 || pat_e[i]==55 || pat_e[i]==59)
		  {flag_uw[i]=kTRUE;miss_v[i]=1;}
		else if (pat_e[i]==60 || pat_e[i]==61 || pat_e[i]==62)
		  {flag_vw[i]=kTRUE;miss_u[i]=1;}
		else {miss_w[i]=1;miss_v[i]=1;miss_u[i]=1;}
		fPate[i]->Fill(pat_e[i]);
      }//for(i=0;i<3;i++)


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



			u[i]=fParame->scalex*((Float_t)(tdc[1][i]-tdc[2][i])+(Float_t)gRandom->Rndm()-0.5);
			v[i]=fParame->scaley*((Float_t)(tdc[3][i]-tdc[4][i])+(Float_t)gRandom->Rndm()-0.5);
			w[i]=fParame->scalez*((Float_t)(tdc[5][i]-tdc[6][i])+(Float_t)gRandom->Rndm()-0.5)+fParame->shiftx;
			fU->Fill(u[0]);
			fV->Fill(v[0]);
			fW->Fill(w[0]);
			fUTusum->Fill(u[0],tusum[0]);
			fVTvsum->Fill(v[0],tvsum[0]);
			fWTwsum->Fill(w[0],twsum[0]);

			if(b_tusum[i] && b_tvsum[i])	//positions from uv - layer
			{
				xuv[i]= u[i];
				yuv[i]= (0.57735 * u[i] + 1.1547 * v[i]);
				fFunction->RotateXY(fParame->xo[i],fParame->yo[i],fParame->phi,xuv[i],yuv[i]);
				fUv[i]->Fill(xuv[i],yuv[i]);
				flag_uv[i]=kTRUE;
			}

			if(b_tusum[i] && b_twsum[i])	//positions from uw - layer
			{
				xuw[i]= u[i];
				yuw[i]= (-0.57735 * u[i] + 1.1547 * w[i]);
				fFunction->RotateXY(fParame->xo[i],fParame->yo[i],fParame->phi,xuw[i],yuw[i]);
				fUw[i]->Fill(xuw[i],yuw[i]);
				flag_uw[i]=kTRUE;
			}

			if(b_tvsum[i] && b_twsum[i])	//positions from vw - layer
			{
				xvw[i]= -v[i] + w[i];
				yvw[i]= (0.57735 * v[i] + 0.57735 * w[i]);
			       	fFunction->RotateXY(fParame->xo[i],fParame->yo[i],fParame->phi,xvw[i],yvw[i]);
				fVw[i]->Fill(xvw[i],yvw[i]);
				flag_vw[i]=kTRUE;
			}
		}//END if(flag_e[i])

	  //		if(flag_uv[i])
	  //		{
	  //			xe[i]=xuv[i];
	  //			ye[i]=yuv[i];
	  //			flag_e[i]=kTRUE;
	  //		}
	  //		if(flag_uw[i])
	  //		{
	  //			xe[i]=xuw[i];
	  //			ye[i]=yuw[i];
	  //			flag_e[i]=kTRUE;
	  //
	  //		}
	  //		if(flag_vw[i])
	  //		{
	  //			xe[i]=xvw[i];
	  //			ye[i]=yvw[i];
	  //			flag_e[i]=kTRUE;
	  //
	  //		}


		if(flag_uv[i] && flag_uw[i] && flag_vw[i])
		  {


		    fFunction->GetXYwithUVWlayer(xuv[i], yuv[i], xuw[i], yuw[i],xvw[i], yvw[i],
						 xe[i], ye[i],distancemax);
		    if(fabs(xe[i])>0 || fabs(ye[i])>0)
		      {
			flag_e[i]=kTRUE;
		      }
		    else
		      {
			xe[i]=xuv[i];
			ye[i]=yuv[i];
			flag_e[i]=kTRUE;
		      }

		  }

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


		////////////////////reconstruct xy begin////////////////////
		if(!flag_e[i] && ((miss_w[i]+miss_v[i]+miss_u[i])==3))
		  {

		    fFunction->ReconstructXYuv(tdc[1][i],tdc[2][i],tdc[3][i],tdc[4][i],tdc[7][i],
					       lusum_const, lusumwidth_fwhm,lvsum_const,lvsumwidth_fwhm,
					       1,1.0e6,1,1.0e6,fParame->scalex,fParame->scaley,
					       fParame->shiftx,lxuv[i],lyuv[i]);

		    fFunction->ReconstructXYuw(tdc[1][i],tdc[2][i],tdc[5][i],tdc[6][i],tdc[7][i],
					       lusum_const, lusumwidth_fwhm,lwsum_const,lwsumwidth_fwhm,
					       1,1.0e6,1,1.0e6,fParame->scalex,fParame->scalez,
					       fParame->shiftx,lxuw[i],lyuw[i]);

		    fFunction->ReconstructXYvw(tdc[3][i],tdc[4][i],tdc[5][i],tdc[6][i],tdc[7][i],
					       lvsum_const, lvsumwidth_fwhm,lwsum_const,lwsumwidth_fwhm,
					       1,1.0e6,1,1.0e6,fParame->scaley,fParame->scalez,
					       fParame->shiftx,lxvw[i],lyvw[i]);


		    if((fabs(lxuv[i])>0 || fabs(lyuv[i])>0) && (fabs(lxuw[i])>0 || fabs(lyuw[i])>0)
		       && (fabs(lxvw[i])>0 || fabs(lyvw[i])>0))
		      {
			fFunction->GetXYwithUVWlayer(lxuv[i],lyuv[i],lxuw[i],lyuw[i],lxvw[i],lyvw[i],
						     lxe[i],lye[i],distancemax);
			if(fabs(lxe[i])>0 || fabs(lye[i])>0)
			  {
			    flag_le[i]=kTRUE;
			  }
			else flag_le[i]=kFALSE;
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
		    else flag_le[i]=kFALSE;
		    if(flag_le[i])
		      {
			flag_le[i]=kFALSE;
			rr=sqrt(pow(lxe[i],2)+pow(lye[i],2));
			if(rr>0 && rr<5500)
			  {
			    fFunction->RotateXY(fParame->xo[i],fParame->yo[i],fParame->phi,lxe[i],lye[i]);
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
		////////////////////reconstruct xy End////////////////////


	}//END for(i=0;i<3;i++)


// ToF of the electrons in [ns]

	// 1st electron
	Tofe[0]=0.025*(Float_t)(tdc[7][0]-tdc[0][last_pulser_hit])+fParame->to;
	fTe[0]->Fill(Tofe[0]);
	//fTe[1]->Fill(tdc[9][0]-tdc[0][0]+25000);
	b_te[0] = fcon_te[0]->Test(Tofe[0]);
	// 2nd electron
	if (fcon_tstart->Test(tdc[7][1]))
	{
	  	Tofe[1]=0.025*(Float_t)(tdc[7][1]-tdc[0][last_pulser_hit])+fParame->to;
	        fTe[1]->Fill(Tofe[1]);
		b_te[1] = fcon_te[1]->Test(Tofe[1]);
	}

	// 3rd electron
	if (fcon_tstart->Test(tdc[7][2]))
	{
		Tofe[2]=0.025*(Float_t)(tdc[7][2]-tdc[0][last_pulser_hit])+fParame->to;
		fTe[2]->Fill(Tofe[2]);
		b_te[2] = fcon_te[2]->Test(Tofe[2]);
	}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                  calculate recoil ion Time-of-Flight              //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

// 	if(b_tr && flag_e[0] & flag_e[1])    //needs ToF of the electron
// 	{
	    	tr = (tdc[8][0]-tdc[0][last_pulser_hit])*0.025;
		fTr->Fill(tr);
		b_tr=fcon_tr->Test(tr);
// 	}



// Here flag for good electron (time+pos) is set !!
        for(i=0;i<3;i++)
	{
 		if(flag_e[i] && b_te[i] && b_tr)
 		{
		    rade[i]=sqrt(pow(xe[i]-fParame->xo[i],2)+pow(ye[i]-fParame->yo[i],2));
		    fXYe[i]->Fill(xe[i],ye[i]);
		    fRadet[i]->Fill(Tofe[i],rade[i]);

		    // Fill electron ToF Spectra
//			fTe[i]->Fill(Tofe[i]);
		}
		else flag_e[i]=kFALSE;
	}
// consitency check off postitions

	if(flag_uv[0] && flag_uw[0])
	{
		fYuv_yuw->Fill((yuv[0]-yuw[0]),yuv[0]);
	}
	if(flag_uv[0] && flag_vw[0])
	{
		fXuv_xvw->Fill((xuv[0]-xvw[0]),xuv[0]);
		fYuv_yvw->Fill((yuv[0]-yvw[0]),yuv[0]);
	}
	if(flag_uw[0] && flag_vw[0])
	{
		fYuw_yvw->Fill((yuw[0]-yvw[0]),yvw[0]);
	}



  } //if(b_tstart)


  if(b_tr)
  {
      for(i=0;i<2;i++)
      {
	  if(flag_e[i] && (rade[i] > fParame->qoff[i]) && (rade[i]<5000))
	  {
	      // calculate azimuthal angle
	      fXy[i]->Fill(xe[i]-(fParame->xo[i]),ye[i]-(fParame->yo[i]));
	      fPhixy_e[i]->Fill(fFunction->AzimuthalAngle(xe[i],ye[i],fParame->xo[i],fParame->yo[i])*180/3.14);
	  }
      }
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
		for(i=0;i<3;i++) q[i]=fParamr->q[i]*((Float_t)adc[i]+gRandom->Rndm()-.5);
		qsum=q[0]+q[1]+q[2];
		xr=q[0]*fParamr->scalex/qsum + fParamr->shiftx;
		yr=q[1]*fParamr->scaley/qsum + fParamr->shifty;
		fFunction->RotateXY(fParamr->xo[0],fParamr->yo[0],fParamr->phi,xr,yr);
		fXYr->Fill(xr,yr);
		fXr->Fill(xr);
		fYr->Fill(yr);
		//Korrektur der Ionenflugzeit
		tac[1]=tac[1]+(int_t)(fParamr->qoff[0])*(int_t)yr-(int_t)(fParamr->qoff[0])*fParamr->yo[0];
		tac[1]=tac[1]+(int_t)(fParamr->qoff[1])*(int_t)xr-(int_t)(fParamr->qoff[1])*fParamr->xo[0];
		fTacXr->Fill(tac[1],xr);
		fTacYr->Fill(tdc[7][0],yr);
		b_poly_r=fPolyConr->Test(xr,yr);
	}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                  Handle Coincidences and other stuff              //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

       	fTeTr1->Fill(tr,Tofe[0]);
	fTeTr2->Fill(tr-Tofe[0],Tofe[0]);

	if(flag_e[0] && flag_e[1])
	{
	    //   fTeTr1->Fill(tac[1],Tofe[0]);
	    fTeTr3->Fill(tr-Tofe[1],Tofe[0]);
	    fTeTr3->Fill(tr-Tofe[1],Tofe[1]);

	}

	//        b_tr=fcon_tr->Test(tr-Tofe[1]);

	if(b_tr)
	{
	    fXYr_ctr->Fill(xr,yr);
	}




	if((flag_uv[0] && flag_uv[1]) || (flag_uw[0] && flag_uw[1]))
	{
	    fDuDt->Fill(Tofe[1]-Tofe[0],u[1]-u[0]);
	}

	if((flag_uv[0] && flag_uv[1]) || (flag_vw[0] && flag_vw[1]))
	{
	    fDvDt->Fill(Tofe[1]-Tofe[0],v[1]-v[0]);
	}

	if((flag_uw[0] && flag_uw[1]) || (flag_vw[0] && flag_vw[1]))
	{
	    fDwDt->Fill(Tofe[1]-Tofe[0],w[1]-w[0]);
	}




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
	poutevt->fiTac[0]=tac[0];
	poutevt->fiTac[1]=tac[1];

	if (b_tr && b_poly_r && flag_e[0] && flag_e[1]) poutevt->SetValid(kTRUE);
	else poutevt->SetValid(kFALSE);

//	delete fFunction;
  return;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------