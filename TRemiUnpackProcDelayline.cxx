//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This class calculates the position of a hit on a delayline
//----------------------------------------------------------------

#include "TRemiUnpackProcDelayline.h"

#include "TRandom3.h"

/**
 * \brief Default constructor. Not to be used!
 */
TRemiUnpackProcDelayline::TRemiUnpackProcDelayline()
{
}

/**
 * \brief Constructor to directly build an object of this class using configuration file
 */
TRemiUnpackProcDelayline::TRemiUnpackProcDelayline(TString ConfName, TString particle) : TRemiUnpackProcPos(ConfName, particle)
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
	paraname = "Par "; paraname = paraname + mShortName + " delayline";
	fParaPos = MakeParam<TRemiDelaylineParameter>(paraname, folder);

	if (mUseReconstruct)
	{
		paraname = "Par " + mShortName + " reconstruct";
		fParaReconst = MakeParam<TRemiReconstructParameter>(paraname, folder);
	}

	//-------------------//
	// Create histograms //
	//-------------------//
	fTsum_x = std::vector<TH1I*> (mNumHits);
	fTsum_y = std::vector<TH1I*> (mNumHits);
	fX_Tsum_x = std::vector<TH2I*> (mNumHits);
	fY_Tsum_y = std::vector<TH2I*> (mNumHits);
	fPattern = std::vector<TH1I*> (mNumHits);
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
		folder = basefolder + "/" + mShortName + (i+1) + "/dline";

		hname = "Pat_"; hname = hname + mShortName + (i+1);
		htitle = "Pattern "; htitle = htitle + mLongName + " hit " + (i+1);
		fPattern[i] = MakeH1<TH1I> (hname, htitle, 16, 0, 16, folder);

		// Time-sum spectra
		folder = basefolder + "/" + mShortName + (i+1) + "/dline/sum";

		hname = "Tsum_" + mXlabel + (i+1);
		htitle = "Time sum " + mXlabel + " wire hit " + (i+1);
		fTsum_x[i] = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder, "[TDC bins]");

		hname = "Tsum_" + mYlabel + (i+1);
		htitle = "Time sum " + mYlabel + " wire hit " + (i+1);
		fTsum_y[i] = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder, "[TDC bins]");

		hname = "TsumCo_" + mXlabel + (i+1);
		htitle = "Time sum vs. coordinate " + mXlabel + " wire hit " + (i+1);
		hytitle = "Time sum " + mXlabel + " [TDC bins]";
		hxtitle = mXlabel + " [mm]";
		fX_Tsum_x[i] = MakeH2<TH2I> (hname, htitle, hist_xy_bins/2, hist_xy_min, hist_xy_max, hist_tsum_bins/4, hist_tsum_min, hist_tsum_max, folder, hxtitle, hytitle);

		hname = "TsumCo_" + mYlabel + (i+1);
		htitle = "Time sum vs. coordinate " + mYlabel + " wire hit " + (i+1);
		hytitle = "Time sum " + mYlabel + " [TDC bins]";
		hxtitle = mYlabel + " [mm]";
		fY_Tsum_y[i] = MakeH2<TH2I> (hname, htitle, hist_xy_bins/2, hist_xy_min, hist_xy_max, hist_tsum_bins/4, hist_tsum_min, hist_tsum_max, folder, hxtitle, hytitle);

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
	
	if (mUseAll)
	{
		folder = basefolder + "/" + mShortName + "_all/dline";
		
		hname = "Pat_" + mShortName + "_all";
		htitle = "Pattern " + mLongName + " all hits";
		fAllPattern = MakeH1<TH1I> (hname, htitle, 16, 0, 16, folder);
		
		// Time-sum spectra
		folder = basefolder + "/" + mShortName + "_all/dline/sum";
		
		hname = "Tsum_" + mXlabel + "_all";
		htitle = "Time sum " + mXlabel + " wire all hits";
		fAllTsum_x = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder, "[TDC bins]");
		
		hname = "Tsum_" + mYlabel + "_all";
		htitle = "Time sum " + mYlabel + " wire all hits";
		fAllTsum_y = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder, "[TDC bins]");
		
		hname = "TsumCo_" + mXlabel + "_all";
		htitle = "Time sum vs. coordinate " + mXlabel + " wire all hits";
		hytitle = "Time sum " + mXlabel + " [TDC bins]";
		hxtitle = mXlabel + " [mm]";
		fAllX_Tsum_x = MakeH2<TH2I> (hname, htitle, hist_xy_bins/2, hist_xy_min, hist_xy_max, hist_tsum_bins/4, hist_tsum_min, hist_tsum_max, folder, hxtitle, hytitle);
		
		hname = "TsumCo_" + mYlabel + "_all";
		htitle = "Time sum vs. coordinate " + mYlabel + " wire all hits";
		hytitle = "Time sum " + mYlabel + " [TDC bins]";
		hxtitle = mYlabel + " [mm]";
		fAllY_Tsum_y = MakeH2<TH2I> (hname, htitle, hist_xy_bins/2, hist_xy_min, hist_xy_max, hist_tsum_bins/4, hist_tsum_min, hist_tsum_max, folder, hxtitle, hytitle);
		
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
	mPattern = std::vector<Short_t> (mNumHitsMax);
	mTsumX = std::vector<Int_t> (mNumHitsMax);
	mTsumY = std::vector<Int_t> (mNumHitsMax);
	mFlag_Tsum_x = std::vector<Bool_t> (mNumHitsMax);
	mFlag_Tsum_y = std::vector<Bool_t> (mNumHitsMax);

	if (mUseReconstruct)
		fReconstruct = new TRemiUnpackProcReconstruct (fConfigFile->getFilename(), particle);

}

