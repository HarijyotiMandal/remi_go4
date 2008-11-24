#include "TRemiUnpackTof.h"

/**
 * \brief Default constructor
 * 
 * Is used by objects of derived classes
 */
TRemiUnpackTof::TRemiUnpackTof()
{
	InitTof();
}

/**
 * \brief Constructor directly build a object of this class
 */
TRemiUnpackTof::TRemiUnpackTof(TString sname, TString lname)
{
	ShortName=sname;
	LongName=lname;
	InitTof();
}

/**
 * \brief Initialize histograms and other dependent objects related to time-of-flight
 */
void TRemiUnpackTof::InitTof()
{
	
}

/**
 * \brief Destructor
 */
TRemiUnpackTof::~TRemiUnpackTof()
{
}

/**
 * \brief calculate Tofs of current event
 */
Double_t* TRemiUnpackTof::GetTof()
{
}

