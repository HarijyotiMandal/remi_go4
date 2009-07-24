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
	destfield = (void*) &fiRe[0];
	memset(destfield,0, sizeof(fiRe));
	
	destfield = (void*) &fiFlagp[0];
	memset(destfield,0, sizeof(fiFlagp)); 
	destfield = (void*) &fiPxp[0];
	memset(destfield,0, sizeof(fiPxp));
	destfield = (void*) &fiPyp[0];
	memset(destfield,0, sizeof(fiPyp)); 
	destfield = (void*) &fiPzp[0];
	memset(destfield,0, sizeof(fiPzp));
	destfield = (void*) &fiEnp[0];
	memset(destfield,0, sizeof(fiEnp));
	destfield = (void*) &fiRp[0];
	memset(destfield,0, sizeof(fiRp));
	
	memset(destfield,0, sizeof(fiFlagr)); 
	destfield = (void*) &fiPxr[0];
	memset(destfield,0, sizeof(fiPxr));
	destfield = (void*) &fiPyr[0];
	memset(destfield,0, sizeof(fiPyr)); 
	destfield = (void*) &fiPzr[0];
	memset(destfield,0, sizeof(fiPzr)); 

}


//----------------------------END OF GO4 SOURCE FILE ---------------------

