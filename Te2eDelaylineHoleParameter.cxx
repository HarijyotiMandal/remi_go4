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

/**
 * \brief Default constructor
 */
Te2eDelaylineHoleParameter::Te2eDelaylineHoleParameter() 
{ 
	Init();
}
//***********************************************************
/**
 * \brief Constructor with name
 */
Te2eDelaylineHoleParameter::Te2eDelaylineHoleParameter(const char* name) 
{ 
	Init();
}
//***********************************************************
/**
 * \brief Initialisation of members
 */
void Te2eDelaylineHoleParameter::Init()
{
	U_width=80;
	U_hole_left=0;
	U_hole_right=0;
	V_width=80;
	V_hole_left=0;
	V_hole_right=0;
	W_width=80;
	W_hole_left=0;
	W_hole_right=0;
	edge_remove=0;
}
//***********************************************************
/**
 * \brief Destructor
 */
Te2eDelaylineHoleParameter::~Te2eDelaylineHoleParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t Te2eDelaylineHoleParameter::PrintParameter(Text_t * n, Int_t)
{
  cout << "Parameter " << GetName()<<":" <<endl; 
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
	  
  }
  else
      cout << "Wrong parameter object: " << pp->ClassName() << endl;
  return kTRUE;
}


ClassImp(Te2eDelaylineHoleParameter)



//----------------------------END OF GO4 SOURCE FILE ---------------------


