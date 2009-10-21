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
#include "TRemiUnpackEvent.h"

#include "Riostream.h"

#include "TGo4FileSource.h"
#include "TRemiUnpackProc.h"


//***********************************************************
TRemiUnpackEvent::TRemiUnpackEvent() 
  :TRemiEventElement(),fxe2eEP(0),fxe2eFS(0)
{ 
}
//***********************************************************
TRemiUnpackEvent::TRemiUnpackEvent(const char* name) 
  :TRemiEventElement(name),fxe2eEP(0),fxe2eFS(0)
{ 
}
//***********************************************************
TRemiUnpackEvent::~TRemiUnpackEvent() 
{ 
}
//***********************************************************

/**
 * \brief Initialise Unpack Event
 */
Int_t TRemiUnpackEvent::Init()
{ 
	Int_t rev=0;
	//cout << "+++ Init event" << endl;
	Clear();
	// is it used by Unpack step as output?
	if(CheckEventSource("TRemiUnpackProc"))
	{
		fxe2eEP = (TRemiUnpackProc*)GetEventSource();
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
	
	// check for macro file and run it if existing
	RunMacro(fxe2eFS);
	return rev;
}

/**
 * \brief Fill Event with data
 */
Int_t TRemiUnpackEvent::Fill()
{ 
	Int_t rev=0;
	Clear();
	if(fxe2eEP)
		fxe2eEP->UnpackProcessor(this);  // user event processing method
	if(fxe2eFS)
		fxe2eFS->BuildEvent(this); // method from framework to restore event from file
	return rev;
}

/**
 * \brief Clear event contents
 */
void  TRemiUnpackEvent::Clear(Option_t *t)
{ 
void* destfield;
   //cout << "+++ event clear" << endl;
   destfield = (void*) &finum_elec1;
   memset(destfield,0, sizeof(finum_elec1)); 
   destfield = (void*) &fiFlage1[0];
   memset(destfield,0, sizeof(fiFlage1)); 
   destfield = (void*) &fiXe1[0];
   memset(destfield,0, sizeof(fiXe1)); 
   destfield = (void*) &fiYe1[0];
   memset(destfield,0, sizeof(fiYe1)); 
   destfield = (void*) &fiTe1[0];
   destfield = (void*) &finum_elec1;
   memset(destfield,0, sizeof(finum_elec2)); 
   destfield = (void*) &fiFlage2[0];
   memset(destfield,0, sizeof(fiFlage2)); 
   destfield = (void*) &fiXe2[0];
   memset(destfield,0, sizeof(fiXe2)); 
   destfield = (void*) &fiYe2[0];
   memset(destfield,0, sizeof(fiYe2)); 
   destfield = (void*) &fiTe2[0];
   memset(destfield,0, sizeof(fiTe2)); 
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

