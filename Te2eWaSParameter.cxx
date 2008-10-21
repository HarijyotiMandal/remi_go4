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

/**
 * \brief Default constructor
 */
Te2eWaSParameter::Te2eWaSParameter() 
: TGo4Parameter("Te2eWaSParameter")
{ 
	Init();
}

/**
 * \brief Constructor with a name
 */
Te2eWaSParameter::Te2eWaSParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}

/**
 * \brief Initialise parameter values
 */
void Te2eWaSParameter::Init()
{
	ADCscale[0]=1.3;
	ADCscale[1]=.9;
	ADCscale[2]=2.3;
	scalex=2800;
	scaley=2800;
	shiftx=-100;
	shifty=-300;
	xo=580;
	yo=450;
	phi=-150;
	to=0;
}
//***********************************************************
Te2eWaSParameter::~Te2eWaSParameter() 
{ 
	ADCscale[0]=1.3;
	ADCscale[1]=.9;
	ADCscale[2]=2.3;
	scalex=2800;
	scaley=2800;
	shiftx=-100;
	shifty=-300;
	xo=580;
	yo=450;
	phi=-150;
	to=0;
}
//***********************************************************

//-----------------------------------------------------------
Int_t Te2eWaSParameter::PrintParameter(Text_t * n, Int_t)
{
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
  }
  else
      cout << "Wrong parameter object: " << pp->ClassName() << endl;
  return kTRUE;
}

ClassImp(Te2eWaSParameter);




//----------------------------END OF GO4 SOURCE FILE ---------------------


