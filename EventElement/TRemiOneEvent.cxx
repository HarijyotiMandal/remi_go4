//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.0
//
//----------------------------------------------------------------
#include "TRemiOneEvent.h"


/**
 * \brief Default constructor. 
 */
TRemiOneEvent::TRemiOneEvent()
: TRemiEventElement()
{
}

/**
 * \brief Principal constructor with object name
 */
TRemiOneEvent::TRemiOneEvent(const char* name)
:TRemiEventElement(name)
{
}

TRemiOneEvent::~TRemiOneEvent()
{
}

/** \brief Clear event data */
void TRemiOneEvent::Clear()
{
}

ClassImp (TRemiOneEvent);


