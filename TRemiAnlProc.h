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
#ifndef TRemiUNPACKPROCESSOR_H
#define TRemiUNPACKPROCESSOR_H

#include "TGo4EventProcessor.h"
#include "UserFunction.h"

class TRemiAnlEvent;
class TRemiRawEvent;
class TRemiParameter;

class TRemiAnlProc : public TGo4EventProcessor {
   public:
      TRemiAnlProc() ;
      TRemiAnlProc(const char* name);
      virtual ~TRemiAnlProc() ;
	  virtual Bool_t BuildEvent(TGo4EventElement* dest);

	  /** This method checks if event class is suited for the source */
      virtual Bool_t CheckEventClass(TClass* cl);
	  
   private:
	  TRemiRawEvent* fInput; ///< Input event
	  TRemiAnlEvent* poutevt; ///< Output event
	  TH1F* fPe_x;
	  TH1F* fPe_y;
	  TH1F* fPe_z;

	  TH1F* fQ_x;
	  TH1F* fQ_y;
	  TH1F* fQ_z;

      UserFunction  *Function;

   ClassDef(TRemiAnlProc,1)
};

#endif //TRemiUNPACKPROCESSOR_H

//----------------------------END OF GO4 SOURCE FILE ---------------------
