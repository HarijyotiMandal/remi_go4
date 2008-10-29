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
#include "Te2eUnpackEvent.h"

#include "Riostream.h"

#include "TGo4FileSource.h"
#include "Te2eUnpackProc.h"


//***********************************************************
Te2eUnpackEvent::Te2eUnpackEvent() 
  :TGo4EventElement(),fxe2eEP(0),fxe2eFS(0)
{ 
}
//***********************************************************
Te2eUnpackEvent::Te2eUnpackEvent(const char* name) 
  :TGo4EventElement(name),fxe2eEP(0),fxe2eFS(0)
{ 
}
//***********************************************************
Te2eUnpackEvent::~Te2eUnpackEvent() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t Te2eUnpackEvent::Init()
{ 
	Int_t rev=0;
	//cout << "+++ Init event" << endl;
	Clear();
	// is it used by Unpack step as output?
	if(CheckEventSource("Te2eUnpackProc"))
	{
		fxe2eEP = (Te2eUnpackProc*)GetEventSource();
		cout << "**** e2eUnpackEvent init for Unpack step"<< endl;
	}
	// or is it used from Analysis step as input
	else if(CheckEventSource("TGo4FileSource"))
	{
		fxe2eFS = (TGo4FileSource*)GetEventSource();
		cout << "**** e2eUnpackEvent init for Analysis step"<< endl;
	}
	else          
		rev=1;
	
	// check for macro file
	if (fxe2eFS)
	{
		cout << "*** Te2eUnpackEvent: Input file is " << fxe2eFS->GetActiveName() << endl;
	}
	
	return rev;
}
//-----------------------------------------------------------
Int_t Te2eUnpackEvent::Fill()
{ 
	Int_t rev=0;
	Clear();
	if(fxe2eEP)
		fxe2eEP->e2eUnpack(this);  // user event processing method
	if(fxe2eFS)
		fxe2eFS->BuildEvent(this); // method from framework to restore event from file
	return rev;
}

//-----------------------------------------------------------
void  Te2eUnpackEvent::Clear(Option_t *t)
{ 
void* destfield;
   //cout << "+++ event clear" << endl;
   destfield = (void*) &finum_elec;
   memset(destfield,0, sizeof(finum_elec)); 
   destfield = (void*) &fiFlage[0];
   memset(destfield,0, sizeof(fiFlage)); 
   destfield = (void*) &fiXe[0];
   memset(destfield,0, sizeof(fiXe)); 
   destfield = (void*) &fiYe[0];
   memset(destfield,0, sizeof(fiYe)); 
   destfield = (void*) &fiTe[0];
   memset(destfield,0, sizeof(fiTe)); 
   destfield = (void*) &finum_ion;
   memset(destfield,0, sizeof(finum_ion)); 
   destfield = (void*) &fiFlagr[0];
   memset(destfield,0, sizeof(fiFlagr[0])); 
   destfield = (void*) &fiXr[0];
   memset(destfield,0, sizeof(fiXr[0])); 
   destfield = (void*) &fiYr[0];
   memset(destfield,0, sizeof(fiYr[0])); 
   destfield = (void*) &fiTr[0];
   memset(destfield,0, sizeof(fiTr[0])); 
   //cout << "+++ event clear" << endl;
}




//----------------------------END OF GO4 SOURCE FILE ---------------------

