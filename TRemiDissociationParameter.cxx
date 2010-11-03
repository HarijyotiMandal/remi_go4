//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This describes the parameters for calculating electron momentum in the molecular frame
//----------------------------------------------------------------
#include "TRemiDissociationParameter.h"

#include "Riostream.h"

/**
 * \brief Default constructor
 */
TRemiDissociationParameter::TRemiDissociationParameter() 
	: TGo4Parameter("AnlParameter")
{
	Init ();
}

/**
 * \brief Constructor with name
 */
TRemiDissociationParameter::TRemiDissociationParameter(const char* name)
	: TGo4Parameter (name)
{
	Init();
}

/**
 * \brief Destructor
 */
TRemiDissociationParameter::~TRemiDissociationParameter()
{
}

/**
 * \brief Set initial values to parameters
 */
void TRemiDissociationParameter::Init()
{
	MOL_MASS = 2;
	SmallDissMom = 0.;
}

/**
 * \brief Print parameter values
 */
Int_t TRemiDissociationParameter::PrintParameter(Text_t * n, Int_t) const
{
	cout << "Parameter " << GetName()<<":" <<endl; 
	cout << "MOL_MASS " << MOL_MASS << endl;
	cout << "SmallDissMom " << SmallDissMom << endl;
	return 0;
}

/**
 * \brief Update parameter object from user interface
 */
Bool_t TRemiDissociationParameter::UpdateFrom(TGo4Parameter *pp)
{
	if(pp->InheritsFrom("TRemiDissociationParameter"))
	{
		TRemiDissociationParameter * from;
		from = (TRemiDissociationParameter *) pp;
		cout << "**** TRemiDissociationParameter " << GetName() << " updated from auto save file" << endl;
		MOL_MASS = from->MOL_MASS;
		SmallDissMom = from->SmallDissMom;
	}
	else
		cout << "Wrong parameter object: " << pp->ClassName() << endl;
	return kTRUE;
}


ClassImp(TRemiDissociationParameter);
