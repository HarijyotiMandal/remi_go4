// //----------------------------------------------------------------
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
ClassImp(TRemiCalcParameter);
