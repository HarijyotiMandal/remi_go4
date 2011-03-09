
#include "TRemiGaussParameter.h"


/**
 * \brief Default constructor. Not advisable to be used
 */
TRemiGaussParameter::TRemiGaussParameter() 
: TGo4Parameter("TRemiGaussParameter")
{ 
	Init();
}

/**
 * \brief Principal constructor creating parameter object with name and title
 */
TRemiGaussParameter::TRemiGaussParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init();
}

TRemiGaussParameter::~TRemiGaussParameter() 
{ 
}

/**
 * \brief Initialise values
 */
void TRemiGaussParameter::Init()
{
	Center = 0;
	Sigma = 1;
	Amplitude = 1;
	Offset = 0;
}

ClassImp(TRemiGaussParameter);




//----------------------------END OF GO4 SOURCE FILE ---------------------


