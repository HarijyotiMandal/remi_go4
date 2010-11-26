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


ClassImp(TRemiDissociationParameter);
