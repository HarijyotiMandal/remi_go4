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
#include "TRemiAnlFact.h"

#include "TRemiUnpackEvent.h"
#include "TRemiAnlEvent.h"
#include "TRemiAnlProc.h"


//***********************************************************
TRemiAnlFact::TRemiAnlFact(const char* name)
: TGo4EventServerFactory(name)
{}
//***********************************************************
TRemiAnlFact::TRemiAnlFact() 
: TGo4EventServerFactory()
{}
//***********************************************************
TRemiAnlFact::~TRemiAnlFact() 
{}
//***********************************************************

//-----------------------------------------------------------
TGo4EventProcessor * TRemiAnlFact::CreateEventProcessor(TGo4EventProcessorParameter* par)
{ 
   TRemiAnlProc*    anlproc      = new TRemiAnlProc("RemiAnlProc");
   return anlproc;
}
//-----------------------------------------------------------
TGo4EventElement * TRemiAnlFact::CreateOutputEvent()
{ 
   TRemiAnlEvent* anlevent = new TRemiAnlEvent("RemiAnlEvent");
   SetOutputEvent(anlevent); // important for some event store implementations!!!
   return anlevent;
}

//-----------------------------------------------------------
TGo4EventElement * TRemiAnlFact::CreateInputEvent()
{  // name is given in TRemiUnpackEvent
   TRemiUnpackEvent* event = new TRemiUnpackEvent();
   return event;
}


//----------------------------END OF GO4 SOURCE FILE ---------------------

