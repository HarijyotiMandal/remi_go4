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
#include "Te2eParameter.h"

#include "Riostream.h"


//***********************************************************
Te2eParameter::Te2eParameter() 
: TGo4Parameter("e2eParameter")
{ 
  scalex=0;
  scaley=0;
  scalez=0;
  shiftx=0;
  shifty=0;
  xo[0]=xo[1]=xo[2]=0;
  yo[0]=yo[1]=xo[2]=0;
  phi=0;
  to=0;
  U=0;
  q[0]=0;q[1]=0;q[2]=0;
  qoff[0]=0;qoff[1]=0;qoff[2]=0;
/*  r_scalex=0;
  r_scaley=0;
  r_shiftx=0;
  r_shifty=0;
  r_xo=0;
  r_yo=0;
  r_phi=0;
*/}
//***********************************************************
Te2eParameter::Te2eParameter(const char* name) 
: TGo4Parameter(name)
{ 
  scalex=1.50;
  scaley=1.50;
  scalez=1;
  shiftx=250;
  shifty=250;
  xo[0]=xo[1]=xo[2]=0;
  yo[0]=yo[1]=xo[2]=0;
  phi=0;
  to=0;
  U=0;
  q[0]=0;q[1]=0;q[2]=0;
  qoff[0]=0;qoff[1]=0;qoff[2]=0;
/*  r_scalex=1400;
  r_scaley=1600;
  r_shiftx=-100;
  r_shifty=-150;
  r_xo=250;
  r_yo=250;
  r_phi=210;
*/}
//***********************************************************
Te2eParameter::~Te2eParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t Te2eParameter::PrintParameter(Text_t * n, Int_t){
//  return 0;
  cout << "Parameter " << GetName()<<":" <<endl; 
  cout << " scalex="<<scalex<<endl;
  cout << " scaley="<<scaley<< endl;
  cout << " scalez="<<scalez<< endl;
  cout << " shiftx="<<shiftx<<endl;
  cout << " shifty="<<shifty<<endl;
  cout << " phi="<<phi<<endl;
  cout << " to="<<to<<endl;
  cout << " U="<<to<<endl;
  cout << " xo[0]="<<xo[0]<<endl;
  cout << " yo[0]="<<yo[0]<<endl;
  cout << " xo[1]="<<xo[1]<<endl;
  cout << " yo[1]="<<yo[1]<<endl;
  cout << " xo[2]="<<xo[2]<<endl;
  cout << " yo[2]="<<yo[2]<<endl;
  for(Int_t i=0;i<3;i++)
  {
  	cout << " q["<<i<<"]="<<q[i]<<endl;
  }
  for(Int_t i=0;i<3;i++)
  {
  	cout << " qoff["<<i<<"]="<<qoff[i]<<endl;
  }
  return 0;
}
//-----------------------------------------------------------
Bool_t Te2eParameter::UpdateFrom(TGo4Parameter *pp){
  if(pp->InheritsFrom("Te2eParameter"))
  {
      Te2eParameter * from;
      from = (Te2eParameter *) pp;
      cout << "**** Te2eParameter " << GetName() << " updated from auto save file" << endl;
      scalex=from->scalex;
      scaley=from->scaley;
      scalez=from->scalez;
      shiftx=from->shiftx;
      shifty=from->shifty;
      phi=from->phi;
      xo[0]=from->xo[0];
      yo[0]=from->yo[0];
      xo[1]=from->xo[1];
      yo[1]=from->yo[1];
      xo[2]=from->xo[2];
      yo[2]=from->yo[2];
      to=from->to;
      U=from->U;
      for(Int_t i=0;i<3;i++)
      {
	  q[i]=from->q[i];
      }
      for(Int_t i=0;i<3;i++)
      {
	  qoff[i]=from->qoff[i];
      }
  }
  else
      cout << "Wrong parameter object: " << pp->ClassName() << endl;
  return kTRUE;
}
ClassImp(Te2eParameter)

/*
// Delayline parameter class
//***********************************************************
TDelaylineParameter::TDelaylineParameter() 
: TGo4Parameter("e2eParameter")
{ 
  scaleU=0;
  scaleV=0;
  scaleW=0;
  shiftW=0;
  to=0;
  xo=0;
  yo=0;
  phi=0;
  useTAC=kFALSE;
}
//***********************************************************
TDelaylineParameter::TDelaylineParameter(const char* name) 
: TGo4Parameter(name)
{ 
  scaleU=0;
  scaleV=0;
  scaleW=0;
  shiftW=0;
  to=0;
  xo=0;
  yo=0;
  phi=0;
  det2mm=0;
  useTAC=kFALSE;
}
//***********************************************************
TDelaylineParameter::~TDelaylineParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t TDelaylineParameter::PrintParameter(Text_t * n, Int_t){
//  return 0;
  cout << "Parameter " << GetName()<<":" <<endl; 
  cout << " scaleU="<<scaleU<<endl;
  cout << " scaleV="<<scaleV<< endl;
  cout << " scaleW="<<scaleW<< endl;
  cout << " shiftW="<<shiftW<<endl;
  cout << " phi="<<phi<<endl;
  cout << " to="<<to<<endl;
  cout << " xo="<<xo<<endl;
  cout << " yo="<<yo<<endl;
  cout << " useTAC="<<useTAC<<endl;
}
//-----------------------------------------------------------
Bool_t TDelaylineParameter::UpdateFrom(TGo4Parameter *pp){
  if(pp->InheritsFrom("TDelaylineParameter"))
  {
      TDelaylineParameter * from;
      from = (TDelaylineParameter *) pp;
      cout << "**** TDelaylineParameter " << GetName() << " updated from auto save file" << endl;
      scaleU=from->scaleU;
      scaleV=from->scaleV;
      scaleW=from->scaleW;
      shiftW=from->shiftW;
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

ClassImp(TDelaylineParameter)
*/



//----------------------------END OF GO4 SOURCE FILE ---------------------


