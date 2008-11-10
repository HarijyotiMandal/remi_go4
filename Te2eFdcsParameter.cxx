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
#include "Te2eFdcsParameter.h"

#include "Riostream.h"

// Fdcs parameter class
//***********************************************************
Te2eFdcsParameter::Te2eFdcsParameter() 
: TGo4Parameter("e2eFdcsParameter")
{ 
	Init();
}
//***********************************************************
Te2eFdcsParameter::Te2eFdcsParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}

/**
 * \brief Initialise parameter values
 */
void Te2eFdcsParameter::Init()
{
	scale=1;
	for (Int_t i=0; i<4; i++)
		polycon[i]=0;
	P_Proj=2.6;
	OutOfPlane = 10.;
	OrientedAxisTol = 10.;
}

//***********************************************************
Te2eFdcsParameter::~Te2eFdcsParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t Te2eFdcsParameter::PrintParameter(Text_t * n, Int_t)
{
	cout << "Parameter " << GetName()<<":" <<endl; 
	cout << " scale="<<scale<<endl;
	for (Int_t i=0; i<4; i++)
	{
		cout << " polycon["<<i<<"]="<<polycon[i]<<endl;
	}
	cout << " P_Proj=" << P_Proj << endl;
	cout << " OutOfPlane=" << OutOfPlane << endl;
	cout << " OrientedAxisTol=" << OrientedAxisTol << endl;
	return 0;
}
//-----------------------------------------------------------
Bool_t Te2eFdcsParameter::UpdateFrom(TGo4Parameter *pp)
{
	if(pp->InheritsFrom("Te2eFdcsParameter"))
	{
		Te2eFdcsParameter * from;
		from = (Te2eFdcsParameter *) pp;
		cout << "**** Te2eFdcsParameter " << GetName() << " updated from auto save file" << endl;
		scale=from->scale;
		for (Int_t i=0; i<4; i++)
		{
			polycon[i]=from->polycon[i];
		}
		P_Proj = from->P_Proj;
		OutOfPlane = from->OutOfPlane;
		OrientedAxisTol = from->OrientedAxisTol;
	}
	else
		cout << "Wrong parameter object: " << pp->ClassName() << endl;
	return kTRUE;
}

ClassImp(Te2eFdcsParameter);



//----------------------------END OF GO4 SOURCE FILE ---------------------


