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
#ifndef TRemiRAWEVENT_H
#define TRemiRAWEVENT_H

#include "TGo4EventElement.h"

class TObjArray;
class TGo4FileSource;
class TGo4FileStore;
class TGo4TreeSource;
class TRemiEventSource;

/**
 * Example for user defined raw event class.
 * This event structure corresponds to the user event source.
 */
class TRemiRawEvent : public TGo4EventElement {

   friend class TRemiEventSource;
   friend class TRemiAnlProc;

   public:

      TRemiRawEvent();

      TRemiRawEvent(const char* name);

      virtual ~TRemiRawEvent();

      /**
       * Method called by the event owner (analysis step) to fill the
       * event element from the set event source. Event source can
       * be the source of the analysis step (if this is a raw event) or the event processor (if this is a reduced event).
       * Fill method has to specify how the event source writes to the
       * members of this event structure. Either by calling methods of
       * the source (like myevent.a=GetEventSource()->GetA(); etc ), or by
       * direct copy to the member (like GetEventSource()->FillMemoryAt(&myevent.a);)
       */
      virtual Int_t Fill();

      virtual Int_t Init();

      /**
        * Method called by the event owner (analysis step) to clear the
        * event element.
        */
      virtual void Clear(Option_t *t="");

      /** Expand data field if necessary */
      void ReAllocate(Int_t newsize);

      void PrintEvent();

      Int_t GetColumns() const { return fiColumns; }

   private:

      /* Number of columns read from the file (used values for this event)  */
      Int_t fiColumns;

      Double_t * fdData; //[fiColumns]

      /** points to mbssource if exists */
      TRemiEventSource* fxUserSource; //!

      /** points to treesource if exists */
      TGo4TreeSource* fxTreeSource; //!

      /** points to filesource if exists */
      TGo4FileSource* fxFileSource; //!

   ClassDef(TRemiRawEvent,1);
};

#endif //TRemiRAWEVENT_H

//----------------------------END OF GO4 SOURCE FILE ---------------------
