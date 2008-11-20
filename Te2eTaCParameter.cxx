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

// Parameter class for TOF measured with TAC

#include "TRemiTaCParameter.h"

#include "Riostream.h"


//***********************************************************
TRemiTaCParameter::TRemiTaCParameter() 
: TGo4Parameter("TRemiTaCParameter")
{ 
  useTAC=kFALSE;
  offTAC=0;
  scaleTAC=0;
}
//***********************************************************
TRemiTaCParameter::TRemiTaCParameter(const char* name) 
: TGo4Parameter(name)
{ 
  useTAC=kFALSE;
  offTAC=0;
  scaleTAC=0;
}
//***********************************************************
TRemiTaCParameter::~TRemiTaCParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t TRemiTaCParameter::PrintParameter(Text_t * n, Int_t)
{
  cout << "Parameter " << GetName()<<":" <<endl; 
  cout << " useTAC="<<useTAC<<endl;
  cout << " offTAC="<<offTAC<<endl;
  cout << " scaleTAC="<<scaleTAC<<endl;
  return 0;
}
//-----------------------------------------------------------
Bool_t TRemiTaCParameter::UpdateFrom(TGo4Parameter *pp)
{
  if(pp->InheritsFrom("TRemiTaCParameter"))
  {
      TRemiTaCParameter * from;
      from = (TRemiTaCParameter *) pp;
      cout << "**** TRemiTaCParameter " << GetName() << " updated from auto save file" << endl;
      useTAC=from->useTAC;
      offTAC=from->offTAC;
      scaleTAC=from->scaleTAC;
  }
  else
      cout << "Wrong parameter object: " << pp->ClassName() << endl;
  return kTRUE;
}
ClassImp(TRemiTaCParameter);




//----------------------------END OF GO4 SOURCE FILE ---------------------


