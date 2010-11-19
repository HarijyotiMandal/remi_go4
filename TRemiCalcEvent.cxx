//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This class describes the interface between the Calc and the finish step
//----------------------------------------------------------------
#include "TRemiCalcEvent.h"



//***********************************************************
TRemiCalcEvent::TRemiCalcEvent() 
  :TRemiEventElement()
{ 
}
//***********************************************************
TRemiCalcEvent::TRemiCalcEvent(const char* name) 
  :TRemiEventElement(name)
{ 
}
//***********************************************************
TRemiCalcEvent::~TRemiCalcEvent() 
{ 
}
//***********************************************************
void TRemiCalcEvent::Clear(Option_t *t)
{ 
	Int_t i;
	for (i=0; i<finum_elec; i++)
	{
		fiFlage[i] = 0;
		fiPxe[i] = 0;
		fiPye[i] = 0;
		fiPze[i] = 0;
	}
	for (i=0; i<finum_ion; i++)
	{
		fiFlagr[i] = 0;
		fiPxr[i] = 0;
		fiPyr[i] = 0;
		fiPze[i] = 0;
	}
}


//----------------------------END OF GO4 SOURCE FILE ---------------------

