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
	TString fieldname, basename="unp_", hname, htitle, folder, basefolder = "Unpack", cname, ctitle, paraname, hxtitle, hytitle, pname, ptitle;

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
	
	paraname = "Par" + mShortName + " sort " + mYlabel;
	fParaSortY = MakeParam<TRemiDelaylineSortParameter>(paraname, folder);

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
		fRecoSwapX = std::vector<TH1I*> (mNumHits);
		fRecoSwapY = std::vector<TH1I*> (mNumHits);
		fRecoDelayX = std::vector<TH1I*> (mNumHits);
		fRecoDelayY = std::vector<TH1I*> (mNumHits);
		fRecoMcp = std::vector<TH1I*> (mNumHits);
	}
	for (ULong_t i=0; i<mNumHits; i++)
	{

		if (mUseReconstruct)
		{
			// Reconstruction spectra
			folder = basefolder + "/" + mShortName + (i+1) + "/dline/reco";

			hname = "RecoSwap_" + mXlabel + (i+1);
			htitle = "No. of swapped delayline signals " + mXlabel + " layer, hit " + (i+1);
			fRecoSwapX[i] = MakeH1<TH1I>(hname, htitle, 3, 0, 3, folder);

			hname = "RecoSwap_" + mYlabel + (i+1);
			htitle = "No. of swapped delayline signals " + mYlabel + " layer, hit " + (i+1);
			fRecoSwapY[i] = MakeH1<TH1I>(hname, htitle, 3, 0, 3, folder);

			hname = "RecoDel_" + mXlabel + (i+1);
			htitle = "Reconstructed delayline signals " + mXlabel + " layer, hit " + (i+1);
			fRecoDelayX[i] = MakeH1<TH1I>(hname, htitle, 3, -1, 2, folder, "-1: left side, 0: none, 1: right side");

			hname = "RecoDel_" + mYlabel + (i+1);
			htitle = "Reconstructed delayline signals " + mYlabel + " layer, hit " + (i+1);
			fRecoDelayY[i] = MakeH1<TH1I>(hname, htitle, 3, -1, 2, folder, "-1: left side, 0: none, 1: right side");

			hname = "RecoMcp_" + mShortName + (i+1);
			htitle = "Reconstructed MCP signals " + mLongName + " hit " + (i+1);
			hxtitle = "0: none, 1: from " + mXlabel + ", 2: from " + mYlabel;
			fRecoMcp[i] = MakeH1<TH1I>(hname, htitle, 3, 0, 3, folder, hxtitle);
		}
		

	}

	if (mUseReconstruct)
	{
		folder = basefolder + "/" + mShortName + "1/dline/reco";
		hname = "RecoSort_" + mShortName;
		htitle = "Swaps performed by bubble sort after reconstruction for " + mLongName;
		fRecoSortEvents = MakeH1<TH1I>(hname, htitle, (mNumHits*(mNumHits-1)/2+1), 0, (mNumHits*(mNumHits-1)/2+1), folder);
	}
	
	folder = basefolder + "/" + mShortName + "_all/dline";
	
	// Time-sum spectra
	
	hname = "Tsum_" + mXlabel + "_all";
	htitle = "Time sum " + mXlabel + " wire all hits";
	fAllTsum_x = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder, "[TDC bins]");
	
	hname = "Tsum_" + mYlabel + "_all";
	htitle = "Time sum " + mYlabel + " wire all hits";
	fAllTsum_y = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder, "[TDC bins]");
	
	folder = basefolder + "/" + mShortName + "_sort/dline";
	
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
	if (mUseAll)
		hname = "Tsum_" + mXlabel + "_all";
	else
		hname = "Tsum_" + mXlabel + "1";
	fconTsum_x = MakeWinCon(cname, ctitle, hist_tsum_min, hist_tsum_max, hname, folder);

	cname = "c_Tsum_" + mYlabel;
	ctitle = "Time sum condition " + mYlabel + " wire";
	if (mUseAll)
		hname = "Tsum_" + mYlabel + "_all";
	else
		hname = "Tsum_" + mYlabel + "1";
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
	mVectorX1 = std::vector<Int_t> ();
	mVectorX2 = std::vector<Int_t> ();
	mVectorY1 = std::vector<Int_t> ();
	mVectorY2 = std::vector<Int_t> ();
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
	
	mDetectorHits.clear();
	Int_t x1, x2, xsum, y1, y2, ysum;
	Double_t xvalue, yvalue;
	Double_t det_px2mm = fParaPos->size_mm / fParaPos->size_raw;
	
	for (std::vector<Int_t>::iterator McpIt = mVectorMcp.begin(); McpIt != mVectorMcp.end(); ++McpIt)
	{
		if ( FindSingleLayerEvent(x1, x2, xsum, mVectorX1, mVectorX2, *McpIt, fconTsum_x, fParaSortX, fAllTsum_x) && FindSingleLayerEvent(y1, y2, ysum, mVectorY1, mVectorY2, *McpIt, fconTsum_y, fParaSortY, fAllTsum_y))
		{
			xvalue = det_px2mm * fParaPos->scaleX * ( static_cast<Float_t>( x1 - x2 ) + static_cast<Float_t>(fRandom.Rndm()) - 0.5 ) - fParaPos->xo;
			yvalue = det_px2mm * fParaPos->scaleY * ( static_cast<Float_t>( y1 - y2 ) + static_cast<Float_t>(fRandom.Rndm()) - 0.5 ) - fParaPos->yo;
			
			TRemiDetectorHit newhit = TRemiDetectorHit(CalculateSingleTof(*McpIt), xvalue, yvalue);
			mDetectorHits.push_back(newhit);
			
			// Fill spectra
			fSortTsum_x->Fill(xsum);
			fSortTsum_y->Fill(ysum);
			fSortX_Tsum_x->Fill(xvalue, xsum);
			fSortY_Tsum_y->Fill(yvalue, ysum);
		}
	}
}


