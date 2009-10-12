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

#include "TRemiElasticParameter.h"

#include "Riostream.h"


//***********************************************************
TRemiElasticParameter::TRemiElasticParameter() 
: TGo4Parameter("TRemiElasticParameter")
{ 
	Init ();
}
//***********************************************************
TRemiElasticParameter::TRemiElasticParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}
//***********************************************************

/**
 * \brief Set initial values
 */
void TRemiElasticParameter::Init()
{
	useElastic = kFALSE;
	strength = 90;
	preElastic = kFALSE;
	preOccur = 0.5;
}

TRemiElasticParameter::~TRemiElasticParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t TRemiElasticParameter::PrintParameter(Text_t * n, Int_t)
{
	cout << "Parameter " << GetName() << ":" <<endl; 
	cout << " useElastic" << useElastic << endl;
	cout << " strength=" << strength << endl;
	cout << " preElastic=" << preElastic << endl;
	cout << " preOccur=" << preOccur << endl;
	return 0;
}
//-----------------------------------------------------------
Bool_t TRemiElasticParameter::UpdateFrom(TGo4Parameter *pp)
{
	if(pp->InheritsFrom("TRemiElasticParameter"))
	{
		TRemiElasticParameter * from;
		from = (TRemiElasticParameter *) pp;
		cout << "**** TRemiElasticParameter " << GetName() << " updated from auto save file" << endl;
		useElastic = from->useElastic;
		strength = from->strength;
		preElastic = from->preElastic;
		preOccur = from->preOccur;
	}
	else
		cout << "Wrong parameter object: " << pp->ClassName() << endl;
	return kTRUE;
}
ClassImp(TRemiElasticParameter);




//----------------------------END OF GO4 SOURCE FILE ---------------------


