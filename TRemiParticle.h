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
		TRemiParticle(const TRemiParticle& part2);
		TRemiParticle(const TRemiDetectorHit &Hit);
		virtual ~TRemiParticle() {}
		
		TRemiParticle&	operator= (const TRemiParticle& part2);
		TRemiParticle&	operator= (const TRemiDetectorHit &Hit);
		
		TRemiPxyz*	Mom()	{ return &mMomentum; }	///< Returns pointer to the particle's momentum
		TRemiPxyz*	GetMomentum()	{ return &mMomentum; }	///< Returns pointer to the particle's momentum
		
		UInt_t	GetIdentifier() const	{ return mIdentifier; }
		void SetIdentifier(UInt_t in)	{ mIdentifier = in; }
		
	protected:
		TRemiPxyz	mMomentum;	///< Three-vector of the particle's momentum
		UInt_t	mIdentifier;	///< Identifying number of the species
};

#endif // TREMIPARTICLE_H
