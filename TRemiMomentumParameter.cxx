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
: TGo4Parameter("e2ePionParameter")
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
	paramA = 0.;
	paramB = 0.;
	paramC = 0.;
	paramD = 0.;
}
//***********************************************************
TRemiMomentumParameter::~TRemiMomentumParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t TRemiMomentumParameter::PrintParameter(Text_t * n, Int_t)
{
	cout << "Parameter " << GetName()<<":" <<endl; 
	cout << " scalePx="<<scalePx<< endl;
	cout << " scalePy="<<scalePy<< endl;
	cout << " scalePz="<<scalePz<<endl;
	cout << " scaleT=" << scaleT << endl;
	cout << " shiftT=" << shiftT << endl;
	cout << " shiftX=" << shiftX << endl;
	cout << " shiftY=" << shiftY << endl;
	cout << " shiftV_x=" << shiftV_x << endl;
	cout << " shiftV_y=" << shiftV_y << endl;
	cout << " MinRadius=" << MinRadius << endl;
	cout << " MagneticField=" << MagneticField << endl;
	cout << " ACCEL_DIRECTION=" << ACCEL_DIRECTION << endl;
	cout << " u="<<u<<endl;
	cout << " accel="<<accel<<endl;
	cout << " drift="<<drift<<endl;
	cout << " MASS="<<MASS<<endl;
	cout << " CHARGE="<<CHARGE<<endl;
	cout << " NewtonPo="<<NewtonPo<<endl;
	cout << " NewtonEpsilon="<<NewtonEpsilon<<endl;
	cout << " NewtonMaxI="<<NewtonMaxI<<endl;
	cout << " A (Parameter)=" << paramA << endl;
	cout << " B (Parameter)=" << paramB << endl;
	cout << " C (Parameter)=" << paramC << endl;
	cout << " D (Parameter)=" << paramD << endl;
	return 0;
}
//-----------------------------------------------------------
Bool_t TRemiMomentumParameter::UpdateFrom(TGo4Parameter *pp)
{
	if(pp->InheritsFrom("TRemiMomentumParameter"))
	{
		TRemiMomentumParameter * from;
		from = (TRemiMomentumParameter *) pp;
		cout << "**** TRemiMomentumParameter " << GetName() << " updated from auto save file" << endl;
		scalePx=from->scalePx;
		scalePy=from->scalePy;
		scalePz=from->scalePz;
		scaleT = from->scaleT;
		shiftT = from->shiftT;
		shiftX = from->shiftX;
		shiftY = from->shiftY;
		shiftV_x = from->shiftV_x;
		shiftV_y = from->shiftV_y;
		MinRadius = from->MinRadius;
		MagneticField = from->MagneticField;
		ACCEL_DIRECTION = from->ACCEL_DIRECTION;
		u=from->u;
		accel=from->accel;
		drift=from->drift;
		MASS=from->MASS;
		CHARGE=from->CHARGE;
		NewtonPo=from->NewtonPo;
		NewtonEpsilon=from->NewtonEpsilon;
		NewtonMaxI=from->NewtonMaxI;
		paramA=from->paramA;
		paramB=from->paramB;
		paramC=from->paramC;
		paramD=from->paramD;
	}
	else
		cout << "Wrong parameter object: " << pp->ClassName() << endl;
	return kTRUE;
}

ClassImp(TRemiMomentumParameter);



//----------------------------END OF GO4 SOURCE FILE ---------------------


