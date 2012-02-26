//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.0
//
//		This class calculates the position of a hit on a hexanode
//----------------------------------------------------------------

#include "TRemiUnpackProcHexAnode.h"

#include "Parameters/TRemiHexAnodeParameter.h"
#include "Parameters/TRemiReconstructParameter.h"
#include "TRemiUnpackProcHexAnodeHole.h"
#include "TRemiUnpackProcReconstruct.h"
#include "../EventElement/TRemiExtractEvent.h"
#include "../Core/Point/TRemiXY.h"

#include "../Core/Extern/ConfigFile.h"

#include "TGo4WinCond.h"
#include "TGo4Picture.h"

#include "TH1.h"
#include "TH2.h"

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
	TString fieldname, basename="unp_", hname, htitle, folder, basefolder = "Unpack", cname, ctitle, paraname, hxtitle, hytitle, pname, ptitle, binsname, minname, maxname;
	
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
	
	binsname = basename + "hist_hits_bins";
	minname = basename + "hist_hits_min";
	maxname = basename + "hist_hits_max";
	
	// Total counts spectra
	folder = basefolder + "/" + mShortName + "_all/det/counts";
	
	hname = "U1Hits_" + mShortName;
	htitle = "No. of U1 Hits " + mLongName + " detector";
	fU1Hits = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder);
	
	hname = "U2Hits_" + mShortName;
	htitle = "No. of U2 Hits " + mLongName + " detector";
	fU2Hits = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder);
	
	hname = "V1Hits_" + mShortName;
	htitle = "No. of V1 Hits " + mLongName + " detector";
	fV1Hits = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder);
	
	hname = "V2Hits_" + mShortName;
	htitle = "No. of V2 Hits " + mLongName + " detector";
	fV2Hits = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder);
	
	hname = "W1Hits_" + mShortName;
	htitle = "No. of W1 Hits " + mLongName + " detector";
	fW1Hits = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder);
	
	hname = "W2Hits_" + mShortName;
	htitle = "No. of W2 Hits " + mLongName + " detector";
	fW2Hits = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder);
	
	hname = "U1HitsVsMcpHits_" + mShortName;
	htitle = "No. of U1 hits vs. MCP hits " + mLongName + " detector";
	fU1McpHits = MakeH2<TH2I> (hname, htitle, binsname, minname, maxname, binsname, minname, maxname, folder, "No. MCP hits", "No. U1 hits");
	
	hname = "U2HitsVsMcpHits_" + mShortName;
	htitle = "No. of U2 hits vs. MCP hits " + mLongName + " detector";
	fU2McpHits = MakeH2<TH2I> (hname, htitle, binsname, minname, maxname, binsname, minname, maxname, folder, "No. MCP hits", "No. U2 hits");
	
	hname = "V1HitsVsMcpHits_" + mShortName;
	htitle = "No. of V1 hits vs. MCP hits " + mLongName + " detector";
	fV1McpHits = MakeH2<TH2I> (hname, htitle, binsname, minname, maxname, binsname, minname, maxname, folder, "No. MCP hits", "No. V1 hits");
	
	hname = "V2HitsVsMcpHits_" + mShortName;
	htitle = "No. of V2 hits vs. MCP hits " + mLongName + " detector";
	fV2McpHits = MakeH2<TH2I> (hname, htitle, binsname, minname, maxname, binsname, minname, maxname, folder, "No. MCP hits", "No. V2 hits");
	
	hname = "W1HitsWsMcpHits_" + mShortName;
	htitle = "No. of W1 hits vs. MCP hits " + mLongName + " detector";
	fW1McpHits = MakeH2<TH2I> (hname, htitle, binsname, minname, maxname, binsname, minname, maxname, folder, "No. MCP hits", "No. W1 hits");
	
	hname = "W2HitsWsMcpHits_" + mShortName;
	htitle = "No. of W2 hits vs. MCP hits " + mLongName + " detector";
	fW2McpHits = MakeH2<TH2I> (hname, htitle, binsname, minname, maxname, binsname, minname, maxname, folder, "No. MCP hits", "No. W2 hits");
	

	// Time-sum spectra
	folder = basefolder + "/" + mShortName + "_all/det/tsum";
	
	hname = "Tsum_" + mUlabel + "_all";
	htitle = "Time sum " + mUlabel + " wire all hits";
	fAllTsum_u = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder, "[TDC bins]");
	
	hname = "Tsum_" + mVlabel + "_all";
	htitle = "Time sum " + mVlabel + " wire all hits";
	fAllTsum_v = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder, "[TDC bins]");
	
	hname = "Tsum_" + mWlabel + "_all";
	htitle = "Time sum " + mWlabel + " wire all hits";
	fAllTsum_w = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder, "[TDC bins]");
	
	// Time-sum spectra for sorted events
	folder = basefolder + "/" + mShortName + "_sort/det/tsum";
	
	hname = "Tsum_" + mUlabel + "_sort";
	htitle = "Time sum " + mUlabel + " wire sorted hits";
	fSortTsum_u = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder, "[TDC bins]");
	
	hname = "Tsum_" + mVlabel + "_sort";
	htitle = "Time sum " + mVlabel + " wire sorted hits";
	fSortTsum_v = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder, "[TDC bins]");
	
	hname = "Tsum_" + mWlabel + "_sort";
	htitle = "Time sum " + mWlabel + " wire sorted hits";
	fSortTsum_w = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder, "[TDC bins]");
	
	hname = "TsumCo_" + mUlabel + "_sort";
	htitle = "Time sum vs. coordinate " + mUlabel + " wire sorted hits";
	hytitle = "Time sum " + mUlabel + " [TDC bins]";
	hxtitle = mUlabel + " [mm]";
	fSortU_Tsum_u = MakeH2<TH2I> (hname, htitle, hist_xy_bins/2, hist_xy_min, hist_xy_max, hist_tsum_bins/4, hist_tsum_min, hist_tsum_max, folder, hxtitle, hytitle);
	
	hname = "TsumCo_" + mVlabel + "_sort";
	htitle = "Time sum vs. coordinate " + mVlabel + " wire sorted hits";
	hytitle = "Time sum " + mVlabel + " [TDC bins]";
	hxtitle = mVlabel + " [mm]";
	fSortV_Tsum_v = MakeH2<TH2I> (hname, htitle, hist_xy_bins/2, hist_xy_min, hist_xy_max, hist_tsum_bins/4, hist_tsum_min, hist_tsum_max, folder, hxtitle, hytitle);
	
	hname = "TsumCo_" + mWlabel + "_sort";
	htitle = "Time sum ws. coordinate " + mWlabel + " wire sorted hits";
	hytitle = "Time sum " + mWlabel + " [TDC bins]";
	hxtitle = mWlabel + " [mm]";
	fSortW_Tsum_w = MakeH2<TH2I> (hname, htitle, hist_xy_bins/2, hist_xy_min, hist_xy_max, hist_tsum_bins/4, hist_tsum_min, hist_tsum_max, folder, hxtitle, hytitle);
	
	// check histograms for sorting
	folder = basefolder + "/" + mShortName + "_sort/det/counts";
	
	binsname = basename + "hist_hits_bins";
	minname = basename + "hist_hits_min";
	maxname = basename + "hist_hits_mau";
	hname = "SortedEvents_" + mShortName;
	htitle = "No. of sorted events " + mLongName + " detector";
	fSortedEvents = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder);
	
	hname = "SortVsMcp_" + mShortName;
	htitle = "No. sorted events vs No. MCP hits " + mLongName;
	fSortvsMcpHits = MakeH2<TH2I>(hname, htitle, binsname,  minname, maxname, binsname,  minname, maxname, folder, "No. MCP hits", "No. sorted events");
	
	hname = "SortedVield_" + mShortName;
	htitle = "No. of sorted events / No. MCP events " + mLongName;
	binsname = basename + "hist_sortedvield_bins";
	minname = basename + "hist_sortedvield_min";
	maxname = basename + "hist_sortedvield_mau";
	fSortedYield = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder);
	
	folder = basefolder + "/" + mShortName + "_sort/det/check";
	
	binsname = basename + "hist_sortcheck_bins";
	minname = basename + "hist_sortcheck_min";
	maxname = basename + "hist_sortcheck_mau";
	
	hname = "SortCheck_" + mUlabel + "1";
	htitle = mUlabel + "1 signal minus MCP signal " + mLongName + " detector";
	fSortU1Mcp = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder, "U1-MCP [TDC bins]");
	
	hname = "SortCheck_" + mUlabel + "2";
	htitle = mUlabel + "2 signal minus MCP signal " + mLongName + " detector";
	fSortU2Mcp = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder, "U2-MCP [TDC bins]");
	
	hname = "SortCheck_" + mVlabel + "1";
	htitle = mVlabel + "1 signal minus MCP signal " + mLongName + " detector";
	fSortV1Mcp = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder, "V1-MCP [TDC bins]");
	
	hname = "SortCheck_" + mVlabel + "2";
	htitle = mVlabel + "2 signal minus MCP signal " + mLongName + " detector";
	fSortV2Mcp = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder, "V2-MCP [TDC bins]");
	
	hname = "SortCheck_" + mWlabel + "1";
	htitle = mWlabel + "1 signal minus MCP signal " + mLongName + " detector";
	fSortW1Mcp = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder, "W1-MCP [TDC bins]");
	
	hname = "SortCheck_" + mWlabel + "2";
	htitle = mWlabel + "2 signal minus MCP signal " + mLongName + " detector";
	fSortW2Mcp = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder, "W2-MCP [TDC bins]");
	
	
	// Layer spectra
	folder = basefolder + "/" + mShortName + "_sort/det/layers";
	hname = mUlabel + "_sort";
	htitle = "Position on " + mUlabel + " wire sorted hits";
	fSortU = MakeH1<TH1I> (hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "[mm]");
	
	hname = mVlabel + "_sort";
	htitle = "Position on " + mVlabel + " wire sorted hits";
	fSortV = MakeH1<TH1I> (hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "[mm]");
	
	hname = mWlabel + "_sort";
	htitle = "Position on " + mWlabel + " wire sorted hits";
	fSortW = MakeH1<TH1I> (hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "[mm]");
	
	hname = "XY_" + mUlabel + mVlabel + "_sort";
	htitle = "XY position from wire " + mUlabel + " and " + mVlabel;
	fSortXY_uv = MakeH2<TH2I> (hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]", "Y [mm]");
	
	hname = "XY_" + mUlabel + mWlabel + "_sort";
	htitle = "XY position from wire " + mUlabel + " and " + mWlabel;
	fSortXY_uw = MakeH2<TH2I> (hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]", "Y [mm]");
	
	hname = "XY_" + mVlabel + mWlabel + "_sort";
	htitle = "XY position from wire " + mVlabel + " and " + mWlabel;
	fSortXY_vw = MakeH2<TH2I> (hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]", "Y [mm]");
	
	
	// Histograms for layer overlay check
	folder = basefolder + "/" + mShortName + "_sort/det/overlay";
	
	hname = "Y" + mUlabel + mVlabel + "_Y" + mUlabel + mWlabel;
	hxtitle = "y(" + mUlabel + mVlabel + ") - y(" + mUlabel + mWlabel + ") [mm]";
	hytitle = "y(" + mUlabel + mWlabel + ") [mm]";
	htitle = hytitle + " vs. " + hxtitle;
	fYuv_yuw = MakeH2<TH2I>(hname, htitle, hist_xy_bins/2, hist_xy_min/10, hist_xy_max/10, hist_xy_bins, hist_xy_min, hist_xy_max, folder, hxtitle, hytitle);
	
	hname = "Y" + mVlabel + mWlabel + "_Y" + mUlabel + mVlabel;
	hxtitle = "y(" + mVlabel + mWlabel + ") - y(" + mUlabel + mVlabel + ") [mm]";
	hytitle = "y(" + mUlabel + mVlabel + ") [mm]";
	htitle = hytitle + " vs. " + hxtitle;
	fYvw_yuv = MakeH2<TH2I>(hname, htitle, hist_xy_bins/2, hist_xy_min/10, hist_xy_max/10, hist_xy_bins, hist_xy_min, hist_xy_max, folder, hxtitle, hytitle);
	
	hname = "Y" + mUlabel + mWlabel + "_Y" + mVlabel + mWlabel;
	hxtitle = "y(" + mUlabel + mWlabel + ") - y(" + mVlabel + mWlabel + ") [mm]";
	hytitle = "y(" + mVlabel + mWlabel + ") [mm]";
	htitle = hytitle + " vs. " + hxtitle;
	fYuw_yvw = MakeH2<TH2I>(hname, htitle, hist_xy_bins/2, hist_xy_min/10, hist_xy_max/10, hist_xy_bins, hist_xy_min, hist_xy_max, folder, hxtitle, hytitle);
	
	hname = "X" + mUlabel + mVlabel + "_X" + mUlabel + mWlabel;
	hxtitle = "x(" + mUlabel + mVlabel + ") - x(" + mUlabel + mWlabel + ") [mm]";
	hytitle = "x(" + mUlabel + mWlabel + ") [mm]";
	htitle = hytitle + " vs. " + hxtitle;
	fXuv_xuw = MakeH2<TH2I>(hname, htitle, hist_xy_bins/2, hist_xy_min/10, hist_xy_max/10, hist_xy_bins, hist_xy_min, hist_xy_max, folder, hxtitle, hytitle);
	
	hname = "X" + mVlabel + mWlabel + "_X" + mUlabel + mVlabel;
	hxtitle = "x(" + mVlabel + mWlabel + ") - x(" + mUlabel + mVlabel + ") [mm]";
	hytitle = "x(" + mUlabel + mVlabel + ") [mm]";
	htitle = hytitle + " vs. " + hxtitle;
	fXvw_xuv = MakeH2<TH2I>(hname, htitle, hist_xy_bins/2, hist_xy_min/10, hist_xy_max/10, hist_xy_bins, hist_xy_min, hist_xy_max, folder, hxtitle, hytitle);
	
	hname = "X" + mUlabel + mWlabel + "_X" + mVlabel + mWlabel;
	hxtitle = "x(" + mUlabel + mWlabel + ") - x(" + mVlabel + mWlabel + ") [mm]";
	hytitle = "x(" + mVlabel + mWlabel + ") [mm]";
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

	// Condition for the delay line signal ranges
	folder = basefolder + "/" + mShortName + "/Sort";
	cname = "c_Sort_" + mUlabel + "1";
	ctitle = "Window for allowed difference between " + mUlabel + "1 signal and MCP";
	hname = "SortCheck_" + mUlabel + "1";
	fconSortU1 = MakeWinCon(cname, ctitle, hname, folder);
	
	cname = "c_Sort_" + mUlabel + "2";
	ctitle = "Window for allowed difference between " + mUlabel + "2 signal and MCP";
	hname = "SortCheck_" + mUlabel + "2";
	fconSortU2 = MakeWinCon(cname, ctitle, hname, folder);
	
	cname = "c_Sort_" + mVlabel + "1";
	ctitle = "Window for allowed difference between " + mVlabel + "1 signal and MCP";
	hname = "SortCheck_" + mVlabel + "1";
	fconSortV1 = MakeWinCon(cname, ctitle, hname, folder);
	
	cname = "c_Sort_" + mVlabel + "2";
	ctitle = "Window for allowed difference between " + mVlabel + "2 signal and MCP";
	hname = "SortCheck_" + mVlabel + "2";
	fconSortV2 = MakeWinCon(cname, ctitle, hname, folder);
	
	cname = "c_Sort_" + mWlabel + "1";
	ctitle = "Window for allowed difference between " + mWlabel + "1 signal and MCP";
	hname = "SortCheck_" + mWlabel + "1";
	fconSortW1 = MakeWinCon(cname, ctitle, hname, folder);
	
	cname = "c_Sort_" + mWlabel + "2";
	ctitle = "Window for allowed difference between " + mWlabel + "2 signal and MCP";
	hname = "SortCheck_" + mWlabel + "2";
	fconSortW2 = MakeWinCon(cname, ctitle, hname, folder);
	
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
	if (mUseReconstruct)
		fReconstruct = new TRemiUnpackProcReconstruct (fConfigFile, particle);
	
}

