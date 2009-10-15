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
#ifndef SPARMOM_H
#define SPARMOM_H

#include "TGo4Parameter.h"

#define __ARRAYSIZE__ 100
#define __MEVX__ 5
#define __MEVY__ 10

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Parameter class for momentum calculation and calibration
 */
class TRemiMomentumParameter : public TGo4Parameter 
{

	public:
		TRemiMomentumParameter();  
		TRemiMomentumParameter(const char* name); 
		virtual ~TRemiMomentumParameter();
		void Init();
		Int_t PrintParameter(Text_t * n, Int_t);
		Bool_t UpdateFrom(TGo4Parameter *);
		
		Float_t scalePx; ///< scaling factor for x momentum
		Float_t scalePy; ///< scaling factor for y momentum
		Float_t scalePz; ///< scaling factor for z momentum
		Float_t scaleT;	///< scaling factor for time-of-flight
		Float_t shiftT;	///< [ns] allows for fine tuning of the time offset
		Float_t shiftX;	///< [mm] shift in position space in x-direction
		Float_t shiftY;	///< [mm] shift in position space in y-direction
		Float_t shiftV_x; ///< [a.u.] shift in velocity space in x-direction
		Float_t shiftV_y; ///< [a.u.] shift in velocity space in y-direction
		Float_t MinRadius; ///< [mm] minimum radius to be processed
		Float_t MagneticField;	///< [Gs] applied magnetic field. Use correct sign! 
		Float_t NewtonPo; ///< [a.u.] Momentum value to initialise Newton method
		Float_t NewtonEpsilon; ///< accuracy factor, Newton will stop when target function smaller than t*epsilon
		Int_t NewtonMaxI; ///< maximum number of Newton iterations
		Int_t ACCEL_DIRECTION; ///< direction of acceleration: positive for +z, negative for -z
		Float_t U; ///< [V] acceleration voltage. Use correct sign! 
		Float_t ACCEL; ///< [m] acceleration length
		Float_t DRIFT; ///< [m] drift length
		Int_t MASS; ///< [a.u.] mass of particle
		Int_t CHARGE; ///< [e] charge of particle. Use correct sign! 
		
		// Paramter for parameter used to gain inverse Tof-function
		Float_t paramA;	///< A - parameter of fitted inverse Tof-function 
		Float_t paramB;	///< B - parameter of fitted inverse Tof-function 
		Float_t paramC;	///< C - parameter of fitted inverse Tof-function 
		Float_t paramD;	///< D - parameter of fitted inverse Tof-function 
		
	ClassDef(TRemiMomentumParameter,1);
};

#endif //SPARPI_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


