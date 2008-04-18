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
#ifndef TONLUNPACKPROCESSOR_H
#define TONLUNPACKPROCESSOR_H

#include "TGo4EventProcessor.h"
#include "UserFunction.h"

class TONLParameter;
class TONLUnpackEvent;

class TONLUnpackProc : public TGo4EventProcessor {
   public:
      TONLUnpackProc();
      TONLUnpackProc(const char* name);
      virtual ~TONLUnpackProc() ;
      void ONLUnpack(TONLUnpackEvent* target);
  private:

      TH1I          *fRawTdc[16][3];
      TH1F          *fTusum[3];
      TH1F          *fTvsum[3];
      TH1F          *fTwsum[3];
      TH1I          *fPate[3];
      TH1I          *fTac[2];
      TH1I          *fAdc[3];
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
      TH2I          *fXYe_ctr[3];
      TH1I          *fPatr;
      TH2I          *fXYr;
      TH2I          *fXYr_ctr;
      TH1I          *fXr;
      TH1I          *fYr;
      TH2I          *fTacXr;
      TH2I          *fTacYr;
      TH1I          *fTr;
      TH2I          *fTeTr1;
      TH2I          *fTeTr2;
      TH2I          *fTeTr3;
      TH2I          *fRadet[3];
      TH2I          *fDuDt;
      TH2I          *fDvDt;
      TH2I          *fDwDt;
      TH2I          *fUTusum;
      TH2I          *fVTvsum;
      TH2I          *fWTwsum;
      TH1I          *fCounter;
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
      TGo4PolyCond   *fPolyCone;
      TGo4PolyCond   *fPolyConr;
      TGo4Picture   *fpXYe[3];
      TGo4Picture   *fpXYr;
      TGo4MbsEvent  *fInput;
      TONLParameter *fParame;
      TONLParameter *fParamr;
      static const Int_t    num_chan=16;
      static const Int_t    num_adc_chan=16;
      static const Int_t    num_hit=3;

      UserFunction  *fFunction;

   ClassDef(TONLUnpackProc,1)
};

#endif //TONLUNPACKPROCESSOR_H

//----------------------------END OF GO4 SOURCE FILE ---------------------
