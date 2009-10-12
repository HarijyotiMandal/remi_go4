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

#ifndef SPARELA_H
#define SPARELA_H

#include "TGo4Parameter.h"

#define __ARRAYSIZE__ 100
#define __MEVX__ 5
#define __MEVY__ 10

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Parameter class for use of the TAC for ion ToF
 */
class TRemiElasticParameter : public TGo4Parameter 
{
	
	public:
		TRemiElasticParameter();  
		TRemiElasticParameter(const char* name); 
		virtual ~TRemiElasticParameter();
		void Init();
		
		Int_t PrintParameter(Text_t * n, Int_t);
		Bool_t UpdateFrom(TGo4Parameter *);
		
		Bool_t useElastic; ///< Use elastic scattering simulation
		Float_t strength; ///< Strenght: Angle of 1/e decrease
		Bool_t preElastic; ///< Elastic scattering before ionization?
		Float_t preOccur; ///< Fraction of events to be pre scattered
	
	ClassDef(TRemiElasticParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


