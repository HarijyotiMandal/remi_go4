
#include "TRemiTofParameter.h"

#include "TString.h"

/**
 * \brief Default constructor
 */
TRemiTofParameter::TRemiTofParameter()
{
}

/**
 * \brief Constructor with name initialization
 */
TRemiTofParameter::TRemiTofParameter(TString name)
{
}

/**
 * \brief Initialise parameter values
 * 
 * Called by either constructor
 */
void TRemiTofParameter::Init()
{
}

/**
 * \brief Destructor
 */
TRemiTofParameter::~TRemiTofParameter()
{
}

/**
 * \brief Print parameter values to STDOUT
 */
Int_t TRemiTofParameter::PrintParameter(Text_t * n, Int_t)
{
	return 0;
}

/**
 * \brief Update parameter values 
 */
Bool_t TRemiTofParameter::UpdateFrom(TGo4Parameter *)
{
	return 0;
}

ClassImp(TRemiTofParameter);



