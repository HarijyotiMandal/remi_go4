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

// Delayline hole parameter class

/**
 * \brief Default constructor
 */
Te2eDelaylineHoleParameter::Te2eDelaylineHoleParameter() 
	: TGo4Parameter("e2eDelaylineHoleParameter")
{ 
	InitHoleParam();
}
//***********************************************************
/**
 * \brief Constructor with name
 */
Te2eDelaylineHoleParameter::Te2eDelaylineHoleParameter(const char* name) 
	: TGo4Parameter(name)
{ 
	InitHoleParam();
}
//***********************************************************
/**
 * \brief Initialisation of members
 */
void Te2eDelaylineHoleParameter::InitHoleParam()
{
	U_WIDTH=79;
	U_HOLE_LEFT=-2.7;
	U_HOLE_RIGHT=4.9;
	V_WIDTH=80.6;
	V_HOLE_LEFT=-3.95;
	V_HOLE_RIGHT=3.95;
	W_WIDTH=80.6;
	W_HOLE_LEFT=-3;
	W_HOLE_RIGHT=5;
	edge_remove=3;
	Prio_uv=3;
	Prio_uw=1;
	Prio_vw=2;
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
  cout << " U_WIDTH="<<U_WIDTH<<endl;
  cout << " U_HOLE_LEFT="<<U_HOLE_LEFT<<endl;
  cout << " U_HOLE_RIGHT="<<U_HOLE_RIGHT<<endl;
  cout << " V_WIDTH="<<V_WIDTH;
  cout << " V_HOLE_LEFT="<<V_HOLE_LEFT<<endl;
  cout << " V_HOLE_RIGHT="<<V_HOLE_RIGHT<<endl;
  cout << " W_WIDTH="<<W_WIDTH;
  cout << " W_HOLE_LEFT="<<W_HOLE_LEFT<<endl;
  cout << " W_HOLE_RIGHT="<<W_HOLE_RIGHT<<endl;
  cout << " edge_remove="<<edge_remove<<endl;
  cout << " Prio_uv="<<Prio_uv<<endl;
  cout << " Prio_uw="<<Prio_uw<<endl;
  cout << " Prio_vw="<<Prio_vw<<endl;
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
	  U_WIDTH = from->U_WIDTH;
	  U_HOLE_LEFT = from->U_HOLE_LEFT;
	  U_HOLE_RIGHT = from->U_HOLE_RIGHT;
	  V_WIDTH = from->V_WIDTH;
	  V_HOLE_LEFT = from->V_HOLE_LEFT;
	  V_HOLE_RIGHT = from->V_HOLE_RIGHT;
	  W_WIDTH = from->W_WIDTH;
	  W_HOLE_LEFT = from->W_HOLE_LEFT;
	  W_HOLE_RIGHT = from->W_HOLE_RIGHT;
	  edge_remove = from->edge_remove;
	  Prio_uv = from->Prio_uv;
	  Prio_uw = from->Prio_uw;
	  Prio_vw = from->Prio_vw;
	  
  }
  else
      cout << "Wrong parameter object: " << pp->ClassName() << endl;
  return kTRUE;
}


ClassImp(Te2eDelaylineHoleParameter)



//----------------------------END OF GO4 SOURCE FILE ---------------------


