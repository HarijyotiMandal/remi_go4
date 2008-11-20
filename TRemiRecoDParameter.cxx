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
#include "TRemiRecoDParameter.h"

#include "Riostream.h"

// RecoD parameter class
//***********************************************************
TRemiRecoDParameter::TRemiRecoDParameter() 
: TGo4Parameter("e2eRecoDParameter")
{ 
  useDuerrReconst=kFALSE;
  median_tusum=10751;
  median_tvsum=10751;
  median_twsum=10751;
  
}
//***********************************************************
TRemiRecoDParameter::TRemiRecoDParameter(const char* name) 
: TGo4Parameter(name)
{ 
  useDuerrReconst=kFALSE;
  median_tusum=10751;
  median_tvsum=10751;
  median_twsum=10751;
}
//***********************************************************
TRemiRecoDParameter::~TRemiRecoDParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t TRemiRecoDParameter::PrintParameter(Text_t * n, Int_t)
{
  cout << "Parameter " << GetName()<<":" <<endl; 
  cout << " useDuerrReconst="<<useDuerrReconst<<endl;
  cout << " median_tusum="<<median_tusum<<endl;
  cout << " median_tvsum="<<median_tvsum<<endl;
  cout << " median_twsum="<<median_twsum<<endl;
  return 0;
}
//-----------------------------------------------------------
Bool_t TRemiRecoDParameter::UpdateFrom(TGo4Parameter *pp)
{
  if(pp->InheritsFrom("TRemiRecoDParameter"))
  {
      TRemiRecoDParameter * from;
      from = (TRemiRecoDParameter *) pp;
      cout << "**** TRemiRecoDParameter " << GetName() << " updated from auto save file" << endl;
      median_tusum=from->median_tusum;
      median_tvsum=from->median_tvsum;
      median_twsum=from->median_twsum;
      useDuerrReconst=from->useDuerrReconst;
  }
  else
      cout << "Wrong parameter object: " << pp->ClassName() << endl;
  return kTRUE;
}

ClassImp(TRemiRecoDParameter);



//----------------------------END OF GO4 SOURCE FILE ---------------------


