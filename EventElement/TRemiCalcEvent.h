//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		This class describes the interface between the Calc and the finish step
//----------------------------------------------------------------
#ifndef GUARD_TREMI_CALC_EVENT_H
#define GUARD_TREMI_CALC_EVENT_H

#include "../Core/TRemiIncludeFunctions.h"
#include "../Core/TRemiEventElement.h"
#include "../Core/Point/TRemiParticle.h"
#include "../Core/Point/TRemiCoincidence.h"

#include "../StepCalc/TRemiCalcProcMomentum.h"
#include "../StepCalc/TRemiCalcProcCoincidences.h"

#include "Rtypes.h"

#include <vector>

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
		
		void CheckSizes ( UInt_t numPart, UInt_t numCoinc );
		void AddParticle ( const TRemiParticle &NewPart );
		void AddCoincidence ( const TRemiCoincidence &NewCoinc );
		void AddParticleVector ( TRemiCalcProcMomentum* fOutputMomCalc );
		void AddCoincidenceVector( TRemiCalcProcCoincidences* fOutputCoincHandler );		
		std::vector<TRemiParticle>	fParticles;	///< Non-coincident particles passed from Calc Step
		std::vector<TRemiCoincidence>	fCoincidences;	///< Coincident events passed from Calc Step
		
		// FEL/Laser parameters redeclaration
		Float_t fiDelay;                ///< Delay value
		Float_t fiIntensity;            ///< Intensity value
		Float_t fiPhotonEnergy;         ///< Photon energy value
		Int_t   fiMinibunchIndex;	///< Minibunch index in FEL pulse train
		ULong64_t   fiPulseID;              ///< FLASH PulseID
		ULong64_t   fiPulseIDdirect;                ///< FLASH PulseID
	
		std::vector< TString >	fiShortname_vector;
		std::vector< Float_t >	fiMass_vector;
		std::vector< Float_t >	fiCharge_vector;
		std::vector< Float_t >	fiEnergy_vector;
		std::vector< Float_t >	fiPx_vector;
		std::vector< Float_t >	fiPy_vector;
		std::vector< Float_t >	fiPz_vector;
		std::vector< Float_t >	fiX_vector;
		std::vector< Float_t >	fiY_vector;
		std::vector< Float_t >	fiTof_vector;
	
		std::vector< TString >	fiCoincidenceShortnameVector;
		std::vector< Float_t >	fiKerVector;
		std::vector< Float_t >	fiPxSumVector;
		std::vector< Float_t >	fiPySumVector;
		std::vector< Float_t >	fiPzSumVector;

		std::vector< std::vector< TString > >	fiShortname_in_Coincidence_vector;
		std::vector< std::vector< Float_t > >	fiMass_in_Coincidence_vector;
		std::vector< std::vector< Float_t > >	fiCharge_in_Coincidence_vector;
		std::vector< std::vector< Float_t > >	fiEnergy_in_Coincidence_vector;
		std::vector< std::vector< Float_t > >	fiPx_in_Coincidence_vector;
		std::vector< std::vector< Float_t > >	fiPy_in_Coincidence_vector;
		std::vector< std::vector< Float_t > >	fiPz_in_Coincidence_vector;
		std::vector< std::vector< Float_t > >	fiX_in_Coincidence_vector;
		std::vector< std::vector< Float_t > >	fiY_in_Coincidence_vector;
		std::vector< std::vector< Float_t > >	fiTof_in_Coincidence_vector;
		std::vector< std::vector< Float_t > >	fiAngle_in_Coincidence_vector;
	private:
		
ClassDef(TRemiCalcEvent, 1);
};
#endif // GUARD_TREMI_CALC_EVENT_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

