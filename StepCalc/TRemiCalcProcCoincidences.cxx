//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		Class to process a coincidence channel
//----------------------------------------------------------------

#include "TRemiCalcProcCoincidences.h"

/** 
 * \brief Default constructor. Not to be used!
 */
TRemiCalcProcCoincidences::TRemiCalcProcCoincidences()
{
}

/**
 * \brief Principal constructor using config file input
 * \param CalcConf ConfigFile object of the Analysis step
 * \param Index (Optional, default = 0) No. to identify a species within a group of particles
 */
TRemiCalcProcCoincidences::TRemiCalcProcCoincidences(ConfigFile* CalcConf, TString Particle, Short_t Index): TRemiIncludeFunctions(CalcConf)
{
	TString fieldname, basename="calc_", coincbasename, hname, htitle, folder, basefolder = "Calc", cname, ctitle, hxtitle, hytitle, pname, ptitle, SumBinsName, SumMinName, SumMaxName, PartBinsName, PartMinName, PartMaxName;
	
	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//
	
	coincbasename.Form(basename + "coinc_%i_", Index);
	
	fieldname =  coincbasename + "shortname";
	mShortName = fConfigFile->read (fieldname.Data(), TString("Coin"));
	fieldname =  coincbasename + "longname";
	mLongName = fConfigFile->read<std::string> (fieldname.Data(), "Coincidences");
	
	// Set identifier for this coincidence handler
	mIdentifier = mShortName.Hash();
	
	fieldname = coincbasename + "num_particles";
	mNumParticles = fConfigFile->read (fieldname.Data(), 0);
	
	mParticleNames = std::vector<TString> (mNumParticles);
	mParticleIdentifiers = std::vector<UInt_t> (mNumParticles);
	for (UInt_t i=0; i<mNumParticles; i++)
	{
		fieldname.Form(coincbasename + "particle_%i_shortname", i);
		mParticleNames[i] = fConfigFile->read (fieldname.Data(), TString("A"));
		mParticleIdentifiers[i] = mParticleNames[i].Hash();
	}
	
	//-------------------//
	// Create histograms //
	//-------------------//
	
	folder = basefolder + "/Coinc/" + mShortName;
	
	SumBinsName = basename + "hist_psum_bins";
	SumMinName = basename + "hist_psum_min";
	SumMaxName = basename + "hist_psum_max";
	
	PartBinsName = basename + Particle + "_hist_mom_bins";
	PartMinName = basename + Particle + "_hist_mom_min";
	PartMaxName = basename + Particle + "_hist_mom_max";
	
	hname = "PxSum_" + mShortName;
	htitle = "X momentum sum " + mLongName;
	fHistPxSum = MakeH1<TH1I>(hname, htitle, SumBinsName, SumMinName, SumMaxName, folder, "PxSum (a.u.)");
	
	hname = "PySum_" + mShortName;
	htitle = "Y momentum sum " + mLongName;
	fHistPySum = MakeH1<TH1I>(hname, htitle, SumBinsName, SumMinName, SumMaxName, folder, "PySum (a.u.)");
	
	hname = "PzSum_" + mShortName;
	htitle = "Z momentum sum " + mLongName;
	fHistPzSum = MakeH1<TH1I>(hname, htitle, SumBinsName, SumMinName, SumMaxName, folder, "PzSum (a.u.)");
	
	fHistPxSumVsPx = std::vector<TH2I*> (mNumParticles);
	fHistPySumVsPy = std::vector<TH2I*> (mNumParticles);
	fHistPzSumVsPz = std::vector<TH2I*> (mNumParticles);
	for (UInt_t i=0; i<mNumParticles; i++)
	{
		folder = basefolder + "/Coinc/" + mShortName + "/" + mParticleNames[i];
		
		hname = "PxSum_" + mShortName + "VsPx_" + mParticleNames[i];
		htitle = "X Momentum sum " + mLongName + " vs X momentum " + mParticleNames[i];
		hxtitle = "Px " + mParticleNames[i] + " (a.u.)";
		fHistPxSumVsPx[i] = MakeH2<TH2I>(hname, htitle, PartBinsName, PartMinName, PartMaxName, SumBinsName, SumMinName, SumMaxName, folder, hxtitle, "PxSum (a.u.)");
		
		hname = "PySum_" + mShortName + "VsPy_" + mParticleNames[i];
		htitle = "Y Momentum sum " + mLongName + " vs Y momentum " + mParticleNames[i];
		hxtitle = "Py " + mParticleNames[i] + " (a.u.)";
		fHistPySumVsPy[i] = MakeH2<TH2I>(hname, htitle, PartBinsName, PartMinName, PartMaxName, SumBinsName, SumMinName, SumMaxName, folder, hxtitle, "PySum (a.u.)");
		
		hname = "PzSum_" + mShortName + "VsPz_" + mParticleNames[i];
		htitle = "Z Momentum sum " + mLongName + " vs Z momentum " + mParticleNames[i];
		hxtitle = "Pz " + mParticleNames[i] + " (a.u.)";
		fHistPzSumVsPz[i] = MakeH2<TH2I>(hname, htitle, PartBinsName, PartMinName, PartMaxName, SumBinsName, SumMinName, SumMaxName, folder, hxtitle, "PzSum (a.u.)");
	}
	
	//-------------------//
	// Create conditions //
	//-------------------//
	folder = basefolder + "/Coinc/" + mShortName;
	
	cname = "c_PxSum_" + mShortName;
	ctitle = "Condition for X momentum conservation for " + mLongName;
	hname = "PxSum_" + mShortName;
	fConPxSum = MakeWinCon(cname, ctitle, hname, folder);
	
	cname = "c_PySum_" + mShortName;
	ctitle = "Condition for Y momentum conservation for " + mLongName;
	hname = "PySum_" + mShortName;
	fConPySum = MakeWinCon(cname, ctitle, hname, folder);
	
	cname = "c_PzSum_" + mShortName;
	ctitle = "Condition for Z momentum conservation for " + mLongName;
	hname = "PzSum_" + mShortName;
	fConPzSum = MakeWinCon(cname, ctitle, hname, folder);
	
	//-----------------//
	// Create Pictures //
	//-----------------//
	
	folder = basefolder + "/Coinc/" + mShortName;
	
	pname = "PicSums_" + mShortName;
	ptitle = "Momentum sums for " + mLongName;
	fPicSums = MakePicture(pname, ptitle, folder, 1, 3);
	AddCondToPicture(fConPxSum, fPicSums, 0, 0);
	AddCondToPicture(fConPySum, fPicSums, 0, 1);
	AddCondToPicture(fConPzSum, fPicSums, 0, 2);
	
	pname = "PicPxSum_" + mShortName;
	ptitle = "Calibration check for X momentum using momentum sum for " + mLongName;
	fPicPxSum = MakePicture(pname, ptitle, folder, (mNumParticles-1)/2+1, 2);
	
	pname = "PicPySum_" + mShortName;
	ptitle = "Calibration check for Y momentum using momentum sum for " + mLongName;
	fPicPySum = MakePicture(pname, ptitle, folder, (mNumParticles-1)/2+1, 2);
	
	pname = "PicPzSum_" + mShortName;
	ptitle = "Calibration check for Z momentum using momentum sum for " + mLongName;
	fPicPzSum = MakePicture(pname, ptitle, folder, (mNumParticles-1)/2+1, 2);
	
	for (UShort_t i=0; i<mNumParticles; i++)
	{
		AddHistToPicture(fHistPxSumVsPx[i], fPicPxSum, i/2, i%2);
		AddHistToPicture(fHistPySumVsPy[i], fPicPySum, i/2, i%2);
		AddHistToPicture(fHistPzSumVsPz[i], fPicPzSum, i/2, i%2);
	}
}

