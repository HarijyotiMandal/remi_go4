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
#include "Te2eDelaylineParameter.h"

#include "Riostream.h"

// Delayline parameter class
//***********************************************************
Te2eDelaylineParameter::Te2eDelaylineParameter() 
: TGo4Parameter("e2eDelaylineParameter")
{ 
  scaleU=0;
  scaleV=0;
  scaleW=0;
  shiftW=0;
  distancemax=0;
  to=0;
  xo=0;
  yo=0;
  phi=0;
  useTAC=kFALSE;
}
//***********************************************************
Te2eDelaylineParameter::Te2eDelaylineParameter(const char* name) 
: TGo4Parameter(name)
{ 
  scaleU=0;
  scaleV=0;
  scaleW=0;
  shiftW=0;
  distancemax=0;
  to=0;
  xo=0;
  yo=0;
  phi=0;
  useTAC=kFALSE;
}
//***********************************************************
Te2eDelaylineParameter::~Te2eDelaylineParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t Te2eDelaylineParameter::PrintParameter(Text_t * n, Int_t)
{
//  return 0;
  cout << "Parameter " << GetName()<<":" <<endl; 
  cout << " scaleU="<<scaleU<<endl;
  cout << " scaleV="<<scaleV<< endl;
  cout << " scaleW="<<scaleW<< endl;
  cout << " shiftW="<<shiftW<<endl;
  cout << " distancemax="<<distancemax<<endl;
  cout << " phi="<<phi<<endl;
  cout << " to="<<to<<endl;
  cout << " xo="<<xo<<endl;
  cout << " yo="<<yo<<endl;
  cout << " useTAC="<<useTAC<<endl;
}
//-----------------------------------------------------------
Bool_t Te2eDelaylineParameter::UpdateFrom(TGo4Parameter *pp)
{
  if(pp->InheritsFrom("Te2eDelaylineParameter"))
  {
      Te2eDelaylineParameter * from;
      from = (Te2eDelaylineParameter *) pp;
      cout << "**** Te2eDelaylineParameter " << GetName() << " updated from auto save file" << endl;
      scaleU=from->scaleU;
      scaleV=from->scaleV;
      scaleW=from->scaleW;
      shiftW=from->shiftW;
      distancemax=from->distancemax;
      phi=from->phi;
      xo=from->xo;
      yo=from->yo;
      to=from->to;
      useTAC=from->useTAC;
  }
  else
      cout << "Wrong parameter object: " << pp->ClassName() << endl;
  return kTRUE;
}

ClassImp(Te2eDelaylineParameter)



//----------------------------END OF GO4 SOURCE FILE ---------------------


