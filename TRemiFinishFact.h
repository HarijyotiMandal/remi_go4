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
#ifndef TRemiFDCSFACTORY_H
#define TRemiFDCSFACTORY_H

#include "TGo4EventServerFactory.h"

class TRemiFinishProc;

class TRemiFinishFact : public TGo4EventServerFactory {
   public:   
      TRemiFinishFact() ;
      TRemiFinishFact(const char* name);
      virtual TGo4EventElement   * CreateInputEvent();
      virtual TGo4EventElement   * CreateOutputEvent();
      virtual TGo4EventProcessor * CreateEventProcessor(TGo4EventProcessorParameter* par);
      virtual ~TRemiFinishFact() ;

ClassDef(TRemiFinishFact,1);            
};
#endif //TRemiFDCSFACTORY_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

