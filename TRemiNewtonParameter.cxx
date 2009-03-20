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
#include "TRemiNewtonParameter.h"

#include "Riostream.h"

// HexAnode parameter class
//***********************************************************
TRemiNewtonParameter::TRemiNewtonParameter() 
: TGo4Parameter("TRemiNewtonParameter")
{ 
	Init();
}
//***********************************************************
TRemiNewtonParameter::TRemiNewtonParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}

/**
 * \brief Initialise parameter values
 */
void TRemiNewtonParameter::Init ()
{
	NewtonTo=100;
	NewtonPoSum=2.71;
	NewtonDelta=1e-5;
	NewtonItNum=20;
}
//***********************************************************
TRemiNewtonParameter::~TRemiNewtonParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t TRemiNewtonParameter::PrintParameter(Text_t * n, Int_t)
{
  cout << " NewtonTo="<<NewtonTo<<endl;
  cout << " NewtonPoSum="<<NewtonPoSum<<endl;
  cout << " NewtonDelta="<<NewtonDelta<<endl;
  cout << " NewtonItNum="<<NewtonItNum<<endl;
  return 0;
}
//-----------------------------------------------------------
Bool_t TRemiNewtonParameter::UpdateFrom(TGo4Parameter *pp)
{
  if(pp->InheritsFrom("TRemiNewtonParameter"))
  {
	  TRemiNewtonParameter * from;
	  from = (TRemiNewtonParameter *) pp;
	  cout << "**** TRemiNewtonParameter " << GetName() << " updated from auto save file" << endl;
	  NewtonTo=from->NewtonTo;
	  NewtonPoSum=from->NewtonPoSum;
      NewtonDelta=from->NewtonDelta;
      NewtonItNum=from->NewtonItNum;
  }
  else
      cout << "Wrong parameter object: " << pp->ClassName() << endl;
  return kTRUE;
}

ClassImp(TRemiNewtonParameter);



//----------------------------END OF GO4 SOURCE FILE ---------------------


