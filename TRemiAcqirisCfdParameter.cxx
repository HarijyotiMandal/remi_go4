//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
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
TRemiAcqirisCfdParameter::TRemiAcqirisCfdParameter(const char* name, const char* title) 
: TGo4Parameter(name, title)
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


