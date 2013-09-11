//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This class defines the interface object between the Unpack and the Calculate step
//----------------------------------------------------------------

#ifndef TRemiEVENT_H
#define TRemiEVENT_H

#include "TRemiEventElement.h"
#include "TRemiUnpackProc.h"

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

	
		Int_t finum_elec;
		Bool_t fiFlage[10];
		Float_t fiXe[10];
		Float_t fiYe[10];
		Float_t fiTe[10];
		Int_t finum_ion;
		Bool_t fiFlagr[10];
		Float_t fiXr[10];
		Float_t fiYr[10];
		Float_t fiTr[10];
		Float_t fiTofIon[10];
		Double_t Delay;
		Double_t Delay_ref1;
		Double_t Delay_ref2;
		Double_t Delay_ref3;
		Double_t Delay_ref4;
		Double_t Delay_ref5;
		Double_t Delay_ref6;
		Double_t Delay_ref7;
		Double_t Delay_ref8;
		Double_t Delay_ref9;
		Double_t Delay_ref10;
		Double_t Delay_ref11;
		Double_t Delay_ref12;
	private:
		TRemiUnpackProc * fxRemiEP;  //! Don't put this to file
		TGo4FileSource * fxRemiFS;  //! Don't put this to file
	
	ClassDef(TRemiUnpackEvent,2);         
};
#endif //TRemiEVENT_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

