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
#include "TRemiFdcsFact.h"

#include "TRemiAnlEvent.h"
#include "TRemiFdcsEvent.h"
#include "TRemiFdcsProc.h"


//***********************************************************
TRemiFdcsFact::TRemiFdcsFact(const char* name)
: TGo4EventServerFactory(name)
{}
//***********************************************************
TRemiFdcsFact::TRemiFdcsFact() 
: TGo4EventServerFactory()
{}
//***********************************************************
TRemiFdcsFact::~TRemiFdcsFact() 
{}
//***********************************************************

//-----------------------------------------------------------
TGo4EventProcessor * TRemiFdcsFact::CreateEventProcessor(TGo4EventProcessorParameter* par)
{ 
   TRemiFdcsProc*    fdcsproc      = new TRemiFdcsProc("RemiFdcsProc");
   return fdcsproc;
}
//-----------------------------------------------------------
TGo4EventElement * TRemiFdcsFact::CreateOutputEvent()
{ 
   TRemiFdcsEvent* fdcsevent = new TRemiFdcsEvent("RemiFdcsEvent");
   SetOutputEvent(fdcsevent); // important for some event store implementations!!!
   return fdcsevent;
}

//-----------------------------------------------------------
TGo4EventElement * TRemiFdcsFact::CreateInputEvent()
{  // name is given in TRemiAnlEvent
   TRemiAnlEvent* anlevent = new TRemiAnlEvent("RemiAnlEvent");
   return anlevent;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------

