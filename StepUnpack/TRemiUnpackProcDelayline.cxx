//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This class calculates the position of a hit on a delayline
//----------------------------------------------------------------

#include "TRemiUnpackProcDelayline.h"

/**
 * \brief Default constructor. Not to be used!
 */
TRemiUnpackProcDelayline::TRemiUnpackProcDelayline()
{
}

/**
 * \brief Constructor to directly build an object of this class using configuration file
 */
TRemiUnpackProcDelayline::TRemiUnpackProcDelayline(ConfigFile* UnpackConf, TString particle) :
	TRemiUnpackProcPos(UnpackConf, particle)
{
	TString fieldname, binsname, minname, maxname, basename="unp_", hname, htitle, folder, basefolder = "Unpack", cname, ctitle, paraname, hxtitle, hytitle, pname, ptitle;

	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//

	basename = basename + particle + "_";

	fieldname = basename + "xlabel";
	mXlabel = fConfigFile->read<TString>(fieldname.Data(), "x");
	fieldname = basename + "ylabel";
	mYlabel = fConfigFile->read<TString>(fieldname.Data(), "y");

	fieldname = basename + "tdc_x1";
	mTdcChanX1 = fConfigFile->read (fieldname.Data(), 1);
	fieldname = basename + "tdc_x2";
	mTdcChanX2 = fConfigFile->read (fieldname.Data(), 2);
	fieldname = basename + "tdc_y1";
	mTdcChanY1 = fConfigFile->read (fieldname.Data(), 3);
	fieldname = basename + "tdc_y2";
	mTdcChanY2 = fConfigFile->read (fieldname.Data(), 4);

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

	fieldname = basename + "use_reconstruct";
	mUseReconstruct = fConfigFile->read (fieldname.Data(), false);


	//-----------------//
	// Make Parameters //
	//-----------------//
	folder = basefolder + "/" + mShortName;
	paraname = "Par " + mShortName + " delayline";
	fParaPos = MakeParam<TRemiDelaylineParameter>(paraname, folder);
	
	paraname = "Par " + mShortName + " sort " + mXlabel;
	fParaSortX = MakeParam<TRemiDelaylineSortParameter>(paraname, folder);
	
	paraname = "Par " + mShortName + " sort " + mYlabel;
	fParaSortY = MakeParam<TRemiDelaylineSortParameter>(paraname, folder);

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

	if (mUseReconstruct)
	{
		folder = basefolder + "/" + mShortName + "1/dline/reco";
		hname = "RecoSort_" + mShortName;
		htitle = "Swaps performed by bubble sort after reconstruction for " + mLongName;
		fRecoSortEvents = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder);
	}
	
	// Total counts spectra
	folder = basefolder + "/" + mShortName + "_all/det/counts";
	
	hname = "X1Hits_" + mShortName;
	htitle = "No. of X1 Hits " + mLongName + " detector";
	fX1Hits = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder);
	
	hname = "X2Hits_" + mShortName;
	htitle = "No. of X2 Hits " + mLongName + " detector";
	fX2Hits = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder);
	
	hname = "Y1Hits_" + mShortName;
	htitle = "No. of Y1 Hits " + mLongName + " detector";
	fY1Hits = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder);
	
	hname = "Y2Hits_" + mShortName;
	htitle = "No. of Y2 Hits " + mLongName + " detector";
	fY2Hits = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder);
	
	hname = "X1HitsVsMcpHits_" + mShortName;
	htitle = "No. of X1 hits vs. MCP hits " + mLongName + " detector";
	fX1McpHits = MakeH2<TH2I> (hname, htitle, binsname, minname, maxname, binsname, minname, maxname, folder, "No. MCP hits", "No. X1 hits");
	
	hname = "X2HitsVsMcpHits_" + mShortName;
	htitle = "No. of X2 hits vs. MCP hits " + mLongName + " detector";
	fX2McpHits = MakeH2<TH2I> (hname, htitle, binsname, minname, maxname, binsname, minname, maxname, folder, "No. MCP hits", "No. X2 hits");
	
	hname = "Y1HitsVsMcpHits_" + mShortName;
	htitle = "No. of Y1 hits vs. MCP hits " + mLongName + " detector";
	fY1McpHits = MakeH2<TH2I> (hname, htitle, binsname, minname, maxname, binsname, minname, maxname, folder, "No. MCP hits", "No. Y1 hits");
	
	hname = "Y2HitsVsMcpHits_" + mShortName;
	htitle = "No. of Y2 hits vs. MCP hits " + mLongName + " detector";
	fY2McpHits = MakeH2<TH2I> (hname, htitle, binsname, minname, maxname, binsname, minname, maxname, folder, "No. MCP hits", "No. Y2 hits");
	
	
	// Time-sum spectra
	folder = basefolder + "/" + mShortName + "_all/det/tsum";
	
	hname = "Tsum_" + mXlabel + "_all";
	htitle = "Time sum " + mXlabel + " wire all hits";
	fAllTsum_x = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder, "[TDC bins]");
	
	hname = "Tsum_" + mYlabel + "_all";
	htitle = "Time sum " + mYlabel + " wire all hits";
	fAllTsum_y = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder, "[TDC bins]");
	
	// Time-sum spectra for sorted events
	folder = basefolder + "/" + mShortName + "_sort/det/tsum";
	
	hname = "Tsum_" + mXlabel + "_sort";
	htitle = "Time sum " + mXlabel + " wire sorted hits";
	fSortTsum_x = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder, "[TDC bins]");
	
	hname = "Tsum_" + mYlabel + "_sort";
	htitle = "Time sum " + mYlabel + " wire sorted hits";
	fSortTsum_y = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder, "[TDC bins]");
	
	hname = "TsumCo_" + mXlabel + "_sort";
	htitle = "Time sum vs. coordinate " + mXlabel + " wire sorted hits";
	hytitle = "Time sum " + mXlabel + " [TDC bins]";
	hxtitle = mXlabel + " [mm]";
	fSortX_Tsum_x = MakeH2<TH2I> (hname, htitle, hist_xy_bins/2, hist_xy_min, hist_xy_max, hist_tsum_bins/4, hist_tsum_min, hist_tsum_max, folder, hxtitle, hytitle);
	
	hname = "TsumCo_" + mYlabel + "_sort";
	htitle = "Time sum vs. coordinate " + mYlabel + " wire sorted hits";
	hytitle = "Time sum " + mYlabel + " [TDC bins]";
	hxtitle = mYlabel + " [mm]";
	fSortY_Tsum_y = MakeH2<TH2I> (hname, htitle, hist_xy_bins/2, hist_xy_min, hist_xy_max, hist_tsum_bins/4, hist_tsum_min, hist_tsum_max, folder, hxtitle, hytitle);
	
	// check histograms for sorting
	folder = basefolder + "/" + mShortName + "_sort/det";
	
	hname = "SortVsMcp_" + mShortName;
	htitle = "No. sorted events vs No. MCP hits " + mLongName;
	binsname = basename + "hist_hits_bins";
	minname = basename + "hist_hits_min";
	maxname = basename + "hist_hits_max";
	fSortvsMcpHits = MakeH2<TH2I>(hname, htitle, binsname,  minname, maxname, binsname,  minname, maxname, folder, "No. MCP hits", "No. sorted events");
	
	hname = "SortedYield_" + mShortName;
	htitle = "No. of sorted events / No. MCP events " + mLongName;
	binsname = basename + "hist_sortedyield_bins";
	minname = basename + "hist_sortedyield_min";
	maxname = basename + "hist_sortedyield_max";
	fSortedYield = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder);
	
	folder = basefolder + "/" + mShortName + "_sort/det/check";
	
	binsname = basename + "hist_sortcheck_bins";
	minname = basename + "hist_sortcheck_min";
	maxname = basename + "hist_sortcheck_max";
	
	hname = "SortCheckX1_" + mShortName;
	htitle = "X1 signal minus MCP signal " + mLongName + " detector";
	fSortX1Mcp = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder, "X1-MCP [TDC bins]");
	
	hname = "SortCheckX2_" + mShortName;
	htitle = "X2 signal minus MCP signal " + mLongName + " detector";
	fSortX2Mcp = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder, "X2-MCP [TDC bins]");
	
	hname = "SortCheckY1_" + mShortName;
	htitle = "Y1 signal minus MCP signal " + mLongName + " detector";
	fSortY1Mcp = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder, "Y1-MCP [TDC bins]");
	
	hname = "SortCheckY2_" + mShortName;
	htitle = "Y2 signal minus MCP signal " + mLongName + " detector";
	fSortY2Mcp = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder, "Y2-MCP [TDC bins]");
	
	if (mUseReconstruct)
	{
		// Reconstruction spectra
		folder = basefolder + "/" + mShortName + "_all/dline/reco";
		
		hname = "RecoSwap_" + mXlabel + "_all";
		htitle = "No. of swapped delayline signals " + mXlabel + " layer, all hit ";
		fAllRecoSwapX = MakeH1<TH1I>(hname, htitle, 3, 0, 3, folder);
		
		hname = "RecoSwap_" + mYlabel + "_all";
		htitle = "No. of swapped delayline signals " + mYlabel + " layer, all hits";
		fAllRecoSwapY = MakeH1<TH1I>(hname, htitle, 3, 0, 3, folder);
		
		hname = "RecoDel_" + mXlabel + "_all";
		htitle = "Reconstructed delayline signals " + mXlabel + " layer, all hits";
		fAllRecoDelayX = MakeH1<TH1I>(hname, htitle, 3, -1, 2, folder, "-1: left side, 0: none, 1: right side");
		
		hname = "RecoDel_" + mYlabel + "_all";
		htitle = "Reconstructed delayline signals " + mYlabel + " layer, all hits";
		fAllRecoDelayY = MakeH1<TH1I>(hname, htitle, 3, -1, 2, folder, "-1: left side, 0: none, 1: right side");
		
		hname = "RecoMcp_" + mShortName + "_all";
		htitle = "Reconstructed MCP signals " + mLongName + " all hits";
		hxtitle = "0: none, 1: from " + mXlabel + ", 2: from " + mYlabel;
		fAllRecoMcp = MakeH1<TH1I>(hname, htitle, 3, 0, 3, folder, hxtitle);
	}
		


	//-------------------//
	// Create conditions //
	//-------------------//
	folder = basefolder + "/TDC";
	fcon_tstart= MakeWinCon(condname_tstart, "Condition for good TDC channel contents", 0, 2200000, "Tdc_0_1", folder); // takes the tstart condition formerly created in TRemiUnpackProc or creates a new condition if it is not existing

	// Time sum conditions
	folder = basefolder + "/" + mShortName + "/Tsum";
	cname = "c_Tsum_" + mXlabel;
	ctitle = "Time sum condition " + mXlabel + " wire";
	hname = "Tsum_" + mXlabel + "_all";
	fconTsum_x = MakeWinCon(cname, ctitle, hist_tsum_min, hist_tsum_max, hname, folder);

	cname = "c_Tsum_" + mYlabel;
	ctitle = "Time sum condition " + mYlabel + " wire";
	hname = "Tsum_" + mYlabel + "_all";
	fconTsum_y = MakeWinCon(cname, ctitle, hist_tsum_min, hist_tsum_max, hname, folder);

	
	//-----------------//
	// Create pictures //
	//-----------------//
	folder = basefolder;
	
	// picture with Time Sums
	pname = "TimeSums_" + mShortName;
	ptitle = "Time sum conditions for " + mLongName;
	fPicTimeSums = MakePicture(pname, ptitle, folder, 1, 2);
	AddCondToPicture(fconTsum_x, fPicTimeSums, 0, 0);
	AddCondToPicture(fconTsum_y, fPicTimeSums, 0, 1);
	
	
	//---------------------------------//
	// Initialise other member objects //
	//---------------------------------//

	if (mUseReconstruct)
		fReconstruct = new TRemiUnpackProcReconstruct (fConfigFile, particle);
	
	mDetectorHits = std::vector<TRemiDetectorHit> ();
	
	InitVectors();

}

