//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		This class defines the interface object between the Unpack and the Calculate step
//----------------------------------------------------------------

#ifndef TSQSEVENT_H
#define TSQSEVENT_H

#include "../Core/TRemiIncludeFunctions.h"
#include "../Core/TRemiEventElement.h"
#include "../Core/Point/TRemiDetectorHit.h"

#include "Rtypes.h"

#include <vector>


/**
 * \brief Defines the Event produced by the Unpack step
 */
class TSQSRemiRawEvent : public TRemiEventElement
{
	public:
		TSQSRemiRawEvent() ;
		TSQSRemiRawEvent(const char* name) ;
		virtual ~TSQSRemiRawEvent() ;
		/**
		* Method called by the event owner (analysis step) to clear the
		* event element.
		*/
		void Clear(Option_t *t="");  
		
		void CheckSizes(Int_t numElec, Int_t numIon);
		
		void AddIon(const TRemiDetectorHit &IonHit);
		void AddElectron(const TRemiDetectorHit &ElectronHit);
		
		std::vector<TRemiDetectorHit>	fiIonHits;	///< Stores ion detector hits
		std::vector<TRemiDetectorHit>	fiElectronHits;	///< Stores electron detector hits
		
		// FEL/Laser parameters redaclaration
		Float_t	fiDelay;			///< Delay value
		Float_t	fiIntensity;		///< Intensity value
		Float_t	fiPhotonEnergy;		///< Photon energy value
		Int_t	fiMinibunchIndex;	///< Minibunch index in FEL pulse train
		Int_t	fiPulseID;			///< EuXFEL PulseID

	private:
	
	ClassDef(TSQSRemiRawEvent, 1);
};
#endif //TSQSEVENT_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

