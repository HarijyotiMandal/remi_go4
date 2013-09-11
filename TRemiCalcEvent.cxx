//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This class describes the interface between the Calc and the finish step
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
	destfield = (void*) &Delay;
	memset(destfield,0, sizeof(Delay));
	destfield = (void*) &Delay_ref1;
	memset(destfield,0, sizeof(Delay_ref1));
	destfield = (void*) &Delay_ref2;
	memset(destfield,0, sizeof(Delay_ref2));
	destfield = (void*) &Delay_ref3;
	memset(destfield,0, sizeof(Delay_ref3));
	destfield = (void*) &Delay_ref4;
	memset(destfield,0, sizeof(Delay_ref4));
	destfield = (void*) &Delay_ref5;
	memset(destfield,0, sizeof(Delay_ref5));
	destfield = (void*) &Delay_ref6;
	memset(destfield,0, sizeof(Delay_ref6));
	destfield = (void*) &Delay_ref7;
	memset(destfield,0, sizeof(Delay_ref7));
	destfield = (void*) &Delay_ref8;
	memset(destfield,0, sizeof(Delay_ref8));
	destfield = (void*) &Delay_ref9;
	memset(destfield,0, sizeof(Delay_ref9));
	destfield = (void*) &Delay_ref10;
	memset(destfield,0, sizeof(Delay_ref10));
	destfield = (void*) &Delay_ref11;
	memset(destfield,0, sizeof(Delay_ref11));
	destfield = (void*) &Delay_ref12;
	memset(destfield,0, sizeof(Delay_ref12));

}


//----------------------------END OF GO4 SOURCE FILE ---------------------