/**
 * \brief Destructor
 */
TRemiUnpackProcHexAnode::~TRemiUnpackProcHexAnode()
{
	if (mIsHole)
		delete fHole;
	if (mUseReconstruct)
		delete fReconstruct;
}

/**
 * \brief calculate positions of current event
 * 
 */
void TRemiUnpackProcHexAnode::CalculatePosition()
{
	SortDetecor();
	
	if (mUseReconstruct);
		Reconstruct();
}


/**
* \brief Sort detector and calculate positions
*/
void TRemiUnpackProcHexAnode::SortDetecor()
{
	// Create references to input vectors
	std::vector<Float_t> &VectorMcp = fRawData->fiTDC[mTdcChanMCP];
	std::vector<Float_t> &VectorU1 = fRawData->fiTDC[mTdcChanU1];
	std::vector<Float_t> &VectorU2 = fRawData->fiTDC[mTdcChanU2];
	std::vector<Float_t> &VectorV1 = fRawData->fiTDC[mTdcChanV1];
	std::vector<Float_t> &VectorV2 = fRawData->fiTDC[mTdcChanV2];
	std::vector<Float_t> &VectorW1 = fRawData->fiTDC[mTdcChanW1];
	std::vector<Float_t> &VectorW2 = fRawData->fiTDC[mTdcChanW2];
	
	// Fill some histograms
	fU1Hits->Fill(VectorU1.size());
	fU2Hits->Fill(VectorU2.size());
	fV1Hits->Fill(VectorV1.size());
	fV2Hits->Fill(VectorV2.size());
	fW1Hits->Fill(VectorW1.size());
	fW2Hits->Fill(VectorW2.size());
	fU1McpHits->Fill(mNumTofHits, VectorU1.size());
	fU2McpHits->Fill(mNumTofHits, VectorU2.size());
	fV1McpHits->Fill(mNumTofHits, VectorV1.size());
	fV2McpHits->Fill(mNumTofHits, VectorV2.size());
	fW1McpHits->Fill(mNumTofHits, VectorW1.size());
	fW2McpHits->Fill(mNumTofHits, VectorW2.size());
	
	mDetectorHits.clear();
	std::vector<Float_t>::iterator u1It, u2It, v1It, v2It, w1It, w2It;
	Char_t RandomWalk, LayerEventMask; 
	
	std::vector<Float_t>::iterator McpIt = VectorMcp.begin();
	while (McpIt != VectorMcp.end())
	{
		RandomWalk = fRandom.Integer(8); // Variable is assigned a random value to deside on which side of the detector one should start searching a hit
		// Construct a bitmask to see which layers have content fulfilling the timesum to the current McpValue
		LayerEventMask = ( (RandomWalk & 0x1) ? FindSingleLayerEvent(u1It, u2It, VectorU1, VectorU2, *McpIt, fconTsum_u, fconSortU1, fconSortU2, fAllTsum_u) : FindSingleLayerEvent(u2It, u1It, VectorU2, VectorU1, *McpIt, fconTsum_u, fconSortU2, fconSortU1, fAllTsum_u) ) + ( (RandomWalk & 0x2) ? FindSingleLayerEvent(v1It, v2It, VectorV1, VectorV2, *McpIt, fconTsum_v, fconSortV1, fconSortV2, fAllTsum_v) : FindSingleLayerEvent(v2It, v1It, VectorV2, VectorV1, *McpIt, fconTsum_v, fconSortV2, fconSortV1, fAllTsum_v) ) * 2 + ( (RandomWalk & 0x4) ? FindSingleLayerEvent(w1It, w2It, VectorW1, VectorW2, *McpIt, fconTsum_w, fconSortW1, fconSortW2, fAllTsum_w) : FindSingleLayerEvent(w2It, w1It, VectorW2, VectorW1, *McpIt, fconTsum_w, fconSortW2, fconSortW1, fAllTsum_w) ) * 4;
		
		// We have to distiguish which wires have hat valid hits
		switch (LayerEventMask)
		{
			case 7 : // All wires
				AddUVWPosition(*McpIt, *u1It, *u2It, *v1It, *v2It, *w1It, *w2It);
				// Erase used times from delay line and MCP hit vectors
				u1It = VectorU1.erase(u1It);
				u2It = VectorU2.erase(u2It);
				v1It = VectorV1.erase(v1It);
				v2It = VectorV2.erase(v2It);
				w1It = VectorW1.erase(w1It);
				w2It = VectorW2.erase(w2It);
				McpIt = VectorMcp.erase(McpIt);
				break;
			case 6 : // V and W wire
				AddVWPosition(*McpIt, *v1It, *v2It, *w1It, *w2It);
				v1It = VectorV1.erase(v1It);
				v2It = VectorV2.erase(v2It);
				w1It = VectorW1.erase(w1It);
				w2It = VectorW2.erase(w2It);
				McpIt = VectorMcp.erase(McpIt);
				break;
			case 5 : // U and W wire
				AddUWPosition(*McpIt, *u1It, *u2It, *w1It, *w2It);
				// Erase used times from delay line and MCP hit vectors
				u1It = VectorU1.erase(u1It);
				u2It = VectorU2.erase(u2It);
				w1It = VectorW1.erase(w1It);
				w2It = VectorW2.erase(w2It);
				McpIt = VectorMcp.erase(McpIt);
				break;
			case 3 : // U and V wires
				AddUVPosition(*McpIt, *u1It, *u2It, *v1It, *v2It);
				// Erase used times from delay line and MCP hit vectors
				u1It = VectorU1.erase(u1It);
				u2It = VectorU2.erase(u2It);
				v1It = VectorV1.erase(v1It);
				v2It = VectorV2.erase(v2It);
				McpIt = VectorMcp.erase(McpIt);
				break;
			case 4 : // only W wire - not sufficient
			case 2 : // only V wire - not sufficient
			case 1 : // only U wire - not sufficient
			case 0 : // no wire
			default :
				++ McpIt;
				break;
		}
			
	}
	
	// Fill spectra showing sorting efficiency
	fSortedEvents->Fill(mDetectorHits.size());
	fSortvsMcpHits->Fill(mNumTofHits, mDetectorHits.size());
	if (mNumTofHits)
		fSortedYield->Fill(static_cast<Float_t>(mDetectorHits.size())/static_cast<Float_t>(mNumTofHits));
	
}

