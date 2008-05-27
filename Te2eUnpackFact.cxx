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
#include "Te2eUnpackFact.h"

#include "Te2eUnpackEvent.h"
#include "Te2eUnpackProc.h"


//***********************************************************
Te2eUnpackFact::Te2eUnpackFact(const char* name)
: TGo4EventServerFactory(name)
{
}
//***********************************************************
Te2eUnpackFact::Te2eUnpackFact() 
: TGo4EventServerFactory()
{ 
}
//***********************************************************
Te2eUnpackFact::~Te2eUnpackFact() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
TGo4EventProcessor * Te2eUnpackFact::CreateEventProcessor(TGo4EventProcessorParameter* par)
{ 
   Te2eUnpackProc* proc = new Te2eUnpackProc("e2eUnpackProc");
   return proc;
}

//-----------------------------------------------------------
TGo4EventElement * Te2eUnpackFact::CreateOutputEvent()
{ // name is given in Te2eUnpackEvent
   Te2eUnpackEvent * event = new Te2eUnpackEvent();
   SetOutputEvent(event); // important for some event store implementations!!!
   return event;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------

