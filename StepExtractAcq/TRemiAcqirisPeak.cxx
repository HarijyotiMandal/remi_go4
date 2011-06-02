#include "TRemiAcqirisPeak.h"

TRemiAcqirisPeak::TRemiAcqirisPeak(const TRemiAcqirisPeak& in)
{
	mFwhm = in.getFWHM();
	mPosition = in.getPosition();
	mStartPos = in.getStartPos();
	mStopPos = in.getStopPos();
	mMaximum = in.getMaximum();
	mMaxPos = in.getMaxPos();
	mPolarity = in.getPolarity();
	mUsed = in.getUsed();
}

//______________________________________________________________________________________________________________________
void TRemiAcqirisPeak::clear()
{
	mFwhm = 0;
	mPosition = 0;
	mStartPos = 0;
	mStopPos = 0;
	mMaxPos = 0;
	mMaximum = 0;
	mPolarity = 0;
	mUsed = false;

}

