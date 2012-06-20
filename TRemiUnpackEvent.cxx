//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This class defines the interface object between the Unpack and the Calculate step
//----------------------------------------------------------------
#include "TRemiUnpackEvent.h"

#include "Riostream.h"
// 
#include "TGo4FileSource.h"
#include "TRemiUnpackProc.h"


//***********************************************************
TRemiUnpackEvent::TRemiUnpackEvent() 
  :TRemiEventElement()
{ 
}
//***********************************************************
TRemiUnpackEvent::TRemiUnpackEvent(const char* name) 
  :TRemiEventElement(name)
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
// Int_t TRemiUnpackEvent::Init()
// { 
// 	Int_t rev=0;
// 	//cout << "+++ Init event" << endl;
// 	Clear();
// 	// is it used by Unpack step as output?
// 	if(CheckEventSource("TRemiUnpackProc"))
// 	{
// 		fxRemiEP = (TRemiUnpackProc*)GetEventSource();
// 		cout << "**** RemiUnpackEvent init for Unpack step"<< endl;
// 	}
// 	// or is it used from Analysis step as input
// 	else if(CheckEventSource("TGo4FileSource"))
// 	{
// 		fxRemiFS = (TGo4FileSource*)GetEventSource();
// 		cout << "**** RemiUnpackEvent init for Analysis step"<< endl;
// 	}
// 	else          
// 		rev=1;
// 	
// 	// check for macro file and run it if existing
// 	RunMacro(fxRemiFS);
// 	return rev;
// }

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
   //cout << "+++ event clear" << endl;
}




//----------------------------END OF GO4 SOURCE FILE ---------------------

