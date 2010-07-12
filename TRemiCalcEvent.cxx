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
#include "TRemiCalcEvent.h"

#include "Riostream.h"

#include "TGo4FileSource.h"
#include "TRemiCalcProc.h"

//***********************************************************
TRemiCalcEvent::TRemiCalcEvent() 
  :TRemiEventElement(),fxRemiCP(0),fxRemiFS(0)
{ 
}
//***********************************************************
TRemiCalcEvent::TRemiCalcEvent(const char* name) 
  :TRemiEventElement(name),fxRemiCP(0),fxRemiFS(0)
{ 
}
//***********************************************************
TRemiCalcEvent::~TRemiCalcEvent() 
{ 
}
//***********************************************************


//-----------------------------------------------------------
Int_t TRemiCalcEvent::Init()
{ 
	// check for different source types
	Int_t rev = 0;
	Clear();
	if(CheckEventSource("TRemiCalcProc"))
	{
		fxRemiCP = (TRemiCalcProc*)GetEventSource();
		cout << "**** TRemiCalcEvent init for Calculate step"<< endl;
	}
	else if(CheckEventSource("TGo4FileSource"))
	{ 
		fxRemiFS = (TGo4FileSource*)GetEventSource();
		cout << "**** TRemiCalcEvent init for Finish step"<< endl;
	}
	else     rev=1;
	
		// check for macro file and run it if existing
	RunMacro(fxRemiFS);
	return rev;

}
//-----------------------------------------------------------
// Int_t TRemiCalcEvent::Fill()
// { 
// 	// check for different source types
// 	Int_t rev = 0;
// 	Clear();
// 	if(fxe2eCP)fxe2eCP->CalcProcessor(this);
// 	if(fxe2eFS)fxe2eFS->BuildEvent(this);
// 	return rev;
// 
// }
//-----------------------------------------------------------
void TRemiCalcEvent::Clear(Option_t *t)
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

