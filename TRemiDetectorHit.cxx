//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		Class for a detector hit consisting of position and Tof
//----------------------------------------------------------------

#include "TRemiDetectorHit.h"

/**
 * \brief Default constructor
 */
TRemiDetectorHit::TRemiDetectorHit() :
	TRemiXY(),
	mTof(0)
{
}

/**
 * \brief Constructor with position and time initialisation
 */
TRemiDetectorHit::TRemiDetectorHit(Double_t tofValue, Double_t xValue, Double_t yValue, Bool_t flag) : 
	TRemiXY(xValue, yValue, flag),
	mTof(tofValue)
{

}


bool TRemiDetectorHit::operator<(TRemiDetectorHit rhs)
{
	return (this->mTof < rhs.GetTof());
}


ClassImp(TRemiDetectorHit);
