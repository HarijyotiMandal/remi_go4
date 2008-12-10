#include "TRemiUnpackProcTof.h"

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
	
	fieldname = basename + "use_tac";
	mUseTAC = UnpackConf->read (fieldname.Data(), false);
	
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
	
	Double_t hist_tac_min, hist_tac_max; Int_t hist_tac_bins;
	if (mUseTAC) 
	{
		fieldname = basename + "adc_tac";
		mAdcChanTac = UnpackConf->read (fieldname.Data(), 1);
		
		fieldname = basename + "hist_tac_min";
		hist_tac_min = UnpackConf->read(fieldname.Data(), 0.);
		fieldname = basename + "hist_tac_max";
		hist_tac_max = UnpackConf->read(fieldname.Data(), 10000.);
		fieldname = basename + "hist_tac_bins";
		hist_tac_bins = UnpackConf->read(fieldname.Data(), 1000);
	}
	
	//-------------------//
	// Create Parameters //
	//-------------------//
	fParaGlobal = MakeParameter<TRemiUnpackParameter> (parname_global, basefolder); // This parameter should usually already be created by TRemiUnpackProc. In this case, no new parameter will be created, but the existing parameter will be taken from the analysis thread
	
	if (mUseTAC)
	{
		TString parname = "Par " + mShortName + " TAC";
		folder = basefolder + "/ " + mShortName;
		fParaTac = MakeParameter<TRemiTacParameter> (parname, folder);
	}
	
	//-------------------//
	// Create histograms //
	//-------------------//
	fTof = vector<TH1I*> (mNumHits);
	if (mUseTAC)
		fTof_TAC = vector<TH2I*> (mNumHits);
	for (Long_t i=0; i<mNumHits; i++)
	{
		folder = basefolder + "/" + mShortName + (i+1);
		hname = "Tof_" + mShortName + (i+1);
		htitle = mLongName + " time-of-flight " + (i+1);
		fTof[i] = MakeH1<TH1I> (hname, htitle, hist_tof_bins, hist_tof_min, hist_tof_max, folder, "[ns]");
		
		if (mUseTAC)
		{
			hname = "Tof_TAC_" + mShortName + (i+1);
			htitle = "Tof vs. TAC " + mLongName + " " + (i+1);
			fTof_TAC[i] = MakeH2<TH2I> (hname, htitle, hist_tac_bins, hist_tac_min, hist_tac_max, hist_tac_bins, hist_tac_min, hist_tac_max, folder, "TAC value (scaled)", "Tof - offsetTAC");
		}
	}
	
	
	//-------------------//
	// Create conditions //
	//-------------------//
	folder = basefolder + "/TDC";
	fcon_tstart= MakeWinCond(condname_tstart, "Condition for good TDC channel contents", 0, 2200000, "Tdc_0_1", folder); // takes the tstart condition formerly created in TRemiUnpackProc or creates a new condition if it is not existing
	
	// Conditions for the particles' times-of-flight
	fcon_Tof = vector <TGo4WinCond*> (mNumHits);
	folder = basefolder + "/" + mShortName;
	for (Long_t i=0; i<mNumHits; i++)
	{
		cname = "c_Tof_"; cname = cname + mShortName + (i+1);
		ctitle = mLongName + " Time-of-flight condition " + (i+1);
		hname = "Tof_" + mShortName + (i+1);
		fcon_Tof[i] = MakeWinCond(cname, ctitle, 0, 200, hname, folder);
	}
	
	//-----------------------//
	// Create member vectors //
	//-----------------------//
	mTof = vector<Double_t>(mNumHits);
	mFlagTof = vector<Bool_t>(mNumHits);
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
	for (Int_t i=0; i<mNumHits; i++)
	{
		if (fcon_tstart->Test(fRawData->TDC[mTdcChanMCP][i]))
		{
			mTof[i] = mTdcBins2ns * static_cast<Float_t>(fRawData->TDC[mTdcChanMCP][i] - fRawData->PulserTime) - fParaGlobal->to;
			fTof[i]->Fill(mTof[i]);
			mFlagTof[i] = fcon_Tof[i]->Test(mTof[i]);
		}
		else
		{
			mTof[i] = 0;
			mFlagTof[i] = kFALSE; 
		}
	}

}

/**
 * \brief returns Tofs of current event
 */
vector<Double_t> TRemiUnpackProcTof::GetTof() const
{
	return mTof;
}

/**
 * \brief returns a single Tof
 */
Double_t TRemiUnpackProcTof::GetTof(Int_t index) const
{
	if (index < mNumHits)
		return mTof[index];
	else
		return 0;
}

/**
 * \brief returns a single boolean value if the targeted time-of-flight is in its desired range
 */
Bool_t TRemiUnpackProcTof::GetFlagTof(Int_t index) const
{
	if (index < mNumHits)
		return mFlagTof[index];
	else
		return 0;
}
		


ClassImp(TRemiUnpackProcTof);
