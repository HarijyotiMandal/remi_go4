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
#include "TRemiFdcsEvent.h"

#include "Riostream.h"

#include "TRemiFdcsProc.h"


//***********************************************************
TRemiFdcsEvent::TRemiFdcsEvent() 
  :TRemiEventElement(),fxRemiCP(0)
{ 
}
//***********************************************************
TRemiFdcsEvent::TRemiFdcsEvent(const char* name) 
  :TRemiEventElement(name),fxRemiCP(0)
{ 
}
//***********************************************************
TRemiFdcsEvent::~TRemiFdcsEvent() 
{ 
}
//***********************************************************


//-----------------------------------------------------------
Int_t TRemiFdcsEvent::Init()
{ 
   // check for different source types
  Int_t rev = 0;
  if(CheckEventSource("TRemiFdcsProc")){
    fxRemiCP = (TRemiFdcsProc*)GetEventSource();
    cout << "**** RemiFdcsEvent init for Fdcs step"<< endl;
  }
  // This event is never used as input from file
  //   else if(CheckEventSource("TGo4FileSource")) fxRemiFS = (TGo4FileSource*)GetEventSource();
   else     rev=1;
   return rev;

}
//-----------------------------------------------------------
Int_t TRemiFdcsEvent::Fill()
{ 
   // check for different source types
   Int_t rev = 0;
   Clear();
   if(fxRemiCP)fxRemiCP->FdcsProcessor(this);
   // This event is never used as input from file
   //   if(fxRemiFS)fxe2eFS->BuildEvent(this);
   return rev;

}
//-----------------------------------------------------------
void TRemiFdcsEvent::Clear(Option_t *t)
{ 
}


//----------------------------END OF GO4 SOURCE FILE ---------------------

