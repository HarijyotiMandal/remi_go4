//---------------------------------------------------------------
//        Go4 Release Package v2.8-0 (build 20800) 
//                      23-Sep-2004
//---------------------------------------------------------------
//	 The GSI Online Offline Object Oriented (Go4) Project
//	 Experiment Data Processing at DVEE department, GSI
//---------------------------------------------------------------
//
//Copyright (C) 2000- Gesellschaft f. Schwerionenforschung, GSI
//                    Planckstr. 1, 64291 Darmstadt, Germany
//Contact:            http://go4.gsi.de
//----------------------------------------------------------------
//This software can be used under the license agreements as stated
//in Go4License.txt file which is part of the distribution.
//----------------------------------------------------------------
#ifndef TRemiANLEVENT_H
#define TRemiANLEVENT_H

#include "TGo4EventElement.h"
#include "TGo4FileSource.h"

#include "TRemiAnlProc.h"
#include "TRemiEventElement.h"

/**
 * \brief Defines the event produced by the Analysis step
 */
class TRemiAnlEvent : public TRemiEventElement
{
	public:
		TRemiAnlEvent() ;
		TRemiAnlEvent(const char* name) ;
		virtual ~TRemiAnlEvent() ;
		Int_t Init();
		Int_t Fill();
		void  Clear(Option_t *t="");  
	
		Bool_t fiFlage[3];
		Float_t fiPxe[3];
		Float_t fiPye[3];
		Float_t fiPze[3];
		Float_t fiEne[3];
		Float_t fiRe[10]; ///< electron radius. Can be used to apply radius-dependent corrections in the FDCS step	
		Bool_t fiFlagp[3];
		Float_t fiPxp[3];
		Float_t fiPyp[3];
		Float_t fiPzp[3];
		Float_t fiEnp[3];
		Float_t fiRp[10]; ///< positron radius. Can be used to apply radius-dependent corrections in the FDCS step
		Bool_t fiFlagr[10];
		Float_t fiPxr[10];
		Float_t fiPyr[10];
		Float_t fiPzr[10];
	
	private:
		// this object is streamed. Therefore pointers must be excluded!
		// Otherwise these objects are streamed as well
		TRemiAnlProc     * fxe2eCP;  //! Don't put this to file
		TGo4FileSource  * fxe2eFS;  //! Don't put this to file
	
ClassDef(TRemiAnlEvent,1);         
};
#endif //TRemiANLEVENT_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

