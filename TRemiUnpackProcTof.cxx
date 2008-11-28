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
	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//
	
	TString fieldname, basename="unp_", hname, htitle, folder, basefolder = "Unpack", parname;
	
	basename = basename + particle + "_";
	
	fieldname = basename + "shortname";
	mShortName = UnpackConf->read (fieldname.Data(), TString(particle(0, 3)));
	fieldname = basename + "longname";
	mLongName = UnpackConf->read (fieldname.Data(), particle);
	
	fieldname = "num_"; fieldname += particle;
	mNumHits = UnpackConf->read (fieldname.Data(), 1);
	fieldname = basename + "tdc_mcp";
	mTdcChanMCP = UnpackConf->read (fieldname.Data(), 0);
	mTdcBins2ns = UnpackConf->read ("unp_tdc_bin2ns", 1.);
	
	fieldname = basename + "hist_tof_min";
	Double_t hist_tof_min = UnpackConf->read (fieldname.Data(), 0.);
	fieldname = basename + "hist_tof_max";
	Double_t hist_tof_max = UnpackConf->read (fieldname.Data(), 1000.);
	fieldname = basename + "hist_tof_bins";
	Int_t hist_tof_bins = UnpackConf->read (fieldname.Data(), 1000);
	
	//-------------------//
	// Create Parameters //
	//-------------------//
	parname = "Par "; parname = parname + mShortName + " tof";
	fParaTof = MakeParameter<TRemiTofParameter>(parname, basefolder);
	
	//-------------------//
	// Create histograms //
	//-------------------//
	fTof = vector<TH1I*> (mNumHits);
	for (Long_t i=0; i<mNumHits; i++)
	{
		folder = basefolder + "/" + mShortName + (i+1);
		hname = "Tof"; hname = hname + mShortName + (i+1);
		htitle = mLongName + " time-of-flight " + (i+1);
		fTof[i] = MakeH1<TH1I> (hname, htitle, hist_tof_bins, hist_tof_min, hist_tof_max, folder, "[ns]");
	}
	
}

/**
 * \brief Destructor
 */
TRemiUnpackProcTof::~TRemiUnpackProcTof()
{
}

/**
 * \brief calculate Tofs of current event
 */
void TRemiUnpackProcTof::CalculateTof()
{
	for (Int_t i=0; i<mNumHits; i++)
 	{
 		mTof[i] = mTdcBins2ns * (Float_t)(fRawData->TDC[mTdcChanMCP][i] - fRawData->PulserTime) - fParame->to;
 		fTof[i]->Fill(mTof[i]);
 		b_te[i] = fcon_te[i]->Test(Tofe[i]);
 	}

}

/**
 * \brief return Tofs of current event
 */
vector<Double_t> TRemiUnpackProcTof::GetTof() const
{
	return mTof;
}

ClassImp(TRemiUnpackProcTof);
