//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This class describes the interface between the Calc and the finish step
//----------------------------------------------------------------
#ifndef TRemiANLEVENT_H
#define TRemiANLEVENT_H

#include "TRemiCalcProc.h"
#include "TRemiEventElement.h"

class TRemiCalcProc; // This declaration is unavoidable because of a loop inclusion between TRemiCalcProc and TRemiCalcEvent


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
	
		Bool_t fiFlage[10];
		Float_t fiPxe[10];
		Float_t fiPye[10];
		Float_t fiPze[10];
		Float_t fiRe[10]; ///< electron radius. Can be used to apply radius-dependent corrections in the FDCS step
		Bool_t fiFlagr[10];
		Float_t fiPxr[10];
		Float_t fiPyr[10];
		Float_t fiPzr[10];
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
		// this object is streamed. Therefore pointers must be excluded!
		// Otherwise these objects are streamed as well
		TRemiCalcProc     * fxRemiCP;  //! Don't put this to file
		TGo4FileSource  * fxRemiFS;  //! Don't put this to file
	
ClassDef(TRemiCalcEvent,1);         
};
#endif //TRemiANLEVENT_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

