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
#include "Te2ePelectronParameter.h"

#include "Riostream.h"

// Delayline parameter class
//***********************************************************
Te2ePelectronParameter::Te2ePelectronParameter() 
: TGo4Parameter("e2ePelectronParameter")
{ 
	Init();
}
//***********************************************************
Te2ePelectronParameter::Te2ePelectronParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}

/**
 * \brief Initialise parameter values
 */
void Te2ePelectronParameter::Init ()
{
	cyclotron = 30;
	scalePx=1;
	scalePy=1;
	scalePz=1;
	scaleT=1;
	deltaT = 0;
	cutradius=5;
	U=20;
	ACCEL=.11;
	DRIFT=.22;
	P_Proj=1;
	useNewton=kFALSE;
	NewtonPo=1.2;
	NewtonEpsilon=1e-4;
	NewtonMaxI=20;
}
//***********************************************************
Te2ePelectronParameter::~Te2ePelectronParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t Te2ePelectronParameter::PrintParameter(Text_t * n, Int_t)
{
  cout << "Parameter " << GetName()<<":" <<endl; 
  cout << " cyclotron="<<cyclotron<<endl;
  cout << " scalePx="<<scalePx<< endl;
  cout << " scalePy="<<scalePy<< endl;
  cout << " scalePz="<<scalePz<<endl;
  cout << " scaleT="<<scaleT<<endl;
  cout << " deltaT="<<deltaT<<endl;
  cout << " cutradius="<<cutradius<<endl;
  cout << " U="<<U<<endl;
  cout << " ACCEL="<<ACCEL<<endl;
  cout << " DRIFT="<<DRIFT<<endl;
  cout << " P_Proj=" << P_Proj << endl;
  cout << " useNewton="<<useNewton<<endl;
  cout << " NewtonPo="<<NewtonPo<<endl;
  cout << " NewtonEpsilon="<<NewtonEpsilon<<endl;
  cout << " NewtonMaxI="<<NewtonMaxI<<endl;
  return 0;
}
//-----------------------------------------------------------
Bool_t Te2ePelectronParameter::UpdateFrom(TGo4Parameter *pp)
{
  if(pp->InheritsFrom("Te2ePelectronParameter"))
  {
      Te2ePelectronParameter * from;
      from = (Te2ePelectronParameter *) pp;
      cout << "**** Te2ePelectronParameter " << GetName() << " updated from auto save file" << endl;
      scalePx=from->scalePx;
      scalePy=from->scalePy;
      scalePz=from->scalePz;
	  scaleT=from->scaleT;
	  deltaT=from->deltaT;
	  cutradius=from->cutradius;
      cyclotron=from->cyclotron;
      U=from->U;
      ACCEL=from->ACCEL;
      DRIFT=from->DRIFT;
	  P_Proj = from->P_Proj;
      useNewton=from->useNewton;
      NewtonPo=from->NewtonPo;
      NewtonEpsilon=from->NewtonEpsilon;
      NewtonMaxI=from->NewtonMaxI;
  }
  else
      cout << "Wrong parameter object: " << pp->ClassName() << endl;
  return kTRUE;
}

ClassImp(Te2ePelectronParameter);



//----------------------------END OF GO4 SOURCE FILE ---------------------


