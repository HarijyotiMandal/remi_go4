//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		Global Parameter class for the Unpack step
//----------------------------------------------------------------

#include "TRemiUnpackParameter.h"

#include "Riostream.h"


//***********************************************************
TRemiUnpackParameter::TRemiUnpackParameter() 
: TGo4Parameter("TRemiUnpackParameter")
{ 
	Init();
}
//***********************************************************
TRemiUnpackParameter::TRemiUnpackParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}
//***********************************************************
TRemiUnpackParameter::~TRemiUnpackParameter() 
{ 
}
//***********************************************************

/**
 * \brief Initialise values
 */
void TRemiUnpackParameter::Init()
{
	to = 0;
}

ClassImp(TRemiUnpackParameter);




//----------------------------END OF GO4 SOURCE FILE ---------------------


