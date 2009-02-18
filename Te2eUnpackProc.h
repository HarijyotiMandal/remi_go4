//---------------------------------------------------------------
//        Go4 Release Package v2.8-0 (build 20800) 
//                      23-Sep-2004
//---------------------------------------------------------------
//	 The GSI Online Offline Object Oriented (Go4) Project
//	 Experiment Data Processing at DVEE department, GSI
//---------------------------------------------------------------
//
//Copyright (C) 2000- Gesellschaft f. Schwerionenforschung, GSI
//                    Planckstr. 1, 64291 Darmstadt, Germany
//Contact:            http://go4.gsi.de
//----------------------------------------------------------------
//This software can be used under the license agreements as stated
//in Go4License.txt file which is part of the distribution.
//----------------------------------------------------------------
#ifndef Te2eUNPACKPROCESSOR_H
#define Te2eUNPACKPROCESSOR_H

#include "TGo4EventProcessor.h"

class Te2eUnpackEvent;
class Te2eParameter;
class Te2eDelaylineParameter;
class Te2eRecoDParameter;
class Te2eRecoRParameter;
class Te2eWaSParameter;
class Te2eTaCParameter;
class UserFunction;

class Te2eUnpackProc : public TGo4EventProcessor {
   public:
      Te2eUnpackProc() ;
      Te2eUnpackProc(const char* name);
      virtual ~Te2eUnpackProc() ;
      void e2eUnpack(Te2eUnpackEvent* target);
 private:

      static const Int_t    num_chan=16;
      static const Int_t    num_adc_chan=16;
      static const Int_t    num_hit=10;
      static const Int_t    num_elec=2;
      TH1I          *fRawTdc[num_chan][num_elec];
      TH1F          *fTusum[num_elec];
      TH1F          *fTvsum[num_elec];
      TH1F          *fTwsum[num_elec];
      TH1I          *fPate[num_elec];
      TH1I          *fRade[num_elec];
      TH1I          *fAdc[num_elec];
// 	  TH1I			*fTAC;
      TH2F          *fTr_TAC;
      TH2I          *fUv[num_elec];
      TH2I          *fUw[num_elec];
      TH2I          *fVw[num_elec];
      TH1I          *fTe[num_elec];
      TH2I          *fYuv_yuw;
      TH2I          *fYuv_yvw;
      TH2I          *fYuw_yvw;
      TH2I          *fXye_check_c[num_elec];
      TH1I          *fPhixy_e[num_elec];
      TH2I          *fXYe[num_elec];
      TH2I          *flXYe[num_elec];
      TH2I          *fXYe_ctr[num_elec];
      TH1I          *fPatr;
      TH2I          *fXYr;
      TH2I          *fXYr_ctr;
      TH1I          *fXr;
      TH1I          *fYr;
      TH1I          *fTr;
      TH2I          *fTr_Te1;
      TH2I          *fTe1Tr_Te1;
      TH2I          *fTe1Tr_Te;
      TH2I          *fRadet[num_elec];
      TH2I          *fDuDt;
      TH2I          *fDvDt;
      TH2I          *fDwDt;
      TH2I          *fUTusum;
      TH2I          *fVTvsum;
      TH2I          *fWTwsum;
      TH1I          *fCounter;
      TH1I          *fReconstruct;
      TH1I          *fU;
      TH1I          *fV;
      TH1I          *fW;
      TH2I          *fScalefactor;
	  TH1I          *fTAC; ///< Histogram for information from TAC
      TGo4WinCond   *fcon_tstart;
      TGo4WinCond   *fcon_tr;
      TGo4WinCond   *fcon_tusum;
      TGo4WinCond   *fcon_tvsum;
      TGo4WinCond   *fcon_twsum;
      TGo4WinCond   *fcon_te[num_elec];
      TGo4WinCond   *fcon_rade[num_elec];
      TGo4PolyCond   *fPolyCone;
      TGo4PolyCond   *fPolyConr;
      TGo4Picture   *fpXYe[num_elec];
      TGo4Picture   *fpXYr;
      TGo4MbsEvent  *fInput;
      Te2eDelaylineParameter  *fParame;
      Te2eRecoDParameter      *fParamDuerr;
      Te2eRecoRParameter      *fParamRen;
      Te2eWaSParameter        *fParamr;
      Te2eTaCParameter        *fParamt;

      UserFunction  	*fFunction;

   ClassDef(Te2eUnpackProc,1);
};

#endif //TONLUNPACKPROCESSOR_H

//----------------------------END OF GO4 SOURCE FILE ---------------------
