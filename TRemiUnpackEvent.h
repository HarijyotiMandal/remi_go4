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
#include "TRemiUnpackProc.h"

#include "TArrayC.h"
#include "TArrayF.h"

class TRemiUnpackProc; // This declaration is unavoidable because of a loop inclusion between TRemiUnpackProc and TRemiUnpackEvent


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
	private:
		void InitArrays ();
	
	ClassDef(TRemiUnpackEvent,2);         
};
#endif //TRemiEVENT_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

