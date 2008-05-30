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
#ifndef Te2eFDCSPROCESSOR_H
#define Te2eFDCSPROCESSOR_H

#include "TGo4EventProcessor.h"

#include "UserFunction.h"

class Te2eAnlEvent;
class Te2eFdcsEvent;
class Te2eParameter;

class Te2eFdcsProc : public TGo4EventProcessor {
      
public:
      Te2eFdcsProc() ;
      Te2eFdcsProc(const char* name);
      void e2eFdcsAnalysis(Te2eFdcsEvent* target);
      virtual ~Te2eFdcsProc() ;

      TH1I             *fFdcs[5][5];
      TH1I             *fPerp[5][5];
      TH1I             *fFdcs_ion[5][5];
      TH1I             *fPerp_ion[5][5];
      TH2I             *fKarte;
      TH2I             *fPxy_estreu;
      TH1I             *fPhi_k;
      TH2I             *fPzr_estreu;
      TH2I             *fPzr_overl;
      TH2I             *fPzr_en;
      TH2I             *fDx_dt;
      TH1I             *fKk;
      TH1I             *fScat;
      TH1I             *fEn_e[2];
      TH2I             *f3dplot[5][5];
      TH2I             *f3dplot_ion[5][5];
      TH1I             *fQmag[5][5];
      TH1I             *fQtheta[5][5];
      TH2I             *fPxy_recoil[5][5];
      TH2I             *fFdcs_vs_q[5];
      TH2I             *fPerp_vs_q[5];
      /////////
      Te2eAnlEvent  *fInput;
      TGo4CondArray    *fconar_kk;
      TGo4CondArray    *fconar_en_e2;
      TGo4CondArray    *fconar_th_e1;
      TGo4CondArray    *fconar_polycut;

      Te2eParameter *fParafdcs;

      UserFunction *fFunction;

   
ClassDef(Te2eFdcsProc,1)   
};
#endif //Te2eFDCSPROCESSOR_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

