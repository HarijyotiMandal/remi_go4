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
		
		TRemiPxyz&	Mom()	{ return mMomentum; }	///< Returns reference to the particle's momentum
		TRemiPxyz&	GetMomentum()	{ return mMomentum; }	///< Returns reference to the particle's momentum
		
		UInt_t	GetIdentifier() const	{ return mIdentifier; }
		void SetIdentifier(UInt_t in)	{ mIdentifier = in; }
		
		Float_t	GetMass()	{ return mMass; }	///< Returns Mass of particle
		void SetMass(Float_t in)	{mMass = in; }	///< Set Mass of particle
		
		Float_t	GetEnergy()	{ return (mMomentum.Enabled()) ? mMomentum.Energy(mMass) : 0; }
		Float_t	Energy()	{ return (mMomentum.Enabled()) ? mMomentum.Energy(mMass) : 0; }
		
	protected:
		TRemiPxyz	mMomentum;	///< Three-vector of the particle's momentum in a.u.
		UInt_t	mIdentifier;	///< Identifying number of the species
		Float_t mMass;	///< Mass of the particle in a.u.
};

#endif // TREMIPARTICLE_H
