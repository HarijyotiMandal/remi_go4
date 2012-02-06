//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		Class for a detector hit consisting of position and Tof
//----------------------------------------------------------------

#include "TRemiElectronHit.h"

/**
 * \brief Default constructor
 */
TRemiElectronHit::TRemiElectronHit() :
	TRemiXY(),
	mTof(0)
{
}

/**
 * \brief Constructor with position and time initialisation
 */
TRemiElectronHit::TRemiElectronHit(Float_t tofValue, Float_t xValue, Float_t yValue, Bool_t flag) : 
	TRemiXY(xValue, yValue, flag),
	mTof(tofValue)
{
}

/**
* \brief Constructor with position and time initialisation where a TRemiXY object is used
*/
TRemiElectronHit::TRemiElectronHit(Float_t tofValue, const TRemiXY &point) : 
TRemiXY(point),
mTof(tofValue)
{
}

/**
 *\brief Copy constructor
 */
TRemiElectronHit::TRemiElectronHit(const TRemiElectronHit& hit2): 
TRemiXY(hit2),
mTof(hit2.GetTof())
{
}

/**
 * \brief Assignment operator
 */
TRemiElectronHit& TRemiElectronHit::operator=(const TRemiElectronHit& hit2)
{
	mData[0] = hit2.mData[0];
	mData[1] = hit2.mData[1];
	mEnabled = hit2.mEnabled;
	mTof = hit2.mTof;
	return *this;
}

/** 
* \brief Operator to test equality of two hits
*/
Bool_t TRemiElectronHit::operator==(const TRemiElectronHit& hit2)
{
	return (mData[0] == hit2.mData[0]) && (mData[1] == hit2.mData[1]) && (mEnabled == hit2.mEnabled) && (mTof == hit2.mTof);
}

/** 
* \brief Operator to test inequality of two hits
*/
Bool_t TRemiElectronHit::operator!=(const TRemiElectronHit& hit2)
{
	return (mData[0] != hit2.mData[0]) || (mData[1] != hit2.mData[1]) || (mEnabled != hit2.mEnabled) || (mTof != hit2.mTof);
}


/**
 * \brief Ordering operator used for sorting
 * 
 * Compares the two time-of-flights
 */
bool TRemiElectronHit::operator<(TRemiElectronHit rhs)
{
	return (this->mTof < rhs.GetTof());
}


ClassImp(TRemiElectronHit);
