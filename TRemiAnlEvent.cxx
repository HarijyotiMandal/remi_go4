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
#include "TRemiAnlEvent.h"

#include "Riostream.h"

#include "TGo4FileSource.h"
#include "TRemiAnlProc.h"

//***********************************************************
TRemiAnlEvent::TRemiAnlEvent() 
  :TRemiEventElement(),fxe2eCP(0),fxe2eFS(0)
{ 
}
//***********************************************************
TRemiAnlEvent::TRemiAnlEvent(const char* name) 
  :TRemiEventElement(name),fxe2eCP(0),fxe2eFS(0)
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
	// check for different source types
	Int_t rev = 0;
	Clear();
	if(CheckEventSource("TRemiAnlProc"))
	{
		fxe2eCP = (TRemiAnlProc*)GetEventSource();
		cout << "**** e2eAnlEvent init for Analysis step"<< endl;
	}
	else if(CheckEventSource("TGo4FileSource"))
	{ 
		fxe2eFS = (TGo4FileSource*)GetEventSource();
		cout << "**** e2eAnlEvent init for Fdcs step"<< endl;
	}
	else     rev=1;
	
		// check for macro file and run it if existing
	RunMacro(fxe2eFS);
	return rev;

}
//-----------------------------------------------------------
Int_t TRemiAnlEvent::Fill()
{ 
	// check for different source types
	Int_t rev = 0;
	Clear();
	if(fxe2eCP)fxe2eCP->AnlProcessor(this);
	if(fxe2eFS)fxe2eFS->BuildEvent(this);
	return rev;

}
//-----------------------------------------------------------
void TRemiAnlEvent::Clear(Option_t *t)
{ 
//-----------------------------------------------------------
void* destfield;
	destfield = (void*) &fiFlage2[0];
	memset(destfield,0, sizeof(fiFlage2)); 
	destfield = (void*) &fiPxe2[0];
	memset(destfield,0, sizeof(fiPxe2));
	destfield = (void*) &fiPye2[0];
	memset(destfield,0, sizeof(fiPye2)); 
	destfield = (void*) &fiPze2[0];
	memset(destfield,0, sizeof(fiPze2));
	destfield = (void*) &fiEne2[0];
	memset(destfield,0, sizeof(fiEne2));
	destfield = (void*) &fiRe2[0];
	memset(destfield,0, sizeof(fiRe2));
	
	destfield = (void*) &fiFlage1[0];
	memset(destfield,0, sizeof(fiFlage1)); 
	destfield = (void*) &fiPxe1[0];
	memset(destfield,0, sizeof(fiPxe1));
	destfield = (void*) &fiPye1[0];
	memset(destfield,0, sizeof(fiPye1)); 
	destfield = (void*) &fiPze1[0];
	memset(destfield,0, sizeof(fiPze1));
	destfield = (void*) &fiEne1[0];
	memset(destfield,0, sizeof(fiEne1));
	destfield = (void*) &fiRe1[0];
	memset(destfield,0, sizeof(fiRe1));
	
	memset(destfield,0, sizeof(fiFlagr)); 
	destfield = (void*) &fiPxr[0];
	memset(destfield,0, sizeof(fiPxr));
	destfield = (void*) &fiPyr[0];
	memset(destfield,0, sizeof(fiPyr)); 
	destfield = (void*) &fiPzr[0];
	memset(destfield,0, sizeof(fiPzr)); 

}


//----------------------------END OF GO4 SOURCE FILE ---------------------

