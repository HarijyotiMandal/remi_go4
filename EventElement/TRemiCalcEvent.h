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

#include "TArrayC.h"
#include "TArrayF.h"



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
	
		void CheckSizes(Int_t numElec, Int_t numIon);
		
		Int_t fiNumElecMomenta;
		TArrayC fiFlage;
		TArrayF fiPxe;
		TArrayF fiPye;
		TArrayF fiPze;
		Int_t fiNumIonMomenta;
		TArrayC fiFlagr;
		TArrayF fiPxr;
		TArrayF fiPyr;
		TArrayF fiPzr;
	
	private:
		void InitArrays ();
		
ClassDef(TRemiCalcEvent,1);         
};
#endif //TRemiANLEVENT_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

