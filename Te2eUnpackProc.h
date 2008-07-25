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
#include "HistExport.h"
#include <vector>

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
      TString    SaveFile;
      vector<TString>  SavedHistograms;
 private:

      TH1I          *fRawTdc[16][3];
      TH1F          *fTusum[3];
      TH1F          *fTvsum[3];
      TH1F          *fTwsum[3];
      TH1I          *fPate[3];
      TH1I          *fRade[3];
      TH1I          *fTac[2];
      TH1I          *fAdc[3];
      TH2F          *fTr_TAC;
      TH2I          *fUv[3];
      TH2I          *fUw[3];
      TH2I          *fVw[3];
      TH1I          *fTe[3];
      TH2I          *fYuv_yuw;
      TH2I          *fXuv_xvw;
      TH2I          *fYuv_yvw;
      TH2I          *fXuw_xvw;
      TH2I          *fYuw_yvw;
      TH2I          *fXy[2];
      TH1I          *fPhixy_e[2];
      TH2I          *fXYe[3];
      TH2I          *flXYe[3];
      TH2I          *fXYe_ctr[3];
      TH1I          *fPatr;
      TH2I          *fXYr;
      TH2I          *fXYr_ctr;
      TH1I          *fXr;
      TH1I          *fYr;
      TH2I          *fTacXr;
      TH2I          *fTacYr;
      TH1I          *fTr;
      TH2I          *fTr_Te1;
      TH2I          *fTe1Tr_Te1;
      TH2I          *fTe1Tr_Te;
      TH2I          *fRadet[3];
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
      TGo4WinCond   *fcon_tstart;
      TGo4WinCond   *fcon_tr;
      TGo4WinCond   *fcon_tusum;
      TGo4WinCond   *fcon_tvsum;
      TGo4WinCond   *fcon_twsum;
      TGo4WinCond   *fcon_te[3];
      TGo4WinCond   *fcon_rade[3];
      TGo4PolyCond   *fPolyCone;
      TGo4PolyCond   *fPolyConr;
      TGo4Picture   *fpXYe[3];
      TGo4Picture   *fpXYr;
      TGo4MbsEvent  *fInput;
      Te2eDelaylineParameter  *fParame;
      Te2eRecoDParameter      *fParamDuerr;
      Te2eRecoRParameter      *fParamRen;
      Te2eWaSParameter        *fParamr;
      Te2eTaCParameter        *fParamt;
      static const Int_t    num_chan=16;
      static const Int_t    num_adc_chan=16;
      static const Int_t    num_hit=10;

      UserFunction  	*fFunction;
      HistExport    	*fExport;
      TList		*fObjectList;

   ClassDef(Te2eUnpackProc,1)
};

#endif //TONLUNPACKPROCESSOR_H

//----------------------------END OF GO4 SOURCE FILE ---------------------
