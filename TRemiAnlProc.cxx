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
#include "TRemiAnlProc.h"

#include "Riostream.h"

#include "TClass.h"
#include "TMath.h"
#include "TH1.h"
#include "TH2.h"
#include "TCutG.h"

#include "TGo4WinCond.h"
#include "TGo4PolyCond.h"
#include "TGo4AnalysisObjectManager.h"


#include "TRemiAnlEvent.h"
#include "TRemiRawEvent.h"

//***********************************************************
TRemiAnlProc::TRemiAnlProc()
  : TGo4EventProcessor("RemiProc")
{
}
//***********************************************************
// this one is used in TRemiAnlFact.cxx
TRemiAnlProc::TRemiAnlProc(const char* name)
  : TGo4EventProcessor(name)
{
  cout << "**** TRemiAnlProc: Create" << endl;

  //// init user analysis objects:

}
//***********************************************************
TRemiAnlProc::~TRemiAnlProc()
{
}
//***********************************************************
Bool_t TRemiAnlProc::CheckEventClass(TClass* cl)
{
   return cl->InheritsFrom(TRemiAnlEvent::Class());
}


//-----------------------------------------------------------
Bool_t TRemiAnlProc::BuildEvent(TGo4EventElement* dest)
{
  fInput	= dynamic_cast<TRemiRawEvent*> (GetInputEvent());
  poutevt = dynamic_cast<TRemiAnlEvent*> (dest);
  
  if(fInput)
    {
	Int_t i;
	Float_t  pe_en[3], pe_x[3], pe_y[3], pe_z[3];
	Float_t q_x, q_y, q_z, pe_i;
	Float_t q_mag, Proj_en;
  
	//----------------------------
	//      Get input event       
	//----------------------------
	// ejected electron momentum components
	pe_x[1]=fInput->fdData[0];
	pe_y[1]=fInput->fdData[1];
	pe_z[1]=fInput->fdData[2];
	// momentum tranfer components
	q_x=fInput->fdData[3];
	q_y=fInput->fdData[4];
	q_z=fInput->fdData[5];
	q_mag = q_x*q_x + q_y*q_y + q_z*q_z;
	//----------------------------
	//        Do something        
	//----------------------------
	Proj_en = 100;
	pe_i = 0.27*sqrt(Proj_en);
	// scattered projectile momentum components
	pe_x[0] = -q_x;
	pe_y[0] = -q_y;
	pe_z[0] = pe_i - q_z;
	for(i=0;i<2;i++)
	{
		pe_en[i] = (pow(pe_x[i],2)+pow(pe_y[i],2)+pow(pe_z[i],2))*13.606;
	}
	
	//----------------------------
	// Write data to output event 
	//----------------------------
	for(i=0;i<2;i++)
	{
		poutevt->fiFlage[i] = kTRUE;
		poutevt->fiFlagr[i] = kTRUE;
		poutevt->fiPxe[i] = pe_x[i];
		poutevt->fiPye[i] = pe_y[i];
		poutevt->fiPze[i] = pe_z[i];
	}
	return kTRUE;
  } // if(fInput)
  else
  {
	cout << "RemiAnlProc: no input event !"<< endl;
	return kFALSE;
  }
}

//----------------------------END OF GO4 SOURCE FILE ---------------------
