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
class Te2eSimParameter;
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
      TH1I          *fPatr;
      TH2I          *fXYr;
      TH2I          *fXYr_ctr;
	  TH2I			*fQMiss_x;
      TH1I          *fXr;
      TH1I          *fYr;
      TH1I          *fTr;
      TH1I          *fCounter;
      TH1I          *fReconstruct;
	  TGo4PolyCond	*fPolyStrip;
	  TGo4PolyCond	*fPolyWedge;
	  TGo4PolyCond	*fPolyMeander1;
	  TGo4PolyCond	*fPolyMeander2;
      TGo4MbsEvent  *fInput;
      Te2eWaSParameter        *fParamr;
      Te2eSimParameter        *fParasim;

      UserFunction  	*fFunction;

   ClassDef(Te2eUnpackProc,1);
};

#endif //TONLUNPACKPROCESSOR_H

//----------------------------END OF GO4 SOURCE FILE ---------------------
