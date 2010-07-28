#include "TRemiUnpackProcHexAnode.h"

#include "TRandom3.h"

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
	TString fieldname, basename="unp_", hname, htitle, folder, basefolder = "Unpack", cname, ctitle, paraname, hxtitle, hytitle, pname, ptitle;
	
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
	
	fieldname = basename + "tdc_u1";
	mTdcChanU1 = UnpackConf->read (fieldname.Data(), 1);
	fieldname = basename + "tdc_u2";
	mTdcChanU2 = UnpackConf->read (fieldname.Data(), 2);
	fieldname = basename + "tdc_v1";
	mTdcChanV1 = UnpackConf->read (fieldname.Data(), 3);
	fieldname = basename + "tdc_v2";
	mTdcChanV2 = UnpackConf->read (fieldname.Data(), 4);
	fieldname = basename + "tdc_w1";
	mTdcChanW1 = UnpackConf->read (fieldname.Data(), 5);
	fieldname = basename + "tdc_w2";
	mTdcChanW2 = UnpackConf->read (fieldname.Data(), 6);
	
	TString condname_tstart = UnpackConf->read<std::string> ("unp_condname_tdc", "c_tstart");
	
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
	
	fieldname = basename + "hist_tof_max";
	Double_t hist_tof_max = UnpackConf->read (fieldname.Data(), 1000.);
	fieldname = basename + "hist_tof_bins";
	Int_t hist_tof_bins = UnpackConf->read (fieldname.Data(), 1000);
	
	fieldname = basename + "use_reconstruct";
	mUseReconstruct = UnpackConf->read (fieldname.Data(), false);
	
	fieldname = basename + "use_scalef";
	mUseScalef = UnpackConf->read (fieldname.Data(), false);
	
	fieldname = basename + "use_timesum_correction";
	mUseTimesumCor = UnpackConf->read (fieldname.Data(), false);
	
	if (mUseScalef)
	{
		fieldname = basename + "scalef_min";
		mScalefMin = UnpackConf->read (fieldname.Data(), .9);
		fieldname = basename + "scalef_max";
		mScalefMax = UnpackConf->read (fieldname.Data(), 1.1);
		fieldname = basename + "scalef_stepsize";
		mScalefStepsize = UnpackConf->read (fieldname.Data(), .1);
		fieldname = basename + "scalef_minerror";
		mScalefMinerror = UnpackConf->read (fieldname.Data(), 1.);
	}

	
	//-----------------//
	// Make Parameters //
	//-----------------//
	folder = basefolder + "/" + mShortName;
	paraname = "Par "; paraname = paraname + mShortName + " hexanode";
	fParaPos = MakeParam<TRemiHexAnodeParameter>(paraname, folder);
	
	if (mUseReconstruct)
	{
		paraname = "Par " + mShortName + " reconstruct";
		fParaReconst = MakeParam<TRemiReconstructParameter>(paraname, folder);
	}
	
	//-------------------//
	// Create histograms //
	//-------------------//
	fTsum_u = std::vector<TH1I*> (mNumHits);
	fTsum_v = std::vector<TH1I*> (mNumHits);
	fTsum_w = std::vector<TH1I*> (mNumHits);
	fU_Tsum_u = std::vector<TH2I*> (mNumHits);
	fV_Tsum_v = std::vector<TH2I*> (mNumHits);
	fW_Tsum_w = std::vector<TH2I*> (mNumHits);
	fUwire = std::vector<TH1I*> (mNumHits);
	fVwire = std::vector<TH1I*> (mNumHits);
	fWwire = std::vector<TH1I*> (mNumHits);
	fXY_uv = std::vector<TH2I*> (mNumHits);
	fXY_uw = std::vector<TH2I*> (mNumHits);
	fXY_vw = std::vector<TH2I*> (mNumHits);
	fPattern = std::vector<TH1I*> (mNumHits);
	fDistancemaxPattern = std::vector<TH1I*> (mNumHits);
	if (mUseReconstruct)
	{
		fRecoSwapU = std::vector<TH1I*> (mNumHits);
		fRecoSwapV = std::vector<TH1I*> (mNumHits);
		fRecoSwapW = std::vector<TH1I*> (mNumHits);
		fRecoDelayU = std::vector<TH1I*> (mNumHits);
		fRecoDelayV = std::vector<TH1I*> (mNumHits);
		fRecoDelayW = std::vector<TH1I*> (mNumHits);
		fRecoMcp = std::vector<TH1I*> (mNumHits);
	}
	for (Long_t i=0; i<mNumHits; i++)
	{
		folder = basefolder + "/" + mShortName + (i+1) + "/" + mUlabel + mVlabel + mWlabel;
		
		// Histograms for position from each layer 
		hname = "XY_"; hname += mUlabel + mVlabel + (i+1);
		htitle = mLongName + " position from " + mUlabel + mVlabel + " layer hit " + (i+1);
		fXY_uv[i] = MakeH2<TH2I> (hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]", "Y [mm]");
		
		hname = "XY_"; hname += mUlabel + mWlabel + (i+1);
		htitle = mLongName + " position from " + mUlabel + mWlabel + " layer hit " + (i+1);
		fXY_uw[i] = MakeH2<TH2I> (hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]", "Y [mm]");

		hname = "XY_"; hname += mVlabel + mWlabel + (i+1);
		htitle = mLongName + " position from " + mVlabel + mWlabel + " layer hit " + (i+1);
		fXY_vw[i] = MakeH2<TH2I> (hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]", "Y [mm]");

		// Histogramm for the wire co-ordinates
		hname = mUlabel + (i+1);
		htitle = mUlabel + " wire hit " + (i+1);
		fUwire[i] = MakeH1<TH1I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "[mm]");
		
		hname = mVlabel + (i+1);
		htitle = mVlabel + " wire hit " + (i+1);
		fVwire[i] = MakeH1<TH1I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "[mm]");
		
		hname = mWlabel + (i+1);
		htitle = mWlabel + " wire hit " + (i+1);
		fWwire[i] = MakeH1<TH1I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "[mm]");
		
		// Raw data pattern spectrum
		hname = "Pat_"; hname = hname + mShortName + (i+1);
		htitle = "Pattern "; htitle = htitle + mLongName + " hit " + (i+1);
		fPattern[i] = MakeH1<TH1I> (hname, htitle, 64, 0, 64, folder);
		
		// Pattern spectrum for coordinate differences
		hname = "DistMaxPattern_" + mShortName + (i+1);
		htitle = "Which distances between different (x,y) coordinates are shorter than set maximum for " + mLongName + " " + (i+1);
		fDistancemaxPattern[i] = MakeH1<TH1I>(hname, htitle, 8, 0, 8, folder, "1: |Uv-Uw|, 2: |Uv-Vw|, 4: |Uw-Vw|");
		
		// Time-sum spectra
		folder = basefolder + "/" + mShortName + (i+1) + "/" + mUlabel + mVlabel + mWlabel + "/sum";
		hname = "Tsum_" + mUlabel + (i+1);
		htitle = "Time sum " + mUlabel + " wire hit " + (i+1);
		fTsum_u[i] = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder, "[TDC bins]");
	
		hname = "Tsum_" + mVlabel + (i+1);
		htitle = "Time sum " + mVlabel + " wire hit " + (i+1);
		fTsum_v[i] = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder, "[TDC bins]");
	
		hname = "Tsum_" + mWlabel + (i+1);
		htitle = "Time sum " + mWlabel + " wire hit " + (i+1);
		fTsum_w[i] = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder, "[TDC bins]");
		
		hname = "TsumCo_" + mUlabel + (i+1);
		htitle = "Time sum vs. coordinate " + mUlabel + " wire hit " + (i+1);
		hytitle = "Time sum " + mUlabel + " [TDC bins]";
		hxtitle = mUlabel + " [mm]";
		fU_Tsum_u[i] = MakeH2<TH2I> (hname, htitle, hist_xy_bins/2, hist_xy_min, hist_xy_max, hist_tsum_bins/4, hist_tsum_min, hist_tsum_max, folder, hxtitle, hytitle);
	
		hname = "TsumCo_" + mVlabel + (i+1);
		htitle = "Time sum vs. coordinate " + mVlabel + " wire hit " + (i+1);
		hytitle = "Time sum " + mVlabel + " [TDC bins]";
		hxtitle = mVlabel + " [mm]";
		fV_Tsum_v[i] = MakeH2<TH2I> (hname, htitle, hist_xy_bins/2, hist_xy_min, hist_xy_max, hist_tsum_bins/4, hist_tsum_min, hist_tsum_max, folder, hxtitle, hytitle);
	
		hname = "TsumCo_" + mWlabel + (i+1);
		htitle = "Time sum vs. coordinate " + mWlabel + " wire hit " + (i+1);
		hytitle = "Time sum " + mWlabel + " [TDC bins]";
		hxtitle = mWlabel + " [mm]";
		fW_Tsum_w[i] = MakeH2<TH2I> (hname, htitle, hist_xy_bins/2, hist_xy_min, hist_xy_max, hist_tsum_bins/4, hist_tsum_min, hist_tsum_max, folder, hxtitle, hytitle);
		
		if (mUseReconstruct)
		{
			// Reconstruction spectra
			folder = basefolder + "/" + mShortName + (i+1) + "/" + mUlabel + mVlabel + mWlabel + "/reco";
			hname = "RecoSwap_" + mUlabel + (i+1);
			htitle = "No. of swapped delayline signals " + mUlabel + " layer, hit " + (i+1);
			fRecoSwapU[i] = MakeH1<TH1I>(hname, htitle, 3, 0, 3, folder);
	
			hname = "RecoSwap_" + mVlabel + (i+1);
			htitle = "No. of swapped delayline signals " + mVlabel + " layer, hit " + (i+1);
			fRecoSwapV[i] = MakeH1<TH1I>(hname, htitle, 3, 0, 3, folder);
	
			hname = "RecoSwap_" + mWlabel + (i+1);
			htitle = "No. of swapped delayline signals " + mWlabel + " layer, hit " + (i+1);
			fRecoSwapW[i] = MakeH1<TH1I>(hname, htitle, 3, 0, 3, folder);
	
			folder = basefolder + "/" + mShortName + (i+1) + "/" + mUlabel + mVlabel + mWlabel + "/reco";
			hname = "RecoDel_" + mUlabel + (i+1);
			htitle = "Reconstructed delayline signals " + mUlabel + " layer, hit " + (i+1);
			fRecoDelayU[i] = MakeH1<TH1I>(hname, htitle, 3, -1, 2, folder, "-1: left side, 0: none, 1: right side");
	
			hname = "RecoDel_" + mVlabel + (i+1);
			htitle = "Reconstructed delayline signals " + mVlabel + " layer, hit " + (i+1);
			fRecoDelayV[i] = MakeH1<TH1I>(hname, htitle, 3, -1, 2, folder, "-1: left side, 0: none, 1: right side");
	
			hname = "RecoDel_" + mWlabel + (i+1);
			htitle = "Reconstructed delayline signals " + mWlabel + " layer, hit " + (i+1);
			fRecoDelayW[i] = MakeH1<TH1I>(hname, htitle, 3, -1, 2, folder, "-1: left side, 0: none, 1: right side");
	
			hname = "RecoMcp_" + mShortName + (i+1);
			htitle = "Reconstructed MCP signals " + mLongName + " hit " + (i+1);
			hxtitle = "0: none, 1: from " + mUlabel + ", 2: from " + mVlabel + ", 3: from " + mWlabel;
			fRecoMcp[i] = MakeH1<TH1I>(hname, htitle, 4, 0, 4, folder, hxtitle);
		}

	}
	
	if (mUseReconstruct)
	{
		folder = basefolder + "/" + mShortName + "1/" + mUlabel + mVlabel + mWlabel + "/reco";
		hname = "RecoSort_" + mShortName;
		htitle = "Swaps performed by bubble sort after reconstruction for " + mLongName;
		fRecoSortEvents = MakeH1<TH1I>(hname, htitle, (mNumHits*(mNumHits-1)/2+1), 0, (mNumHits*(mNumHits-1)/2+1), folder);
	}
	
	
	// Histograms for layer overlay check
	folder = basefolder + "/" + mShortName + "_check";
	
	hname = "Y" + mUlabel + mVlabel + "_Y" + mUlabel + mWlabel;
	hxtitle = "y(" + mUlabel + mVlabel + ") - y(" + mUlabel + mWlabel + ")";
	hytitle = "y(" + mUlabel + mWlabel + ")";
	htitle = hytitle + " vs. " + hxtitle;
	fYuv_yuw = MakeH2<TH2I>(hname, htitle, hist_xy_bins/2, hist_xy_min/10, hist_xy_max/10, hist_xy_bins, hist_xy_min, hist_xy_max, folder, hxtitle, hytitle);
	
	hname = "Y" + mVlabel + mWlabel + "_Y" + mUlabel + mVlabel;
	hxtitle = "y(" + mVlabel + mWlabel + ") - y(" + mUlabel + mVlabel + ")";
	hytitle = "y(" + mUlabel + mVlabel + ")";
	htitle = hytitle + " vs. " + hxtitle;
	fYvw_yuv = MakeH2<TH2I>(hname, htitle, hist_xy_bins/2, hist_xy_min/10, hist_xy_max/10, hist_xy_bins, hist_xy_min, hist_xy_max, folder, hxtitle, hytitle);
	
	hname = "Y" + mUlabel + mWlabel + "_Y" + mVlabel + mWlabel;
	hxtitle = "y(" + mUlabel + mWlabel + ") - y(" + mVlabel + mWlabel + ")";
	hytitle = "y(" + mVlabel + mWlabel + ")";
	htitle = hytitle + " vs. " + hxtitle;
	fYuw_yvw = MakeH2<TH2I>(hname, htitle, hist_xy_bins/2, hist_xy_min/10, hist_xy_max/10, hist_xy_bins, hist_xy_min, hist_xy_max, folder, hxtitle, hytitle);
	
	hname = "X" + mUlabel + mVlabel + "_X" + mUlabel + mWlabel;
	hxtitle = "x(" + mUlabel + mVlabel + ") - x(" + mUlabel + mWlabel + ")";
	hytitle = "x(" + mUlabel + mWlabel + ")";
	htitle = hytitle + " vs. " + hxtitle;
	fXuv_xuw = MakeH2<TH2I>(hname, htitle, hist_xy_bins/2, hist_xy_min/10, hist_xy_max/10, hist_xy_bins, hist_xy_min, hist_xy_max, folder, hxtitle, hytitle);
	
	hname = "X" + mVlabel + mWlabel + "_X" + mUlabel + mVlabel;
	hxtitle = "x(" + mVlabel + mWlabel + ") - x(" + mUlabel + mVlabel + ")";
	hytitle = "x(" + mUlabel + mVlabel + ")";
	htitle = hytitle + " vs. " + hxtitle;
	fXvw_xuv = MakeH2<TH2I>(hname, htitle, hist_xy_bins/2, hist_xy_min/10, hist_xy_max/10, hist_xy_bins, hist_xy_min, hist_xy_max, folder, hxtitle, hytitle);
	
	hname = "X" + mUlabel + mWlabel + "_X" + mVlabel + mWlabel;
	hxtitle = "x(" + mUlabel + mWlabel + ") - x(" + mVlabel + mWlabel + ")";
	hytitle = "x(" + mVlabel + mWlabel + ")";
	htitle = hytitle + " vs. " + hxtitle;
	fXuw_xvw = MakeH2<TH2I>(hname, htitle, hist_xy_bins/2, hist_xy_min/10, hist_xy_max/10, hist_xy_bins, hist_xy_min, hist_xy_max, folder, hxtitle, hytitle);
	
	
	if (mUseScalef)
	{
		hname = "Scalef_" + mShortName;
		htitle = "Find best hex anode scalefactors for " + mLongName + ", " + mUlabel + " factor set to 1";
		hxtitle = mVlabel + " scale factor";
		hytitle = mWlabel + " scale factor";
		Int_t bins = static_cast<Int_t> ( (mScalefMax - mScalefMin) / mScalefStepsize );
		fScalefactors = MakeH2<TH2I> (hname, htitle, bins, mScalefMin, mScalefMax, bins, mScalefMin, mScalefMax, folder, hxtitle, hytitle);
	}
	
	// Histograms to check for lost events
	if (mNumHits>1)
	{
		folder = basefolder + "/" + mShortName + "_check/lost";
		fDuDt = std::vector<TH2I*> (mNumHits-1);
		fDvDt = std::vector<TH2I*> (mNumHits-1);
		fDwDt = std::vector<TH2I*> (mNumHits-1);
		for (Long_t i=0; i<mNumHits-1; i++)
		{
			hname = "DuDt_" + mShortName + (i+1) + (i+2);
			htitle = mUlabel + " coordinate difference vs. ToF difference " + mLongName + " " + (i+1) + " and " + (i+2);
			hxtitle = "ToF " + mShortName + (i+2) + " - ToF " + mShortName + (i+1) + " [ns]";
			hytitle = mUlabel + " " + mShortName + (i+2) + " - " + mUlabel + " " + mShortName + (i+1) + " [mm]";
			fDuDt[i] = MakeH2<TH2I> (hname, htitle, hist_tof_bins/2, 0, hist_tof_max, hist_xy_bins, 2*hist_xy_min, 2*hist_xy_max, folder, hxtitle, hytitle);
			
			hname = "DvDt_" + mShortName + (i+1) + (i+2);
			htitle = mVlabel + " coordinate difference vs. ToF difference " + mLongName + " " + (i+1) + " and " + (i+2);
			hxtitle = "ToF " + mShortName + (i+2) + " - ToF " + mShortName + (i+1) + " [ns]";
			hytitle = mVlabel + " " + mShortName + (i+2) + " - " + mVlabel + " " + mShortName + (i+1) + " [mm]";
			fDvDt[i] = MakeH2<TH2I> (hname, htitle, hist_tof_bins/2, 0, hist_tof_max, hist_xy_bins, 2*hist_xy_min, 2*hist_xy_max, folder, hxtitle, hytitle);
			
			hname = "DwDt_" + mShortName + (i+1) + (i+2);
			htitle = mWlabel + " coordinate difference vs. ToF difference " + mLongName + " " + (i+1) + " and " + (i+2);
			hxtitle = "ToF " + mShortName + (i+2) + " - ToF " + mShortName + (i+1) + " [ns]";
			hytitle = mWlabel + " " + mShortName + (i+2) + " - " + mWlabel + " " + mShortName + (i+1) + " [mm]";
			fDwDt[i] = MakeH2<TH2I> (hname, htitle, hist_tof_bins/2, 0, hist_tof_max, hist_xy_bins, 2*hist_xy_min, 2*hist_xy_max, folder, hxtitle, hytitle);
		}
	}
	
	//-------------------//
	// Create conditions //
	//-------------------//
	folder = basefolder + "/TDC";
	fcon_tstart= MakeWinCon(condname_tstart, "Condition for good TDC channel contents", 0, 2200000, "Tdc_0_1", folder); // takes the tstart condition formerly created in TRemiUnpackProc or creates a new condition if it is not existing

	// Time sum conditions
	folder = basefolder + "/" + mShortName + "/Tsum";
	cname = "c_Tsum_" + mUlabel;
	ctitle = "Time sum condition " + mUlabel + " wire";
	hname = "Tsum_" + mUlabel + "1";
	fconTsum_u = MakeWinCon(cname, ctitle, hist_tsum_min, hist_tsum_max, hname, folder);
	
	cname = "c_Tsum_" + mVlabel;
	ctitle = "Time sum condition " + mVlabel + " wire";
	hname = "Tsum_" + mVlabel + "1";
	fconTsum_v = MakeWinCon(cname, ctitle, hist_tsum_min, hist_tsum_max, hname, folder);
	
	cname = "c_Tsum_" + mWlabel;
	ctitle = "Time sum condition " + mWlabel + " wire";
	hname = "Tsum_" + mWlabel + "1";
	fconTsum_w = MakeWinCon(cname, ctitle, hist_tsum_min, hist_tsum_max, hname, folder);
	
	//-----------------//
	// Create pictures //
	//-----------------//
	folder = basefolder;
	
	// picture for layer overlay check
	pname = "Overlap_" + mShortName;
	ptitle = "Check overlap of hex-anode layers for " + mLongName;
	fPicOverlap = MakePicture(pname, ptitle, folder, 2, 3);
	AddHistToPicture(fYvw_yuv, fPicOverlap, 0, 0);
	AddHistToPicture(fYuv_yuw, fPicOverlap, 0, 1);
	AddHistToPicture(fYuw_yvw, fPicOverlap, 0, 2);
	AddHistToPicture(fXvw_xuv, fPicOverlap, 1, 0);
	AddHistToPicture(fXuv_xuw, fPicOverlap, 1, 1);
	AddHistToPicture(fXuw_xvw, fPicOverlap, 1, 2);
	
	// picture with Time Sums
	pname = "TimeSums_" + mShortName;
	ptitle = "Time sum conditions for " + mLongName;
	fPicTimeSums = MakePicture(pname, ptitle, folder, 1, 3);
	AddCondToPicture(fconTsum_u, fPicOverlap, 0, 0);
	AddCondToPicture(fconTsum_v, fPicOverlap, 0, 1);
	AddCondToPicture(fconTsum_w, fPicOverlap, 0, 2);
	
	//-----------------------------//
	// Initialise hole environment //
	//-----------------------------//
	if (mIsHole)
	{
		folder = basefolder + "/" + mShortName;
		fHole = new TRemiUnpackProcHexAnodeHole(mShortName, mLongName, mNumHits, mUlabel, mVlabel, mWlabel, folder);
	}
	
	//---------------------------------//
	// Initialise other member objects //
	//---------------------------------//
	mXY_uv = new TRemiXY (0, 0, kFALSE);
	mXY_uw = new TRemiXY (0, 0, kFALSE);
	mXY_vw = new TRemiXY (0, 0, kFALSE);
	mFlag_Tsum_u = std::vector<Bool_t> (mNumHits);
	mFlag_Tsum_v = std::vector<Bool_t> (mNumHits);
	mFlag_Tsum_w = std::vector<Bool_t> (mNumHits);
	mU = std::vector<Double_t> (mNumHits);
	mV = std::vector<Double_t> (mNumHits);
	mW = std::vector<Double_t> (mNumHits);
	
	if (mUseReconstruct)
		fReconstruct = new TRemiUnpackProcReconstruct (UnpackConf, particle);
	
	if (mUseTimesumCor)
	{
		fTimesumCorU = new TRemiUnpackProcTimesumCor (UnpackConf, particle, mUlabel);
		fTimesumCorV = new TRemiUnpackProcTimesumCor (UnpackConf, particle, mVlabel);
		fTimesumCorW = new TRemiUnpackProcTimesumCor (UnpackConf, particle, mWlabel);
	}
	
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
	// Definitions
	
	Int_t miss_u[mNumHits], miss_v[mNumHits], miss_w[mNumHits];
	Int_t pattern[mNumHits];
	Bool_t flag_pos[mNumHits];
	Int_t tsum_u[mNumHits], tsum_v[mNumHits], tsum_w[mNumHits];
	TRandom3 random(0);
	Double_t det_raw2mm = fParaPos->size_mm / fParaPos->size_pixel;
	
	// Perform reconstruction on Raw-Data
	if (mUseReconstruct)
		ReconstructRaw();
	
	// Create pattern (contains information, which layer has a valid count)
	for(Int_t i=0; i<mNumHits; i++)
	{
		// reset all temporary and member variables
		mPos[i]->Disable();
		mXY_uv->Disable();
		mXY_uw->Disable();
		mXY_vw->Disable();
		miss_u[i] = 0;
		miss_v[i] = 0;
		miss_w[i] = 0;
		pattern[i] = 0;
		flag_pos[i] = kFALSE;
		mFlag_Tsum_u[i] = kFALSE;
		mFlag_Tsum_v[i] = kFALSE;
		mFlag_Tsum_w[i] = kFALSE;
		tsum_u[i] = 0;
		tsum_v[i] = 0;
		tsum_w[i] = 0;
		
		pattern[i] =
				(fcon_tstart->Test(fRawData->TDC[mTdcChanU1][i]) ? 0x1  : 0) +
				(fcon_tstart->Test(fRawData->TDC[mTdcChanU2][i]) ? 0x2  : 0) +
				(fcon_tstart->Test(fRawData->TDC[mTdcChanV1][i]) ? 0x4  : 0) +
				(fcon_tstart->Test(fRawData->TDC[mTdcChanV2][i]) ? 0x8  : 0) +
				(fcon_tstart->Test(fRawData->TDC[mTdcChanW1][i]) ? 0x10 : 0) +
				(fcon_tstart->Test(fRawData->TDC[mTdcChanW2][i]) ? 0x20 : 0);
		if(pattern[i]==63) 
			flag_pos[i] = kTRUE;
		else if (pattern[i]==15 || pattern[i]==31 || pattern[i]==47)
			miss_w[i] = 1;
		else if (pattern[i]==51 || pattern[i]==55 || pattern[i]==59)
			miss_v[i] = 1;
		else if (pattern[i]==60 || pattern[i]==61 || pattern[i]==62)
			miss_u[i] = 1;
		else 
		{
			miss_w[i] = 1; 
			miss_v[i] = 1; 
			miss_u[i] = 1;
		}
		fPattern[i]->Fill(pattern[i]);

		
		if(flag_pos[i] || (!miss_u[i]) || (!miss_v[i]) || (!miss_w[i]) )
		{
			
			// calculate time-sums for each wire
			tsum_u[i] = fRawData->TDC[mTdcChanU1][i] + fRawData->TDC[mTdcChanU2][i] - (2*fRawData->TDC[mTdcChanMCP][i]);
			tsum_v[i] = fRawData->TDC[mTdcChanV1][i] + fRawData->TDC[mTdcChanV2][i] - (2*fRawData->TDC[mTdcChanMCP][i]);
			tsum_w[i] = fRawData->TDC[mTdcChanW1][i] + fRawData->TDC[mTdcChanW2][i] - (2*fRawData->TDC[mTdcChanMCP][i]);
			
			// Check if layer has valid contents: Check time sum and position within detector boundaries
			// NOTE: This is a product of three boolean expressions
			mFlag_Tsum_u[i] = fconTsum_u->Test(tsum_u[i]) * (!miss_u[i]) * (TMath::Abs(mU[i]) < fParaPos->size_pixel/2);
			mFlag_Tsum_v[i] = fconTsum_v->Test(tsum_v[i]) * (!miss_v[i]) * (TMath::Abs(mV[i]) < fParaPos->size_pixel/2);
			mFlag_Tsum_w[i] = fconTsum_w->Test(tsum_w[i]) * (!miss_w[i]) * (TMath::Abs(mW[i]) < fParaPos->size_pixel/2);

			// calculate wire coordinates
			mU[i] = ( static_cast<Float_t>( fRawData->TDC[mTdcChanU1][i] - fRawData->TDC[mTdcChanU2][i] ) + static_cast<Float_t>(random.Rndm()) - 0.5 );
			mV[i] = ( static_cast<Float_t>( fRawData->TDC[mTdcChanV1][i] - fRawData->TDC[mTdcChanV2][i] ) + static_cast<Float_t>(random.Rndm()) - 0.5);
			mW[i] = ( static_cast<Float_t>( fRawData->TDC[mTdcChanW1][i] - fRawData->TDC[mTdcChanW2][i] ) + static_cast<Float_t>(random.Rndm()) - 0.5);
			
			// correct timesums if activated
			if (mUseTimesumCor)
			{
				if (mFlag_Tsum_u[i])
					mU[i] = fTimesumCorU->CorrectTimesum(mU[i], tsum_u[i], fParaPos->size_pixel);
				if (mFlag_Tsum_v[i])
					mV[i] = fTimesumCorV->CorrectTimesum(mV[i], tsum_v[i], fParaPos->size_pixel);
				if (mFlag_Tsum_w[i])
					mW[i] = fTimesumCorW->CorrectTimesum(mW[i], tsum_w[i], fParaPos->size_pixel);
			}
			
			// scale wire coordinates
			mU[i] *= det_raw2mm * fParaPos->scaleU;
			mV[i] *= det_raw2mm * fParaPos->scaleV;
			mW[i] *= det_raw2mm * fParaPos->scaleW;
			mW[i] += fParaPos->shiftW;
			
			// Insert hole if activated
			if (mIsHole)
			{
				mU[i] = fHole->CorrectUvalue(mU[i]);
				mV[i] = fHole->CorrectVvalue(mV[i]);
				mW[i] = fHole->CorrectWvalue(mW[i]);
			}
			// Fill Histograms
			if (mFlag_Tsum_u[i])
				fUwire[i]->Fill(mU[i]);
			if (mFlag_Tsum_v[i])
				fVwire[i]->Fill(mV[i]);
			if (mFlag_Tsum_w[i])
				fWwire[i]->Fill(mW[i]);
			
			fTsum_u[i]->Fill(tsum_u[i]);
			fTsum_v[i]->Fill(tsum_v[i]);
			fTsum_w[i]->Fill(tsum_w[i]);
			
			fU_Tsum_u[i]->Fill(mU[i], tsum_u[i]);
			fV_Tsum_v[i]->Fill(mV[i], tsum_v[i]);
			fW_Tsum_w[i]->Fill(mW[i], tsum_w[i]);
			
			// Find position from Wire information

			if(mFlag_Tsum_u[i] && mFlag_Tsum_v[i])	//positions from uv - layer
			{
				mXY_uv->SetX( mU[i] - fParaPos->xo[i] );
				mXY_uv->SetY( 0.57735 * mU[i] - 1.1547 * mV[i] - fParaPos->yo[i] );
				mXY_uv->Rotate(fParaPos->phi);
				mXY_uv->Enable();
				fXY_uv[i]->Fill(mXY_uv->X(), mXY_uv->Y());
			}

			if(mFlag_Tsum_u[i] && mFlag_Tsum_w[i])	//positions from uw - layer
			{
				mXY_uw->SetX( mU[i]-fParaPos->xo[i] );
				mXY_uw->SetY( -0.57735 * mU[i] - 1.1547 * mW[i] - fParaPos->yo[i] );
				mXY_uw->Rotate(fParaPos->phi);
				mXY_uw->Enable();
				fXY_uw[i]->Fill(mXY_uw->X(), mXY_uw->Y());
			}

			if(mFlag_Tsum_v[i] && mFlag_Tsum_w[i])	//positions from vw - layer
			{
				mXY_vw->SetX( mV[i] - mW[i]-fParaPos->xo[i] );
				mXY_vw->SetY( - 0.57735 * mV[i] - 0.57735 * mW[i] - fParaPos->yo[i] );
				mXY_vw->Rotate(fParaPos->phi);
				mXY_vw->Enable();
				fXY_vw[i]->Fill(mXY_vw->X(), mXY_vw->Y());
			}
		}  //END if(mFlagPos[i] || mFlag_uv[i]|| mFlag_uw[i]|| mFlag_vw[i])

		// Fill spectra to check layer overlap
		if (mXY_uv->Enabled() && mXY_uw->Enabled())
		{
			fYuv_yuw->Fill (mXY_uv->Y() - mXY_uw->Y(), mXY_uw->Y());
			fXuv_xuw->Fill (mXY_uv->X() - mXY_uw->X(), mXY_uw->X());
		}
		if (mXY_vw->Enabled() && mXY_uv->Enabled())
		{
			fYvw_yuv->Fill (mXY_vw->Y() - mXY_uv->Y(), mXY_uv->Y());
			fXvw_xuv->Fill (mXY_vw->X() - mXY_uv->X(), mXY_uv->X());
		}
		if (mXY_uw->Enabled() && mXY_vw->Enabled())
		{
			fYuw_yvw->Fill (mXY_uw->Y() - mXY_vw->Y(), mXY_vw->Y());
			fXuw_xvw->Fill (mXY_uw->X() - mXY_vw->X(), mXY_vw->X());
		}
		
		// Run scale factor optimisation if requested
		if ( (mUseScalef) && (mFlag_Tsum_u[i]) && (mFlag_Tsum_v[i]) && (mFlag_Tsum_w[i]) )
			FindBestScalefactors (i);
					
		if (mIsHole)
			mPos[i] = fHole->GetXYwithHole(mXY_uv, mXY_uw, mXY_vw, i);
		else
		{
			if(mXY_uv->Enabled() && mXY_uw->Enabled() && mXY_vw->Enabled())
				GetXYwithUVWlayer(i); // the function tries to locate the electron position from as many layer information as possible, hereby the fParaPos->distancemax parameter defines the maximum tolerance for information from different layers
			else if(mXY_vw->Enabled())
				*mPos[i] = *mXY_vw;
			else if(mXY_uw->Enabled())
				*mPos[i] = *mXY_uw;
			else if(mXY_uv->Enabled())
				*mPos[i] = *mXY_uv;
		}
		
	} // for(Int_t i=0; i<mNumHits; i++)
	
	// Fill histograms with coordinate difference to see how many events are lost due to dead-time
	for (Int_t i=0; i<mNumHits-1; i++)
	{
		if (mFlag_Tsum_u[i] && mFlag_Tsum_u[i+1])
			fDuDt[i]->Fill(mTof[i+1]-mTof[i], mU[i+1]-mU[i]);
	
		if (mFlag_Tsum_v[i] && mFlag_Tsum_v[i+1])
			fDvDt[i]->Fill(mTof[i+1]-mTof[i], mV[i+1]-mV[i]);
	
		if (mFlag_Tsum_w[i] && mFlag_Tsum_w[i+1]) 
			fDwDt[i]->Fill(mTof[i+1]-mTof[i], mW[i+1]-mW[i]);
	}
}

