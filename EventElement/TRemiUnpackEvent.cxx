//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		This class defines the interface object between the Unpack and the Calculate step
//----------------------------------------------------------------

#include "TRemiUnpackEvent.h"


/** \brief Default constructor */
TRemiUnpackEvent::TRemiUnpackEvent() 
  :TRemiEventElement(),
  fiIonHits(),
  fiElectronHits(),
  fiIonXs(),
  fiIonYs(),
  fiIonTOFs(),
  fiElectronXs(),
  fiElectronYs(),
  fiElectronTOFs()
{ 
}

/** \brief Constructor with object name */
TRemiUnpackEvent::TRemiUnpackEvent(const char* name) 
  :TRemiEventElement(name),
  fiIonHits(),
  fiElectronHits(),
  fiIonXs(),
  fiIonYs(),
  fiIonTOFs(),
  fiElectronXs(),
  fiElectronYs(),
  fiElectronTOFs()
{ 
}
//***********************************************************
TRemiUnpackEvent::~TRemiUnpackEvent() 
{ 
}
//***********************************************************

/**
* \brief Checks if internal arrays are large enough for communication with step processors
* \param numElec Required electron number
* \param numIon Required ion number
*
*/
void TRemiUnpackEvent::CheckSizes(Int_t numElec , Int_t numIon )
{
	fiElectronHits.resize(numElec);
	fiIonHits.resize(numIon);

	fiIonXs.resize(numIon);
	fiIonYs.resize(numIon);
	fiIonTOFs.resize(numIon);
	fiElectronXs.resize(numElec);
	fiElectronYs.resize(numElec);
	fiElectronTOFs.resize(numElec);
}


/**
 * \brief Clear event contents
 */
void  TRemiUnpackEvent::Clear(Option_t *t)
{ 
	TRemiEventElement::Clear();
	fiIonHits.clear();
	fiElectronHits.clear();

	fiIonXs.clear();
	fiIonYs.clear();
	fiIonTOFs.clear();
	fiElectronXs.clear();
	fiElectronYs.clear();
	fiElectronTOFs.clear();
}

/**
 * \brief Adds ion detector hit to event
 * \param IonHit TRemiDetectorhit object containing the Hit
 */
void TRemiUnpackEvent::AddIon(const TRemiDetectorHit& IonHit)
{
	fiIonHits.push_back(IonHit);

	fiIonXs.push_back(IonHit.X());
	fiIonYs.push_back(IonHit.Y());
	fiIonTOFs.push_back(IonHit.Tof());
}


/**
* \brief Adds electron detector hit to event
* \param IonHit TRemiDetectorhit object containing the Hit
*/
void TRemiUnpackEvent::AddElectron(const TRemiDetectorHit& ElectronHit)
{
	fiElectronHits.push_back(ElectronHit);

	fiElectronXs.push_back(ElectronHit.X());
	fiElectronYs.push_back(ElectronHit.Y());
	fiElectronTOFs.push_back(ElectronHit.Tof());
}



//----------------------------END OF GO4 SOURCE FILE ---------------------

