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
	TString fieldname, basename="unp_", hname, htitle, folder, basefolder = "Unpack", cname, ctitle;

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
	mTdcBins2ns = UnpackConf->read ("unp_tdc_bin2ns", 1.);
	TString parname_global = UnpackConf->read<std::string> ("unp_parname_global", "Par unpack global");
	TString condname_tstart = UnpackConf->read<std::string> ("unp_condname_tdc", "c_tstart");
	
	fieldname = basename + "hist_tof_min";
	Double_t hist_tof_min = UnpackConf->read (fieldname.Data(), 0.);
	fieldname = basename + "hist_tof_max";
	Double_t hist_tof_max = UnpackConf->read (fieldname.Data(), 1000.);
	fieldname = basename + "hist_tof_bins";
	Int_t hist_tof_bins = UnpackConf->read (fieldname.Data(), 1000);
	
	mUseCoinc = UnpackConf->read ("unp_ions_coincidence", false);
	mIonCoinc=0;
	if(particle=="ions" && mUseCoinc) mIonCoinc = 1;
	
	//-------------------//
	// Create Parameters //
	//-------------------//
	fParaGlobal = MakeParam<TRemiUnpackParameter> (parname_global, basefolder); // This parameter should usually already be created by TRemiUnpackProc. In this case, no new parameter will be created, but the existing parameter will be taken from the analysis thread
	
	
	//-------------------//
	// Create histograms //
	//-------------------//
	fTof = std::vector<TH1I*> (mNumHits);
	for (Long_t i=0; i<mNumHits; i++)
	{
		folder = basefolder + "/" + mShortName + (i+1);
		hname = "Tof_" + mShortName + (i+1);
		htitle = mLongName + " time-of-flight " + (i+1);
		fTof[i] = MakeH1<TH1I> (hname, htitle, hist_tof_bins, hist_tof_min, hist_tof_max, folder, "[ns]");
		
	}
	
	
	//-------------------//
	// Create conditions //
	//-------------------//
	folder = basefolder + "/TDC";
	fcon_tstart= MakeWinCon(condname_tstart, "Condition for good TDC channel contents", 0, 2200000, "Tdc_0_1", folder); // takes the tstart condition formerly created in TRemiUnpackProc or creates a new condition if it is not existing
	
	// Conditions for the particles' times-of-flight
	fcon_Tof = std::vector <TGo4WinCond*> (mNumHits);
	if(mIonCoinc)
		fcon_Tof_red = std::vector <TGo4WinCond*> (mNumHits);
	for (Long_t i=0; i<mNumHits; i++)
	{
		folder = basefolder + "/" + mShortName + "/" + (i+1);
		cname = "c_Tof_"; cname = cname + mShortName + (i+1);
		ctitle = mLongName + " Time-of-flight condition " + (i+1);
		hname = "Tof_" + mShortName + (i+1);
		fcon_Tof[i] = MakeWinCon(cname, ctitle, 0, 200, hname, folder);
		if(mIonCoinc)
		{ //NOTE: this conditions is utilized for ion coincidences to remove particle
			// of a broader TOF condition
			cname += "_red";
			ctitle = mLongName + " Time-of-flight condition reduction " + (i+1);
			fcon_Tof_red[i] = MakeWinCon(cname, ctitle, 0, 200, hname, folder);
		}
	}
	
	//-----------------------//
	// Create member std::vectors //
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
	
	for (Int_t i=0; i<mNumHits; i++)
	{
		if (fcon_tstart->Test(fRawData->TDC[mTdcChanMCP][i]))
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
	for (Int_t i=0; i<mNumHits; i++)
	{
		if(mIonCoinc)
		{	// XOR of two ion TOF conditions
		mFlagTof[i] = ( (fcon_Tof[i]->Test(mTof[i]) && !(fcon_Tof_red[i]->Test(mTof[i]))) || (!(fcon_Tof[i]->Test(mTof[i])) && (fcon_Tof_red[i]->Test(mTof[i]))) );
		}else{
			mFlagTof[i] = fcon_Tof[i]->Test(mTof[i]);
		}
	}
}

/**
 * \brief Fill time-of-flight histograms
 */
void TRemiUnpackProcTof::FillTofHistograms()
{
	for (Int_t i=0; i<mNumHits; i++)
		fTof[i]->Fill(mTof[i]);
}

/**
 * \brief returns Tofs of current event
 */
std::vector<Double_t> TRemiUnpackProcTof::GetTof() const
{
	return mTof;
}

/**
 * \brief returns the vector of boolean values for the Time-of-flight condition flags
 */
std::vector<Bool_t> TRemiUnpackProcTof::GetCondTof() const
{
	return mFlagTof;
}

/**
 * \brief Set the internal vector of time-of-flight values to a new value
 */
void TRemiUnpackProcTof::SetTof(std::vector<Double_t> tof)
{
	mTof = tof;
}


ClassImp(TRemiUnpackProcTof);
