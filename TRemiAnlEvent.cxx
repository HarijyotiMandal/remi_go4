//---------------------------------------------------------------
//        Go4 Release Package v4.00-02 (build 40002)
//                      13-May-2008
//---------------------------------------------------------------
//   The GSI Online Offline Object Oriented (Go4) Project
//   Experiment Data Processing at EE department, GSI
//---------------------------------------------------------------
//
//Copyright (C) 2000- Gesellschaft f. Schwerionenforschung, GSI
//                    Planckstr. 1, 64291 Darmstadt, Germany
//Contact:            http://go4.gsi.de
//----------------------------------------------------------------
//This software can be used under the license agreements as stated
//in Go4License.txt file which is part of the distribution.
//----------------------------------------------------------------
#include "TRemiAnlEvent.h"

#include "Riostream.h"

#include "TGo4FileSource.h"
#include "TRemiAnlProc.h"

//***********************************************************
TRemiAnlEvent::TRemiAnlEvent()
  :TRemiEventElement(),fxRemiEP(0),fxRemiFS(0)
{
}
//***********************************************************
TRemiAnlEvent::TRemiAnlEvent(const char* name)
  :TRemiEventElement(name),fxRemiEP(0),fxRemiFS(0)
{
}
//***********************************************************
TRemiAnlEvent::~TRemiAnlEvent()
{
}
//***********************************************************

//-----------------------------------------------------------
Int_t TRemiAnlEvent::Init()
{
  Int_t rev=0;
  //cout << "+++ Init event" << endl;
  Clear();
  // is it used by Anl step as output?
  if(CheckEventSource("TRemiAnlProc")){
    fxRemiEP = (TRemiAnlProc*)GetEventSource();
    cout << "**** RemiAnlEvent init for Anl step"<< endl;
  }
  // or is it used from Analysis step as input
  else if(CheckEventSource("TGo4FileSource")){
    fxRemiFS = (TGo4FileSource*)GetEventSource();
    cout << "**** RemiAnlEvent init for Analysis step"<< endl;
  }
  else          rev=1;
  return rev;
}
//-----------------------------------------------------------
Int_t TRemiAnlEvent::Fill()
{
   Int_t rev=0;
   Clear();
   if(fxRemiEP)fxRemiEP->RemiAnl(this);  // user event processing method
   if(fxRemiFS)fxRemiFS->BuildEvent(this); // method from framework to restore event from file
   return rev;
}

//-----------------------------------------------------------
void  TRemiAnlEvent::Clear(Option_t *t)
{
void* destfield;
   destfield = (void*) &fiFlage[0];
   memset(destfield,0, sizeof(fiFlage)); 
   destfield = (void*) &fiPxe[0];
   memset(destfield,0, sizeof(fiPxe));
   destfield = (void*) &fiPye[0];
   memset(destfield,0, sizeof(fiPye)); 
   destfield = (void*) &fiPze[0];
   memset(destfield,0, sizeof(fiPze));
   destfield = (void*) &fiRe[0];
   memset(destfield,0, sizeof(fiRe));
   destfield = (void*) &fiFlagr[0];
   memset(destfield,0, sizeof(fiFlagr)); 
   destfield = (void*) &fiPxr[0];
   memset(destfield,0, sizeof(fiPxr));
   destfield = (void*) &fiPyr[0];
   memset(destfield,0, sizeof(fiPyr)); 
   destfield = (void*) &fiPzr[0];
   memset(destfield,0, sizeof(fiPzr));

}

//----------------------------END OF GO4 SOURCE FILE ---------------------
