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
#include "Te2eFdcsFact.h"

#include "Te2eAnlEvent.h"
#include "Te2eFdcsEvent.h"
#include "Te2eFdcsProc.h"


//***********************************************************
Te2eFdcsFact::Te2eFdcsFact(const char* name)
: TGo4EventServerFactory(name)
{}
//***********************************************************
Te2eFdcsFact::Te2eFdcsFact() 
: TGo4EventServerFactory()
{}
//***********************************************************
Te2eFdcsFact::~Te2eFdcsFact() 
{}
//***********************************************************

//-----------------------------------------------------------
TGo4EventProcessor * Te2eFdcsFact::CreateEventProcessor(TGo4EventProcessorParameter* par)
{ 
   Te2eFdcsProc*    fdcsproc      = new Te2eFdcsProc("e2eFdcsProc");
   return fdcsproc;
}
//-----------------------------------------------------------
TGo4EventElement * Te2eFdcsFact::CreateOutputEvent()
{ 
   Te2eFdcsEvent* fdcsevent = new Te2eFdcsEvent("e2eFdcsEvent");
   SetOutputEvent(fdcsevent); // important for some event store implementations!!!
   return fdcsevent;
}

//-----------------------------------------------------------
TGo4EventElement * Te2eFdcsFact::CreateInputEvent()
{  // name is given in Te2eAnlEvent
   Te2eAnlEvent* anlevent = new Te2eAnlEvent("e2eAnlEvent");
   return anlevent;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------

