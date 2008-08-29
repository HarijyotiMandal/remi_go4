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
#include "TMath.h"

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
  edge_remove=0;
  
  InitCenterBorderOffset (); // calculate internal parameters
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
  edge_remove=0;
  
  InitCenterBorderOffset (); // calculate internal parameters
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
  cout << " edge_remove="<<edge_remove<<endl;
  return 0;
}
//-----------------------------------------------------------
Bool_t Te2eDelaylineHoleParameter::UpdateFrom(TGo4Parameter *pp)
{
  if(pp->InheritsFrom("Te2eDelaylineHoleParameter"))
  {
      Te2eDelaylineHoleParameter * from;
      from = (Te2eDelaylineHoleParameter *) pp;
      cout << "**** Te2eDelaylineHoleParameter " << GetName() << " updated" << endl;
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
	  edge_remove=from->edge_remove;
	  
	  
	  InitCenterBorderOffset (); // recalculate internal parameters
  }
  else
      cout << "Wrong parameter object: " << pp->ClassName() << endl;
  return kTRUE;
}

/**
 * \brief Initialises center, border and offset parameters for each layer
 */

void Te2eDelaylineHoleParameter::InitCenterBorderOffset ()
{
	U_center = (U_hole_right + U_hole_left)/2;
	U_offset = (U_hole_right - U_hole_left)/2;
	U_border = U_width/2 - U_offset;
	V_center = (V_hole_right + V_hole_left)/2;
	V_offset = (V_hole_right - V_hole_left)/2;
	V_border = V_width/2 - V_offset;
	W_center = (W_hole_right + W_hole_left)/2;
	W_offset = (W_hole_right - W_hole_left)/2;
	W_border = W_width/2 - W_offset;
}

/**
 * \brief Produces corrected value for U-layer coordinate
 */
Float_t Te2eDelaylineHoleParameter::CorrectUvalue( Float_t value )
{
	if ( (value > -U_border) && (value < (U_center - edge_remove) ) )
		return (value - U_offset);
	else if ( (value > (U_center + edge_remove) ) && (value < U_border) )
		return (value + U_offset);
	else
		return NAN;
}

/**
 * \brief Produces corrected value for V-layer coordinate
 */
Float_t Te2eDelaylineHoleParameter::CorrectVvalue( Float_t value )
{
	if ( (value > -V_border) && (value < (V_center - edge_remove) ) )
		return (value - V_offset);
	else if ( (value > (V_center + edge_remove) ) && (value < V_border) )
		return (value + V_offset);
	else
		return NAN;
}

/**
 * \brief Produces corrected value for W-layer coordinate
 */
Float_t Te2eDelaylineHoleParameter::CorrectWvalue( Float_t value )
{
	if ( (value > -W_border) && (value < (W_center - edge_remove) ) )
		return (value - W_offset);
	else if ( (value > (W_center + edge_remove) ) && (value < W_border) )
		return (value + W_offset);
	else
		return NAN;
}


ClassImp(Te2eDelaylineHoleParameter)



//----------------------------END OF GO4 SOURCE FILE ---------------------


