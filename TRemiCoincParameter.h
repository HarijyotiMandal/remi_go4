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

#ifndef SPARCOINC_H
#define SPARCOINC_H

#include "TGo4Parameter.h"

#define __ARRAYSIZE__ 100
#define __MEVX__ 5
#define __MEVY__ 10

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Parameter class for use of the TAC for ion ToF
 */
class TRemiCoincParameter : public TGo4Parameter 
{
	
	public:
		TRemiCoincParameter();  
		TRemiCoincParameter(const char* name); 
		virtual ~TRemiCoincParameter();
		void Init();
		
		Int_t PrintParameter(Text_t * n, Int_t);
		Bool_t UpdateFrom(TGo4Parameter *);
		
		Float_t KERmean; ///< Mean of KER dist
		Float_t KERfwhm; ///< FWHM of KER dist
		Double_t TOF0; ///< scale factor for uncorrelated events
		Double_t ScaleUC; ///< scale factor for uncorrelated events
	
	ClassDef(TRemiCoincParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


