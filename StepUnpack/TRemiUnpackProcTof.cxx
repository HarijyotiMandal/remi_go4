//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		Base class for time-of-flight retrieval of a hit. This is the base class for position calculation
//----------------------------------------------------------------

#include "TRemiUnpackProcTof.h"

/**
 * \brief Default constructor. Not to be used!
 * 
 * Is used by objects of derived classes
 */
TRemiUnpackProcTof::TRemiUnpackProcTof()
	: fRandom(0)
{
}

/**
 * \brief Constructor to build a object of this class using configuration file
 */
TRemiUnpackProcTof::TRemiUnpackProcTof(ConfigFile * UnpackConf, TString particle) : 
	TRemiIncludeFunctions(UnpackConf),
	fRandom(0)
{
	TString fieldname, basename="unp_", hname, htitle, folder, basefolder = "Unpack", cname, ctitle;

	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//
	
	fieldname = basename + "use_pulser";
	mUsePulser = fConfigFile->read (fieldname.Data(), true);
	
	fieldname = basename + "use_delay";
	mUseDelay = fConfigFile->read (fieldname.Data(), false);
	fieldname = basename + "hist_delay_min";
	Double_t hist_delay_min = fConfigFile->read (fieldname.Data(), 0.);
	fieldname = basename + "hist_delay_max";
	Double_t hist_delay_max = fConfigFile->read (fieldname.Data(), 100.);
	fieldname = basename + "hist_delay_bins";
	Int_t hist_delay_bins = fConfigFile->read (fieldname.Data(), 100);
	
	basename = basename + particle + "_";
	
	fieldname = basename + "shortname";
	mShortName = fConfigFile->read (fieldname.Data(), TString(particle(0, 3)));
	fieldname = basename + "longname";
	mLongName = fConfigFile->read<std::string> (fieldname.Data(), particle.Data());
	
	fieldname = "num_" + particle;
	mNumHits = fConfigFile->read (fieldname.Data(), 1);
	fieldname = "num_" + particle + "_all";
	mNumHitsAll = fConfigFile->read (fieldname.Data(), 0);
	mNumHitsMax = (mNumHits > mNumHitsAll) ? mNumHits : mNumHitsAll;
	
	fieldname = basename + "use_all";
	mUseAll = fConfigFile->read (fieldname.Data(), false);
	fieldname = basename + "tdc_mcp";
	mTdcChanMCP = fConfigFile->read (fieldname.Data(), 0);
	mTdcBins2ns = fConfigFile->read ("unp_tdc_bin2ns", 1.);
	TString parname_global = fConfigFile->read<std::string> ("unp_parname_global", "Par unpack global");
	TString condname_tstart = fConfigFile->read<std::string> ("unp_condname_tdc", "c_tstart");
	
	fieldname = basename + "hist_tof_min";
	Double_t hist_tof_min = fConfigFile->read (fieldname.Data(), 0.);
	fieldname = basename + "hist_tof_max";
	Double_t hist_tof_max = fConfigFile->read (fieldname.Data(), 1000.);
	fieldname = basename + "hist_tof_bins";
	Int_t hist_tof_bins = fConfigFile->read (fieldname.Data(), 1000);
	
	
	//-------------------//
	// Create Parameters //
	//-------------------//
	fParaGlobal = MakeParam<TRemiUnpackParameter> (parname_global, basefolder); // This parameter should usually already be created by TRemiUnpackProc. In this case, no new parameter will be created, but the existing parameter will be taken from the analysis thread
	
	
	//-------------------//
	// Create histograms //
	//-------------------//
	fTof = std::vector<TH1I*> (mNumHits);
	for (ULong_t i=0; i<mNumHits; i++)
	{
		folder = basefolder + "/" + mShortName + (i+1);
		hname = "Tof_" + mShortName + (i+1);
		htitle = mLongName + " time-of-flight " + (i+1);
		fTof[i] = MakeH1<TH1I> (hname, htitle, hist_tof_bins, hist_tof_min, hist_tof_max, folder, "[ns]");
		
	}

	if (mUseAll)
	{
		folder = basefolder + "/" + mShortName + "_all";
		hname = "Tof_" + mShortName + "_all";
		htitle = mLongName + " time-of-flight all hits";
		fTofAll = MakeH1<TH1I> (hname, htitle, hist_tof_bins, hist_tof_min, hist_tof_max, folder, "[ns]");
	}
	
	if (mUseDelay)
	{
		if (mUseAll)
		{
			folder = basefolder + "/Delay";
			
			hname = "DelayTof_" + mShortName + "_all";
			htitle = "Delay vs. " + mLongName + "time-of-flight all hits";
			fDelayTofAll = MakeH2<TH2I>(hname, htitle, hist_tof_bins, hist_tof_min, hist_tof_max, hist_delay_bins, hist_delay_min, hist_delay_max, folder, "Tof [ns]", "Delay [fs]");
			
			hname = "Delay_ct_" + mShortName + "_all";
			htitle = "Delay with " + mLongName + " time-of-flight condition for all hits";
			fDelayCTofAll = MakeH1<TH1I>(hname, htitle, hist_delay_bins, hist_delay_min, hist_delay_max, folder, "Delay [fs]");
		}
	}

	
	//-------------------//
	// Create conditions //
	//-------------------//
	folder = basefolder + "/TDC";
	fcon_tstart= MakeWinCon(condname_tstart, "Condition for good TDC channel contents", 0, 2200000, "Tdc_0_1", folder); // takes the tstart condition formerly created in TRemiUnpackProc or creates a new condition if it is not existing
	
	// Conditions for the particles' times-of-flight
	fcon_Tof = std::vector <TGo4WinCond*> (mNumHits);
	for (ULong_t i=0; i<mNumHits; i++)
	{
		folder = basefolder + "/" + mShortName + "/" + (i+1);
		cname = "c_Tof_"; cname = cname + mShortName + (i+1);
		ctitle = mLongName + " Time-of-flight condition " + (i+1);
		hname = "Tof_" + mShortName + (i+1);
		fcon_Tof[i] = MakeWinCon(cname, ctitle, hist_tof_min, hist_tof_max, hname, folder);
	}
	
	if (mUseAll)
	{
		folder = basefolder + "/" + mShortName + "/all";
		cname = "c_Tof_" + mShortName + "_all";
		ctitle = mLongName + " Time-of-flight condition for all hits";
		hname = "Tof_" + mShortName + "_all";
		fcon_TofAll = MakeWinCon(cname, ctitle, hist_tof_min, hist_tof_max, hname, folder);
	}
	
	
	//-----------------------//
	// Create member vectors //
	//-----------------------//
	mTof = std::vector<Double_t>(mNumHitsMax);
	mFlagTof = std::vector<Bool_t>(mNumHits);
	mFlagTofAll = std::vector<Bool_t>(mNumHitsAll);
}

