#include "Te2eUnpackTof.h"

/**
 * \brief Default constructor
 * 
 * Is used by objects of derived classes
 */
Te2eUnpackTof::Te2eUnpackTof()
{
	InitTof();
}

/**
 * \brief Constructor directly build a object of this class
 */
Te2eUnpackTof::Te2eUnpackTof(TString sname, TString lname)
{
	ShortName=sname;
	LongName=lname;
	InitTof();
}

/**
 * \brief Initialize histograms and other dependent objects related to time-of-flight
 */
void Te2eUnpackTof::InitTof()
{
	
}

/**
 * \brief Destructor
 */
Te2eUnpackTof::~Te2eUnpackTof()
{
}

/**
 * \brief calculate Tofs of current event
 */
Double_t* Te2eUnpackTof::GetTof()
{
}

