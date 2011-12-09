//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This class defines the interface object between the Unpack and the Calculate step
//----------------------------------------------------------------

#ifndef TRemiEVENT_H
#define TRemiEVENT_H

#include "TRemiIncludeFunctions.h"
#include "TRemiEventElement.h"

#include "TArrayC.h"
#include "TArrayF.h"


/**
 * \brief Defines the Event produced by the Unpack step
 */
class TRemiUnpackEvent : public TRemiEventElement
{
	public:
		TRemiUnpackEvent() ;
		TRemiUnpackEvent(const char* name) ;
		virtual ~TRemiUnpackEvent() ;
		/**
		* Method called by the event owner (analysis step) to clear the
		* event element.
		*/
		void Clear(Option_t *t="");  
		
		void CheckSizes(Int_t numElec, Int_t numIon);
	
		Int_t finum_elec;
		TArrayC fiFlage;
		TArrayF fiXe;
		TArrayF fiYe;
		TArrayF fiTe;
		Int_t finum_ion;
		TArrayC fiFlagr;
		TArrayF fiXr;
		TArrayF fiYr;
		TArrayF fiTr;
		Float_t fiTofIon[10];
		Double_t Delay;
		Double_t Delay_ref1;
		Double_t Delay_ref2;
		Double_t Delay_ref3;
	private:
		void InitArrays ();
	
	ClassDef(TRemiUnpackEvent,2);         
};
#endif //TRemiEVENT_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

