//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		Global parameter class for te Finish step
//----------------------------------------------------------------
#include "TRemiFinishParameter.h"

#include "Riostream.h"

//***********************************************************
TRemiFinishParameter::TRemiFinishParameter()
: TGo4Parameter("e2eFinParameter")
{
	Init();
}
//***********************************************************
TRemiFinishParameter::TRemiFinishParameter(const char* name)
: TGo4Parameter(name)
{
	Init();
}

/**
 * \brief Initialise parameter values
 */
void TRemiFinishParameter::Init()
{
	P_Proj=0;
}

//***********************************************************
TRemiFinishParameter::~TRemiFinishParameter()
{
}
//***********************************************************

//-----------------------------------------------------------
Int_t TRemiFinishParameter::PrintParameter(Text_t * n, Int_t)
{
	cout << "Parameter " << GetName()<<":" <<endl;
	cout << " P_Proj=" << P_Proj << endl;
	return 0;
}
//-----------------------------------------------------------
Bool_t TRemiFinishParameter::UpdateFrom(TGo4Parameter *pp)
{
	if(pp->InheritsFrom("TRemiFinishParameter"))
	{
		TRemiFinishParameter * from;
		from = (TRemiFinishParameter *) pp;
		cout << "**** TRemiFinishParameter " << GetName() << " updated from auto save file" << endl;
		P_Proj = from->P_Proj;
	}
	else
		cout << "Wrong parameter object: " << pp->ClassName() << endl;
	return kTRUE;
}

ClassImp(TRemiFinishParameter);





