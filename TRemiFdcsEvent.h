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
#ifndef TRemiFDCSEVENT_H
#define TRemiFDCSEVENT_H

#include "TRemiEventElement.h"
#include "TRemiFdcsProc.h"

class TRemiFdcsProc; // This declaration is unavoidable because of a loop inclusion between TRemiFdcsProc and TRemiFdcsEvent

/**
 * \brief Defines the event produced by the Fdcs step
 */
class TRemiFdcsEvent : public TRemiEventElement
   {
   public:
       TRemiFdcsEvent();
       TRemiFdcsEvent(const char* name) ;
      virtual ~TRemiFdcsEvent();
      virtual Int_t Init();
      virtual Int_t Fill();
      virtual void  Clear(Option_t *t="");  

   private:
      // this object is streamed. Therefore pointers must be excluded!
      // Otherwise these objects are streamed as well
      TRemiFdcsProc     * fxRemiCP;  //! Don't put this to file
      //      TGo4FileSource  * fxRemiFS;  //! Don't put this to file

ClassDef(TRemiFdcsEvent,1);         
};
#endif //TRemiFDCSEVENT_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

