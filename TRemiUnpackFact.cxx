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
#include "TRemiUnpackFact.h"

#include "TRemiUnpackEvent.h"
#include "TRemiUnpackProc.h"


//***********************************************************
TRemiUnpackFact::TRemiUnpackFact(const char* name)
: TGo4EventServerFactory(name)
{
}
//***********************************************************
TRemiUnpackFact::TRemiUnpackFact() 
: TGo4EventServerFactory()
{ 
}
//***********************************************************
TRemiUnpackFact::~TRemiUnpackFact() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
TGo4EventProcessor * TRemiUnpackFact::CreateEventProcessor(TGo4EventProcessorParameter* par)
{ 
   TRemiUnpackProc* proc = new TRemiUnpackProc("RemiUnpackProc");
   return proc;
}

//-----------------------------------------------------------
TGo4EventElement * TRemiUnpackFact::CreateOutputEvent()
{ // name is given in TRemiUnpackEvent
   TRemiUnpackEvent * event = new TRemiUnpackEvent();
   SetOutputEvent(event); // important for some event store implementations!!!
   return event;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------

