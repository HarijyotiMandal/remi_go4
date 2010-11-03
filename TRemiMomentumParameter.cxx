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
#include "TRemiMomentumParameter.h"

#include "Riostream.h"

// HexAnode parameter class
//***********************************************************
TRemiMomentumParameter::TRemiMomentumParameter() 
: TGo4Parameter("RemiMomentumParameter")
{ 
	Init();
}
//***********************************************************
TRemiMomentumParameter::TRemiMomentumParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}

/**
 * \brief Initialise parameter values
 */
void TRemiMomentumParameter::Init()
{
	scalePx=1;
	scalePy=1;
	scalePz=1;
	scaleT = 1.;
	shiftT = 0.;
	shiftX = 0.;
	shiftY = 0.;
	shiftV_x = 0.;
	shiftV_y = 0.;
	scaleEn = 1.;
	MinRadius = 0.;
	MagneticField = 0.;
	NewtonPo = 2.0;
	NewtonEpsilon = 0.0001;
	NewtonMaxI= 20;
	ACCEL_DIRECTION = 1;
	u=20;
	accel=.11;
	drift=.22;
	MASS=1;
	CHARGE=-1;
}
//***********************************************************
TRemiMomentumParameter::~TRemiMomentumParameter() 
{ 
}
//***********************************************************


ClassImp(TRemiMomentumParameter);



//----------------------------END OF GO4 SOURCE FILE ---------------------


