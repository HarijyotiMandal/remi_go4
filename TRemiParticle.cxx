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

/**
* \brief Assignment operator using a TRemiDetectorHit as input
*/
TRemiParticle& TRemiParticle::operator=(TRemiDetectorHit& Hit)
{
	mTof = Hit.Tof();
	SetXY( Hit.X(), Hit.Y() );
	
	// reset all momentum related things
	mIdentifier = 0;
	mMomentum.Disable();
	mMomentum.SetXYZ(0,0,0);
	return *this;
}
