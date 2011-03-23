//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This describes the parameter object for the extraction of a single shot event
//----------------------------------------------------------------

#include "TRemiAcqirisSingleShotParameter.h"


/**
 * \brief Default constructor. Not advisable to be used
 */
TRemiAcqirisSingleShotParameter::TRemiAcqirisSingleShotParameter() 
: TGo4Parameter("TRemiAcqirisSingleShotParameter")
{ 
	Init();
}

/**
 * \brief Principal constructor creating parameter object with name and title
 */
TRemiAcqirisSingleShotParameter::TRemiAcqirisSingleShotParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}

TRemiAcqirisSingleShotParameter::~TRemiAcqirisSingleShotParameter() 
{ 
}

/**
 * \brief Initialise values
 */
void TRemiAcqirisSingleShotParameter::Init()
{
	NumMinibunches = 10;
	MinibunchDistance = 5000.;
	Offset = 0.;
	Overlap = 0.;
}

ClassImp(TRemiAcqirisSingleShotParameter);




//----------------------------END OF GO4 SOURCE FILE ---------------------


