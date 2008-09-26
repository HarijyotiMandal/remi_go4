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
  scaleU=1;
  scaleV=0.97;
  scaleW=0.95;
  shiftW=-2;
  distancemax=1;
  to=144.26;
  for (Int_t i=0; i<3; i++)
  {
    xo[i]=0;
    yo[i]=0;
  }
  phi=0;
  TDC_CHAN2NS=.025;
  SIZE_PIXEL=9850;
  SIZE_MM=80;
}
//***********************************************************
Te2eDelaylineParameter::Te2eDelaylineParameter(const char* name) 
: TGo4Parameter(name)
{ 
  scaleU=1;
  scaleV=0.97;
  scaleW=0.95;
  shiftW=-2;
  distancemax=1;
  to=144.26;
  for (Int_t i=0; i<3; i++)
  {
    xo[i]=0;
    yo[i]=0;
  }
  phi=0;
  TDC_CHAN2NS=.025;
  SIZE_PIXEL=9850;
  SIZE_MM=80;
}
//***********************************************************
Te2eDelaylineParameter::~Te2eDelaylineParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t Te2eDelaylineParameter::PrintParameter(Text_t * n, Int_t)
{
  cout << "Parameter " << GetName()<<":" <<endl; 
  cout << " scaleU="<<scaleU<<endl;
  cout << " scaleV="<<scaleV<< endl;
  cout << " scaleW="<<scaleW<< endl;
  cout << " shiftW="<<shiftW<<endl;
  cout << " distancemax="<<distancemax<<endl;
  cout << " phi="<<phi<<endl;
  cout << " to="<<to<<endl;
  for (Int_t i=0; i<3; i++)
  {
    cout << " xo["<<i<<"]="<<xo[i]<<endl;
    cout << " yo["<<i<<"]="<<yo[i]<<endl;
  }
  cout << " SIZE_MM="<<SIZE_MM<<endl;
  cout << " SIZE_PIXEL="<<SIZE_PIXEL<<endl;
  cout << " TDC_CHAN2NS="<<TDC_CHAN2NS<<endl;
  return 0;
}
//-----------------------------------------------------------
Bool_t Te2eDelaylineParameter::UpdateFrom(TGo4Parameter *pp)
{
  if(pp->InheritsFrom("Te2eDelaylineParameter"))
  {
      Te2eDelaylineParameter * from;
      from = (Te2eDelaylineParameter *) pp;
      cout << "**** Te2eDelaylineParameter " << GetName() << " updated" << endl;
      scaleU=from->scaleU;
      scaleV=from->scaleV;
      scaleW=from->scaleW;
      shiftW=from->shiftW;
      distancemax=from->distancemax;
      phi=from->phi;
      for (Int_t i=0; i<3; i++)
      {
        xo[i]=from->xo[i];
        yo[i]=from->yo[i];
      }
      to=from->to;
      SIZE_MM=from->SIZE_MM;
      SIZE_PIXEL=from->SIZE_PIXEL;
      TDC_CHAN2NS=from->TDC_CHAN2NS;
  }
  else
      cout << "Wrong parameter object: " << pp->ClassName() << endl;
  return kTRUE;
}

ClassImp(Te2eDelaylineParameter)



//----------------------------END OF GO4 SOURCE FILE ---------------------


