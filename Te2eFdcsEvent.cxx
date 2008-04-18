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
#include "Te2eFdcsEvent.h"

#include "Riostream.h"

#include "Te2eFdcsProc.h"


//***********************************************************
Te2eFdcsEvent::Te2eFdcsEvent() 
  :TGo4EventElement(),fxe2eCP(0)
{ 
}
//***********************************************************
Te2eFdcsEvent::Te2eFdcsEvent(const char* name) 
  :TGo4EventElement(name),fxe2eCP(0)
{ 
}
//***********************************************************
Te2eFdcsEvent::~Te2eFdcsEvent() 
{ 
}
//***********************************************************


//-----------------------------------------------------------
Int_t Te2eFdcsEvent::Init()
{ 
   // check for different source types
  Int_t rev = 0;
  if(CheckEventSource("Te2eFdcsProc")){
    fxe2eCP = (Te2eFdcsProc*)GetEventSource();
    cout << "**** e2eFdcsEvent init for Fdcs step"<< endl;
  }
  // This event is never used as input from file
  //   else if(CheckEventSource("TGo4FileSource")) fxe2eFS = (TGo4FileSource*)GetEventSource();
   else     rev=1;
   return rev;

}
//-----------------------------------------------------------
Int_t Te2eFdcsEvent::Fill()
{ 
   // check for different source types
   Int_t rev = 0;
   Clear();
   if(fxe2eCP)fxe2eCP->e2eFdcsAnalysis(this);
   // This event is never used as input from file
   //   if(fxe2eFS)fxe2eFS->BuildEvent(this);
   return rev;

}
//-----------------------------------------------------------
void Te2eFdcsEvent::Clear(Option_t *t)
{ 
//-----------------------------------------------------------
void* destfield;
   destfield = (void*) &frData[0];
   memset(destfield,0, sizeof(frData)); 
}


//----------------------------END OF GO4 SOURCE FILE ---------------------

