//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This class calculates the position of a hit on a hexanode
//----------------------------------------------------------------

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
TRemiUnpackProcHexAnode::TRemiUnpackProcHexAnode(ConfigFile* UnpackConf, TString particle) : 
	TRemiUnpackProcPos(UnpackConf, particle)
{
	TString fieldname, basename="unp_", hname, htitle, folder, basefolder = "Unpack", cname, ctitle, paraname, hxtitle, hytitle, pname, ptitle;
	
	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//
	
	basename = basename + particle + "_";
	
	fieldname = basename + "ulabel";
	mUlabel = fConfigFile->read<TString>(fieldname.Data(), "u");
	fieldname = basename + "vlabel";
	mVlabel = fConfigFile->read<TString>(fieldname.Data(), "v");
	fieldname = basename + "wlabel";
	mWlabel = fConfigFile->read<TString>(fieldname.Data(), "w");
	
	fieldname = basename + "tdc_u1";
	mTdcChanU1 = fConfigFile->read (fieldname.Data(), 1);
	fieldname = basename + "tdc_u2";
	mTdcChanU2 = fConfigFile->read (fieldname.Data(), 2);
	fieldname = basename + "tdc_v1";
	mTdcChanV1 = fConfigFile->read (fieldname.Data(), 3);
	fieldname = basename + "tdc_v2";
	mTdcChanV2 = fConfigFile->read (fieldname.Data(), 4);
	fieldname = basename + "tdc_w1";
	mTdcChanW1 = fConfigFile->read (fieldname.Data(), 5);
	fieldname = basename + "tdc_w2";
	mTdcChanW2 = fConfigFile->read (fieldname.Data(), 6);
	
	TString condname_tstart = fConfigFile->read<std::string> ("unp_condname_tdc", "c_tstart");
	
	fieldname = basename + "hist_xy_min";
	Double_t hist_xy_min = fConfigFile->read (fieldname.Data(), -50);
	fieldname = basename + "hist_xy_max";
	Double_t hist_xy_max = fConfigFile->read (fieldname.Data(), 50);
	fieldname = basename + "hist_xy_bins";
	Int_t hist_xy_bins = fConfigFile->read (fieldname.Data(), 200);
	
	fieldname = basename + "hist_tsum_min";
	Double_t hist_tsum_min = fConfigFile->read (fieldname.Data(), 0.);
	fieldname = basename + "hist_tsum_max";
	Double_t hist_tsum_max = fConfigFile->read (fieldname.Data(), 20000.);
	fieldname = basename + "hist_tsum_bins";
	Int_t hist_tsum_bins = fConfigFile->read (fieldname.Data(), 5000);
	
	fieldname = basename + "hist_tof_max";
	Double_t hist_tof_max = fConfigFile->read (fieldname.Data(), 1000.);
	fieldname = basename + "hist_tof_bins";
	Int_t hist_tof_bins = fConfigFile->read (fieldname.Data(), 1000);
	
	fieldname = basename + "use_reconstruct";
	mUseReconstruct = fConfigFile->read (fieldname.Data(), false);
	
	fieldname = basename + "use_scalef";
	mUseScalef = fConfigFile->read (fieldname.Data(), false);
	
	if (mUseScalef)
	{
		fieldname = basename + "scalef_min";
		mScalefMin = fConfigFile->read (fieldname.Data(), .9);
		fieldname = basename + "scalef_max";
		mScalefMax = fConfigFile->read (fieldname.Data(), 1.1);
		fieldname = basename + "scalef_stepsize";
		mScalefStepsize = fConfigFile->read (fieldname.Data(), .1);
		fieldname = basename + "scalef_minerror";
		mScalefMinerror = fConfigFile->read (fieldname.Data(), 1.);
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
	
	if (mUseReconstruct)
	{
		folder = basefolder + "/" + mShortName + "1/" + mUlabel + mVlabel + mWlabel + "/reco";
		hname = "RecoSort_" + mShortName;
		TString binsname = basename + "hist_hits_bins";
		TString minname = basename + "hist_hits_min";
		TString maxname = basename + "hist_hits_max";
		htitle = "Swaps performed by bubble sort after reconstruction for " + mLongName;
		fRecoSortEvents = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder);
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
	AddHistToPicture(fYvw_yuv, fPicOverlap, 0, 1);
	AddHistToPicture(fYvw_yuv, fPicOverlap, 0, 2);
	AddHistToPicture(fYvw_yuv, fPicOverlap, 1, 0);
	AddHistToPicture(fYvw_yuv, fPicOverlap, 1, 1);
	AddHistToPicture(fYvw_yuv, fPicOverlap, 1, 2);
	
	// picture with Time Sums
	pname = "TimeSums_" + mShortName;
	ptitle = "Time sum conditions for " + mLongName;
	fPicTimeSums = MakePicture(pname, ptitle, folder, 1, 3);
	AddCondToPicture(fconTsum_u, fPicTimeSums, 0, 0);
	AddCondToPicture(fconTsum_v, fPicTimeSums, 0, 1);
	AddCondToPicture(fconTsum_w, fPicTimeSums, 0, 2);
	
	//-----------------------------//
	// Initialise hole environment //
	//-----------------------------//
	if (mIsHole)
	{
		folder = basefolder + "/" + mShortName;
// 		fHole = new TRemiUnpackProcHexAnodeHole(mShortName, mLongName, mNumHitsAll, mUlabel, mVlabel, mWlabel, folder);
	}
	
	//---------------------------------//
	// Initialise other member objects //
	//---------------------------------//
	mXY_uv = TRemiXY (0, 0, kFALSE);
	mXY_uw = TRemiXY (0, 0, kFALSE);
	mXY_vw = TRemiXY (0, 0, kFALSE);
	
	if (mUseReconstruct)
		fReconstruct = new TRemiUnpackProcReconstruct (fConfigFile, particle);
	
}

/**
 * \brief Destructor
 */
TRemiUnpackProcHexAnode::~TRemiUnpackProcHexAnode()
{
	delete fHole;
	delete fReconstruct;
}

/**
 * \brief calculate positions of current event
 * 
 */
void TRemiUnpackProcHexAnode::CalculatePosition()
{
	// Definitions
	
}

/**
 * \brief Determines X and Y from three-layer position information
 * \param result Resulting position
 */
void TRemiUnpackProcHexAnode::GetXYwithUVWlayer(TRemiXY &result)
{
	TRemiXY xy12(kFALSE), xy13(kFALSE), xy23(kFALSE);
		
	// Combine uv and uw layer
	if(mXY_uv.Distance(mXY_uw) < fParaPos->distancemax)
	{
		xy12 = (mXY_uv + mXY_uw) * .5;
		result = xy12;
	}

	// Combine uv and vw layer
	if(mXY_uv.Distance(mXY_vw) < fParaPos->distancemax)
	{
		xy13 = (mXY_uv + mXY_vw) * .5;
		if(xy12.Enabled()) // If uv and vw have already been combined the two combination have to be combined again
			result = (xy12 + xy13) * .5;
		else 
			result = xy13;
	}

	// Combine uw and vw layer
	if(mXY_uw.Distance(mXY_vw) < fParaPos->distancemax)
	{
		xy23 = (mXY_uw + mXY_vw) * .5;
		if(xy12.Enabled() && xy13.Enabled()) // If all three have been combined, use full geometrical average
			result = (mXY_uv + mXY_uw + mXY_vw) / 3;
		else if (xy12.Enabled()) // If uv and uw have been combined but not uv and vw
			result = (xy12 + xy23) * .5;
		else if (xy13.Enabled()) // If uv and vw have been combined but not uv and uw
			result = (xy13 + xy23) * .5;
		else 
			result = xy13;
	}
		
	if(!xy12.Enabled() && !xy13.Enabled() && !xy23.Enabled())
	{
		Int_t choice = static_cast<Int_t> (fRandom.Rndm() * 3);
		switch (choice)
		{
			case 0 : result = mXY_uv; break;
			case 1 : result = mXY_uw; break;
			case 2 : result = mXY_vw; break;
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
	
	
	
}

/**
 * \brief Produces histogram to see distribution of best scale factors
 * 
 * This bases on the section "How to obtain scalefactors" on page 7 of Achim Czasch documentation for hexanodes
 */
void TRemiUnpackProcHexAnode::FindBestScalefactors(Int_t hit)
{
/*	Float_t this_u, this_v, this_w, scale_v, scale_w, best_scale_v=0, best_scale_w=0, error, minerror = mScalefMinerror;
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
	fScalefactors->Fill(best_scale_v, best_scale_w);*/
}

/**
 * \brief Swaps two complete HexAnode events
 * 
 * This is used in the hand-written bubble-sort algorithm in ReconstructRaw()
 */
void TRemiUnpackProcHexAnode::SwapEvents (Int_t hit1, Int_t hit2)
{
	SwapNumbers (fRawData->fiTDC[mTdcChanMCP][hit1], fRawData->fiTDC[mTdcChanMCP][hit2]);
	SwapNumbers (fRawData->fiTDC[mTdcChanU1][hit1], fRawData->fiTDC[mTdcChanU1][hit2]);
	SwapNumbers (fRawData->fiTDC[mTdcChanU2][hit1], fRawData->fiTDC[mTdcChanU2][hit2]);
	SwapNumbers (fRawData->fiTDC[mTdcChanV1][hit1], fRawData->fiTDC[mTdcChanV1][hit2]);
	SwapNumbers (fRawData->fiTDC[mTdcChanV2][hit1], fRawData->fiTDC[mTdcChanV2][hit2]);
	SwapNumbers (fRawData->fiTDC[mTdcChanW1][hit1], fRawData->fiTDC[mTdcChanW1][hit2]);
	SwapNumbers (fRawData->fiTDC[mTdcChanW2][hit1], fRawData->fiTDC[mTdcChanW2][hit2]);
}
		
/**
* \brief Swaps two numbers
*/
void TRemiUnpackProcHexAnode::SwapNumbers (Float_t &one, Float_t &two)
{
	Int_t temp;
	temp = one;
	one = two;
	two = temp;
}
	

ClassImp(TRemiUnpackProcHexAnode);
