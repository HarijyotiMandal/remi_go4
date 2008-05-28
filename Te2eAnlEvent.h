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
#ifndef Te2eANLEVENT_H
#define Te2eANLEVENT_H

#include "TGo4EventElement.h"

class Te2eAnlProc;
class TGo4FileSource;

class Te2eAnlEvent : public TGo4EventElement
   {
   public:
       Te2eAnlEvent() ;
       Te2eAnlEvent(const char* name) ;
      virtual ~Te2eAnlEvent() ;
      Int_t Init();
      Int_t Fill();
      void  Clear(Option_t *t="");  
/*       virtual Int_t Init(); */
/*       virtual Int_t Fill(); */
/*       virtual void  Clear(Option_t *t="");   */

      Bool_t fiFlage[3];
      Float_t fiPxe[3];
      Float_t fiPye[3];
      Float_t fiPze[3];
      Float_t fiEne[3];
      Float_t fiX[3];
      Float_t fiY[3];
      Float_t fiT[3];
      Bool_t fiFlagr;
      Float_t fiPxr;
      Float_t fiPyr;
      Float_t fiPzr;

   private:
      // this object is streamed. Therefore pointers must be excluded!
      // Otherwise these objects are streamed as well
      Te2eAnlProc     * fxe2eCP;  //! Don't put this to file
      TGo4FileSource  * fxe2eFS;  //! Don't put this to file

ClassDef(Te2eAnlEvent,1)         
};
#endif //Te2eANLEVENT_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

