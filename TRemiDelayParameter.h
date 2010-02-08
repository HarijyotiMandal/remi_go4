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

// Parameter class for TOF measured with TAC

#ifndef SPAR_DELAY_H
#define SPAR_DELAY_H

#include "TGo4Parameter.h"

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Parameter class for global Unpack step settings
 */
class TRemiDelayParameter : public TGo4Parameter 
{
	
	public:
		TRemiDelayParameter();  
		TRemiDelayParameter(const char* name); 
		virtual ~TRemiDelayParameter();
		Int_t PrintParameter(Text_t * n, Int_t);
		Bool_t UpdateFrom(TGo4Parameter *);
		
		Double_t	raw2fs;	///< Conversion factor from ADC channels to femtoseconds
		Double_t	to;	///< [fs] Origin for delay scale
		
	private:
		void Init();
	
	ClassDef(TRemiDelayParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


