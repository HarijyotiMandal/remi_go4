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
#include "Te2eDelaylineHoleParameter.h"

#include "Riostream.h"

// Delayline parameter class
//***********************************************************
Te2eDelaylineHoleParameter::Te2eDelaylineHoleParameter() 
: Te2eDelaylineParameter("e2eDelaylineHoleParameter")
{ 
  U_width=SIZE_MM;
  U_hole_left=0;
  U_hole_right=0;
  V_width=SIZE_MM;
  V_hole_left=0;
  V_hole_right=0;
  W_width=SIZE_MM;
  W_hole_left=0;
  W_hole_right=0;
}
//***********************************************************
Te2eDelaylineHoleParameter::Te2eDelaylineHoleParameter(const char* name) 
: Te2eDelaylineParameter(name)
{ 
  U_width=SIZE_MM;
  U_hole_left=0;
  U_hole_right=0;
  V_width=SIZE_MM;
  V_hole_left=0;
  V_hole_right=0;
  W_width=SIZE_MM;
  W_hole_left=0;
  W_hole_right=0;
}
//***********************************************************
Te2eDelaylineHoleParameter::~Te2eDelaylineHoleParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t Te2eDelaylineHoleParameter::PrintParameter(Text_t * n, Int_t)
{
  cout << "Parameter " << GetName()<<":" <<endl; 
  cout << " scaleU="<<scaleU<<endl;
  cout << " scaleV="<<scaleV<< endl;
  cout << " scaleW="<<scaleW<< endl;
  cout << " shiftW="<<shiftW<<endl;
  cout << " distancemax="<<distancemax<<endl;
  cout << " phi="<<phi<<endl;
  cout << " to="<<to<<endl;
  for (Int_t i=0; i<3; i++)
  {
    cout << " xo["<<i<<"]="<<xo[i]<<endl;
    cout << " yo["<<i<<"]="<<yo[i]<<endl;
  }
  cout << " SIZE_MM="<<SIZE_MM<<endl;
  cout << " SIZE_PIXEL="<<SIZE_PIXEL<<endl;
  cout << " TDC_CHAN2NS="<<TDC_CHAN2NS<<endl;
  cout << " U_width="<<U_width;
  cout << " U_hole_left="<<U_hole_left<<endl;
  cout << " U_hole_right="<<U_hole_right<<endl;
  cout << " V_width="<<V_width;
  cout << " V_hole_left="<<V_hole_left<<endl;
  cout << " V_hole_right="<<V_hole_right<<endl;
  cout << " W_width="<<W_width;
  cout << " W_hole_left="<<W_hole_left<<endl;
  cout << " W_hole_right="<<W_hole_right<<endl;
  return 0;
}
//-----------------------------------------------------------
Bool_t Te2eDelaylineHoleParameter::UpdateFrom(TGo4Parameter *pp)
{
  if(pp->InheritsFrom("Te2eDelaylineHoleParameter"))
  {
      Te2eDelaylineHoleParameter * from;
      from = (Te2eDelaylineHoleParameter *) pp;
      cout << "**** Te2eDelaylineHoleParameter " << GetName() << " updated from auto save file" << endl;
      scaleU=from->scaleU;
      scaleV=from->scaleV;
      scaleW=from->scaleW;
      shiftW=from->shiftW;
      distancemax=from->distancemax;
      phi=from->phi;
      for (Int_t i=0; i<3; i++)
      {
        xo[i]=from->xo[i];
        yo[i]=from->yo[i];
      }
      to=from->to;
      SIZE_MM=from->SIZE_MM;
      SIZE_PIXEL=from->SIZE_PIXEL;
      TDC_CHAN2NS=from->TDC_CHAN2NS;
	  U_width=from->U_width;
	  U_hole_left=from->U_hole_left;
	  U_hole_right=from->U_hole_right;
	  V_width=from->V_width;
	  V_hole_left=from->V_hole_left;
	  V_hole_right=from->V_hole_right;
	  W_width=from->W_width;
	  W_hole_left=from->W_hole_left;
	  W_hole_right=from->W_hole_right;
  }
  else
      cout << "Wrong parameter object: " << pp->ClassName() << endl;
  return kTRUE;
}

ClassImp(Te2eDelaylineHoleParameter)



//----------------------------END OF GO4 SOURCE FILE ---------------------