/** 
* \brief Calculates position for a hit where we only have a valid hit on the U and V wire
*/
void TRemiUnpackProcHexAnode::AddUVPosition(Float_t McpValue, Float_t U1Value, Float_t U2Value, Float_t V1Value, Float_t V2Value)
{
	Float_t uvalue = GetScaledUvalue ( U1Value - U2Value );
	Float_t vvalue = GetScaledVvalue ( V1Value - V2Value );
	Float_t xvalue = CalculateXfromUV(uvalue, vvalue);
	Float_t yvalue = CalculateYfromUV(uvalue, vvalue);
	
	AddXYPosition(McpValue, xvalue, yvalue);
	
	// Fill spectra
	fSortU->Fill(uvalue);
	fSortV->Fill(vvalue);
	fSortXY_uv->Fill(xvalue, yvalue);
	Float_t usum = U1Value + U2Value - 2 * McpValue;
	Float_t vsum = V1Value + V2Value - 2 * McpValue;
	fSortTsum_u->Fill(usum);
	fSortTsum_v->Fill(vsum);
	fSortU_Tsum_u->Fill(uvalue, usum);
	fSortV_Tsum_v->Fill(vvalue, vsum);
	fSortU1Mcp->Fill(U1Value - McpValue);
	fSortU2Mcp->Fill(U2Value - McpValue);
	fSortV1Mcp->Fill(V1Value - McpValue);
	fSortV2Mcp->Fill(V2Value - McpValue);
	
}

