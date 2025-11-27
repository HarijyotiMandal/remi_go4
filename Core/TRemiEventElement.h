//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		General base class for Event classes defined in GENERiC
//----------------------------------------------------------------
#ifndef GUARD_TREMI_EVENT_ELEMENT_H
#define GUARD_TREMI_EVENT_ELEMENT_H

#include "TGo4EventElement.h"

class TGo4FileSource;

/**
 * \brief User class for analysis event elements. 
 * 
 * Extends Go4's TGo4EventElement by some useful functions. Analysis event elements should extend this class
 */
class TRemiEventElement : public TGo4EventElement
{
	public:
		TRemiEventElement();
		TRemiEventElement(const char* name);
		~TRemiEventElement();
		void  Clear(Option_t *t=""); 
		
		void CheckForParameterMacro();

		// FEL/Laser parameters
		Float_t	fiDelay;		///< Delay value
		Float_t	fiIntensity;		///< Intensity value
		Float_t fiPhotonEnergy;		///< Photon energy value
		Int_t	fiMinibunchIndex;	///< Minibunch index in FEL pulse train
		ULong64_t	fiPulseID;		///< FLASH PulseID
		ULong64_t	fiPulseIDdirect;		///< FLASH PulseID
		
	protected:
	
	ClassDef(TRemiEventElement, 1);
};

#endif // GUARD_TREMI_EVENT_ELEMENT_H
