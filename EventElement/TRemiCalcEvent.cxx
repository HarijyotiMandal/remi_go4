//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This class describes the interface between the Calc and the finish step
//----------------------------------------------------------------
#include "TRemiCalcEvent.h"



/** \brief Default constructor */
TRemiCalcEvent::TRemiCalcEvent() 
  :TRemiEventElement(),
  fParticles(),
  fDelayValue(0)
{ 
}

/** \brief Constructor with object name */
TRemiCalcEvent::TRemiCalcEvent(const char* name) 
  :TRemiEventElement(name),
  fParticles(),
  fDelayValue(0)
{ 
}
//***********************************************************
TRemiCalcEvent::~TRemiCalcEvent() 
{ 
}

/**
* \brief Clear event contents
*/
void TRemiCalcEvent::Clear(Option_t *t)
{ 
	fDelayValue = 0;
	fParticles.clear();
}

/** 
* \brief Check sizes of data arrays
* \param numPart Number of particles to store
*/
void TRemiCalcEvent::CheckSizes ( UInt_t numPart)
{
	fParticles.resize(numPart);
}



//----------------------------END OF GO4 SOURCE FILE ---------------------