/** 
 * \brief Finds coincidences in the momentum data
 * \param Coincidences Reference to the vector of coincidences owned by the TRemiCalcProc processor
 * \param Particles Reference to the vector of particles owned by the TRemiCalcProc processor
 */
void TRemiCalcProcCoincidences::FindCoincidences(vector< TRemiCoincidence >& Coincidences, vector< TRemiParticle >& Particles)
{
	std::vector< std::vector<TRemiParticle>::iterator > PartIts (mNumParticles);
	for (UInt_t i=0; i<mNumParticles; i++)
		PartIts[i] = Particles.begin();
	
	while (GetNextParticle(PartIts, Particles.begin(), Particles.end(), 0)) // This now loops automatically through all possible combinations of particle coincidences
	{
		// Calculate momentum sum
		mMomentumSum.Null();
		for (UInt_t i=0; i<mNumParticles; i++)
			mMomentumSum += PartIts[i]->Mom();
		
		// Check momentum sum conditions
		if ( fConPxSum->Test(mMomentumSum.X()) && fConPySum->Test(mMomentumSum.Y()) && fConPzSum->Test(mMomentumSum.Z()) )
		{
			TRemiCoincidence NewCoincidence (mIdentifier, mNumParticles);
			for (UInt_t i=0; i<mNumParticles; i++)
				NewCoincidence.SetParticle(i, *(PartIts[i]));
			NewCoincidence.SetMomentumSum(mMomentumSum);
			Coincidences.push_back(NewCoincidence);
		}
		
		++(PartIts.back()); // Only the iterator of the deepest recursion level is incremented and the surch continues...
	}
}

