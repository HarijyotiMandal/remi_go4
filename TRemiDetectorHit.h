//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		Class for a detector hit consisting of position and Tof
//----------------------------------------------------------------

#ifndef TREMIDETECTORHIT_H
#define TREMIDETECTORHIT_H

#include "TRemiXY.h"

#include "Rtypes.h"

class TRemiDetectorHit : public TRemiXY
{
	public:
		TRemiDetectorHit();
		TRemiDetectorHit(Double_t tofValue, Double_t xValue, Double_t yValue, Bool_t flag=kTRUE);
		virtual ~TRemiDetectorHit() {}
		
		const Double_t	GetTof() const	{ return mTof; }	///< Returns value of Tof
		const Double_t	Tof() const	{ return mTof; }	///< Returns value of Tof
		void	SetTof(Double_t tofValue)	{ mTof = tofValue; } ///< Set value of Tof
		
		bool operator< (TRemiDetectorHit rhs);
		
	protected:
		Double_t mTof;	///< Saves the time-of-flight
		
	ClassDef(TRemiDetectorHit, 1);
};

#endif // TREMIDETECTORHIT_H