/** 
* \brief Calculates position for a hit where we only have a valid hit on the U and W wire
*/
void TRemiUnpackProcHexAnode::AddUWPosition(Float_t McpValue, Float_t U1Value, Float_t U2Value, Float_t W1Value, Float_t W2Value)
{
	Float_t uvalue = GetScaledUvalue ( U1Value - U2Value );
	Float_t wvalue = GetScaledWvalue ( W1Value - W2Value );
	Float_t xvalue = CalculateXfromUW(uvalue, wvalue);
	Float_t yvalue = CalculateYfromUW(uvalue, wvalue);
	
	AddXYPosition(McpValue, xvalue, yvalue);
	
	// Fill spectra
	fSortU->Fill(uvalue);
	fSortW->Fill(wvalue);
	fSortXY_uw->Fill(xvalue, yvalue);
	Float_t usum = U1Value + U2Value - 2 * McpValue;
	Float_t wsum = W1Value + W2Value - 2 * McpValue;
	fSortTsum_u->Fill(usum);
	fSortTsum_w->Fill(wsum);
	fSortU_Tsum_u->Fill(uvalue, usum);
	fSortW_Tsum_w->Fill(wvalue, wsum);
	fSortU1Mcp->Fill(U1Value - McpValue);
	fSortU2Mcp->Fill(U2Value - McpValue);
	fSortW1Mcp->Fill(W1Value - McpValue);
	fSortW2Mcp->Fill(W2Value - McpValue);
	
}