/**
 * \brief Destructor
 */
TRemiUnpackProcTof::~TRemiUnpackProcTof()
{
}

/**
 * \brief Set the pointer to the current input object
 */
void TRemiUnpackProcTof::SetInput(TRemiExtractEvent *Input)
{
	fRawData = Input;
	FillSingleVector(mVectorMcp, mTdcChanMCP);
	mNumTofHits = mVectorMcp.size();
}

/** 
 * \brief Set Delay value
 */
void TRemiUnpackProcTof::SetDelay(Float_t delay)
{
	mDelayValue = delay;
}


/**
 * \brief calculate Tofs of current event
 */
void TRemiUnpackProcTof::CalculateTof()
{
	for (UInt_t i=0; i < mNumTofHits; i++)
	{
		mTof[i] = CalculateSingleTof (fRawData->fiTDC[mTdcChanMCP][i]);
	}

}

/**
* \brief calculates single Tof in current event
*/
Double_t TRemiUnpackProcTof::CalculateSingleTof(Int_t McpTime)
{
	if (fcon_tstart->Test(McpTime))
	{
		if ( mUsePulser )
			if (fcon_tstart->Test(fRawData->fiPulserTime))
				return ( mTdcBins2ns * (static_cast<Double_t>(McpTime - fRawData->fiPulserTime) +  fRandom.Rndm()) - 0.5 - fParaGlobal->to );
			else
				return -1.;
		else 
			return ( mTdcBins2ns * (static_cast<Float_t>(McpTime) +  fRandom.Rndm()) - 0.5 - fParaGlobal->to );
	}
	else
		return -1.;
	
	
}


/**
 * \brief Test time-of-flight window conditions
 */
void TRemiUnpackProcTof::TestTofCond()
{
	for (UInt_t i=0; (i<mNumHits) && (i<mNumTofHits); i++)
		mFlagTof[i] = fcon_Tof[i]->Test(mTof[i]);
	if (mUseAll)
		for (UInt_t i=0; i<mNumTofHits; i++)
			mFlagTofAll[i] = fcon_TofAll->Test(mTof[i]);
}

/**
 * \brief Fill time-of-flight histograms
 */
void TRemiUnpackProcTof::FillTofHistograms()
{
	for (UInt_t i=0; (i<mNumHits) && (i<mNumTofHits); i++)
		fTof[i]->Fill(mTof[i]);
	if (mUseAll)
		for (UInt_t i=0; i<mNumTofHits; i++)
		{
			fTofAll->Fill(mTof[i]);
			if (mUseDelay)
			{
				fDelayTofAll->Fill(mTof[i], mDelayValue);
				if (mFlagTofAll[i])
					fDelayCTofAll->Fill(mDelayValue);
			}
		}
}

/**
 * \brief returns Tofs of current event
 */
void TRemiUnpackProcTof::GetTof(std::vector<Double_t> &Tof) const
{
	for (UInt_t i=0; i<mNumTofHits; i++)
	{
		if (i<Tof.size())
			Tof[i]=mTof[i];
		else
			Tof.push_back(mTof[i]);
	}
}

/**
 * \brief returns the vector of boolean values for the Time-of-flight condition flags
 */
void TRemiUnpackProcTof::GetCondTof(std::vector<Bool_t> &CondTof) const
{
	for (UInt_t i=0; i<mNumHits; i++)
	{
		if (i<CondTof.size())
			CondTof[i] = mFlagTof[i];
		else
			CondTof.push_back(mFlagTof[i]);
	}
}

/**
 * \brief Set the internal vector of time-of-flight values to a new value
 */
void TRemiUnpackProcTof::SetTof(std::vector<Double_t> tof)
{
	mTof = tof;
}

/**
* \brief Helper function to fill a single vector with TDC data
* \param Vector Reference to the vector to fill
* \param Chan Number of the respective TDC channel
*/
void TRemiUnpackProcTof::FillSingleVector(vector< Int_t >& Vector, Int_t Chan)
{
	Vector.resize(fRawData->fiTdcHits[Chan]);
	for (Int_t i=0; i<fRawData->fiTdcHits[Chan]; i++)
		Vector[i] = fRawData->fiTDC[Chan][i];
}


ClassImp(TRemiUnpackProcTof);
