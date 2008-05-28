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
#include "Te2ePionParameter.h"

#include "Riostream.h"

// Delayline parameter class
//***********************************************************
Te2ePionParameter::Te2ePionParameter() 
: TGo4Parameter("e2ePionParameter")
{ 
  scalePx=1;
  scalePy=1;
  scalePz=1;
  xo=0; 
  yo=0;  
  to=10000; 
  DET_MM2PIXEL=1;
  U=20;
  ACCEL=.11;
  DRIFT=.22;
  MASS=2;
  CHARGE=1;
}
//***********************************************************
Te2ePionParameter::Te2ePionParameter(const char* name) 
: TGo4Parameter(name)
{ 
  scalePx=1;
  scalePy=1;
  scalePz=1;
  xo=0; 
  yo=0;  
  to=10000; 
  DET_MM2PIXEL=1;
  U=20;
  ACCEL=.11;
  DRIFT=.22;
  MASS=2;
  CHARGE=1;
}
//***********************************************************
Te2ePionParameter::~Te2ePionParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t Te2ePionParameter::PrintParameter(Text_t * n, Int_t)
{
//  return 0;
  cout << "Parameter " << GetName()<<":" <<endl; 
  cout << " xo="<<xo<< endl;
  cout << " yo="<<yo<< endl;
  cout << " to="<<to<<endl;
  cout << " scalePx="<<scalePx<< endl;
  cout << " scalePy="<<scalePy<< endl;
  cout << " scalePz="<<scalePz<<endl;
  cout << " DET_MM2PIXEL="<<DET_MM2PIXEL<<endl;
  cout << " U="<<U<<endl;
  cout << " ACCEL="<<ACCEL<<endl;
  cout << " DRIFT="<<DRIFT<<endl;
  cout << " MASS="<<MASS<<endl;
  cout << " CHARGE="<<CHARGE<<endl;
}
//-----------------------------------------------------------
Bool_t Te2ePionParameter::UpdateFrom(TGo4Parameter *pp)
{
  if(pp->InheritsFrom("Te2ePionParameter"))
  {
      Te2ePionParameter * from;
      from = (Te2ePionParameter *) pp;
      cout << "**** Te2ePionParameter " << GetName() << " updated from auto save file" << endl;
      xo=from->xo;
      yo=from->yo;
      to=from->to;
      scalePx=from->scalePx;
      scalePy=from->scalePy;
      scalePz=from->scalePz;
      DET_MM2PIXEL=from->DET_MM2PIXEL;
      U=from->U;
      ACCEL=from->ACCEL;
      DRIFT=from->DRIFT;
      MASS=from->MASS;
      CHARGE=from->CHARGE;
  }
  else
      cout << "Wrong parameter object: " << pp->ClassName() << endl;
  return kTRUE;
}

ClassImp(Te2ePionParameter)



//----------------------------END OF GO4 SOURCE FILE ---------------------