/**
 * \brief Destructor
 */
TRemiUnpackProcDelayline::~TRemiUnpackProcDelayline()
{
}

/** 
 * \brief Initialise vectors necessary for detector sorting
 */
void TRemiUnpackProcDelayline::InitVectors()
{
	mVectorX1 = std::vector<Float_t> ();
	mVectorX2 = std::vector<Float_t> ();
	mVectorY1 = std::vector<Float_t> ();
	mVectorY2 = std::vector<Float_t> ();
}

/**
 * \brief Fill vectors necessary for detector sorting with event data
 */
void TRemiUnpackProcDelayline::FillVectors()
{
	FillSingleVector(mVectorX1, mTdcChanX1);
	FillSingleVector(mVectorX2, mTdcChanX2);
	FillSingleVector(mVectorY1, mTdcChanY1);
	FillSingleVector(mVectorY2, mTdcChanY2);
}

/**
 * \brief calculate positions of current event
 *
 */
void TRemiUnpackProcDelayline::CalculatePosition()
{
	SortDetecor();
}

/**
 * \brief Sort detector and calculate positions
 */
void TRemiUnpackProcDelayline::SortDetecor()
{
	FillVectors();
	
	// Fill some histograms
	fX1Hits->Fill(mVectorX1.size());
	fX2Hits->Fill(mVectorX2.size());
	fY1Hits->Fill(mVectorY1.size());
	fY2Hits->Fill(mVectorY2.size());
	fX1McpHits->Fill(mNumTofHits, mVectorX1.size());
	fX2McpHits->Fill(mNumTofHits, mVectorX2.size());
	fY1McpHits->Fill(mNumTofHits, mVectorY1.size());
	fY2McpHits->Fill(mNumTofHits, mVectorY2.size());
	
	mDetectorHits.clear();
	Float_t xsum, ysum;
	std::vector<Float_t>::iterator x1It, x2It, y1It, y2It;
	Float_t xvalue, yvalue;
	Float_t det_px2mm = fParaPos->size_mm / fParaPos->size_raw;
	
	for (std::vector<Float_t>::iterator McpIt = mVectorMcp.begin(); McpIt != mVectorMcp.end(); ++McpIt)
	{
		if ( FindSingleLayerEvent(x1It, x2It, xsum, mVectorX1, mVectorX2, *McpIt, fconTsum_x, fParaSortX, fAllTsum_x) && FindSingleLayerEvent(y1It, y2It, ysum, mVectorY1, mVectorY2, *McpIt, fconTsum_y, fParaSortY, fAllTsum_y))
		{
			// We have found a matching time sum on each delay line wire. The iterators x1It, x2It, y1It amd y2It point to the corresponding times in the vectors
			xvalue = det_px2mm * fParaPos->scaleX * ( *x1It - *x2It + ( mUseRandomizer ? static_cast<Float_t>(fRandom.Rndm()) - 0.5 : 0 ) ) - fParaPos->xo;
			yvalue = det_px2mm * fParaPos->scaleY * ( *y1It - *y2It + ( mUseRandomizer ? static_cast<Float_t>(fRandom.Rndm()) - 0.5 : 0 ) ) - fParaPos->yo;
			
			TRemiDetectorHit newhit = TRemiDetectorHit(CalculateSingleTof(*McpIt), xvalue, yvalue);
			newhit.Rotate(fParaPos->phi);
			mDetectorHits.push_back(newhit);
			
			// Fill spectra
			fSortTsum_x->Fill(xsum);
			fSortTsum_y->Fill(ysum);
			fSortX_Tsum_x->Fill(xvalue, xsum);
			fSortY_Tsum_y->Fill(yvalue, ysum);
			fSortX1Mcp->Fill(*x1It - *McpIt);
			fSortX2Mcp->Fill(*x2It - *McpIt);
			fSortY1Mcp->Fill(*y1It - *McpIt);
			fSortY2Mcp->Fill(*y2It - *McpIt);
			
			// Erase used times from delay line hit vectors
			mVectorX1.erase(x1It);
			mVectorX2.erase(x2It);
			mVectorY1.erase(y1It);
			mVectorY2.erase(y2It);
		}
	}
	
	// Fill spectra showing sorting efficiency
	if (mNumTofHits)
	{
		fSortedYield->Fill(static_cast<Float_t>(mDetectorHits.size())/static_cast<Float_t>(mNumTofHits));
		fSortvsMcpHits->Fill(mNumTofHits, mDetectorHits.size());
	}
}


