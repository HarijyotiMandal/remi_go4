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
#include "TRemiFinishFact.h"

#include "TRemiCalcEvent.h"
#include "TRemiFinishEvent.h"
#include "TRemiFinishProc.h"


//***********************************************************
TRemiFinishFact::TRemiFinishFact(const char* name)
: TGo4EventServerFactory(name)
{}
//***********************************************************
TRemiFinishFact::TRemiFinishFact() 
: TGo4EventServerFactory()
{}
//***********************************************************
TRemiFinishFact::~TRemiFinishFact() 
{}
//***********************************************************

//-----------------------------------------------------------
TGo4EventProcessor * TRemiFinishFact::CreateEventProcessor(TGo4EventProcessorParameter* par)
{ 
   TRemiFinishProc*    fdcsproc      = new TRemiFinishProc("RemiFinishishProc");
   return fdcsproc;
}
//-----------------------------------------------------------
TGo4EventElement * TRemiFinishFact::CreateOutputEvent()
{ 
   TRemiFinishEvent* fdcsevent = new TRemiFinishEvent("RemiFinishishEvent");
   SetOutputEvent(fdcsevent); // important for some event store implementations!!!
   return fdcsevent;
}

//-----------------------------------------------------------
TGo4EventElement * TRemiFinishFact::CreateInputEvent()
{  // name is given in TRemiCalcEvent
   TRemiCalcEvent* calcevent = new TRemiCalcEvent("RemiCalcEvent");
   return calcevent;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------