/** 
* \brief Calculates position for a hit where we only have a valid hit on the V and W wire
*/
void TRemiUnpackProcHexAnode::AddVWPosition(Float_t McpValue, Float_t V1Value, Float_t V2Value, Float_t W1Value, Float_t W2Value)
{
	Float_t vvalue = GetScaledVvalue ( V1Value - V2Value );
	Float_t wvalue = GetScaledWvalue ( W1Value - W2Value );
	Float_t xvalue = CalculateXfromVW(vvalue, wvalue);
	Float_t yvalue = CalculateYfromVW(vvalue, wvalue);
	
	AddXYPosition(McpValue, xvalue, yvalue);
	
	// Fill spectra
	fSortV->Fill(vvalue);
	fSortW->Fill(wvalue);
	fSortXY_vw->Fill(xvalue, yvalue);
	Float_t vsum = V1Value + V2Value - 2 * McpValue;
	Float_t wsum = W1Value + W2Value - 2 * McpValue;
	fSortTsum_u->Fill(vsum);
	fSortTsum_w->Fill(wsum);
	fSortV_Tsum_v->Fill(vvalue, vsum);
	fSortW_Tsum_w->Fill(wvalue, wsum);
	fSortV1Mcp->Fill(V1Value - McpValue);
	fSortV2Mcp->Fill(V2Value - McpValue);
	fSortW1Mcp->Fill(W1Value - McpValue);
	fSortW2Mcp->Fill(W2Value - McpValue);
	
}