/**
 * \brief Determines X and Y from three-layer position information
 */
void TRemiUnpackProcHexAnode::GetXYwithUVWlayer(Int_t Hit)
{
	TRemiXY xy12(kFALSE), xy13(kFALSE), xy23(kFALSE);
	TRandom3 random(0);
	Int_t distmax_pattern=0;
		
	// Combine uv and uw layer
	if(mXY_uv->Distance(*mXY_uw) < fParaPos->distancemax)
	{
		distmax_pattern++;
		xy12 = (*mXY_uv + *mXY_uw) * .5;
		*mPos[Hit] = xy12;
	}

	// Combine uv and vw layer
	if(mXY_uv->Distance(*mXY_vw) < fParaPos->distancemax)
	{
		distmax_pattern+=2;
		xy13 = (*mXY_uv + *mXY_vw) * .5;
		if(xy12.Enabled()) // If uv and vw have already been combined the two combination have to be combined again
			*mPos[Hit] = (xy12 + xy13) * .5;
		else 
			*mPos[Hit] = xy13;
	}

	// Combine uw and vw layer
	if(mXY_uw->Distance(*mXY_vw) < fParaPos->distancemax)
	{
		distmax_pattern+=4;
		xy23 = (*mXY_uw + *mXY_vw) * .5;
		if(xy12.Enabled() && xy13.Enabled()) // If all three have been combined, use full geometrical average
			*mPos[Hit] = (*mXY_uv + *mXY_uw + *mXY_vw) / 3;
		else if (xy12.Enabled()) // If uv and uw have been combined but not uv and vw
			*mPos[Hit] = (xy12 + xy23) * .5;
		else if (xy13.Enabled()) // If uv and vw have been combined but not uv and uw
			*mPos[Hit] = (xy13 + xy23) * .5;
		else 
			*mPos[Hit] = xy13;
	}
	
	fDistancemaxPattern[Hit]->Fill(distmax_pattern);
		
	// If no poissble combinations fulfill the maximum distance condition, randomly use one of the three possible positions. This can be switched off via the position parameter
	if(!xy12.Enabled() && !xy13.Enabled() && !xy23.Enabled() && (fParaPos->useRandomCombination))
	{
// 		TRandom3 random(0);
		Int_t choice = static_cast<Int_t> (random.Rndm() * 3);
		switch (choice)
		{
			case 0 : *mPos[Hit] = *mXY_uv; break;
			case 1 : *mPos[Hit] = *mXY_uw; break;
			case 2 : *mPos[Hit] = *mXY_vw; break;
			default : break;
		}
	}

}

