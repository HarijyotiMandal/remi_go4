//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		Class for a complete physical particle including the detector hit and the calculated momentum
//----------------------------------------------------------------

#ifndef GUARD_TREMI_PARTICLE_H
#define GUARD_TREMI_PARTICLE_H

#include "TRemiDetectorHit.h"
#include "TRemiPxyz.h"

#include "Rtypes.h"

class TRemiParticle : public TRemiDetectorHit
{
	public: 
		TRemiParticle();
		TRemiParticle(Float_t tofValue, Float_t xValue, Float_t yValue);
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
		
		Float_t	GetMassAmu()	{ return mMass / mMassMultiplier; }	///< Returns Mass of particle
		void SetMassMultiplier(Float_t in)	{mMassMultiplier = in; }	///< Set Mass of particle
		
		Float_t	GetCharge()	{ return mCharge; }	///< Returns Charge of particle
		void SetCharge(Float_t in)	{mCharge = in; }	///< Set Charge of particle
		
		Float_t	GetEnergy()	{ return mMomentum.Energy(mMass); }
		Float_t	Energy()	{ return mMomentum.Energy(mMass); }
		
	protected:
		TRemiPxyz	mMomentum;	///< Three-vector of the particle's momentum in a.u.
		UInt_t	mIdentifier;	///< Identifying number of the species
		Float_t mMass;	///< Mass of the particle in a.u.
		Float_t mMassMultiplier;	///< Mass unit multiplier
		Float_t mCharge;	///< Charge of the particle in a.u.
		
	ClassDef(TRemiParticle, 1);
};

#endif // GUARD_TREMI_PARTICLE_H