/**
* \brief Calculates position for a hit where he have a valid hit on each wire
*/
void TRemiUnpackProcHexAnode::AddUVWPosition(Float_t McpValue, Float_t U1Value, Float_t U2Value, Float_t V1Value, Float_t V2Value, Float_t W1Value, Float_t W2Value)
{
	Float_t uvalue = GetScaledUvalue ( U1Value - U2Value );
	Float_t vvalue = GetScaledVvalue ( V1Value - V2Value );
	Float_t wvalue = GetScaledWvalue ( W1Value - W2Value );
	
	TRemiXY XY_uv ( CalculateXfromUV(uvalue, vvalue), CalculateYfromUV(uvalue, vvalue) );
	TRemiXY XY_uw ( CalculateXfromUW(uvalue, wvalue), CalculateYfromUW(uvalue, wvalue) );
	TRemiXY XY_vw ( CalculateXfromVW(vvalue, wvalue), CalculateYfromVW(vvalue, wvalue) );
	TRemiXY XY_final (0,0);
	
	// Now we have three different XY positions and combine them to find the final values
	
	// Generate a bitmask that contains the information which distances between points are in the limit
	Short_t DistancesInLimit = (XY_uv.Distance(XY_uw) < fParaPos->distancemax) + (XY_uv.Distance(XY_vw) < fParaPos->distancemax) * 2 + (XY_uw.Distance(XY_vw) < fParaPos->distancemax) * 4; 
	
	switch (DistancesInLimit)
	{
		case 7 :	// All distances in limit
			XY_final = (XY_uv + XY_uw + XY_vw) / 3.;
			break;
		case 6 :	// Distances uv-vw and uw-vw in limits
			XY_final = (XY_uv + XY_uw + XY_vw * 2.) / 4.;
			break;
		case 5 :	// Distances uv-uw and uw-vw in limits
			XY_final = (XY_uv + XY_uw * 2. + XY_vw) / 4.;
			break;
		case 3 :	// Distances uv-uw and uv-vw in limits
			XY_final = (XY_uv * 2. + XY_uw + XY_vw) / 4.;
			break;
		case 4 :	// Only distance uw-vw in limit
			XY_final = (XY_uw + XY_vw) / 2.;
			break;
		case 2 :	// Only distance uv-vw in limit
			XY_final = (XY_uv + XY_vw) / 2.;
			break;
		case 1 :	// Only distance uv-uw in limit
			XY_final = (XY_uv + XY_uw) / 2.;
			break;
		case 0 :	// No distance in limit: Take a random position
		default :
			Int_t choice = fRandom.Integer(3);
			switch (choice)
			{
				case 0 : XY_final = XY_uv; break;
				case 1 : XY_final = XY_uw; break;
				case 2 : XY_final = XY_vw; break;
				default : break;
			}
			break;
	}
	
	AddXYPosition(McpValue, XY_final.X(), XY_final.Y());
	
	// Fill spectra
	fSortU->Fill(uvalue);
	fSortV->Fill(vvalue);
	fSortW->Fill(wvalue);
	fSortXY_uv->Fill(XY_uv.X(), XY_uv.Y());
	fSortXY_uw->Fill(XY_uw.X(), XY_uw.Y());
	fSortXY_vw->Fill(XY_vw.X(), XY_vw.Y());
	fYuv_yuw->Fill(XY_uv.Y() - XY_uw.Y(), XY_uw.Y());
	fXuv_xuw->Fill(XY_uv.X() - XY_uw.X(), XY_uw.X());
	fYuw_yvw->Fill(XY_uw.Y() - XY_vw.Y(), XY_vw.Y());
	fXuw_xvw->Fill(XY_uw.X() - XY_vw.X(), XY_vw.X());
	fYvw_yuv->Fill(XY_vw.Y() - XY_uv.Y(), XY_uv.Y());
	fXvw_xuv->Fill(XY_vw.X() - XY_uv.X(), XY_uv.X());
	Float_t usum = U1Value + U2Value - 2 * McpValue;
	Float_t vsum = V1Value + V2Value - 2 * McpValue;
	Float_t wsum = W1Value + W2Value - 2 * McpValue;
	fSortTsum_u->Fill(usum);
	fSortTsum_u->Fill(vsum);
	fSortTsum_w->Fill(wsum);
	fSortU_Tsum_u->Fill(uvalue, usum);
	fSortV_Tsum_v->Fill(vvalue, vsum);
	fSortW_Tsum_w->Fill(wvalue, wsum);
	fSortU1Mcp->Fill(U1Value - McpValue);
	fSortU2Mcp->Fill(U2Value - McpValue);
	fSortV1Mcp->Fill(V1Value - McpValue);
	fSortV2Mcp->Fill(V2Value - McpValue);
	fSortW1Mcp->Fill(W1Value - McpValue);
	fSortW2Mcp->Fill(W2Value - McpValue);
}


