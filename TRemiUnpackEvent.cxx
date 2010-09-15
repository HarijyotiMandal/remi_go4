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
  :TRemiEventElement(),fxRemiEP(0),fxRemiFS(0)
{ 
}
//***********************************************************
TRemiUnpackEvent::TRemiUnpackEvent(const char* name) 
  :TRemiEventElement(name),fxRemiEP(0),fxRemiFS(0)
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
		fxRemiEP = (TRemiUnpackProc*)GetEventSource();
		cout << "**** RemiUnpackEvent init for Unpack step"<< endl;
	}
	// or is it used from Analysis step as input
	else if(CheckEventSource("TGo4FileSource"))
	{
		fxRemiFS = (TGo4FileSource*)GetEventSource();
		cout << "**** RemiUnpackEvent init for Calculate step"<< endl;
	}
	else          
		rev=1;
	
	// check for macro file and run it if existing
	RunMacro(fxRemiFS);
	return rev;
}

/**
 * \brief Fill Event with data
 */
Int_t TRemiUnpackEvent::Fill()
{ 
	Int_t rev=0;
	Clear();
	if(fxRemiEP)
		fxRemiEP->UnpackProcessor(this);  // user event processing method
	if(fxRemiFS)
		fxRemiFS->BuildEvent(this); // method from framework to restore event from file
	return rev;
}

/**
 * \brief Clear event contents
 */
void  TRemiUnpackEvent::Clear(Option_t *t)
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
   destfield = (void*) &fiPhaseX[0]; //!NGJ
   memset(destfield,0, sizeof(fiPhaseX[0])); 
   destfield = (void*) &fiPhaseY[0];
   memset(destfield,0, sizeof(fiPhaseY[0])); //!NGJ
   destfield = (void*) &fiDelay[0];
   memset(destfield,0, sizeof(fiDelay[0])); //!NGJ
   //cout << "+++ event clear" << endl;
}




//----------------------------END OF GO4 SOURCE FILE ---------------------

