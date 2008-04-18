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
#ifndef Te2eEVENT_H
#define Te2eEVENT_H
#include "TGo4EventElement.h"

class Te2eUnpackProc;
class TGo4FileSource;

class Te2eUnpackEvent : public TGo4EventElement
   {
   public:
      Te2eUnpackEvent() ;
      Te2eUnpackEvent(const char* name) ;
      virtual ~Te2eUnpackEvent() ;
      /**
       * Method called by the event owner (analysis step) to fill the
       * event element from the set event source. Event source can
       * be the source of the analysis step (if this is a raw event) 
       * or the event processor (if this is a reduced event).
       */
      Int_t Fill();

      /**
       * Method called by the event owner (analysis step) to clear the
       * event element.
       */
      void Clear(Option_t *t="");  
      Int_t Init();  

	  Bool_t fiFlage[3];
      Float_t fiXe[3];
      Float_t fiYe[3];
      Float_t fiU[3];
      Float_t fiTe[3];
      Bool_t fiFlagr;
      Float_t fiXr;
      Float_t fiYr;
      Float_t fiTr;
      Int_t fiTac[2];
   private:
      Te2eUnpackProc * fxe2eEP;  //! Don't put this to file
      TGo4FileSource * fxe2eFS;  //! Don't put this to file

ClassDef(Te2eUnpackEvent,1)         
};
#endif //Te2eEVENT_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

