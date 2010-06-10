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
#include "TRemiCalcFact.h"

#include "TRemiUnpackEvent.h"
#include "TRemiCalcEvent.h"
#include "TRemiCalcProc.h"


//***********************************************************
TRemiCalcFact::TRemiCalcFact(const char* name)
: TGo4EventServerFactory(name)
{}
//***********************************************************
TRemiCalcFact::TRemiCalcFact() 
: TGo4EventServerFactory()
{}
//***********************************************************
TRemiCalcFact::~TRemiCalcFact() 
{}
//***********************************************************

//-----------------------------------------------------------
TGo4EventProcessor * TRemiCalcFact::CreateEventProcessor(TGo4EventProcessorParameter* par)
{ 
   TRemiCalcProc*    calcproc      = new TRemiCalcProc("RemiCalcProc");
   return calcproc;
}
//-----------------------------------------------------------
TGo4EventElement * TRemiCalcFact::CreateOutputEvent()
{ 
   TRemiCalcEvent* calcevent = new TRemiCalcEvent("RemiCalcEvent");
   SetOutputEvent(calcevent); // important for some event store implementations!!!
   return calcevent;
}

//-----------------------------------------------------------
TGo4EventElement * TRemiCalcFact::CreateInputEvent()
{  // name is given in TRemiUnpackEvent
   TRemiUnpackEvent* event = new TRemiUnpackEvent();
   return event;
}


//----------------------------END OF GO4 SOURCE FILE ---------------------