/**
 * \brief Adds a calculated position to the list of detector hits
 * \param McpValue Mcp hit time
 * \param XValue X position
 * \param YValue Y position
 */
void TRemiUnpackProcHexAnode::AddXYPosition(Float_t McpValue, Float_t Xvalue, Float_t Yvalue)
{
	TRemiDetectorHit newhit = TRemiDetectorHit(CalculateSingleTof(McpValue), Xvalue, Yvalue);
	newhit.SetIndex(mDetectorHits.size());
	newhit.Rotate(fParaPos->phi);
	mDetectorHits.push_back(newhit);
	
}


void TRemiUnpackProcHexAnode::Reconstruct()
{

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

/** \brief Scales the raw difference U1 - U2 to the final U value */
Float_t TRemiUnpackProcHexAnode::GetScaledUvalue(Float_t Udiff)
{
	return Udiff * fParaPos->scaleU * fParaPos->size_mm / fParaPos->size_raw;
}

/** \brief Scales the raw difference V1 - V2 to the final V value */
Float_t TRemiUnpackProcHexAnode::GetScaledVvalue(Float_t Vdiff)
{
	return Vdiff * fParaPos->scaleV * fParaPos->size_mm / fParaPos->size_raw;
}

/** \brief Scales the raw difference W1 - W2 to the final W value */
Float_t TRemiUnpackProcHexAnode::GetScaledWvalue(Float_t Wdiff)
{
	return Wdiff * fParaPos->scaleW * fParaPos->size_mm / fParaPos->size_raw + fParaPos->shiftW;
}

/** \brief Calculates the X position from U and V values */
Float_t TRemiUnpackProcHexAnode::CalculateXfromUV(Float_t Uvalue, Float_t Vvalue)
{
	return Uvalue - fParaPos->xo;
}

/** \brief Calculates the Y position from U and V values */
Float_t TRemiUnpackProcHexAnode::CalculateYfromUV(Float_t Uvalue, Float_t Vvalue)
{
	return 0.57735 * Uvalue - 1.1547 * Vvalue - fParaPos->yo;
}

/** \brief Calculates the X position from U and W values */
Float_t TRemiUnpackProcHexAnode::CalculateXfromUW(Float_t Uvalue, Float_t Wvalue)
{
	return Uvalue - fParaPos->xo;
}

/** \brief Calculates the Y position from U and W values */
Float_t TRemiUnpackProcHexAnode::CalculateYfromUW(Float_t Uvalue, Float_t Wvalue)
{
	return - 0.57735 * Uvalue - 1.1547 * Wvalue - fParaPos->yo;
}

/** \brief Calculates the X position from V and W values */
Float_t TRemiUnpackProcHexAnode::CalculateXfromVW(Float_t Vvalue, Float_t Wvalue)
{
	return Vvalue - Wvalue - fParaPos->xo;
}

/** \brief Calculates the Y position from V and W values */
Float_t TRemiUnpackProcHexAnode::CalculateYfromVW(Float_t Vvalue, Float_t Wvalue)
{
	return  - 0.57735 * Vvalue - 0.57735 * Wvalue - fParaPos->yo;
}



ClassImp(TRemiUnpackProcHexAnode);
