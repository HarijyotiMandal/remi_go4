//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This class defines the interface object between the Unpack and the Calculate step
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
	destfield = (void*) &fiTofIon[0];
	memset(destfield,0, sizeof(fiTofIon[0]));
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
	//cout << "+++ event clear" << endl;
}




//----------------------------END OF GO4 SOURCE FILE ---------------------

