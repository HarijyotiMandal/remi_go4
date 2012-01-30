//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This class describes the interface between the Calc and the finish step
//----------------------------------------------------------------
#ifndef TRemiANLEVENT_H
#define TRemiANLEVENT_H

#include "../Core/TRemiIncludeFunctions.h"
#include "../Core/TRemiEventElement.h"
#include "../Core/Point/TRemiParticle.h"

/**
 * \brief Defines the event produced by the Analysis step
 */
class TRemiCalcEvent : public TRemiEventElement
{
	public:
		TRemiCalcEvent() ;
		TRemiCalcEvent(const char* name) ;
		virtual ~TRemiCalcEvent() ;
		void  Clear(Option_t *t="");  
		
		void CheckSizes ( UInt_t numPart );
		void AddParticle ( const TRemiParticle &NewPart );
	
		std::vector<TRemiParticle>	fParticles;	///< Non-coincident particles passed from Calc Step
		
		Float_t	fDelayValue;	///< Pump-Probe delay
	
	private:
		
ClassDef(TRemiCalcEvent,1);         
};
#endif //TRemiANLEVENT_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

