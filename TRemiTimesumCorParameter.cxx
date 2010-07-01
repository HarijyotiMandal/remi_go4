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

#include "TRemiTimesumCorParameter.h"

#include "Riostream.h"


//***********************************************************
TRemiTimesumCorParameter::TRemiTimesumCorParameter() 
: TGo4Parameter("TRemiTimesumCorParameter")
{ 
	Init();
}
//***********************************************************
TRemiTimesumCorParameter::TRemiTimesumCorParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}
//***********************************************************
TRemiTimesumCorParameter::~TRemiTimesumCorParameter() 
{ 
}
//***********************************************************

/**
 * \brief Initialise values
 */
void TRemiTimesumCorParameter::Init()
{
	 order = 0;
	 for (Int_t i=0; i<10; i++)
		a[i] = 0.;
}

//-----------------------------------------------------------
Int_t TRemiTimesumCorParameter::PrintParameter(Text_t * n, Int_t)
{
	cout << "Parameter " << GetName()<<":" <<endl; 
	cout << " order=" << order <<endl;
	for (Int_t i=0; i<10; i++)
		cout << " a[" << i << "]=" << a[i];
	return 0;
}
//-----------------------------------------------------------
Bool_t TRemiTimesumCorParameter::UpdateFrom(TGo4Parameter *pp)
{
	if(pp->InheritsFrom("TRemiTimesumCorParameter"))
	{
		TRemiTimesumCorParameter * from;
		from = (TRemiTimesumCorParameter *) pp;
		cout << "**** TRemiTimesumCorParameter " << GetName() << " updated from auto save file" << endl;
		order = from->order;
		for (Int_t i=0; i<10; i++)
			a[i] = from->a[i];
	}
	else
		cout << "Wrong parameter object: " << pp->ClassName() << endl;
	return kTRUE;
}
ClassImp(TRemiTimesumCorParameter);




//----------------------------END OF GO4 SOURCE FILE ---------------------


