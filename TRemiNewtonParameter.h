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
#ifndef SPARNEW_H
#define SPARNEW_H

#include "TGo4Parameter.h"

#define __ARRAYSIZE__ 100
#define __MEVX__ 5
#define __MEVY__ 10

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Parameter class for Newton iteration to find propper time origin
 */
class TRemiNewtonParameter : public TGo4Parameter 
{

	public:
		TRemiNewtonParameter();  
		TRemiNewtonParameter(const char* name); 
		virtual ~TRemiNewtonParameter();
		void Init();
		Int_t PrintParameter(Text_t * n, Int_t);
		Bool_t UpdateFrom(TGo4Parameter *);
		
		Double_t NewtonTo; ///< [ns] T_0 value to initialise momentum Newton method
		Double_t NewtonPoSum; ///< [a.u.] P_0 to initialize time origin Newton method
		Double_t NewtonDelta; ///< accuracy factor, Newton will stop when target function smaller than t*epsilon
		Int_t NewtonItNum; ///< maximum number of Newton iterations
	
	ClassDef(TRemiNewtonParameter,1);
};

#endif //SPARPE_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


