//---------------------------------------------------------------
//        Go4 Release Package v4.00-02 (build 40002)
//                      13-May-2008
//---------------------------------------------------------------
//   The GSI Online Offline Object Oriented (Go4) Project
//   Experiment Data Processing at EE department, GSI
//---------------------------------------------------------------
//
//Copyright (C) 2000- Gesellschaft f. Schwerionenforschung, GSI
//                    Planckstr. 1, 64291 Darmstadt, Germany
//Contact:            http://go4.gsi.de
//----------------------------------------------------------------
//This software can be used under the license agreements as stated
//in Go4License.txt file which is part of the distribution.
//----------------------------------------------------------------
#include "TRemiParameter.h"

#include "Riostream.h"

#include "TGo4Fitter.h"

//***********************************************************
TRemiParameter::TRemiParameter()
: TGo4Parameter("RemiParameter")
{
  frP1=0;
  frP2=0;

  for(Int_t ix=0;ix<__ARRAYSIZE__;++ix)
  {
     fiDataArray[ix]=0;
     fxFitArray[ix]=0;
  }
}

//***********************************************************
TRemiParameter::TRemiParameter(const char* name)
: TGo4Parameter(name)
{
  frP1=10;
  frP2=20;
  for(Int_t ix=0;ix<__ARRAYSIZE__;++ix)
  {
     fiDataArray[ix]=ix+30;
     fxFitArray[ix]=new TGo4Fitter();
  }
}
//***********************************************************
TRemiParameter::~TRemiParameter()
{
for(Int_t ix=0;ix<__ARRAYSIZE__;++ix)
  {
     if(fxFitArray[ix]) delete fxFitArray[ix];
  }
}
//***********************************************************

//-----------------------------------------------------------
Int_t TRemiParameter::PrintParameter(Text_t * n, Int_t){
  return 0;
  cout << "Parameter " << GetName()<<":" <<endl;
  cout << " P1="<<frP1<<endl;
  cout << " P2="<<frP2<< endl;
  for(Int_t ix=0;ix<__ARRAYSIZE__;++ix)
    {
       cout << "fiDataArray["<<ix<<"]="<<fiDataArray[ix]<<endl;
       fxFitArray[ix]->PrintLines();
    }
  return 0;
}
//-----------------------------------------------------------
Bool_t TRemiParameter::UpdateFrom(TGo4Parameter *pp){
  if(pp->InheritsFrom("TRemiParameter"))
  {
    TRemiParameter * from;
    from = (TRemiParameter *) pp;
    cout << "Parameter " << GetName() << ": P1=" << frP1 << " P2="<< frP2 << endl;
    frP1=from->frP1;
    frP2=from->frP2;
    for(Int_t ix=0;ix<__ARRAYSIZE__;++ix)
    {
       fiDataArray[ix]=from->fiDataArray[ix];
       // replace old fitters by copy of source fitter:
       if(fxFitArray[ix]) delete fxFitArray[ix];
       fxFitArray[ix]=(TGo4Fitter*) from->fxFitArray[ix]->Clone();
    }
   cout <<"Updated Parameter:" << endl;
   //PrintParameter(0,0);
  }
     else
     cout << "Wrong parameter object: " << pp->ClassName() << endl;
  return kTRUE;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------
