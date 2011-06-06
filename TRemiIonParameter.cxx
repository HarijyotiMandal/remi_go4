
#include "TRemiIonParameter.h"


/**
 * \brief Default constructor. Not advisable to be used
 */
TRemiIonParameter::TRemiIonParameter() 
: TGo4Parameter("TRemiIonParameter")
{ 
	Init();
}

/**
 * \brief Principal constructor creating parameter object with name and title
 */
TRemiIonParameter::TRemiIonParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}

TRemiIonParameter::~TRemiIonParameter() 
{ 
}

/**
 * \brief Initialise values
 */
void TRemiIonParameter::Init()
{
	Mass = 1;
	Charge = 1;
}

ClassImp(TRemiIonParameter);




//----------------------------END OF GO4 SOURCE FILE ---------------------


