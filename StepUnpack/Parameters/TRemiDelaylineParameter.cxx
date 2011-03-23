//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This describes the parameters for a two-layer delayline detector
//----------------------------------------------------------------
#include "TRemiDelaylineParameter.h"

#include "Riostream.h"

/**
* \brief Default constructor
*/
TRemiDelaylineParameter::TRemiDelaylineParameter() 
: TGo4Parameter("RemiDelaylineParameter")
{ 
	Init();
}

/**
* \brief Constructor with name
*/
TRemiDelaylineParameter::TRemiDelaylineParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}

/**
* \brief Initialise parameter values
*/
void TRemiDelaylineParameter::Init()
{
	scaleX=1;
	scaleY=1;
	xo=0;
	yo=0;
	phi=0;
	size_raw=5600;
	size_mm=80;
}

/**
* \brief Destructor
*/
TRemiDelaylineParameter::~TRemiDelaylineParameter() 
{ 
}


ClassImp(TRemiDelaylineParameter);



//----------------------------END OF GO4 SOURCE FILE ---------------------


