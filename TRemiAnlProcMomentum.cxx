#include "TRemiAnlProcMomentum.h"

/**
 * \brief Principal constructor using configuration file
 * \param AnlConf ConfigFile object of the Analysis step
 * \param Particle String to identify particle in configuration file
 */
TRemiAnlProcMomentum::TRemiAnlProcMomentum(ConfigFile *AnlConf, TString Particle)
{
	TString fieldname, basename="anl_", hname, htitle, folder, basefolder = "Anl", cname, ctitle, hxtitle, hytitle, paraname;
	
	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//
	
	fieldname = "num_" + Particle;
	mNumHits = AnlConf->read (fieldname.Data(), 1);

	basename = basename + Particle + "_";
	
	fieldname = basename + "shortname";
	mShortName = AnlConf->read (fieldname.Data(), TString(Particle(0, 3)));
	fieldname = basename + "longname";
	mLongName = AnlConf->read<std::string> (fieldname.Data(), Particle.Data());

	
	//-----------------//
	// Make Parameters //
	//-----------------//
	folder = basefolder;
	paraname = "Par " + mShortName + " momentum";
	fParaMom = MakeParameter<TRemiMomentumParameter> (paraname, folder);
	
	//-----------------------//
	// Create member objects //
	//-----------------------//
	mPos = vector<TRemiXY*> (mNumHits);
	mTof = vector<Double_t> (mNumHits);
	mMomentum = vector<TRemiPxyz*> (mNumHits);
	for (Int_t i=0; i<mNumHits; i++)
	{
		mPos[i] = new TRemiXY (kFALSE);
		mMomentum[i] = new TRemiPxyz (kFALSE);
	}

}

/**
 * \brief Default constructor. Not to be used.
 */
TRemiAnlProcMomentum::TRemiAnlProcMomentum()
{
}


TRemiAnlProcMomentum::~TRemiAnlProcMomentum()
{
}

/**
 * \brief Set input values
 * \param Tof Vector with time-of-flight values of particles
 * \param Pos Vector with position information of particles
 * 
 * The size of both vectors must be at least the value specified by "num_hits" for the corresponding particle in the analysis step configure file
 */
void TRemiAnlProcMomentum::SetInput(vector<Double_t> Tof, vector<TRemiXY*> Pos)
{
	for (Int_t i=0; i<mNumHits; i++)
	{
		mPos[i] = Pos[i];
		mTof[i] = Tof[i];
	}
}

/**
 * \brief Calculates momentum
 */
void TRemiAnlProcMomentum::CalculateMomentum()
{
}

/**
 * \brief Fills momentum related histograms
 */
void TRemiAnlProcMomentum::FillMomentumHistograms()
{
}

/**
 * \brief Returns a vector of the 3-D momenta for this kind of particle
 */
vector<TRemiPxyz*> TRemiAnlProcMomentum::GetMomentum()
{
	return mMomentum;
}

ClassImp(TRemiAnlProcMomentum);
