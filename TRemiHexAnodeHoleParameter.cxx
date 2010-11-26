//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		Parameter class for the position calculation for Hexanodes with a central hole
//----------------------------------------------------------------
#include "TRemiHexAnodeHoleParameter.h"

#include "Riostream.h"

/**
 * \brief Default constructor
 */
TRemiHexAnodeHoleParameter::TRemiHexAnodeHoleParameter() 
	: TGo4Parameter("RemiHexAnodeHoleParameter")
{ 
	InitHoleParam();
}

/**
 * \brief Constructor with name
 */
TRemiHexAnodeHoleParameter::TRemiHexAnodeHoleParameter(const char* name) 
	: TGo4Parameter(name)
{ 
	InitHoleParam();
}

/**
 * \brief Initialisation of members
 */
void TRemiHexAnodeHoleParameter::InitHoleParam()
{
	U_WIDTH=79;
	U_HOLE_LEFT=-2.7;
	U_HOLE_RIGHT=4.9;
	V_WIDTH=80.6;
	V_HOLE_LEFT=-3.95;
	V_HOLE_RIGHT=3.95;
	W_WIDTH=80.6;
	W_HOLE_LEFT=-3;
	W_HOLE_RIGHT=5;
	edge_remove=3;
	distancemax=1;
	Prio_uv=3;
	Prio_uw=1;
	Prio_vw=2;
}

/**
 * \brief Destructor
 */
TRemiHexAnodeHoleParameter::~TRemiHexAnodeHoleParameter() 
{ 
}


ClassImp(TRemiHexAnodeHoleParameter);



//----------------------------END OF GO4 SOURCE FILE ---------------------


