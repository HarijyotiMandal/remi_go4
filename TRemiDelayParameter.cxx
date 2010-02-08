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

// Parameter class for TOF measured with TAC

#include "TRemiDelayParameter.h"

#include "Riostream.h"


//***********************************************************
TRemiDelayParameter::TRemiDelayParameter() 
: TGo4Parameter("TRemiDelayParameter")
{ 
	Init();
}
//***********************************************************
TRemiDelayParameter::TRemiDelayParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}
//***********************************************************
TRemiDelayParameter::~TRemiDelayParameter() 
{ 
}
//***********************************************************

/**
 * \brief Initialise values
 */
void TRemiDelayParameter::Init()
{
	raw2fs = 1;
	to = 0;
}

//-----------------------------------------------------------
Int_t TRemiDelayParameter::PrintParameter(Text_t * n, Int_t)
{
	cout << "Parameter " << GetName()<<":" <<endl; 
	cout << " raw2fs=" << raw2fs <<endl;
	cout << " to=" << to <<endl;
	return 0;
}
//-----------------------------------------------------------
Bool_t TRemiDelayParameter::UpdateFrom(TGo4Parameter *pp)
{
	if(pp->InheritsFrom("TRemiDelayParameter"))
	{
		TRemiDelayParameter * from;
		from = (TRemiDelayParameter *) pp;
		cout << "**** TRemiDelayParameter " << GetName() << " updated from auto save file" << endl;
		to = from->to;
	}
	else
		cout << "Wrong parameter object: " << pp->ClassName() << endl;
	return kTRUE;
}
ClassImp(TRemiDelayParameter);




//----------------------------END OF GO4 SOURCE FILE ---------------------


