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

#include "TRemiWaSParameter.h"

#include "Riostream.h"

/**
 * \brief Default constructor
 */
TRemiWaSParameter::TRemiWaSParameter() 
: TGo4Parameter("TRemiWaSParameter")
{ 
	Init();
}

/**
 * \brief Constructor with a name
 */
TRemiWaSParameter::TRemiWaSParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}

/**
 * \brief Initialise parameter values
 */
void TRemiWaSParameter::Init()
{
	ADCscale[0]=1.3;
	ADCscale[1]=.9;
	ADCscale[2]=2.3;
	scalex=1.09;
	scaley=1.57;
	xo=155;
	yo=166;
	phi=0;
	to=0;
	SIZE_MM=80;
	SIZE_PIXEL=0.151;
	useCR=0;   //use cross-talk 
	mw=0;
	ms=0;
	ws=0;
}
//***********************************************************
TRemiWaSParameter::~TRemiWaSParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t TRemiWaSParameter::PrintParameter(Text_t * n, Int_t)
{
  cout << "Parameter " << GetName()<<":" <<endl; 
  cout << " scalex="<<scalex<<endl;
  cout << " scaley="<<scaley<< endl;
  cout << " phi="<<phi<<endl;
  cout << " to="<<to<<endl;
  cout << " xo="<<xo<<endl;
  cout << " yo="<<yo<<endl;
  cout << " SIZE_MM="<<SIZE_MM<<endl;
  cout << " SIZE_PIXEL="<<SIZE_PIXEL<<endl;
  cout << " useCR="<<useCR<<endl;
  cout << " mw="<<mw<<endl;
  cout << " ms="<<ms<<endl;
  cout << " ws="<<ws<<endl;
  for(Int_t i=0;i<3;i++)
  {
  	cout << " ADCscale["<<i<<"]="<<ADCscale[i]<<endl;
  }
  return 0;
}
//-----------------------------------------------------------
Bool_t TRemiWaSParameter::UpdateFrom(TGo4Parameter *pp)
{
  if(pp->InheritsFrom("TRemiWaSParameter"))
  {
      TRemiWaSParameter * from;
      from = (TRemiWaSParameter *) pp;
      cout << "**** TRemiWaSParameter " << GetName() << " updated from auto save file" << endl;
	scalex=from->scalex;
	scaley=from->scaley;
	phi=from->phi;
	xo=from->xo;
	yo=from->yo;
	to=from->to;
	SIZE_MM=from->SIZE_MM;
	SIZE_PIXEL=from->SIZE_PIXEL;
	useCR=from->useCR;
	mw=from->mw;
	ms=from->ms;
	ws=from->ws;
      for(Int_t i=0;i<3;i++)
      {
	  ADCscale[i]=from->ADCscale[i];
      }
  }
  else
      cout << "Wrong parameter object: " << pp->ClassName() << endl;
  return kTRUE;
}

ClassImp(TRemiWaSParameter);




//----------------------------END OF GO4 SOURCE FILE ---------------------


