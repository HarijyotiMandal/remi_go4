//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		Global Parameter class for the Unpack step
//----------------------------------------------------------------

#include "TRemiUnpackParameter.h"

#include "Riostream.h"


//***********************************************************
TRemiUnpackParameter::TRemiUnpackParameter() 
: TGo4Parameter("TRemiUnpackParameter")
{ 
	Init();
}
//***********************************************************
TRemiUnpackParameter::TRemiUnpackParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}
//***********************************************************
TRemiUnpackParameter::~TRemiUnpackParameter() 
{ 
}
//***********************************************************

/**
 * \brief Initialise values
 */
void TRemiUnpackParameter::Init()
{
	to = 0;
}

//-----------------------------------------------------------
Int_t TRemiUnpackParameter::PrintParameter(Text_t * n, Int_t)
{
	cout << "Parameter " << GetName()<<":" <<endl; 
	cout << " to=" << to <<endl;
	return 0;
}
//-----------------------------------------------------------
Bool_t TRemiUnpackParameter::UpdateFrom(TGo4Parameter *pp)
{
	if(pp->InheritsFrom("TRemiUnpackParameter"))
	{
		TRemiUnpackParameter * from;
		from = (TRemiUnpackParameter *) pp;
		cout << "**** TRemiUnpackParameter " << GetName() << " updated from auto save file" << endl;
		to = from->to;
	}
	else
		cout << "Wrong parameter object: " << pp->ClassName() << endl;
	return kTRUE;
}
ClassImp(TRemiUnpackParameter);




//----------------------------END OF GO4 SOURCE FILE ---------------------


