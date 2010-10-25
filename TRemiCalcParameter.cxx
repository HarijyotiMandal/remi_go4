//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This class describes a global parameter class for the Calc step
//----------------------------------------------------------------
#include "TRemiCalcParameter.h"

#include "Riostream.h"

/**
 * \brief Default constructor
 */
TRemiCalcParameter::TRemiCalcParameter() 
	: TGo4Parameter("CalcParameter")
{
	Init ();
}

/**
 * \brief Constructor with name
 */
TRemiCalcParameter::TRemiCalcParameter(const char* name)
	: TGo4Parameter (name)
{
	Init();
}

/**
 * \brief Destructor
 */
TRemiCalcParameter::~TRemiCalcParameter()
{
}

/**
 * \brief Set initial values to parameters
 */
void TRemiCalcParameter::Init()
{
	P_Proj = 1.;
}

/**
 * \brief Print parameter values
 */
Int_t TRemiCalcParameter::PrintParameter(Text_t * n, Int_t) const
{
	cout << "Parameter " << GetName()<<":" <<endl; 
	cout << "P_Proj=" << P_Proj << endl;
	return 0;
}

/**
 * \brief Update parameter object from user interface
 */
Bool_t TRemiCalcParameter::UpdateFrom(TGo4Parameter *pp)
{
	if(pp->InheritsFrom("TRemiCalcParameter"))
	{
		TRemiCalcParameter * from;
		from = (TRemiCalcParameter *) pp;
		cout << "**** TRemiCalcParameter " << GetName() << " updated from auto save file" << endl;
		P_Proj = from->P_Proj;
	}
	else
		cout << "Wrong parameter object: " << pp->ClassName() << endl;
	return kTRUE;
}


ClassImp(TRemiCalcParameter);
