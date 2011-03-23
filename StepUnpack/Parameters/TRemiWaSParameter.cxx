//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		Parameter class for Wedge and Strip detectors
//----------------------------------------------------------------

#include "TRemiWaSParameter.h"

#include "Riostream.h"

/**
 * \brief Default constructor
 */
TRemiWaSParameter::TRemiWaSParameter() 
: TGo4Parameter("TRemiWaSParameter")
{ 
	Init();
}

/**
 * \brief Constructor with a name
 */
TRemiWaSParameter::TRemiWaSParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}

/**
 * \brief Initialise parameter values
 */
void TRemiWaSParameter::Init()
{
	ADCscale[0]=1.3;
	ADCscale[1]=.9;
	ADCscale[2]=2.3;
	scalex=5000;
	scaley=5000;
	xo=53;
	yo=50;
	phi=-145;
	size_mm=40;
	size_raw=1000;
	useCR=0; 
	mw=0;
	ms=0;
	ws=0;
}
//***********************************************************
TRemiWaSParameter::~TRemiWaSParameter() 
{ 
}
//***********************************************************


ClassImp(TRemiWaSParameter);




//----------------------------END OF GO4 SOURCE FILE ---------------------