/**
 * \brief Reconstruction routines applied before any position finding
 */
void TRemiUnpackProcDelayline::ReconstructRaw ()
{
	Int_t result;

	// Permute hits of MCP and position signals to find events fulfilling time-sum condition
	if (fParaReconst->useTsumCheckHits)
	{
		for (UInt_t i=0; i<mNumHits; i++)
		{

			result = fReconstruct->TsumCheckHits(fRawData->fiTDC[mTdcChanX1], fRawData->fiTDC[mTdcChanX2], fRawData->fiTDC[mTdcChanMCP], fconTsum_x, i);
			fRecoSwapX[i]->Fill(result);
			result = fReconstruct->TsumCheckHits(fRawData->fiTDC[mTdcChanY1], fRawData->fiTDC[mTdcChanY2], fRawData->fiTDC[mTdcChanMCP], fconTsum_y, i);
			fRecoSwapY[i]->Fill(result);
		}
	}

	// Reconstruct a missing delayline-signal if the other signal and the MCP signal are available
	if (fParaReconst->useRecoDelayline)
	{
		for (UInt_t i=0; i<mNumHits; i++)
		{
			if (fcon_tstart->Test(fRawData->fiTDC[mTdcChanMCP][i]))
			{
				result = fReconstruct->RecoDelayline(fRawData->fiTDC[mTdcChanX1][i], fRawData->fiTDC[mTdcChanX2][i], fRawData->fiTDC[mTdcChanMCP][i], (fconTsum_x->GetXLow() + fconTsum_x->GetXUp())/2 + fParaReconst->TsumCenter1);
				fRecoDelayX[i]->Fill(result);
				result = fReconstruct->RecoDelayline(fRawData->fiTDC[mTdcChanY1][i], fRawData->fiTDC[mTdcChanY2][i], fRawData->fiTDC[mTdcChanMCP][i], (fconTsum_y->GetXLow() + fconTsum_y->GetXUp())/2 + fParaReconst->TsumCenter2);
				fRecoDelayY[i]->Fill(result);
			}
			else
			{
				fRecoDelayX[i]->Fill(0);
				fRecoDelayY[i]->Fill(0);
			}
		}
	}

	// Reconstruct a missing MCP signals
	if (fParaReconst->useRecoMCP)
	{
		Bool_t reconstructedMCP = kFALSE;
		for (UInt_t i=0; i<mNumHits; i++)
		{
			Bool_t notimesum = (!(fconTsum_x->Test(fRawData->fiTDC[mTdcChanX1][i] + fRawData->fiTDC[mTdcChanX2][i] - 2*fRawData->fiTDC[mTdcChanMCP][i]))) * (!(fconTsum_y->Test(fRawData->fiTDC[mTdcChanY1][i] + fRawData->fiTDC[mTdcChanY2][i] - 2*fRawData->fiTDC[mTdcChanMCP][i])));
			if ( (!fcon_tstart->Test(fRawData->fiTDC[mTdcChanMCP][i])) || (notimesum) )
			{
				// first try to reconstruct from X layer and check Y time-sum
				if ( fReconstruct->RecoMCP(fRawData->fiTDC[mTdcChanX1][i], fRawData->fiTDC[mTdcChanX2][i], fRawData->fiTDC[mTdcChanMCP][i], (fconTsum_x->GetXLow() + fconTsum_x->GetXUp())/2 + fParaReconst->TsumCenter1) && fconTsum_y->Test(fRawData->fiTDC[mTdcChanY1][i] + fRawData->fiTDC[mTdcChanY2][i] - 2 * fRawData->fiTDC[mTdcChanMCP][i]) )
				{
					reconstructedMCP = kTRUE;
					fRecoMcp[i]->Fill(1);
				}
				// then try to reconstruct from Y layer and check X time-sum
				else if ( fReconstruct->RecoMCP(fRawData->fiTDC[mTdcChanY1][i], fRawData->fiTDC[mTdcChanY2][i], fRawData->fiTDC[mTdcChanMCP][i], (fconTsum_y->GetXLow() + fconTsum_y->GetXUp())/2 + fParaReconst->TsumCenter2) && fconTsum_x->Test(fRawData->fiTDC[mTdcChanX1][i] + fRawData->fiTDC[mTdcChanX2][i] - 2 * fRawData->fiTDC[mTdcChanMCP][i]) )
				{
					reconstructedMCP = kTRUE;
					fRecoMcp[i]->Fill(2);
				}
				else
					fRecoMcp[i]->Fill(0);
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
					if ( (fcon_tstart->Test(fRawData->fiTDC[mTdcChanMCP][i])) && (fcon_tstart->Test(fRawData->fiTDC[mTdcChanMCP][i+1])) && (fRawData->fiTDC[mTdcChanMCP][i] > fRawData->fiTDC[mTdcChanMCP][i+1]) )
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
void TRemiUnpackProcDelayline::SwapNumbers (Int_t &one, Int_t &two)
{
	Int_t temp;
	temp = one;
	one = two;
	two = temp;
}


ClassImp(TRemiUnpackProcDelayline);
