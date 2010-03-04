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
#ifndef TRemiFDCSPROCESSOR_H
#define TRemiFDCSPROCESSOR_H

#include "TRemiIncludeFunctions.h"
#include "TRemiCalcEvent.h"
#include "TRemiFinishParameter.h"
#include "TRemiFinishEvent.h"
#include "TH2Fsmooth.h"
#include "TRemiPxyz.h"

#include "TGo4EventProcessor.h"
#include "TGo4WinCond.h"
#include "TGo4PolyCond.h"

#include "TH1.h"
#include "TH2.h"

#include <vector>

class TRemiFinishEvent; // This declaration is unavoidable because of a loop inclusion between TRemiFinishProc and TRemiFinishEvent

/**
 * \brief Main class running the Finish step
 */
class TRemiFinishProc : public TGo4EventProcessor, protected TRemiIncludeFunctions
{
	public:
		TRemiFinishProc() ;
		TRemiFinishProc(const char* name);
		void FinishProcessor (TRemiFinishEvent* target);
		virtual ~TRemiFinishProc() ;
	
	private:
		TRemiCalcEvent		*fInput; ///< Input event
	
		Int_t mNumElec;	///< No. of electrons
		Int_t mNumIon;	///< No. of ions
		
		TRemiFinishParameter *fParaFinish; ///< Parameter Object for Fin step
	
		std::vector <TRemiPxyz*> Pr; ///< Ion momentum vectors
		std::vector <TRemiPxyz*> Pe; ///< Electron momentum vectors
		TRemiPxyz *Po; ///< Initial momentum vector of the projectile;
		
	
	
	ClassDef(TRemiFinishProc,1);   
};
#endif //TRemiFDCSPROCESSOR_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

