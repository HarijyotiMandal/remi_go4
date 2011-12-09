//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This class describes the interface between the Calc and the finish step
//----------------------------------------------------------------
#ifndef TRemiANLEVENT_H
#define TRemiANLEVENT_H

#include "TRemiIncludeFunctions.h"
#include "TRemiEventElement.h"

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
		
		Int_t finum_elec;
		TArrayC fiFlage;
		TArrayF fiPxe;
		TArrayF fiPye;
		TArrayF fiPze;
		Int_t finum_ion;
		TArrayC fiFlagr;
		TArrayF fiPxr;
		TArrayF fiPyr;
		TArrayF fiPzr;
		Double_t Delay;
		Double_t Delay_ref1;
		Double_t Delay_ref2;
		Double_t Delay_ref3;
	
	private:
		void InitArrays ();
		
ClassDef(TRemiCalcEvent,1);         
};
#endif //TRemiANLEVENT_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

