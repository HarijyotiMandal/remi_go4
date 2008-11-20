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
#ifndef SPARPE_H
#define SPARPE_H

#include "TGo4Parameter.h"

#define __ARRAYSIZE__ 100
#define __MEVX__ 5
#define __MEVY__ 10

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Parameter class for electron momentum calibration and calculation
 */
class TRemiPelectronParameter : public TGo4Parameter 
{

	public:
		TRemiPelectronParameter();  
		TRemiPelectronParameter(const char* name); 
		virtual ~TRemiPelectronParameter();
		void Init();
		Int_t PrintParameter(Text_t * n, Int_t);
		Bool_t UpdateFrom(TGo4Parameter *);
		
		Float_t cyclotron; ///< [ns] cyclotron period
		Float_t scalePx; ///< scaling factor for x momentum
		Float_t scalePy; ///< scaling factor for y momentum
		Float_t scalePz; ///< scaling factor for z momentum
		Float_t scaleT; ///< scaling factor for time
		Float_t deltaT; ///< [ns] allows for finetuning of the electron time of flight coordinate
		Float_t cutradius; ///< [mm] below this radius all electrons will be cut
		Float_t U; ///< [V] acceleration voltage
		Float_t ACCEL; ///< [m] acceleration length
		Float_t DRIFT; ///< [m] drift length
		Float_t P_Proj; ///< [a.u.] Projectile momentum
		Bool_t useNewton; ///< use Newton algorithm to calculate longitudinal momentum
		Float_t NewtonPo; ///< [a.u.] Momentum value to initialise Newton method
		Float_t NewtonEpsilon; ///< accuracy factor, Newton will stop when target function smaller than t*epsilon
		Int_t NewtonMaxI; ///< maximum number of Newton iterations
	
	ClassDef(TRemiPelectronParameter,1);
};

#endif //SPARPE_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


