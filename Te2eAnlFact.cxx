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
#include "Te2eAnlFact.h"

#include "Te2eUnpackEvent.h"
#include "Te2eAnlEvent.h"
#include "Te2eAnlProc.h"


//***********************************************************
Te2eAnlFact::Te2eAnlFact(const char* name)
: TGo4EventServerFactory(name)
{}
//***********************************************************
Te2eAnlFact::Te2eAnlFact() 
: TGo4EventServerFactory()
{}
//***********************************************************
Te2eAnlFact::~Te2eAnlFact() 
{}
//***********************************************************

//-----------------------------------------------------------
TGo4EventProcessor * Te2eAnlFact::CreateEventProcessor(TGo4EventProcessorParameter* par)
{ 
   Te2eAnlProc*    anlproc      = new Te2eAnlProc("e2eAnlProc");
   return anlproc;
}
//-----------------------------------------------------------
TGo4EventElement * Te2eAnlFact::CreateOutputEvent()
{ 
   Te2eAnlEvent* anlevent = new Te2eAnlEvent("e2eAnlEvent");
   SetOutputEvent(anlevent); // important for some event store implementations!!!
   return anlevent;
}

//-----------------------------------------------------------
TGo4EventElement * Te2eAnlFact::CreateInputEvent()
{  // name is given in Te2eUnpackEvent
   Te2eUnpackEvent* event = new Te2eUnpackEvent();
   return event;
}


//----------------------------END OF GO4 SOURCE FILE ---------------------