/**
 * \brief Reconstruction routines applied before any position finding
 */
void TRemiUnpackProcDelayline::ReconstructRaw ()
{
	Int_t result;


}

/**
 * \brief Swaps two complete HexAnode events
 *
 * This is used in the hand-written bubble-sort algorithm in ReconstructRaw()
 */
void TRemiUnpackProcDelayline::SwapEvents (Int_t hit1, Int_t hit2)
{
	SwapNumbers (fRawData->fiTDC[mTdcChanMCP][hit1], fRawData->fiTDC[mTdcChanMCP][hit2]);
	SwapNumbers (fRawData->fiTDC[mTdcChanX1][hit1], fRawData->fiTDC[mTdcChanX1][hit2]);
	SwapNumbers (fRawData->fiTDC[mTdcChanX2][hit1], fRawData->fiTDC[mTdcChanX2][hit2]);
	SwapNumbers (fRawData->fiTDC[mTdcChanY1][hit1], fRawData->fiTDC[mTdcChanY1][hit2]);
	SwapNumbers (fRawData->fiTDC[mTdcChanY2][hit1], fRawData->fiTDC[mTdcChanY2][hit2]);
}

/**
* \brief Swaps two numbers
*/
void TRemiUnpackProcDelayline::SwapNumbers (Float_t &one, Float_t &two)
{
	Float_t temp;
	temp = one;
	one = two;
	two = temp;
}


ClassImp(TRemiUnpackProcDelayline);