/**
 * \brief Destructor
 */
TRemiUnpackProcDelayline::~TRemiUnpackProcDelayline()
{
}

/**
 * \brief calculate positions of current event
 *
 */
void TRemiUnpackProcDelayline::CalculatePosition()
{
	// Definitions

	Int_t miss_x[mNumHitsMax], miss_y[mNumHitsMax];
	Bool_t flag_pos[mNumHitsMax];
	TRandom3 random(0);

	Double_t det_px2mm = fParaPos->size_mm / fParaPos->size_raw;

	// Perform reconstruction on Raw-Data
	if (mUseReconstruct)
		ReconstructRaw();

	// Create pattern (contains information, which layer has a valid count)
	for(UInt_t i=0; i<mNumHitsMax; i++)
	{
		// reset all temporary and member variables
		mPos[i].SetXY(-fParaPos->size_mm/2.,-fParaPos->size_mm/2.);
		mPos[i].Disable();
		miss_x[i] = 0;
		miss_y[i] = 0;
		mPattern[i] = 0;
		flag_pos[i] = kFALSE;
		mFlag_Tsum_x[i] = kFALSE;
		mFlag_Tsum_y[i] = kFALSE;
		mTsumX[i] = 0;
		mTsumY[i] = 0;

		mPattern[i] =
				(fcon_tstart->Test(fRawData->fiTDC[mTdcChanX1][i]) ? 0x1  : 0) +
				(fcon_tstart->Test(fRawData->fiTDC[mTdcChanX2][i]) ? 0x2  : 0) +
				(fcon_tstart->Test(fRawData->fiTDC[mTdcChanY1][i]) ? 0x4  : 0) +
				(fcon_tstart->Test(fRawData->fiTDC[mTdcChanY2][i]) ? 0x8  : 0);
		if(mPattern[i]==15)
			flag_pos[i] = kTRUE;
		else if (mPattern[i]==3 || mPattern[i]==7 || mPattern[i]==11)
			miss_y[i] = 1;
		else if (mPattern[i]==12 || mPattern[i]==13 || mPattern[i]==14)
			miss_x[i] = 1;
		else
		{
			miss_y[i] = 1;
			miss_x[i] = 1;
		}

		Int_t test; Double_t testd;
		if(flag_pos[i] || (!miss_x[i]) || (!miss_y[i]) )
		{

			// calculate wire coordinates
			mPos[i].SetX( det_px2mm * fParaPos->scaleX * ( static_cast<Float_t>( fRawData->fiTDC[mTdcChanX1][i] - fRawData->fiTDC[mTdcChanX2][i] ) + static_cast<Float_t>(random.Rndm()) - 0.5 ) - fParaPos->xo[i]);
			mPos[i].SetY( det_px2mm * fParaPos->scaleY * ( static_cast<Float_t>( fRawData->fiTDC[mTdcChanY1][i] - fRawData->fiTDC[mTdcChanY2][i] ) + static_cast<Float_t>(random.Rndm()) - 0.5) - fParaPos->yo[i]);
			testd = mPos[i].X();
			testd = mPos[i].Y();
			
			// calculate time-sums for each wire
			mTsumX[i] = fRawData->fiTDC[mTdcChanX1][i] + fRawData->fiTDC[mTdcChanX2][i] - (2*fRawData->fiTDC[mTdcChanMCP][i]);
			test = mTsumX[i];
			mTsumY[i] = fRawData->fiTDC[mTdcChanY1][i] + fRawData->fiTDC[mTdcChanY2][i] - (2*fRawData->fiTDC[mTdcChanMCP][i]);
			test = mTsumY[i];
			
			// Check if layer has valid contents: Check time sum and position within detector boundaries
			// NOTE: This is a product of three boolean expressions
			mFlag_Tsum_x[i] = fconTsum_x->Test(mTsumX[i]) * (!miss_x[i]) * (TMath::Abs(mPos[i].X()) < fParaPos->size_mm/2);
			mFlag_Tsum_y[i] = fconTsum_y->Test(mTsumY[i]) * (!miss_y[i]) * (TMath::Abs(mPos[i].Y()) < fParaPos->size_mm/2);

			if(mFlag_Tsum_x[i] && mFlag_Tsum_y[i])	// both time sums are valid -> correct position
			{
				mPos[i].Rotate(fParaPos->phi);
				mPos[i].Enable();
			}
		}
	}
	
	FillDelaylineSpectra();
}


/** 
 * \brief Fill spectra belonging to the delayline position calculation 
 */
void TRemiUnpackProcDelayline::FillDelaylineSpectra()
{
	for (UInt_t i=0; i<mNumHits; i++)
	{
		fPattern[i]->Fill(mPattern[i]);
		fTsum_x[i]->Fill(mTsumX[i]);
		fTsum_y[i]->Fill(mTsumY[i]);
		fX_Tsum_x[i]->Fill(mPos[i].X(), mTsumX[i]);
		fY_Tsum_y[i]->Fill(mPos[i].Y(), mTsumY[i]);
	}
	if (mUseAll)
		for (UInt_t i=0; i<mNumHitsAll; i++)
		{
			fAllPattern->Fill(mPattern[i]);
			fAllTsum_x->Fill(mTsumX[i]);
			fAllTsum_y->Fill(mTsumY[i]);
			fAllX_Tsum_x->Fill(mPos[i].X(), mTsumX[i]);
			fAllY_Tsum_y->Fill(mPos[i].Y(), mTsumY[i]);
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
