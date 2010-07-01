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
TRemiUnpackProcDelayline::TRemiUnpackProcDelayline(ConfigFile* UnpackConf, TString particle) : TRemiUnpackProcPos(UnpackConf, particle)
{
	TString fieldname, basename="unp_", hname, htitle, folder, basefolder = "Unpack", cname, ctitle, paraname, hxtitle, hytitle;
	
	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//
	
	basename = basename + particle + "_";
	
	fieldname = basename + "xlabel";
	mXlabel = UnpackConf->read<TString>(fieldname.Data(), "x");
	fieldname = basename + "ylabel";
	mYlabel = UnpackConf->read<TString>(fieldname.Data(), "y");
	
	fieldname = basename + "tdc_x1";
	mTdcChanX1 = UnpackConf->read (fieldname.Data(), 1);
	fieldname = basename + "tdc_x2";
	mTdcChanX2 = UnpackConf->read (fieldname.Data(), 2);
	fieldname = basename + "tdc_y1";
	mTdcChanY1 = UnpackConf->read (fieldname.Data(), 3);
	fieldname = basename + "tdc_y2";
	mTdcChanY2 = UnpackConf->read (fieldname.Data(), 4);
	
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
	
	fieldname = basename + "use_reconstruct";
	mUseReconstruct = UnpackConf->read (fieldname.Data(), false);

	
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
	for (Long_t i=0; i<mNumHits; i++)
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
	
			folder = basefolder + "/" + mShortName + (i+1) + "/dline/reco";
			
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
	
	
	//-------------------//
	// Create conditions //
	//-------------------//
	folder = basefolder + "/TDC";
	fcon_tstart= MakeWinCon(condname_tstart, "Condition for good TDC channel contents", 0, 2200000, "Tdc_0_1", folder); // takes the tstart condition formerly created in TRemiUnpackProc or creates a new condition if it is not existing

	// Time sum conditions
	folder = basefolder + "/" + mShortName + "/Tsum";
	cname = "c_Tsum_" + mXlabel;
	ctitle = "Time sum condition " + mXlabel + " wire";
	hname = "Tsum_" + mXlabel + "1";
	fconTsum_x = MakeWinCon(cname, ctitle, hist_tsum_min, hist_tsum_max, hname, folder);
	
	cname = "c_Tsum_" + mYlabel;
	ctitle = "Time sum condition " + mYlabel + " wire";
	hname = "Tsum_" + mYlabel + "1";
	fconTsum_y = MakeWinCon(cname, ctitle, hist_tsum_min, hist_tsum_max, hname, folder);
	
	//---------------------------------//
	// Initialise other member objects //
	//---------------------------------//
	mFlag_Tsum_x = std::vector<Bool_t> (mNumHits);
	mFlag_Tsum_y = std::vector<Bool_t> (mNumHits);
	
	if (mUseReconstruct)
		fReconstruct = new TRemiUnpackProcReconstruct (UnpackConf, particle);
	
	if (mUseTimesumCor)
	{
		fTimesumCorX = new TRemiUnpackProcTimesumCor (UnpackConf, particle, mXlabel);
		fTimesumCorY = new TRemiUnpackProcTimesumCor (UnpackConf, particle, mYlabel);
	}
	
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
	
	Int_t miss_x[mNumHits], miss_y[mNumHits];
	Int_t pattern[mNumHits];
	Bool_t flag_pos[mNumHits];
	Int_t tsum_x[mNumHits], tsum_y[mNumHits];
	TRandom3 random(0);

	Double_t det_px2mm = fParaPos->size_mm / fParaPos->size_pixel;
	
	// Perform reconstruction on Raw-Data
	if (mUseReconstruct)
		ReconstructRaw();
	
	// Create pattern (contains information, which layer has a valid count)
	for(Int_t i=0; i<mNumHits; i++)
	{
		// reset all temporary and member variables
		mPos[i]->Disable();
		miss_x[i] = 0;
		miss_y[i] = 0;
		pattern[i] = 0;
		flag_pos[i] = kFALSE;
		mFlag_Tsum_x[i] = kFALSE;
		mFlag_Tsum_y[i] = kFALSE;
		tsum_x[i] = 0;
		tsum_y[i] = 0;
		
		pattern[i] =
				(fcon_tstart->Test(fRawData->TDC[mTdcChanX1][i]) ? 0x1  : 0) +
				(fcon_tstart->Test(fRawData->TDC[mTdcChanX2][i]) ? 0x2  : 0) +
				(fcon_tstart->Test(fRawData->TDC[mTdcChanY1][i]) ? 0x4  : 0) +
				(fcon_tstart->Test(fRawData->TDC[mTdcChanY2][i]) ? 0x8  : 0);
		if(pattern[i]==15) 
			flag_pos[i] = kTRUE;
		else if (pattern[i]==3 || pattern[i]==7 || pattern[i]==11)
			miss_y[i] = 1;
		else if (pattern[i]==12 || pattern[i]==13 || pattern[i]==14)
			miss_x[i] = 1;
		else 
		{
			miss_y[i] = 1; 
			miss_x[i] = 1;
		}
		fPattern[i]->Fill(pattern[i]);

		
		if(flag_pos[i] || (!miss_x[i]) || (!miss_y[i]) )
		{
			
			// calculate time-sums for each wire
			tsum_x[i] = fRawData->TDC[mTdcChanX1][i] + fRawData->TDC[mTdcChanX2][i] - (2*fRawData->TDC[mTdcChanMCP][i]);
			tsum_y[i] = fRawData->TDC[mTdcChanY1][i] + fRawData->TDC[mTdcChanY2][i] - (2*fRawData->TDC[mTdcChanMCP][i]);
			
			// Check if layer has valid contents: Check time sum and position within detector boundaries
			// NOTE: This is a product of three boolean expressions
			mFlag_Tsum_x[i] = fconTsum_x->Test(tsum_x[i]) * (!miss_x[i]) * (TMath::Abs(mPos[i]->X()) < fParaPos->size_mm/2);
			mFlag_Tsum_y[i] = fconTsum_y->Test(tsum_y[i]) * (!miss_y[i]) * (TMath::Abs(mPos[i]->Y()) < fParaPos->size_mm/2);
			
			// calculate wire coordinates
			mPos[i]->SetX( static_cast<Float_t>( fRawData->TDC[mTdcChanX1][i] - fRawData->TDC[mTdcChanX2][i] ) + static_cast<Float_t>(random.Rndm()) - 0.5  );
			mPos[i]->SetY( static_cast<Float_t>( fRawData->TDC[mTdcChanY1][i] - fRawData->TDC[mTdcChanY2][i] ) + static_cast<Float_t>(random.Rndm()) - 0.5 );
			
			// correct timesums if activated
			if (mUseTimesumCor)
			{
				if (mFlag_Tsum_x[i])
					mPos[i]->SetX( fTimesumCorX->CorrectTimesum(mPos[i]->X(), tsum_x[i], fParaPos->size_pixel) );
				if (mFlag_Tsum_y[i])
					mPos[i]->SetY( fTimesumCorY->CorrectTimesum(mPos[i]->Y(), tsum_y[i], fParaPos->size_pixel) );
			}
			
			// scale coordinates
			mPos[i]->ScaleX( det_px2mm * fParaPos->scaleX );
			mPos[i]->ScaleY( det_px2mm * fParaPos->scaleY );
			
			// fill histograms
			fTsum_x[i]->Fill(tsum_x[i]);
			fTsum_y[i]->Fill(tsum_y[i]);
			fX_Tsum_x[i]->Fill(mPos[i]->X(), tsum_x[i]);
			fY_Tsum_y[i]->Fill(mPos[i]->Y(), tsum_y[i]);

			if(mFlag_Tsum_x[i] && mFlag_Tsum_y[i])	// both time sums are valid -> correct position
			{
				mPos[i]->Rotate(fParaPos->phi);
				mPos[i]->Enable();
			}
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
		for (Int_t i=0; i<mNumHits; i++)
		{
			result = fReconstruct->TsumCheckHits(fRawData->TDC[mTdcChanX1], fRawData->TDC[mTdcChanX2], fRawData->TDC[mTdcChanMCP], fconTsum_x, i);
			fRecoSwapX[i]->Fill(result);
			result = fReconstruct->TsumCheckHits(fRawData->TDC[mTdcChanY1], fRawData->TDC[mTdcChanY2], fRawData->TDC[mTdcChanMCP], fconTsum_y, i);
			fRecoSwapY[i]->Fill(result);
		}
	}
	
	// Reconstruct a missing delayline-signal if the other signal and the MCP signal are available
	if (fParaReconst->useRecoDelayline)
	{
		for (Int_t i=0; i<mNumHits; i++)
		{
			if (fcon_tstart->Test(fRawData->TDC[mTdcChanMCP][i]))
			{
				result = fReconstruct->RecoDelayline(fRawData->TDC[mTdcChanX1][i], fRawData->TDC[mTdcChanX2][i], fRawData->TDC[mTdcChanMCP][i], (fconTsum_x->GetXLow() + fconTsum_x->GetXUp())/2 + fParaReconst->TsumCenter1);
				fRecoDelayX[i]->Fill(result);
				result = fReconstruct->RecoDelayline(fRawData->TDC[mTdcChanY1][i], fRawData->TDC[mTdcChanY2][i], fRawData->TDC[mTdcChanMCP][i], (fconTsum_y->GetXLow() + fconTsum_y->GetXUp())/2 + fParaReconst->TsumCenter2);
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
		for (Int_t i=0; i<mNumHits; i++)
		{
			Bool_t notimesum = (!(fconTsum_x->Test(fRawData->TDC[mTdcChanX1][i] + fRawData->TDC[mTdcChanX2][i] - 2*fRawData->TDC[mTdcChanMCP][i]))) * (!(fconTsum_y->Test(fRawData->TDC[mTdcChanY1][i] + fRawData->TDC[mTdcChanY2][i] - 2*fRawData->TDC[mTdcChanMCP][i])));
			
			// Reconstruction of MCP signal is done in two cases: either no MCP signal is recorded or all timesums are wrong
			if ( (!fcon_tstart->Test(fRawData->TDC[mTdcChanMCP][i])) || (notimesum) )
			{
				// first try to reconstruct from X layer and check Y time-sum
				if ( fReconstruct->RecoMCP(fRawData->TDC[mTdcChanX1][i], fRawData->TDC[mTdcChanX2][i], fRawData->TDC[mTdcChanMCP][i], (fconTsum_x->GetXLow() + fconTsum_x->GetXUp())/2 + fParaReconst->TsumCenter1) && fconTsum_y->Test(fRawData->TDC[mTdcChanY1][i] + fRawData->TDC[mTdcChanY2][i] - 2 * fRawData->TDC[mTdcChanMCP][i]) )
				{
					reconstructedMCP = kTRUE;
					fRecoMcp[i]->Fill(1);
				}
				// then try to reconstruct from Y layer and check X time-sum
				else if ( fReconstruct->RecoMCP(fRawData->TDC[mTdcChanY1][i], fRawData->TDC[mTdcChanY2][i], fRawData->TDC[mTdcChanMCP][i], (fconTsum_y->GetXLow() + fconTsum_y->GetXUp())/2 + fParaReconst->TsumCenter2) && fconTsum_x->Test(fRawData->TDC[mTdcChanX1][i] + fRawData->TDC[mTdcChanX2][i] - 2 * fRawData->TDC[mTdcChanMCP][i]) )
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
 * \brief Swaps two complete HexAnode events
 * 
 * This is used in the hand-written bubble-sort algorithm in ReconstructRaw()
 */
void TRemiUnpackProcDelayline::SwapEvents (Int_t hit1, Int_t hit2)
{
	SwapNumbers (fRawData->TDC[mTdcChanMCP][hit1], fRawData->TDC[mTdcChanMCP][hit2]);
	SwapNumbers (fRawData->TDC[mTdcChanX1][hit1], fRawData->TDC[mTdcChanX1][hit2]);
	SwapNumbers (fRawData->TDC[mTdcChanX2][hit1], fRawData->TDC[mTdcChanX2][hit2]);
	SwapNumbers (fRawData->TDC[mTdcChanY1][hit1], fRawData->TDC[mTdcChanY1][hit2]);
	SwapNumbers (fRawData->TDC[mTdcChanY2][hit1], fRawData->TDC[mTdcChanY2][hit2]);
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
