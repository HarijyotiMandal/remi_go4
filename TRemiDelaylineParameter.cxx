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
#include "TRemiDelaylineParameter.h"

#include "Riostream.h"

/**
 * \brief Default constructor
 */
TRemiDelaylineParameter::TRemiDelaylineParameter() 
: TGo4Parameter("e2eHexAnodeParameter")
{ 
	Init();
}

/**
 * \brief Constructor with name
 */
TRemiDelaylineParameter::TRemiDelaylineParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}

/**
 * \brief Initialise parameter values
 */
void TRemiDelaylineParameter::Init()
{
  scaleX=1;
  scaleY=0.97;
  for (Int_t i=0; i<3; i++)
  {
    xo[i]=0;
    yo[i]=0;
  }
  phi=0;
  size_pixel=9850;
  size_mm=80;
  tolerance=0;
}

/**
 * \brief Destructor
 */
TRemiDelaylineParameter::~TRemiDelaylineParameter() 
{ 
}

/**
 * \brief Print parameters
 */
Int_t TRemiDelaylineParameter::PrintParameter(Text_t * n, Int_t)
{
  cout << "Parameter " << GetName()<<":" <<endl; 
  cout << " scaleX="<<scaleX<<endl;
  cout << " scaleY="<<scaleY<< endl;
  cout << " phi="<<phi<<endl;
  for (Int_t i=0; i<3; i++)
  {
    cout << " xo["<<i<<"]="<<xo[i]<<endl;
    cout << " yo["<<i<<"]="<<yo[i]<<endl;
  }
  cout << " size_mm="<<size_mm<<endl;
  cout << " size_pixel="<<size_pixel<<endl;
  cout << " tolerance="<<tolerance<<endl;
  return 0;
}

/**
 * \brief Update parameters from GUI
 */
Bool_t TRemiDelaylineParameter::UpdateFrom(TGo4Parameter *pp)
{
  if(pp->InheritsFrom("TRemiDelaylineParameter"))
  {
      TRemiDelaylineParameter * from;
      from = (TRemiDelaylineParameter *) pp;
      cout << "**** TRemiDelaylineParameter " << GetName() << " updated" << endl;
      scaleX=from->scaleX;
      scaleY=from->scaleY;
      phi=from->phi;
      for (Int_t i=0; i<3; i++)
      {
        xo[i]=from->xo[i];
        yo[i]=from->yo[i];
      }
      size_mm=from->size_mm;
      size_pixel=from->size_pixel;
	  tolerance=from->tolerance;
  }
  else
      cout << "Wrong parameter object: " << pp->ClassName() << endl;
  return kTRUE;
}

ClassImp(TRemiDelaylineParameter);



//----------------------------END OF GO4 SOURCE FILE ---------------------


