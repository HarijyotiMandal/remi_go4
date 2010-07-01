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

#ifndef SPARTIMESUMCOR_H
#define SPARTIMESUMCOR_H

#include "TGo4Parameter.h"

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Parameter class for correction of position dependent time sum at delay line detectors
 */
class TRemiTimesumCorParameter : public TGo4Parameter 
{
	
	public:
		TRemiTimesumCorParameter();  
		TRemiTimesumCorParameter(const char* name); 
		virtual ~TRemiTimesumCorParameter();
		Int_t PrintParameter(Text_t * n, Int_t);
		Bool_t UpdateFrom(TGo4Parameter *);
		
		Int_t	order;	///< Order of correction polynomial (max. 10)
		Double_t	a[10];	///< polynomial coefficients for position dependent time sum
		
	private:
		void Init();
	
	ClassDef(TRemiTimesumCorParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


