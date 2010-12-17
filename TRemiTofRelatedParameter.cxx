//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This describes the parameters for a two-layer delayline detector
//----------------------------------------------------------------
#include "TRemiTofRelatedParameter.h"

#include "Riostream.h"

/**
* \brief Default constructor
*/
TRemiTofRelatedParameter::TRemiTofRelatedParameter() 
: TGo4Parameter("RemiTofRelatedParameter")
{ 
	Init();
}

/**
* \brief Constructor with name
*/
TRemiTofRelatedParameter::TRemiTofRelatedParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}

/**
* \brief Initialise parameter values
*/
void TRemiTofRelatedParameter::Init()
{
	for (Int_t i=0; i<3; i++)
	{
		tof_center[i]=3910;
	}
}

/**
* \brief Destructor
*/
TRemiTofRelatedParameter::~TRemiTofRelatedParameter() 
{ 
}


ClassImp(TRemiTofRelatedParameter);



//----------------------------END OF GO4 SOURCE FILE ---------------------


