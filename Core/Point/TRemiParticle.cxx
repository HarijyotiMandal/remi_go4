#include "TRemiParticle.h"

/**
* \brief Default constructor
*/
TRemiParticle::TRemiParticle() :
TRemiDetectorHit(),
mMomentum(),
mIsScaled(kFALSE),
mIdentifier(0)
{
}

/**
* \brief Constructor with position and time initialisation
*/
TRemiParticle::TRemiParticle(Float_t tofValue, Float_t xValue, Float_t yValue, Bool_t flag) : 
TRemiDetectorHit(tofValue, xValue, yValue, flag),
mMomentum(),
mIsScaled(kFALSE),
mIdentifier(0)
{
	
}

