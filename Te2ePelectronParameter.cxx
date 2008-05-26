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
  cyclotron = 30;
  scalePx=1;
  scalePy=1;
  scalePz=1;
  scaleT=1;
  cutradius=780;
  det_mm2pixel=1;
  U=20;
  accel=.11;
  drift=.22;
  useNewton=kFALSE;
  NewtonPo=1.0;
  NewtonEpsilon=1e-5;
  NewtonMaxI=20;
}
//***********************************************************
Te2ePelectronParameter::Te2ePelectronParameter(const char* name) 
: TGo4Parameter(name)
{ 
  cyclotron = 30;
  scalePx=1;
  scalePy=1;
  scalePz=1;
  scaleT=1;
  cutradius=780;
  det_mm2pixel=1;
  U=20;
  accel=.11;
  drift=.22;
  useNewton=kFALSE;
  NewtonPo=1.0;
  NewtonEpsilon=1e-5;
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
//  return 0;
  cout << "Parameter " << GetName()<<":" <<endl; 
  cout << " cyclotron="<<cyclotron<<endl;
  cout << " scalePx="<<scalePx<< endl;
  cout << " scalePy="<<scalePy<< endl;
  cout << " scalePz="<<scalePz<<endl;
  cout << " scaleT="<<scaleT<<endl;
  cout << " cutradius="<<cutradius<<endl;
  cout << " det_mm2pixel="<<det_mm2pixel<<endl;
  cout << " U="<<U<<endl;
  cout << " accel="<<accel<<endl;
  cout << " drift="<<drift<<endl;
  cout << " useNewton="<<useNewton<<endl;
  cout << " NewtonPo="<<NewtonPo<<endl;
  cout << " NewtonEpsilon="<<NewtonEpsilon<<endl;
  cout << " NewtonMaxI="<<NewtonMaxI<<endl;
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
      cutradius=from->cutradius;
      cyclotron=from->cyclotron;
      det_mm2pixel=from->det_mm2pixel;
      U=from->U;
      accel=from->accel;
      drift=from->drift;
      useNewton=from->useNewton;
      NewtonPo=from->NewtonPo;
      NewtonEpsilon=from->NewtonEpsilon;
      NewtonMaxI=from->NewtonMaxI;
  }
  else
      cout << "Wrong parameter object: " << pp->ClassName() << endl;
  return kTRUE;
}

ClassImp(Te2ePelectronParameter)



//----------------------------END OF GO4 SOURCE FILE ---------------------


