#include "TRemiUnpackProcHexAnode.h"

/**
 * \brief Default constructor. Not to be used!
 */
TRemiUnpackProcHexAnode::TRemiUnpackProcHexAnode()
{
}

/**
 * \brief Constructor to directly build an object of this class using configuration file
 */
TRemiUnpackProcHexAnode::TRemiUnpackProcHexAnode(ConfigFile* UnpackConf, TString particle) : TRemiUnpackProcPos(UnpackConf, particle)
{
	TString fieldname, basename="unp_", hname, htitle, folder, basefolder = "Unpack", cname, ctitle, paraname, hxtitle, hytitle;
	
	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//
	
	basename = basename + particle + "_";
	
	fieldname = basename + "ulabel";
	mUlabel = UnpackConf->read<TString>(fieldname.Data(), "u");
	fieldname = basename + "vlabel";
	mVlabel = UnpackConf->read<TString>(fieldname.Data(), "v");
	fieldname = basename + "wlabel";
	mWlabel = UnpackConf->read<TString>(fieldname.Data(), "w");
	
	fieldname = basename + "hist_xy_min";
	Double_t hist_xy_min = UnpackConf->read (fieldname.Data(), -50);
	fieldname = basename + "hist_xy_max";
	Double_t hist_xy_max = UnpackConf->read (fieldname.Data(), 50);
	fieldname = basename + "hist_xy_bins";
	Int_t hist_xy_bins = UnpackConf->read (fieldname.Data(), 200);
	
	fieldname = basename + "hist_tsum_min";
	Double_t hist_tsum_min = UnpackConf->read (fieldname.Data(), 0.);
	fieldname = basename + "hist_tsum_max";
	Double_t hist_tsum_max = UnpackConf->read (fieldname.Data(), 20000.);
	fieldname = basename + "hist_tsum_bins";
	Int_t hist_tsum_bins = UnpackConf->read (fieldname.Data(), 5000);
	
	//-----------------//
	// Make Parameters //
	//-----------------//
	paraname = "Par "; paraname = paraname + mShortName + " pos";
	fParaPos = MakeParameter<TRemiHexAnodeParameter>(paraname, basefolder);
	
	//-------------------//
	// Create histograms //
	//-------------------//
	fTsum_u = vector<TH1I*> (mNumHits);
	fTsum_v = vector<TH1I*> (mNumHits);
	fTsum_w = vector<TH1I*> (mNumHits);
	fUwire = vector<TH1I*> (mNumHits);
	fVwire = vector<TH1I*> (mNumHits);
	fWwire = vector<TH1I*> (mNumHits);
	fXY_uv = vector<TH2I*> (mNumHits);
	fXY_uw = vector<TH2I*> (mNumHits);
	fXY_vw = vector<TH2I*> (mNumHits);
	fPattern = vector<TH1I*> (mNumHits);
	for (Long_t i=0; i<mNumHits; i++)
	{
		folder = basefolder + "/" + mShortName + (i+1) + "/" + mUlabel + mVlabel + mWlabel;
		
		hname = "XY_"; hname += mUlabel + mVlabel + (i+1);
		htitle = mLongName + " position from " + mUlabel + mVlabel + " layer hit " + (i+1);
		fXY_uv[i] = MakeH2<TH2I> (hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]", "Y [mm]");
		
		hname = "XY_"; hname += mUlabel + mWlabel + (i+1);
		htitle = mLongName + " position from " + mUlabel + mWlabel + " layer hit " + (i+1);
		fXY_uw[i] = MakeH2<TH2I> (hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]", "Y [mm]");

		hname = "XY_"; hname += mVlabel + mWlabel + (i+1);
		htitle = mLongName + " position from " + mVlabel + mWlabel + " layer hit " + (i+1);
		fXY_vw[i] = MakeH2<TH2I> (hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]", "Y [mm]");

		hname = mUlabel + (i+1);
		htitle = mUlabel + " wire hit " + (i+1);
		fUwire[i] = MakeH1<TH1I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, folder);
		
		hname = mVlabel + (i+1);
		htitle = mVlabel + " wire hit " + (i+1);
		fVwire[i] = MakeH1<TH1I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, folder);
		
		hname = mWlabel + (i+1);
		htitle = mWlabel + " wire hit " + (i+1);
		fWwire[i] = MakeH1<TH1I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, folder);
		
		hname = "Tsum_"; hname += mUlabel + (i+1);
		htitle = "Time sum "; htitle = htitle + mUlabel + " wire hit " + (i+1);
		fTsum_u[i] = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder);
	
		hname = "Tsum_"; hname += mVlabel + (i+1);
		htitle = "Time sum "; htitle = htitle + mVlabel + " wire hit " + (i+1);
		fTsum_v[i] = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder);
	
		hname = "Tsum_"; hname += mWlabel + (i+1);
		htitle = "Time sum "; htitle = htitle + mWlabel + " wire hit " + (i+1);
		fTsum_w[i] = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder);
		
		hname = "Pat_"; hname = hname + mShortName + (i+1);
		htitle = "Pattern "; htitle = htitle + mLongName + " hit " + (i+1);
		fPattern[i] = MakeH1<TH1I> (hname, htitle, 64, 0, 64, folder);
	}
	
	folder = basefolder + "/" + mShortName + "_check";
	hname = "Y" + mUlabel + mVlabel + "_Y" + mUlabel + mWlabel;
	hxtitle = "y(" + mUlabel + mVlabel + ") - y(" + mUlabel + mWlabel + ")";
	hytitle = "y(" + mUlabel + mWlabel + ")";
	htitle = hytitle + " vs. " + hxtitle;
	fYuv_yuw = MakeH2<TH2I>(hname, htitle, hist_xy_bins/5, hist_xy_min/10, hist_xy_max/10, hist_xy_bins, hist_xy_min, hist_xy_max, folder, hxtitle, hytitle);
	
	folder = basefolder + "/" + mShortName + "_check";
	hname = "Y" + mVlabel + mWlabel + "_Y" + mUlabel + mVlabel;
	hxtitle = "y(" + mVlabel + mWlabel + ") - y(" + mUlabel + mVlabel + ")";
	hytitle = "y(" + mUlabel + mVlabel + ")";
	htitle = hytitle + " vs. " + hxtitle;
	fYvw_yuv = MakeH2<TH2I>(hname, htitle, hist_xy_bins/5, hist_xy_min/10, hist_xy_max/10, hist_xy_bins, hist_xy_min, hist_xy_max, folder, hxtitle, hytitle);
	
	folder = basefolder + "/" + mShortName + "_check";
	hname = "Y" + mUlabel + mWlabel + "_Y" + mVlabel + mWlabel;
	hxtitle = "y(" + mUlabel + mWlabel + ") - y(" + mVlabel + mWlabel + ")";
	hytitle = "y(" + mVlabel + mWlabel + ")";
	htitle = hytitle + " vs. " + hxtitle;
	fYuw_yvw = MakeH2<TH2I>(hname, htitle, hist_xy_bins/5, hist_xy_min/10, hist_xy_max/10, hist_xy_bins, hist_xy_min, hist_xy_max, folder, hxtitle, hytitle);
	
	//

}

/**
 * \brief Destructor
 */
TRemiUnpackProcHexAnode::~TRemiUnpackProcHexAnode()
{
}

/**
 * \brief calculate positions of current event
 * 
 */
void TRemiUnpackProcHexAnode::CalculatePosition()
{
}


