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
#ifndef TRemiUNPACKFACTORY_H
#define TRemiUNPACKFACTORY_H

#include "TGo4EventServerFactory.h"
#include "TGo4AnalysisObjectManager.h"

class TRemiAnlFact : public TGo4EventServerFactory {
   public:
      TRemiAnlFact() ;
      TRemiAnlFact(const char* name);
      virtual ~TRemiAnlFact() ;

      virtual TGo4EventElement   * CreateInputEvent();
      virtual TGo4EventElement   * CreateOutputEvent();
      virtual TGo4EventProcessor * CreateEventProcessor(TGo4EventProcessorParameter* par);
      virtual TGo4EventSource* CreateEventSource(TGo4EventSourceParameter* par);

   ClassDef(TRemiAnlFact,1)
};
#endif //TRemiUNPACKFACTORY_H




//----------------------------END OF GO4 SOURCE FILE ---------------------
