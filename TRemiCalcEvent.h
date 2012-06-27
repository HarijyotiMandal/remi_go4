//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This class defines the interface object between the Calc and the Fdcs step
//----------------------------------------------------------------
#ifndef TRemiANLEVENT_H
#define TRemiANLEVENT_H

#include "TRemiEventElement.h"
#include "TRemiCalcProc.h"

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
		TArrayF fiRe;		///< electron radius. Can be used to apply radius-dependent corrections in the FDCS step
		Int_t finum_ion;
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

