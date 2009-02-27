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
//ConSimt:            http://go4.gsi.de
//----------------------------------------------------------------
//This software can be used under the license agreements as stated
//in Go4License.txt file which is part of the distribution.
//----------------------------------------------------------------

// Parameter class for TOF measured with Sim

#include "Te2eSimParameter.h"

#include "Riostream.h"


//***********************************************************
Te2eSimParameter::Te2eSimParameter() 
: TGo4Parameter("Te2eSimParameter")
{ 
  holedim=2;
  holespace=5;
  detdia=1;
  counts=20000;
}
//***********************************************************
Te2eSimParameter::Te2eSimParameter(const char* name) 
: TGo4Parameter(name)
{ 
	holedim=2;
	holespace=5;
	detdia=1;
	counts=20000;
}
//***********************************************************
Te2eSimParameter::~Te2eSimParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t Te2eSimParameter::PrintParameter(Text_t * n, Int_t)
{
  cout << "Parameter " << GetName()<<":" <<endl; 
  cout << " holedim="<<holedim<<endl;
  cout << " holespace="<<holespace<<endl;
  cout << " detdia="<<detdia<<endl;
  cout << " counts="<<counts<<endl;
  return 0;
}
//-----------------------------------------------------------
Bool_t Te2eSimParameter::UpdateFrom(TGo4Parameter *pp)
{
  if(pp->InheritsFrom("Te2eSimParameter"))
  {
      Te2eSimParameter * from;
      from = (Te2eSimParameter *) pp;
      cout << "**** Te2eSimParameter " << GetName() << " updated from auto save file" << endl;
      holedim=from->holedim;
      holespace=from->holespace;
	  detdia=from->detdia;
	  counts=from->counts;
  }
  else
      cout << "Wrong parameter object: " << pp->ClassName() << endl;
  return kTRUE;
}
ClassImp(Te2eSimParameter);




//----------------------------END OF GO4 SOURCE FILE ---------------------


