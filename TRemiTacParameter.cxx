//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		Parameter class for TOF measured with TAC
//----------------------------------------------------------------

#include "TRemiTacParameter.h"

#include "Riostream.h"


//***********************************************************
TRemiTacParameter::TRemiTacParameter() 
: TGo4Parameter("TRemiTacParameter")
{ 
	Init ();
}
//***********************************************************
TRemiTacParameter::TRemiTacParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}
//***********************************************************

/**
 * \brief Set initial values
 */
void TRemiTacParameter::Init()
{
	replaceTof = kFALSE;
	offsetTAC = 0;
	scaleTAC = 1;
}

TRemiTacParameter::~TRemiTacParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t TRemiTacParameter::PrintParameter(Text_t * n, Int_t)
{
	cout << "Parameter " << GetName() << ":" <<endl; 
	cout << " replaceTof" << replaceTof << endl;
	cout << " offsetTAC=" << offsetTAC << endl;
	cout << " scaleTAC=" << scaleTAC << endl;
	return 0;
}
//-----------------------------------------------------------
Bool_t TRemiTacParameter::UpdateFrom(TGo4Parameter *pp)
{
	if(pp->InheritsFrom("TRemiTacParameter"))
	{
		TRemiTacParameter * from;
		from = (TRemiTacParameter *) pp;
		cout << "**** TRemiTacParameter " << GetName() << " updated from auto save file" << endl;
		replaceTof = from->replaceTof;
		offsetTAC = from->offsetTAC;
		scaleTAC = from->scaleTAC;
	}
	else
		cout << "Wrong parameter object: " << pp->ClassName() << endl;
	return kTRUE;
}
ClassImp(TRemiTacParameter);




//----------------------------END OF GO4 SOURCE FILE ---------------------


