
#include "TRemiExtractParameter.h"

#include "TString.h"

/**
 * \brief Default constructor
 */
TRemiExtractParameter::TRemiExtractParameter()
{
}

/**
 * \brief Constructor with name initialization
 */
TRemiExtractParameter::TRemiExtractParameter(TString name)
{
}

/**
 * \brief Initialise parameter values
 * 
 * Called by either constructor
 */
void TRemiExtractParameter::Init()
{
}

/**
 * \brief Destructor
 */
TRemiExtractParameter::~TRemiExtractParameter()
{
}

/**
 * \brief Print parameter values to STDOUT
 */
Int_t TRemiExtractParameter::PrintParameter(Text_t * n, Int_t)
{
	return 0;
}

/**
 * \brief Update parameter values 
 */
Bool_t TRemiExtractParameter::UpdateFrom(TGo4Parameter *)
{
	return 0;
}

ClassImp(TRemiExtractParameter);


