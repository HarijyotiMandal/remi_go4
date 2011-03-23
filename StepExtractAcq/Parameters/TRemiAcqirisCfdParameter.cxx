//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This describes a generic one-value parameter object
//----------------------------------------------------------------

#include "TRemiAcqirisCfdParameter.h"


/**
 * \brief Default constructor. Not advisable to be used
 */
TRemiAcqirisCfdParameter::TRemiAcqirisCfdParameter() 
: TGo4Parameter("TRemiAcqirisCfdParameter")
{ 
	Init();
}

/**
 * \brief Principal constructor creating parameter object with name and title
 */
TRemiAcqirisCfdParameter::TRemiAcqirisCfdParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}

TRemiAcqirisCfdParameter::~TRemiAcqirisCfdParameter() 
{ 
}

/**
 * \brief Initialise values
 */
void TRemiAcqirisCfdParameter::Init()
{
	Threshold = 30.;
	Delay = 4.;
	Fraction = .5;
	Walk = 0;
}

ClassImp(TRemiAcqirisCfdParameter);




//----------------------------END OF GO4 SOURCE FILE ---------------------


