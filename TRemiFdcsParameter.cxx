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
#include "TRemiFdcsParameter.h"

#include "Riostream.h"

// Fdcs parameter class
//***********************************************************
TRemiFdcsParameter::TRemiFdcsParameter() 
: TGo4Parameter("RemiFdcsParameter")
{ 
	Init();
}
//***********************************************************
TRemiFdcsParameter::TRemiFdcsParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}

/**
 * \brief Initialise parameter values
 */
void TRemiFdcsParameter::Init()
{
	scale_1 = 1;
	scale_2 = 1;
	scale_3 = 1;
	scale_12 = 1;
	scale_13 = 1;
	scale_23 = 1;
	scale_123 = 1;
	scale_default = 1;
	RadialEfficiencyCorrection = 0;
	for (Int_t i=0; i<4; i++)
		polycon[i]=0;
	P_Proj=2.6;
	OutOfPlane = 10.;
	AlignedAxisTol = 10.;
	OrientedAxisTol = 10.;
	SmallTransMomentum = .5;
	useCrossNorm = 0;
}

//***********************************************************
TRemiFdcsParameter::~TRemiFdcsParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t TRemiFdcsParameter::PrintParameter(Text_t * n, Int_t)
{
	cout << "Parameter " << GetName()<<":" <<endl; 
	cout << " scale_1=" << scale_1 << endl;
	cout << " scale_2=" << scale_2 << endl;
	cout << " scale_3=" << scale_3 << endl;
	cout << " scale_12=" << scale_12 << endl;
	cout << " scale_13=" << scale_13 << endl;
	cout << " scale_23=" << scale_23 << endl;
	cout << " scale_123=" << scale_123 << endl;
	cout << " scale_default=" << scale_default << endl;
	for (Int_t i=0; i<4; i++)
	{
		cout << " polycon["<<i<<"]="<<polycon[i]<<endl;
	}
	cout << " RadialEfficiencyCorrection" << RadialEfficiencyCorrection << endl;
	cout << " P_Proj=" << P_Proj << endl;
	cout << " OutOfPlane=" << OutOfPlane << endl;
	cout << " AlignedAxisTol=" << AlignedAxisTol << endl;
	cout << " OrientedAxisTol=" << OrientedAxisTol << endl;
	cout << " SmallTransMomentum=" << SmallTransMomentum << endl;
	cout << " useCrossNorm=" << useCrossNorm << endl;
	return 0;
}
//-----------------------------------------------------------
Bool_t TRemiFdcsParameter::UpdateFrom(TGo4Parameter *pp)
{
	if(pp->InheritsFrom("TRemiFdcsParameter"))
	{
		TRemiFdcsParameter * from;
		from = (TRemiFdcsParameter *) pp;
		cout << "**** TRemiFdcsParameter " << GetName() << " updated from auto save file" << endl;
		scale_1 = from->scale_1;
		scale_2 = from->scale_2;
		scale_3 = from->scale_3;
		scale_12 = from->scale_12;
		scale_13 = from->scale_13;
		scale_23 = from->scale_23;
		scale_123 = from->scale_123;
		scale_default = from->scale_default;
		for (Int_t i=0; i<4; i++)
		{
			polycon[i]=from->polycon[i];
		}
		RadialEfficiencyCorrection = from->RadialEfficiencyCorrection;
		P_Proj = from->P_Proj;
		OutOfPlane = from->OutOfPlane;
		AlignedAxisTol = from->AlignedAxisTol;
		OrientedAxisTol = from->OrientedAxisTol;
		SmallTransMomentum = from->SmallTransMomentum;
		useCrossNorm = from->useCrossNorm;
	}
	else
		cout << "Wrong parameter object: " << pp->ClassName() << endl;
	return kTRUE;
}

ClassImp(TRemiFdcsParameter);



//----------------------------END OF GO4 SOURCE FILE ---------------------


