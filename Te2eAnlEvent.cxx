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
#include "Te2eAnlEvent.h"

#include "Riostream.h"

#include "TGo4FileSource.h"
#include "Te2eAnlProc.h"

//***********************************************************
Te2eAnlEvent::Te2eAnlEvent() 
  :TGo4EventElement(),fxe2eCP(0),fxe2eFS(0)
{ 
}
//***********************************************************
Te2eAnlEvent::Te2eAnlEvent(const char* name) 
  :TGo4EventElement(name),fxe2eCP(0),fxe2eFS(0)
{ 
}
//***********************************************************
Te2eAnlEvent::~Te2eAnlEvent() 
{ 
}
//***********************************************************


//-----------------------------------------------------------
Int_t Te2eAnlEvent::Init()
{ 
   // check for different source types
  Int_t rev = 0;
  Clear();
  if(CheckEventSource("Te2eAnlProc")){
    fxe2eCP = (Te2eAnlProc*)GetEventSource();
    cout << "**** e2eAnlEvent init for Analysis step"<< endl;
  }
  else if(CheckEventSource("TGo4FileSource")){ 
    fxe2eFS = (TGo4FileSource*)GetEventSource();
    cout << "**** e2eAnlEvent init for Fdcs step"<< endl;
  }
  else     rev=1;
  return rev;

}
//-----------------------------------------------------------
Int_t Te2eAnlEvent::Fill()
{ 
   // check for different source types
   Int_t rev = 0;
   Clear();
   if(fxe2eCP)fxe2eCP->e2eEventAnalysis(this);
   if(fxe2eFS)fxe2eFS->BuildEvent(this);
   return rev;

}
//-----------------------------------------------------------
void Te2eAnlEvent::Clear(Option_t *t)
{ 
//-----------------------------------------------------------
void* destfield;
   destfield = (void*) &fiFlage[0];
   memset(destfield,0, sizeof(fiFlage)); 
   destfield = (void*) &fiPxe[0];
   memset(destfield,0, sizeof(fiPxe));
   destfield = (void*) &fiPye[0];
   memset(destfield,0, sizeof(fiPye)); 
   destfield = (void*) &fiPze[0];
   memset(destfield,0, sizeof(fiPze));
   destfield = (void*) &fiEne[0];
   memset(destfield,0, sizeof(fiEne));
   destfield = (void*) &fiX[0];
   memset(destfield,0, sizeof(fiX));
   destfield = (void*) &fiY[0];
   memset(destfield,0, sizeof(fiY));
   destfield = (void*) &fiT[0];
   memset(destfield,0, sizeof(fiT)); 
   destfield = (void*) &fiFlagr;
   memset(destfield,0, sizeof(fiFlagr)); 
   destfield = (void*) &fiPxr;
   memset(destfield,0, sizeof(fiPxr));
   destfield = (void*) &fiPyr;
   memset(destfield,0, sizeof(fiPyr)); 
   destfield = (void*) &fiPzr;
   memset(destfield,0, sizeof(fiPzr)); 


}


//----------------------------END OF GO4 SOURCE FILE ---------------------

