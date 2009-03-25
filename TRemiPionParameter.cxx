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
#include "TRemiPionParameter.h"

#include "Riostream.h"

// HexAnode parameter class
//***********************************************************
TRemiPionParameter::TRemiPionParameter() 
: TGo4Parameter("e2ePionParameter")
{ 
	Init();
}
//***********************************************************
TRemiPionParameter::TRemiPionParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}

/**
 * \brief Initialise parameter values
 */
void TRemiPionParameter::Init()
{
	scalePx=1;
	scalePy=1;
	scalePz=1;
	scaleT=1;
	xo=0; 
	yo=0;  
	to=15000; 
	U=20;
	ACCEL=.11;
	DRIFT=.22;
	MASS=4;
	MOL_MASS=2;
	CHARGE=1;
	
	NewtonPo=1.2;
	NewtonEpsilon=1e-4;
	NewtonMaxI=20;
}
//***********************************************************
TRemiPionParameter::~TRemiPionParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t TRemiPionParameter::PrintParameter(Text_t * n, Int_t)
{
	cout << "Parameter " << GetName()<<":" <<endl; 
	cout << " xo="<<xo<< endl;
	cout << " yo="<<yo<< endl;
	cout << " to="<<to<<endl;
	cout << " scalePx="<<scalePx<< endl;
	cout << " scalePy="<<scalePy<< endl;
	cout << " scalePz="<<scalePz<<endl;
	cout << " scaleT="<<scaleT<<endl;
	cout << " U="<<U<<endl;
	cout << " ACCEL="<<ACCEL<<endl;
	cout << " DRIFT="<<DRIFT<<endl;
	cout << " MASS="<<MASS<<endl;
	cout << " MOL_MASS=" << MOL_MASS << endl;
	cout << " CHARGE="<<CHARGE<<endl;
	
	cout << " NewtonPo="<<NewtonPo<<endl;
	cout << " NewtonEpsilon="<<NewtonEpsilon<<endl;
	cout << " NewtonMaxI="<<NewtonMaxI<<endl;
	return 0;
}
//-----------------------------------------------------------
Bool_t TRemiPionParameter::UpdateFrom(TGo4Parameter *pp)
{
	if(pp->InheritsFrom("TRemiPionParameter"))
	{
		TRemiPionParameter * from;
		from = (TRemiPionParameter *) pp;
		cout << "**** TRemiPionParameter " << GetName() << " updated from auto save file" << endl;
		xo=from->xo;
		yo=from->yo;
		to=from->to;
		scalePx=from->scalePx;
		scalePy=from->scalePy;
		scalePz=from->scalePz;
		scaleT=from->scaleT;
		U=from->U;
		ACCEL=from->ACCEL;
		DRIFT=from->DRIFT;
		MASS=from->MASS;
		MOL_MASS = from->MOL_MASS;
		CHARGE=from->CHARGE;
		
		NewtonPo=from->NewtonPo;
		NewtonEpsilon=from->NewtonEpsilon;
		NewtonMaxI=from->NewtonMaxI;
	}
	else
		cout << "Wrong parameter object: " << pp->ClassName() << endl;
	return kTRUE;
}

ClassImp(TRemiPionParameter);



//----------------------------END OF GO4 SOURCE FILE ---------------------


