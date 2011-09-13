//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		Class for a complete physical particle including the detector hit and the calculated momentum
//----------------------------------------------------------------

#ifndef TREMIPARTICLE_H
#define TREMIPARTICLE_H

#include "TRemiDetectorHit.h"
#include "TRemiPxyz.h"

class TRemiParticle : public TRemiDetectorHit
{
	public: 
		TRemiParticle();
		TRemiParticle(Float_t tofValue, Float_t xValue, Float_t yValue, Bool_t flag=kTRUE);
		virtual ~TRemiParticle() {}
		
		TRemiParticle&	operator= (TRemiDetectorHit &Hit);
		
		TRemiPxyz*	Mom()	{ return &mMomentum; }	///< Returns pointer to the particle's momentum
		TRemiPxyz*	GetMomentum()	{ return &mMomentum; }	///< Returns pointer to the particle's momentum
		
		UInt_t	GetIdentifier() const	{ return mIdentifier; }
		void SetIdentifier(UInt_t in)	{ mIdentifier = in; }
		
		Bool_t GetIsScaled() const	{ return mIsScaled; }
		void SetIsScaled(Bool_t in)	{ mIsScaled = in; }
	
	protected:
		TRemiPxyz	mMomentum;	///< Three-vector of the particle's momentum
		Bool_t	mIsScaled;	///< Flag if position and time have been scaled by momentum calculator
		UInt_t	mIdentifier;	///< Identifying number of the species
};

#endif // TREMIPARTICLE_H