/**
 * \brief Reconstruction routines applied before any position finding
 */
void TRemiUnpackProcHexAnode::ReconstructRaw ()
{
	Int_t result;
	
	// Permute hits position signals to find events fulfilling time-sum condition
	if (fParaReconst->useTsumCheckHits)
	{
		for (Int_t i=0; i<mNumHits; i++)
		{
			result = fReconstruct->TsumCheckHits(fRawData->TDC[mTdcChanU1], fRawData->TDC[mTdcChanU2], fRawData->TDC[mTdcChanMCP], fconTsum_u, i);
			fRecoSwapU[i]->Fill(result);
			result = fReconstruct->TsumCheckHits(fRawData->TDC[mTdcChanV1], fRawData->TDC[mTdcChanV2], fRawData->TDC[mTdcChanMCP], fconTsum_v, i);
			fRecoSwapV[i]->Fill(result);
			result = fReconstruct->TsumCheckHits(fRawData->TDC[mTdcChanW1], fRawData->TDC[mTdcChanW2], fRawData->TDC[mTdcChanMCP], fconTsum_w, i);
			fRecoSwapW[i]->Fill(result);
		}
	}
	
	// Not for the first hit: Double earlier MCP signal and permute hits position signals to find events fulfilling time-sum condition
	if (fParaReconst->useTsumCheckHitsDoubleMCP)
	{
		Int_t timesumsresult;
		for (Int_t i=1; i<mNumHits; i++) // start from second hit
		{
			timesumsresult = static_cast<Int_t>(mFlag_Tsum_u[i]) + static_cast<Int_t>(mFlag_Tsum_v[i]) + static_cast<Int_t>(mFlag_Tsum_w[i]);
			
			if (timesumsresult<2) // if less than two timesums are fulfilled
			{
				for (Int_t j=i-1; j>=0; j--) // count backwards through the earlier hits
				{
					// first check, if timesums are fulfilled with the current delay line signals
					Int_t thistimesumresult = static_cast<Int_t>( fconTsum_u->Test(fRawData->TDC[mTdcChanU1][i] + fRawData->TDC[mTdcChanU2][i] - 2*fRawData->TDC[mTdcChanMCP][j]) ) + static_cast<Int_t>( fconTsum_v->Test(fRawData->TDC[mTdcChanV1][i] + fRawData->TDC[mTdcChanV2][i] - 2*fRawData->TDC[mTdcChanMCP][j]) ) + static_cast<Int_t>( fconTsum_w->Test(fRawData->TDC[mTdcChanW1][i] + fRawData->TDC[mTdcChanW2][i] - 2*fRawData->TDC[mTdcChanMCP][j]) );
					if (thistimesumresult >= 2)
					{
						fRawData->TDC[mTdcChanMCP][i] = fRawData->TDC[mTdcChanMCP][j];
						break;
					}
					else 
					{
						result = fReconstruct->TsumCheckHits(fRawData->TDC[mTdcChanU1], fRawData->TDC[mTdcChanU2], fRawData->TDC[mTdcChanMCP], fconTsum_u, j, i);
						result = fReconstruct->TsumCheckHits(fRawData->TDC[mTdcChanV1], fRawData->TDC[mTdcChanV2], fRawData->TDC[mTdcChanMCP], fconTsum_v, j, i);
						result = fReconstruct->TsumCheckHits(fRawData->TDC[mTdcChanW1], fRawData->TDC[mTdcChanW2], fRawData->TDC[mTdcChanMCP], fconTsum_w, j, i);
						
						thistimesumresult = static_cast<Int_t>( fconTsum_u->Test(fRawData->TDC[mTdcChanU1][i] + fRawData->TDC[mTdcChanU2][i] - 2*fRawData->TDC[mTdcChanMCP][j]) ) + static_cast<Int_t>( fconTsum_v->Test(fRawData->TDC[mTdcChanV1][i] + fRawData->TDC[mTdcChanV2][i] - 2*fRawData->TDC[mTdcChanMCP][j]) ) + static_cast<Int_t>( fconTsum_w->Test(fRawData->TDC[mTdcChanW1][i] + fRawData->TDC[mTdcChanW2][i] - 2*fRawData->TDC[mTdcChanMCP][j]) );
						if (thistimesumresult >= 2)
						{
							fRawData->TDC[mTdcChanMCP][i] = fRawData->TDC[mTdcChanMCP][j];
							break;
						}
						
					}
						
				}
			}
		}
	}
	
	// Reconstruct a missing delayline-signal if the other signal and the MCP signal are available
	if (fParaReconst->useRecoDelayline)
	{
		for (Int_t i=0; i<mNumHits; i++)
		{
			if (fcon_tstart->Test(fRawData->TDC[mTdcChanMCP][i]))
			{
				result = fReconstruct->RecoDelayline(fRawData->TDC[mTdcChanU1][i], fRawData->TDC[mTdcChanU2][i], fRawData->TDC[mTdcChanMCP][i], (fconTsum_u->GetXLow() + fconTsum_u->GetXUp())/2 + fParaReconst->TsumCenter1);
				fRecoDelayU[i]->Fill(result);
				result = fReconstruct->RecoDelayline(fRawData->TDC[mTdcChanV1][i], fRawData->TDC[mTdcChanV2][i], fRawData->TDC[mTdcChanMCP][i], (fconTsum_v->GetXLow() + fconTsum_v->GetXUp())/2 + fParaReconst->TsumCenter2);
				fRecoDelayV[i]->Fill(result);
				result = fReconstruct->RecoDelayline(fRawData->TDC[mTdcChanW1][i], fRawData->TDC[mTdcChanW2][i], fRawData->TDC[mTdcChanMCP][i], (fconTsum_w->GetXLow() + fconTsum_w->GetXUp())/2 + fParaReconst->TsumCenter3);
				fRecoDelayW[i]->Fill(result);
			}
			else
			{
				fRecoDelayU[i]->Fill(0);
				fRecoDelayV[i]->Fill(0);
				fRecoDelayW[i]->Fill(0);
			}
		}
	}
	
	// Reconstruct a missing MCP signals
	if (fParaReconst->useRecoMCP)
	{
		Bool_t reconstructedMCP = kFALSE;
		for (Int_t i=0; i<mNumHits; i++)
		{
			Bool_t notimesum = (!(fconTsum_u->Test(fRawData->TDC[mTdcChanU1][i] + fRawData->TDC[mTdcChanU2][i] - 2*fRawData->TDC[mTdcChanMCP][i]))) * (!(fconTsum_v->Test(fRawData->TDC[mTdcChanV1][i] + fRawData->TDC[mTdcChanV2][i] - 2*fRawData->TDC[mTdcChanMCP][i]))) * (!(fconTsum_w->Test(fRawData->TDC[mTdcChanW1][i] + fRawData->TDC[mTdcChanW2][i] - 2*fRawData->TDC[mTdcChanMCP][i])));
			
			// Reconstruction of MCP signal is done in two cases: either no MCP signal is recorded or all timesums are wrong
			if ( (!fcon_tstart->Test(fRawData->TDC[mTdcChanMCP][i])) || (notimesum) )
			{
				// first try to reconstruct from U layer and check V and W time-sums
				if ( fReconstruct->RecoMCP(fRawData->TDC[mTdcChanU1][i], fRawData->TDC[mTdcChanU2][i], fRawData->TDC[mTdcChanMCP][i], (fconTsum_u->GetXLow() + fconTsum_u->GetXUp())/2 + fParaReconst->TsumCenter1) && fconTsum_v->Test(fRawData->TDC[mTdcChanV1][i] + fRawData->TDC[mTdcChanV2][i] - 2 * fRawData->TDC[mTdcChanMCP][i]) && fconTsum_w->Test(fRawData->TDC[mTdcChanW1][i] + fRawData->TDC[mTdcChanW2][i] - 2 * fRawData->TDC[mTdcChanMCP][i]) )
				{
					reconstructedMCP = kTRUE;
					fRecoMcp[i]->Fill(1);
				}
				// then try to reconstruct from V layer and check U and W time-sums
				else if ( fReconstruct->RecoMCP(fRawData->TDC[mTdcChanV1][i], fRawData->TDC[mTdcChanV2][i], fRawData->TDC[mTdcChanMCP][i], (fconTsum_v->GetXLow() + fconTsum_v->GetXUp())/2 + fParaReconst->TsumCenter2) && fconTsum_u->Test(fRawData->TDC[mTdcChanU1][i] + fRawData->TDC[mTdcChanU2][i] - 2 * fRawData->TDC[mTdcChanMCP][i]) && fconTsum_w->Test(fRawData->TDC[mTdcChanW1][i] + fRawData->TDC[mTdcChanW2][i] - 2 * fRawData->TDC[mTdcChanMCP][i]) )
				{
					reconstructedMCP = kTRUE;
					fRecoMcp[i]->Fill(2);
				}
				// if still not successfull try to reconstruct from W layer and check U and V time-sums
				else if ( fReconstruct->RecoMCP(fRawData->TDC[mTdcChanW1][i], fRawData->TDC[mTdcChanW2][i], fRawData->TDC[mTdcChanMCP][i], (fconTsum_w->GetXLow() + fconTsum_w->GetXUp())/2 + fParaReconst->TsumCenter3) && fconTsum_u->Test(fRawData->TDC[mTdcChanU1][i] + fRawData->TDC[mTdcChanU2][i] - 2 * fRawData->TDC[mTdcChanMCP][i]) && fconTsum_v->Test(fRawData->TDC[mTdcChanV1][i] + fRawData->TDC[mTdcChanV2][i] - 2 * fRawData->TDC[mTdcChanMCP][i]) )
				{
					reconstructedMCP = kTRUE;
					fRecoMcp[i]->Fill(3);
				}
				else
				{
					fRecoMcp[i]->Fill(0);
					fRawData->TDC[mTdcChanMCP][i] = -1;
				}
			}
		}
		
		// Now the hits might be in wrong order, so we have to sort them again. We use a simple, in-place implemented bubble sort algorithm to do so
		
		if (reconstructedMCP)
		{
			Bool_t swapped = kFALSE;
			Int_t i = 0;
			Int_t n = mNumHits;
			Int_t num_swaps = 0;
			do
			{
				swapped = kFALSE;
				for (i=0; i<n-1; i++)
				{
					if ( (fcon_tstart->Test(fRawData->TDC[mTdcChanMCP][i])) && (fcon_tstart->Test(fRawData->TDC[mTdcChanMCP][i+1])) && (fRawData->TDC[mTdcChanMCP][i] > fRawData->TDC[mTdcChanMCP][i+1]) )
					{
						SwapEvents (i, i+1);
						swapped = kTRUE;
						num_swaps++;
					}
				}
				n--;
			}
			while ((swapped == kTRUE) && (n>=1) );
			fRecoSortEvents->Fill(num_swaps);
		}
		
	}
	
	
}

