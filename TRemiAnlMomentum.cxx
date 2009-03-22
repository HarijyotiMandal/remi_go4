#include "TRemiAnlMomentum.h"

/**
 * \brief Principal constructor using configuration file
 */
TRemiAnlMomentum::TRemiAnlMomentum(ConfigFile *AnlConf)
{
}

/**
 * \brief Default constructor. Not to be used.
 */
TRemiAnlMomentum::TRemiAnlMomentum()
{
}


TRemiAnlMomentum::~TRemiAnlMomentum()
{
}

/**
 * \brief Set input values
 * \param Tof Vector with time-of-flight values of particles
 * \param Pos Vector with position information of particles
 * 
 * The size of both vectors must be at least the value specified by "num_hits" for the corresponding particle in the analysis step configure file
 */
void TRemiAnlMomentum::SetInput(vector<Double_t> Tof, vector<TRemiXY*> Pos)
{
}

/**
 * \brief Calculates momentum
 */
void TRemiAnlMomentum::CalculateMomentum()
{
}

/**
 * \brief Fills momentum related histograms
 */
void TRemiAnlMomentum::FillMomentumHistograms()
{
}

/**
 * \brief Returns a vector of the 3-D momenta for this kind of particle
 */
vector<TRemiPxyz*> TRemiAnlMomentum::GetMomentum()
{
}

ClassImp(TRemiAnlMomentum);
