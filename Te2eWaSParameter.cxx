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

// Parameter class for Wedge and Strip detectors

#include "Te2eWaSParameter.h"

#include "Riostream.h"


//***********************************************************
Te2eWaSParameter::Te2eWaSParameter() 
: TGo4Parameter("Te2eWaSParameter")
{ 
  ADCscale[0]=1;
  ADCscale[1]=1;
  ADCscale[2]=1;
  scalex=0;
  scaley=0;
  shiftx=0;
  shifty=0;
  xo=0;
  yo=0;
  phi=0;
  to=0;
  useTAC=kFALSE;
}
//***********************************************************
Te2eWaSParameter::Te2eWaSParameter(const char* name) 
: TGo4Parameter(name)
{ 
  ADCscale[0]=1;
  ADCscale[1]=1;
  ADCscale[2]=1;
  scalex=0;
  scaley=0;
  shiftx=0;
  shifty=0;
  xo=0;
  yo=0;
  phi=0;
  to=0;
  useTAC=kFALSE;
}
//***********************************************************
Te2eWaSParameter::~Te2eWaSParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t Te2eWaSParameter::PrintParameter(Text_t * n, Int_t)
{
//  return 0;
  cout << "Parameter " << GetName()<<":" <<endl; 
  cout << " scalex="<<scalex<<endl;
  cout << " scaley="<<scaley<< endl;
  cout << " shiftx="<<shiftx<<endl;
  cout << " shifty="<<shifty<<endl;
  cout << " phi="<<phi<<endl;
  cout << " to="<<to<<endl;
  cout << " xo="<<xo<<endl;
  cout << " yo="<<yo<<endl;
  for(Int_t i=0;i<3;i++)
  {
  	cout << " ADCscale["<<i<<"]="<<ADCscale[i]<<endl;
  }
  cout << " useTAC="<<useTAC<<endl;
  return 0;
}
//-----------------------------------------------------------
Bool_t Te2eWaSParameter::UpdateFrom(TGo4Parameter *pp)
{
  if(pp->InheritsFrom("Te2eWaSParameter"))
  {
      Te2eWaSParameter * from;
      from = (Te2eWaSParameter *) pp;
      cout << "**** Te2eWaSParameter " << GetName() << " updated from auto save file" << endl;
      scalex=from->scalex;
      scaley=from->scaley;
      shiftx=from->shiftx;
      shifty=from->shifty;
      phi=from->phi;
      xo=from->xo;
      yo=from->yo;
      to=from->to;
      for(Int_t i=0;i<3;i++)
      {
	  ADCscale[i]=from->ADCscale[i];
      }
      useTAC=from->useTAC;
  }
  else
      cout << "Wrong parameter object: " << pp->ClassName() << endl;
  return kTRUE;
}
ClassImp(Te2eWaSParameter)




//----------------------------END OF GO4 SOURCE FILE ---------------------