/**
 * \brief Recursively searches the momentum vector for coincidences
 * \param PartIts Reference to vector of iterators on the particle vector
 * \param Particles Reference to the vector of particles
 * \param Level Level of recursion
 */
Bool_t TRemiCalcProcCoincidences::GetNextParticle(std::vector< std::vector<TRemiParticle>::iterator > &PartIts, const vector< TRemiParticle >::iterator Start, const vector<TRemiParticle>::iterator Finish, UInt_t Level)
{
	while (PartIts[Level] != Finish)
	{
		if ( (PartIts[Level]->GetIdentifier() == mParticleIdentifiers[Level]) && ( (Level==0) || CheckUnique(PartIts, Level) ) )
		{	// We have found the species we are looking for. 
			if (Level == mNumParticles-1)
				return kTRUE; // Have reached deepest level of recursion, e.g. all particles have been found!
			else
			{
				if (GetNextParticle(PartIts, Start, Finish, Level+1))
					return kTRUE; // Going back the whole recursion chain if a coincidence was found
				else 
					PartIts[Level+1] = Start; // have to reset next level iterator
			}
		}
		// when we get to this point, no return has been made, so we have to increment current iterator
		++(PartIts[Level]);
	}
	// At this point, no particle was found in this level
	return kFALSE;
}

/**
 * \brief Checks uniqueness of a particle in a coincidence
 * \return False if the Particle at Level is already accessed by an iterator of smaller index
 */
Bool_t TRemiCalcProcCoincidences::CheckUnique(vector< __gnu_cxx::__normal_iterator< TRemiParticle*, vector< TRemiParticle > > >& PartIts, UInt_t Level)
{
	for (UInt_t i=0; i<Level; i++)
		if (PartIts[Level] == PartIts[i])
			return kFALSE;
	return kTRUE;
}


void TRemiCalcProcCoincidences::FillCoincidenceHistograms(std::vector< TRemiCoincidence >& Coincidences)
{
	for (std::vector<TRemiCoincidence>::iterator CoinIt = Coincidences.begin(); CoinIt != Coincidences.end(); ++CoinIt)
		if (CoinIt->GetIdentifier() == mIdentifier)
	{
		// Momentum sums
		fHistPxSum->Fill(CoinIt->GetMomentumSum().X());
		fHistPySum->Fill(CoinIt->GetMomentumSum().Y());
		fHistPzSum->Fill(CoinIt->GetMomentumSum().Z());
		
		// Momentum sum vs. individual party
		for (UInt_t i=0; i<mNumParticles; i++)
		{
			fHistPxSumVsPx[i]->Fill(CoinIt->GetParticle(i).Mom().X(), CoinIt->GetMomentumSum().X());
			fHistPySumVsPy[i]->Fill(CoinIt->GetParticle(i).Mom().Y(), CoinIt->GetMomentumSum().Y());
			fHistPzSumVsPz[i]->Fill(CoinIt->GetParticle(i).Mom().Z(), CoinIt->GetMomentumSum().Z());
		}
	}
}

