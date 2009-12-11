//---------------------------------------------------------------
//        Go4 Release Package v4.00-02 (build 40002)
//                      13-May-2008
//---------------------------------------------------------------
//   The GSI Online Offline Object Oriented (Go4) Project
//   Experiment Data Processing at EE department, GSI
//---------------------------------------------------------------
//
//Copyright (C) 2000- Gesellschaft f. Schwerionenforschung, GSI
//                    Planckstr. 1, 64291 Darmstadt, Germany
//Contact:            http://go4.gsi.de
//----------------------------------------------------------------
//This software can be used under the license agreements as stated
//in Go4License.txt file which is part of the distribution.
//----------------------------------------------------------------
#ifndef TRemiANALYSIS_H
#define TRemiANALYSIS_H

#include "TGo4Analysis.h"

class TH1D;
class TFile;

class TRemiRawEvent;
class TRemiAnlEvent;
class TRemiFdcsEvent;
class TRemiParameter;

class TRemiAnalysis : public TGo4Analysis {
   public:
      TRemiAnalysis();
      TRemiAnalysis(int argc, char** argv);
      virtual ~TRemiAnalysis() ;
      virtual Int_t UserPreLoop();
      virtual Int_t UserEventFunc();
      virtual Int_t UserPostLoop();

   private:
      TFile				*fUserFile;
      TRemiRawEvent		*fRawEvent;
      TRemiAnlEvent		*fAnlEvent;
	  TRemiFdcsEvent	*fFdcsEvent;
      TH1D				*fSize;
      TRemiParameter	*fPar;
      Int_t            	fEvents;
      Int_t            	fLastEvent;

   ClassDef(TRemiAnalysis,1);
};
#endif //TRemiANALYSIS_H




//----------------------------END OF GO4 SOURCE FILE ---------------------
