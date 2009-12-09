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
#ifndef TRemiEVENT_H
#define TRemiEVENT_H

#include "TRemiAnlProc.h"
#include "TRemiEventElement.h"

class TRemiAnlProc;
class TGo4FileSource;

class TRemiAnlEvent : public TRemiEventElement
{
   public:
      TRemiAnlEvent() ;
      TRemiAnlEvent(const char* name) ;
      virtual ~TRemiAnlEvent() ;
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
	  
	  Bool_t fiFlage[10];
	  Float_t fiPxe[10];
	  Float_t fiPye[10];
	  Float_t fiPze[10];
	  Float_t fiRe[10]; ///< electron radius. Can be used to apply radius-dependent corrections in the FDCS step
	  Bool_t fiFlagr[10];
	  Float_t fiPxr[10];
	  Float_t fiPyr[10];
	  Float_t fiPzr[10];

   private:
      TRemiAnlProc * fxRemiEP;  //! Don't put this to file
      TGo4FileSource * fxRemiFS;  //! Don't put this to file

   ClassDef(TRemiAnlEvent,1);
};
#endif //TRemiEVENT_H




//----------------------------END OF GO4 SOURCE FILE ---------------------