/**
 * \brief Produces histogram to see distribution of best scale factors
 * 
 * This bases on the section "How to obtain scalefactors" on page 7 of Achim Czasch documentation for hexanodes
 */
void TRemiUnpackProcHexAnode::FindBestScalefactors(Int_t hit)
{
	Float_t this_u, this_v, this_w, scale_v, scale_w, best_scale_v=0, best_scale_w=0, error, minerror = mScalefMinerror;
	this_u = mU[hit]/fParaPos->scaleU; // un-apply current scale factor for u
	for (scale_v = mScalefMin; scale_v < mScalefMax; scale_v += mScalefStepsize)
		for (scale_w = mScalefMin; scale_w < mScalefMax; scale_w += mScalefStepsize)
		{
			this_v = mV[hit] / fParaPos->scaleV * scale_v;
			this_w = mW[hit] / fParaPos->scaleW * scale_w;
			error = TMath::Abs(this_v - this_u - this_w);
			if (error < minerror)
			{
				minerror = error;
				best_scale_v = scale_v;
				best_scale_w = scale_w;
			}
		}
	fScalefactors->Fill(best_scale_v, best_scale_w);
}

/**
 * \brief Swaps two complete HexAnode events
 * 
 * This is used in the hand-written bubble-sort algorithm in ReconstructRaw()
 */
