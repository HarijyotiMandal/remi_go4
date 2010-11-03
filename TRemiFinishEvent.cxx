//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		Describes Output Event of the Finish step which has no real contents
//		It is, however, required by the Go4 Framework
//----------------------------------------------------------------
#include "TRemiFinishEvent.h"

#include "Riostream.h"

#include "TRemiFinishProc.h"


//***********************************************************
TRemiFinishEvent::TRemiFinishEvent() 
  :TRemiEventElement(),fxRemiCP(0)
{ 
}
//***********************************************************
TRemiFinishEvent::TRemiFinishEvent(const char* name) 
  :TRemiEventElement(name),fxRemiCP(0)
{ 
}
//***********************************************************
TRemiFinishEvent::~TRemiFinishEvent() 
{ 
}
//***********************************************************
void TRemiFinishEvent::Clear(Option_t *t)
{ 
}


//----------------------------END OF GO4 SOURCE FILE ---------------------

