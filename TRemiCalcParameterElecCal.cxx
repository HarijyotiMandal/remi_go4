//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This class describes a global parameter class for the Calc step
//----------------------------------------------------------------
#include "TRemiCalcParameterElecCal.h"

#include "Riostream.h"

/**
 * \brief Default constructor
 */
TRemiCalcParameterElecCal::TRemiCalcParameterElecCal() 
	: TGo4Parameter("CalcParameterElecCal")
{
	Init ();
}

/**
 * \brief Constructor with name
 */
TRemiCalcParameterElecCal::TRemiCalcParameterElecCal(const char* name)
	: TGo4Parameter (name)
{
	Init();
}

/**
 * \brief Destructor
 */
TRemiCalcParameterElecCal::~TRemiCalcParameterElecCal()
{
}

/**
 * \brief Set initial values to parameters
 */
void TRemiCalcParameterElecCal::Init()
{
	energy_offset = 2.;
	energy_dist = 3.2;
	height1 = 1000.;
	height2 = 500.;
}
ClassImp(TRemiCalcParameterElecCal);
