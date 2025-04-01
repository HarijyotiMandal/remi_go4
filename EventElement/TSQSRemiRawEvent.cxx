//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		This class defines the interface object between the Unpack and the Calculate step
//----------------------------------------------------------------

#include "TSQSRemiRawEvent.h"


/** \brief Default constructor */
TSQSRemiRawEvent::TSQSRemiRawEvent() 
  :TRemiEventElement(),
  fiIonHits(),
  fiElectronHits()
{ 
}

/** \brief Constructor with object name */
TSQSRemiRawEvent::TSQSRemiRawEvent(const char* name) 
  :TRemiEventElement(name),
  fiIonHits(),
  fiElectronHits()
{ 
}
//***********************************************************
TSQSRemiRawEvent::~TSQSRemiRawEvent() 
{ 
}
//***********************************************************

/**
* \brief Checks if internal arrays are large enough for communication with step processors
* \param numElec Required electron number
* \param numIon Required ion number
*
*/
void TSQSRemiRawEvent::CheckSizes(Int_t numElec , Int_t numIon )
{
	fiElectronHits.resize(numElec);
	fiIonHits.resize(numIon);
}


/**
 * \brief Clear event contents
 */
void  TSQSRemiRawEvent::Clear(Option_t *t)
{ 
	TRemiEventElement::Clear();
	fiIonHits.clear();
	fiElectronHits.clear();
}

/**
 * \brief Adds ion detector hit to event
 * \param IonHit TRemiDetectorhit object containing the Hit
 */
void TSQSRemiRawEvent::AddIon(const TRemiDetectorHit& IonHit)
{
	fiIonHits.push_back(IonHit);
}


/**
* \brief Adds electron detector hit to event
* \param IonHit TRemiDetectorhit object containing the Hit
*/
void TSQSRemiRawEvent::AddElectron(const TRemiDetectorHit& ElectronHit)
{
	fiElectronHits.push_back(ElectronHit);
}



//----------------------------END OF GO4 SOURCE FILE ---------------------

