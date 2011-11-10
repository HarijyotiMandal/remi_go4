//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		Class for several physical particles forming a coincidence
//----------------------------------------------------------------

#include "TRemiCoincidence.h"

#include "TRemiParticle.h"


/**
 * \brief Default constructor
 */
TRemiCoincidence::TRemiCoincidence():
mParticles(),
mIdentifier(0),
mKer(0),
mMomentumSum()
{
}

/**
 * \brief Constructor with identifier and optional size
 */
TRemiCoincidence::TRemiCoincidence(UInt_t Identifier, UInt_t Size):
mParticles(Size),
mIdentifier(Identifier),
mKer(0),
mMomentumSum()
{
	for (UInt_t i=0; i<Size; i++)
		mParticles[i] = &mDUMMY;
}

/**
 * \brief Copy constructor
 */
TRemiCoincidence::TRemiCoincidence(const TRemiCoincidence& Coin2):
mParticles(Coin2.mParticles),
mIdentifier(Coin2.mIdentifier),
mKer(Coin2.mKer),
mMomentumSum(Coin2.mMomentumSum)
{
}

/**
 * \brief Sorts the internal vector of pointers to particles
 * 
 * This is a prerequisite for successful comparison of coincidences
 */
void TRemiCoincidence::Sort()
{
	std::sort(mParticles.begin(), mParticles.end());
}


/**
 * \brief Clear the current object
 */
void TRemiCoincidence::Clear()
{
	mParticles.clear();
	mIdentifier = 0;
	mMomentumSum.Null();
}

/**
 * \brief Assignment operator
 */
TRemiCoincidence& TRemiCoincidence::operator=(const TRemiCoincidence& Coin2)
{
	mIdentifier = Coin2.mIdentifier;
	mParticles = Coin2.mParticles;
	mMomentumSum = Coin2.mMomentumSum;
	mKer = Coin2.mKer;
	return *this;
}

/**
 * \brief Test equality of two coincidences
 * 
 * This only works if the two coincidences to compare are "sorted", i.e. that the vectors of pointers to particles are sorted, using the Sort() method
 */
Bool_t TRemiCoincidence::operator==(const TRemiCoincidence& Coin2) const
{
	if (Coin2.mIdentifier != mIdentifier)
		return kFALSE; // Coincidences have different identifiers - cannot be identical
/*	Bool_t result = kTRUE;
	// Go through all particles in the containers and compare them
	for (UInt_t i=0; i<mParticles.size(); i++)
		result *= (Coin2.mParticles[i] == mParticles[i]); 
	return result;*/
	return std::equal(mParticles.begin(), mParticles.end(), Coin2.mParticles.begin());
}


/**
 * \brief Access a Particle in the coincidence container
 * \return Reference to the actual Particle object. Note that this is not stored in TRemiCoincidence, but only a pointer to it. For safety, reference to the static member mDUMMY is returned if the pointer is turning nowhere
 */
TRemiParticle& TRemiCoincidence::GetParticle(UInt_t i)
{
	if (i < mParticles.size())
		return *(mParticles[i]);
	else
		return mDUMMY;
}

/**
 * \brief Set pointer i to the passed Particle
 */
void TRemiCoincidence::SetParticle(UInt_t i, TRemiParticle& Particle)
{
	if (i < mParticles.size())
		mParticles[i] = &Particle;
}

/** 
 * \brief Add a new pointer to the container
 */
void TRemiCoincidence::AddParticle(TRemiParticle& Particle)
{
	mParticles.push_back(&Particle);
}

/**
 * \brief Calculate momentum sum from particles in the coincidence
 */
void TRemiCoincidence::CalculateMomentumSum()
{
	mMomentumSum.Null();
	for (std::vector<TRemiParticle*>::iterator PartIt = mParticles.begin(); PartIt != mParticles.end(); ++ PartIt)
		if (*PartIt)
			mMomentumSum += (*PartIt)->Mom();
}

/** 
 * \brief Calculate Kinetic energy release
 */
void TRemiCoincidence::CalculateKer()
{
	mKer = 0;
	for (std::vector<TRemiParticle*>::iterator PartIt = mParticles.begin(); PartIt != mParticles.end(); ++ PartIt)
		if (*PartIt)
			mKer += (*PartIt)->Energy();
}



// Initialize static member
TRemiParticle TRemiCoincidence::mDUMMY = TRemiParticle();

ClassImp (TRemiCoincidence);

