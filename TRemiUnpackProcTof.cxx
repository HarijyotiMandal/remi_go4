//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		Base class for time-of-flight retrieval of a hit. This is the base class for position calculation
//----------------------------------------------------------------

#include "TRemiUnpackProcTof.h"

#include "TRandom3.h"

/**
 * \brief Default constructor. Not to be used!
 * 
 * Is used by objects of derived classes
 */
TRemiUnpackProcTof::TRemiUnpackProcTof()
{
}

/**
 * \brief Constructor to build a object of this class using configuration file
 */
TRemiUnpackProcTof::TRemiUnpackProcTof(ConfigFile* UnpackConf, TString particle)
{
        TString fieldname, basename="unp_", hname, htitle, folder, basefolder = "Unpack", cname, ctitle, paraname;

	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//
	
	basename = basename + particle + "_";
	
	fieldname = basename + "shortname";
	mShortName = UnpackConf->read (fieldname.Data(), TString(particle(0, 3)));
	fieldname = basename + "longname";
	mLongName = UnpackConf->read<std::string> (fieldname.Data(), particle.Data());
	
	fieldname = "num_"; fieldname += particle;
	mNumHits = UnpackConf->read (fieldname.Data(), 1);
	fieldname = basename + "tdc_mcp";
	mTdcChanMCP = UnpackConf->read (fieldname.Data(), 0);
	fieldname = basename + "use_dump_multi_hits";
	mDumpMultiHits = UnpackConf->read (fieldname.Data(), false);
	mTdcBins2ns = UnpackConf->read ("unp_tdc_bin2ns", 1.);
	TString parname_global = UnpackConf->read<std::string> ("unp_parname_global", "Par unpack global");
	TString condname_tstart = UnpackConf->read<std::string> ("unp_condname_tdc", "c_tstart");
	
	fieldname = basename + "hist_tof_min";
	Double_t hist_tof_min = UnpackConf->read (fieldname.Data(), 0.);
	fieldname = basename + "hist_tof_max";
	Double_t hist_tof_max = UnpackConf->read (fieldname.Data(), 1000.);
	fieldname = basename + "hist_tof_bins";
	Int_t hist_tof_bins = UnpackConf->read (fieldname.Data(), 1000);
	
// sperl 17.12.2010
	fieldname = basename + "hist_zoom_tof_half_range";
	Double_t hist_zoom_tof_min = -1*UnpackConf->read (fieldname.Data(), 0.);
	Double_t hist_zoom_tof_max = UnpackConf->read (fieldname.Data(), 1000.);
	fieldname = basename + "hist_zoom_tof_bins";
	Int_t hist_zoom_tof_bins = UnpackConf->read (fieldname.Data(), 1000);
// sperl 17.12.2010
	
	//-------------------//
	// Create Parameters //
	//-------------------//
	fParaGlobal = MakeParam<TRemiUnpackParameter> (parname_global, basefolder); // This parameter should usually already be created by TRemiUnpackProc. In this case, no new parameter will be created, but the existing parameter will be taken from the analysis thread

	folder = basefolder + "/" + mShortName;
	paraname = "Par "; paraname = paraname + mShortName + " tof related";
	fParaTofRel = MakeParam<TRemiTofRelatedParameter>(paraname, folder);	
	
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

// sperl 17.12.2010
	fZoomTof = std::vector<TH1I*> (mNumHits);
	for (ULong_t i=0; i<mNumHits; i++)
	{
		folder = basefolder + "/" + mShortName + (i+1);
		hname = "ZoomTof_" + mShortName + (i+1);
		htitle = mLongName + " zoomed time-of-flight " + (i+1);
		fZoomTof[i] = MakeH1<TH1I> (hname, htitle, hist_zoom_tof_bins, hist_zoom_tof_min, hist_zoom_tof_max, folder, "[ns]");	
	}
// sperl 17.12.2010

// 	folder = basefolder + "/" + mShortName;
// 	paraname = "Par "; paraname = paraname + mShortName + " delayline";
// 	fParaTofRel = MakeParam<TRemiTofRelatedParameter>(paraname, folder);

	
	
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
	
	//-----------------------//
	// Create member vectors //
	//-----------------------//
	mTof = std::vector<Double_t>(mNumHits);
	mFlagTof = std::vector<Bool_t>(mNumHits);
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
void TRemiUnpackProcTof::SetInput(TRemiExtracted *Input)
{
	fRawData = Input;
}

/**
 * \brief calculate Tofs of current event
 */
void TRemiUnpackProcTof::CalculateTof()
{
	TRandom3 random(0);
	
	
	//test if more ions are detected than expected, if yes, throw away the event (all tofs at -1)!!!
	Float_t hit_time = -1;
	if (mDumpMultiHits)
	{
	  hit_time = (static_cast<Float_t>(fRawData->TDC[mTdcChanMCP][mNumHits] - fRawData->PulserTime));
	}
	
	for (UInt_t i=0; i<mNumHits; i++)
	{		
		if (hit_time < 0. && fcon_tstart->Test(fRawData->TDC[mTdcChanMCP][i]) && fcon_tstart->Test(fRawData->PulserTime))
		{
			mTof[i] = mTdcBins2ns * (static_cast<Float_t>(fRawData->TDC[mTdcChanMCP][i] - fRawData->PulserTime) +  static_cast<Float_t>(random.Rndm()) - 0.5) - fParaGlobal->to;
		}
		else
			mTof[i] = -1;		
	}

}

/**
 * \brief Test time-of-flight window conditions
 */
void TRemiUnpackProcTof::TestTofCond()
{
	for (UInt_t i=0; i<mNumHits; i++)
		mFlagTof[i] = fcon_Tof[i]->Test(mTof[i]);
}

/**
 * \brief Fill time-of-flight histograms
 */
void TRemiUnpackProcTof::FillTofHistograms()
{
	for (UInt_t i=0; i<mNumHits; i++)
	{
		fTof[i]->Fill(mTof[i]);
// sperl 17.12.2010
		fZoomTof[i]->Fill(mTof[i] - fParaTofRel->tof_center[i]);
// sperl 17.12.2010: 
	}
}



/**
 * \brief returns Tofs of current event
 */
void TRemiUnpackProcTof::GetTof(std::vector<Double_t> &Tof) const
{
	for (UInt_t i=0; i<mNumHits; i++)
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


ClassImp(TRemiUnpackProcTof);
