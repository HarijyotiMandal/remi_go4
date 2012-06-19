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

#include "TRemiCoincParameter.h"

#include "Riostream.h"


//***********************************************************
TRemiCoincParameter::TRemiCoincParameter() 
: TGo4Parameter("TRemiCoincParameter")
{ 
	Init ();
}
//***********************************************************
TRemiCoincParameter::TRemiCoincParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}
//***********************************************************

/**
 * \brief Set initial values
 */
void TRemiCoincParameter::Init()
{
	KERmean = 0;
	KERfwhm = 1;
	TOF0 = 9400;
	ScaleUC = 1;
}

TRemiCoincParameter::~TRemiCoincParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t TRemiCoincParameter::PrintParameter(Text_t * n, Int_t)
{
	cout << "Parameter " << GetName() << ":" <<endl; 
	cout << " KERmean" << KERmean << endl;
	cout << " KERfwhm=" << KERfwhm << endl;
	cout << " TOF 0=" << TOF0 << endl;
	cout << " ScaleUC=" << ScaleUC << endl;
	return 0;
}
//-----------------------------------------------------------
Bool_t TRemiCoincParameter::UpdateFrom(TGo4Parameter *pp)
{
	if(pp->InheritsFrom("TRemiCoincParameter"))
	{
		TRemiCoincParameter * from;
		from = (TRemiCoincParameter *) pp;
		cout << "**** TRemiCoincParameter " << GetName() << " updated from auto save file" << endl;
		KERmean = from->KERmean;
		KERfwhm = from->KERfwhm;
		TOF0 = from->TOF0;
		ScaleUC = from->ScaleUC;
	}
	else
		cout << "Wrong parameter object: " << pp->ClassName() << endl;
	return kTRUE;
}
ClassImp(TRemiCoincParameter);




//----------------------------END OF GO4 SOURCE FILE ---------------------


