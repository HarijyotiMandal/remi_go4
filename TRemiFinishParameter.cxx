//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		Global parameter class for te Finish step
//----------------------------------------------------------------
#include "TRemiFinishParameter.h"

#include "Riostream.h"

//***********************************************************
TRemiFinishParameter::TRemiFinishParameter()
: TGo4Parameter("e2eFinParameter")
{
	Init();
}
//***********************************************************
TRemiFinishParameter::TRemiFinishParameter(const char* name)
: TGo4Parameter(name)
{
	Init();
}

/**
 * \brief Initialise parameter values
 */
void TRemiFinishParameter::Init()
{
	P_Proj=0;
}

//***********************************************************
TRemiFinishParameter::~TRemiFinishParameter()
{
}
//***********************************************************


ClassImp(TRemiFinishParameter);





