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
		* Method called by the event owner (analysis step) to fill the
		* event element from the set event source. Event source can
		* be the source of the analysis step (if this is a raw event) 
		* or the event processor (if this is a reduced event).
		*/
		Int_t Fill();
	
		/**
		* Method called by the event owner (analysis step) to clear the
		* event element.
		*/
		void Clear(Option_t *t="");  
		Int_t Init();  
	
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
		Float_t fiPhaseX[10]; //!NGJ
		Float_t fiPhaseY[10]; //!NGJ
		Float_t fiDelay[10]; //!NGJ
	private:
		TRemiUnpackProc * fxRemiEP;  //! Don't put this to file
		TGo4FileSource * fxRemiFS;  //! Don't put this to file
	
	ClassDef(TRemiUnpackEvent,2);         
};
#endif //TRemiEVENT_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

