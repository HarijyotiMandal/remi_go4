#include "TRemiUnpackProcTof.h"

/**
 * \brief Default constructor
 * 
 * Is used by objects of derived classes
 */
TRemiUnpackProcTof::TRemiUnpackProcTof()
{
	InitTof();
}

/**
 * \brief Constructor directly build a object of this class
 */
TRemiUnpackProcTof::TRemiUnpackProcTof(TString sname, TString lname)
{
	ShortName=sname;
	LongName=lname;
	InitTof();
}

/**
 * \brief Initialize histograms and other dependent objects related to time-of-flight
 */
void TRemiUnpackProcTof::InitTof()
{
	
}

/**
 * \brief Destructor
 */
TRemiUnpackProcTof::~TRemiUnpackProcTof()
{
}

/**
 * \brief calculate Tofs of current event
 */
Double_t* TRemiUnpackProcTof::GetTof()
{
	return 0;
}

ClassImp(TRemiUnpackProcTof);