void TRemiUnpackProcHexAnode::SwapEvents (Int_t hit1, Int_t hit2)
{
	SwapNumbers (fRawData->TDC[mTdcChanMCP][hit1], fRawData->TDC[mTdcChanMCP][hit2]);
	SwapNumbers (fRawData->TDC[mTdcChanU1][hit1], fRawData->TDC[mTdcChanU1][hit2]);
	SwapNumbers (fRawData->TDC[mTdcChanU2][hit1], fRawData->TDC[mTdcChanU2][hit2]);
	SwapNumbers (fRawData->TDC[mTdcChanV1][hit1], fRawData->TDC[mTdcChanV1][hit2]);
	SwapNumbers (fRawData->TDC[mTdcChanV2][hit1], fRawData->TDC[mTdcChanV2][hit2]);
	SwapNumbers (fRawData->TDC[mTdcChanW1][hit1], fRawData->TDC[mTdcChanW1][hit2]);
	SwapNumbers (fRawData->TDC[mTdcChanW2][hit1], fRawData->TDC[mTdcChanW2][hit2]);
}
		
/**
* \brief Swaps two numbers
*/
void TRemiUnpackProcHexAnode::SwapNumbers (Int_t &one, Int_t &two)
{
	Int_t temp;
	temp = one;
	one = two;
	two = temp;
}
	

ClassImp(TRemiUnpackProcHexAnode);
