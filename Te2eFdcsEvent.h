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
#ifndef Te2eFDCSEVENT_H
#define Te2eFDCSEVENT_H

#include "TGo4EventElement.h"

class Te2eFdcsProc;

/**
 * \brief Defines the event produced by the Fdcs step
 */
class Te2eFdcsEvent : public TGo4EventElement
   {
   public:
       Te2eFdcsEvent();
       Te2eFdcsEvent(const char* name) ;
      virtual ~Te2eFdcsEvent();
      virtual Int_t Init();
      virtual Int_t Fill();
      virtual void  Clear(Option_t *t="");  

      Float_t frData[16];
   private:
      // this object is streamed. Therefore pointers must be excluded!
      // Otherwise these objects are streamed as well
      Te2eFdcsProc     * fxe2eCP;  //! Don't put this to file
      //      TGo4FileSource  * fxe2eFS;  //! Don't put this to file

ClassDef(Te2eFdcsEvent,1);         
};
#endif //Te2eFDCSEVENT_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

