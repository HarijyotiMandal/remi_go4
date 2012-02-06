//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		Class for a detector hit consisting of position and Tof
//----------------------------------------------------------------

#ifndef TREMIELECTRONHIT_H
#define TREMIELECTRONHIT_H

#include "TRemiXY.h"

#include "Rtypes.h"

class TRemiElectronHit : public TRemiXY
{
	public:
		TRemiElectronHit();
		TRemiElectronHit(Float_t tofValue, Float_t xValue, Float_t yValue, Bool_t flag=kTRUE);
		TRemiElectronHit(const TRemiElectronHit& hit2);
		TRemiElectronHit(Float_t tofValue, const TRemiXY& point);
		virtual ~TRemiElectronHit() {}
		
		TRemiElectronHit&	operator = (const TRemiElectronHit& hit2);
		
		Bool_t	operator == (const TRemiElectronHit& hit2);
		Bool_t	operator != (const TRemiElectronHit& hit2);
		
		const Float_t	GetTof() const	{ return mTof; }	///< Returns value of Tof
		const Float_t	Tof() const	{ return mTof; }	///< Returns value of Tof
		void	SetTof(Float_t tofValue)	{ mTof = tofValue; } ///< Set value of Tof
		
		bool operator< (TRemiElectronHit rhs);
		
	protected:
		Float_t mTof;	///< Saves the time-of-flight
		
	ClassDef(TRemiElectronHit, 1);
};

#endif // TREMIELECTRONHIT_H
