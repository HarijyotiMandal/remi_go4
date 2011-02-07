//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		Parameter class for the position calculation for Hexanodes
//----------------------------------------------------------------
#include "TRemiHexAnodeParameter.h"

#include "Riostream.h"

/**
* \brief Default constructor
*/
TRemiHexAnodeParameter::TRemiHexAnodeParameter() 
: TGo4Parameter("RemiHexAnodeParameter")
{ 
	Init();
}

/**
* \brief Constructor with name
*/
TRemiHexAnodeParameter::TRemiHexAnodeParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}

/**
* \brief Initialise parameter values
*/
void TRemiHexAnodeParameter::Init()
{
	scaleU=1;
	scaleV=0.97;
	scaleW=0.95;
	shiftW=-2;
	distancemax=1;
	for (Int_t i=0; i<3; i++)
	{
		xo[i]=0;
		yo[i]=0;
	}
	phi=0;
	size_raw=9850;
	size_mm=80;
}

/**
* \brief Destructor
*/
TRemiHexAnodeParameter::~TRemiHexAnodeParameter() 
{ 
}


ClassImp(TRemiHexAnodeParameter);



//----------------------------END OF GO4 SOURCE FILE ---------------------


