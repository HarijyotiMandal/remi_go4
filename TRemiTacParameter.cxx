//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		Parameter class for TOF measured with TAC
//----------------------------------------------------------------

#include "TRemiTacParameter.h"

#include "Riostream.h"


//***********************************************************
TRemiTacParameter::TRemiTacParameter() 
: TGo4Parameter("TRemiTacParameter")
{ 
	Init ();
}
//***********************************************************
TRemiTacParameter::TRemiTacParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}
//***********************************************************

/**
 * \brief Set initial values
 */
void TRemiTacParameter::Init()
{
	replaceTof = kFALSE;
	offsetTAC = 0;
	scaleTAC = 1;
}

TRemiTacParameter::~TRemiTacParameter() 
{ 
}
//***********************************************************

ClassImp(TRemiTacParameter);




//----------------------------END OF GO4 SOURCE FILE ---------------------


