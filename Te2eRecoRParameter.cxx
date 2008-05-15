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
#include "Te2eRecoRParameter.h"

#include "Riostream.h"

// Reconstruction Ren parameter class
//***********************************************************
Te2eRecoRParameter::Te2eRecoRParameter() 
: TGo4Parameter("e2eRecoRParameter")
{ 
  useRenReconst=kFALSE; 
  median_tusum=0; 
  median_tvsum=0; 
  median_twsum=0; 
  width_tusum=10; 
  width_tvsum=10; 
  width_twsum=10; 
  tdc_min=1; 
  tdc_max=1<<20; 
  tdcMCP_min=1; 
  tdcMCP_max=1<<20; 
}
//***********************************************************
Te2eRecoRParameter::Te2eRecoRParameter(const char* name) 
: TGo4Parameter(name)
{ 
  useRenReconst=kFALSE; 
  median_tusum=0; 
  median_tvsum=0; 
  median_twsum=0; 
  width_tusum=10; 
  width_tvsum=10; 
  width_twsum=10; 
  tdc_min=1; 
  tdc_max=1; 
  tdcMCP_min=1<<20; 
  tdcMCP_max=1<<20; 
}
//***********************************************************
Te2eRecoRParameter::~Te2eRecoRParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t Te2eRecoRParameter::PrintParameter(Text_t * n, Int_t)
{
//  return 0;
  cout << "Parameter " << GetName()<<":" <<endl; 
  cout << " useRenReconst="<<useRenReconst<<endl;
  cout << " median_tusum="<<median_tusum<<endl;
  cout << " median_tvsum="<<median_tvsum<<endl;
  cout << " median_twsum="<<median_twsum<<endl;
  cout << " width_tusum="<<width_tusum<<endl;
  cout << " width_tvsum="<<width_tvsum<<endl;
  cout << " width_twsum="<<width_twsum<<endl;
  cout << " tdc_min="<<tdc_min<<endl;
  cout << " tdc_max="<<tdc_max<<endl;
  cout << " tdcMCP_min="<<tdcMCP_min<<endl;
  cout << " tdcMCP_max="<<tdcMCP_max<<endl;
}
//-----------------------------------------------------------
Bool_t Te2eRecoRParameter::UpdateFrom(TGo4Parameter *pp)
{
  if(pp->InheritsFrom("Te2eRecoRParameter"))
  {
      Te2eRecoRParameter * from;
      from = (Te2eRecoRParameter *) pp;
      cout << "**** Te2eRecoRParameter " << GetName() << " updated from auto save file" << endl;
      useRenReconst=from->useRenReconst;
      median_tusum=from->median_tusum;
      median_tvsum=from->median_tvsum;
      median_twsum=from->median_twsum;
      width_tusum=from->width_tusum;
      width_tvsum=from->width_tvsum;
      width_twsum=from->width_twsum;
      tdc_min=from->tdc_min;
      tdc_max=from->tdc_max;
      tdcMCP_min=from->tdcMCP_min;
      tdcMCP_max=from->tdcMCP_max;
  }
  else
      cout << "Wrong parameter object: " << pp->ClassName() << endl;
  return kTRUE;
}

ClassImp(Te2eRecoRParameter)



//----------------------------END OF GO4 SOURCE FILE ---------------------


