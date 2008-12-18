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

	
	//-----------------//
	// Make Parameters //
	//-----------------//
	folder = basefolder + "/" + mShortName;
	paraname = "Par "; paraname = paraname + mShortName + " hexanode";
	fParaPos = MakeParameter<TRemiHexAnodeParameter>(paraname, folder);
	
	if (mUseReconstruct)
	{
		paraname = "Par " + mShortName + " reconstruct";
		fParaReconst = MakeParameter<TRemiReconstructParameter>(paraname, folder);
	}
	
	//-------------------//
	// Create histograms //
	//-------------------//
	fTsum_u = vector<TH1I*> (mNumHits);
	fTsum_v = vector<TH1I*> (mNumHits);
	fTsum_w = vector<TH1I*> (mNumHits);
	fU_Tsum_u = vector<TH2I*> (mNumHits);
	fV_Tsum_v = vector<TH2I*> (mNumHits);
	fW_Tsum_w = vector<TH2I*> (mNumHits);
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
		
		// Time-sum spectra
		hname = "Tsum_" + mUlabel + (i+1);
		htitle = "Time sum " + mUlabel + " wire hit " + (i+1);
		fTsum_u[i] = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder);
	
		hname = "Tsum_" + mVlabel + (i+1);
		htitle = "Time sum " + mVlabel + " wire hit " + (i+1);
		fTsum_v[i] = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder);
	
		hname = "Tsum_" + mWlabel + (i+1);
		htitle = "Time sum " + mWlabel + " wire hit " + (i+1);
		fTsum_w[i] = MakeH1<TH1I> (hname, htitle, hist_tsum_bins, hist_tsum_min, hist_tsum_max, folder);
		
		hname = "TsumCo_" + mUlabel + (i+1);
		htitle = "Time sum vs. coordinate " + mUlabel + " wire hit " + (i+1);
		fU_Tsum_u[i] = MakeH2<TH2I> (hname, htitle, hist_xy_bins/2, hist_xy_min, hist_xy_max, hist_tsum_bins/4, hist_tsum_min, hist_tsum_max, folder);
	
		hname = "TsumCo_" + mVlabel + (i+1);
		htitle = "Time sum vs. coordinate " + mVlabel + " wire hit " + (i+1);
		fV_Tsum_v[i] = MakeH2<TH2I> (hname, htitle, hist_xy_bins/2, hist_xy_min, hist_xy_max, hist_tsum_bins/4, hist_tsum_min, hist_tsum_max, folder);
	
		hname = "TsumCo_" + mWlabel + (i+1);
		htitle = "Time sum vs. coordinate " + mWlabel + " wire hit " + (i+1);
		fW_Tsum_w[i] = MakeH2<TH2I> (hname, htitle, hist_xy_bins/2, hist_xy_min, hist_xy_max, hist_tsum_bins/4, hist_tsum_min, hist_tsum_max, folder);
		
		hname = "Pat_"; hname = hname + mShortName + (i+1);
		htitle = "Pattern "; htitle = htitle + mLongName + " hit " + (i+1);
		fPattern[i] = MakeH1<TH1I> (hname, htitle, 64, 0, 64, folder);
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
	
	// Histograms to check for lost events
	if (mNumHits>1)
	{
		folder = basefolder + "/" + mShortName + "_check/lost";
		fDuDt = vector<TH2I*> (mNumHits-1);
		fDvDt = vector<TH2I*> (mNumHits-1);
		fDwDt = vector<TH2I*> (mNumHits-1);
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
	fcon_tstart= MakeWinCond(condname_tstart, "Condition for good TDC channel contents", 0, 2200000, "Tdc_0_1", folder); // takes the tstart condition formerly created in TRemiUnpackProc or creates a new condition if it is not existing

	// Time sum conditions
	folder = basefolder + "/" + mShortName + "/Tsum";
	cname = "c_Tsum_" + mUlabel;
	ctitle = "Time sum condition " + mUlabel + " wire";
	hname = "Tsum_" + mUlabel + "1";
	fconTsum_u = MakeWinCond(cname, ctitle, hist_tsum_min, hist_tsum_max, hname, folder);
	
	cname = "c_Tsum_" + mVlabel;
	ctitle = "Time sum condition " + mVlabel + " wire";
	hname = "Tsum_" + mVlabel + "1";
	fconTsum_v = MakeWinCond(cname, ctitle, hist_tsum_min, hist_tsum_max, hname, folder);
	
	cname = "c_Tsum_" + mWlabel;
	ctitle = "Time sum condition " + mWlabel + " wire";
	hname = "Tsum_" + mWlabel + "1";
	fconTsum_w = MakeWinCond(cname, ctitle, hist_tsum_min, hist_tsum_max, hname, folder);
	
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
	mFlag_Tsum_u = vector<Bool_t> (mNumHits);
	mFlag_Tsum_v = vector<Bool_t> (mNumHits);
	mFlag_Tsum_w = vector<Bool_t> (mNumHits);
	mU = vector<Double_t> (mNumHits);
	mV = vector<Double_t> (mNumHits);
	mW = vector<Double_t> (mNumHits);
	
	if (mUseReconstruct)
		fReconstruct = new TRemiUnpackProcReconstruct (UnpackConf, particle);
	
	//----------------------//
	// Initialise constants //
	//----------------------//
	mDET_PX2MM = fParaPos->SIZE_MM / fParaPos->SIZE_PIXEL;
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
	
	// Perform reconstruction on Raw-Data
	if (mUseReconstruct)
		ReconstructRaw();
	
	// Create pattern (contains information, which layer has a valid count)
	for(Int_t i=0; i<mNumHits; i++)
	{
		mPos[i]->Disable();
		miss_u[i] = 0;
		miss_v[i] = 0;
		miss_w[i] = 0;
		pattern[i] = 0;
		flag_pos[i] = kFALSE;
		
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


	// checking time sum for each layer
		
		if(flag_pos[i] || (!miss_u[i]) || (!miss_v[i]) || (!miss_w[i]) )
		{
			mXY_uv->Disable();
			mXY_uw->Disable();
			mXY_vw->Disable();
			
			tsum_u[i] = 0;
			tsum_v[i] = 0;
			tsum_w[i] = 0;
			
			tsum_u[i] = fRawData->TDC[mTdcChanU1][i] + fRawData->TDC[mTdcChanU2][i] - (2*fRawData->TDC[mTdcChanMCP][i]);
			tsum_v[i] = fRawData->TDC[mTdcChanV1][i] + fRawData->TDC[mTdcChanV2][i] - (2*fRawData->TDC[mTdcChanMCP][i]);
			tsum_w[i] = fRawData->TDC[mTdcChanW1][i] + fRawData->TDC[mTdcChanW2][i] - (2*fRawData->TDC[mTdcChanMCP][i]);

			fTsum_u[i]->Fill(tsum_u[i]);
			fTsum_v[i]->Fill(tsum_v[i]);
			fTsum_w[i]->Fill(tsum_w[i]);

			mFlag_Tsum_u[i] = fconTsum_u->Test(tsum_u[i]);
			mFlag_Tsum_v[i] = fconTsum_v->Test(tsum_v[i]);
			mFlag_Tsum_w[i] = fconTsum_w->Test(tsum_w[i]);

			mU[i] = mDET_PX2MM * fParaPos->scaleU * ((Float_t)(fRawData->TDC[mTdcChanU1][i]-fRawData->TDC[mTdcChanU2][i]) + (Float_t)random.Rndm()-0.5);
			mV[i] = mDET_PX2MM * fParaPos->scaleV * ((Float_t)(fRawData->TDC[mTdcChanV1][i]-fRawData->TDC[mTdcChanV2][i]) + (Float_t)random.Rndm()-0.5);
			mW[i] = mDET_PX2MM * fParaPos->scaleW * ((Float_t)(fRawData->TDC[mTdcChanW1][i]-fRawData->TDC[mTdcChanW2][i]) + (Float_t)random.Rndm()-0.5) + fParaPos->shiftW;
			
			// Insert hole if activated
			if (mIsHole)
			{
				mU[i] = fHole->CorrectUvalue(mU[i]);
				mV[i] = fHole->CorrectVvalue(mV[i]);
				mW[i] = fHole->CorrectWvalue(mW[i]);
			}
			
			fUwire[i]->Fill(mU[i]);
			fVwire[i]->Fill(mV[i]);
			fWwire[i]->Fill(mW[i]);
			fU_Tsum_u[i]->Fill(mU[i], tsum_u[i]);
			fV_Tsum_v[i]->Fill(mV[i], tsum_v[i]);
			fW_Tsum_w[i]->Fill(mW[i], tsum_w[i]);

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
		
	// Combine uv and uw layer
	if(mXY_uv->Distance(*mXY_uw) < fParaPos->distancemax)
	{
		xy12 = (*mXY_uv + *mXY_uw) * .5;
		*mPos[Hit] = xy12;
	}

	// Combine uv and vw layer
	if(mXY_uv->Distance(*mXY_vw) < fParaPos->distancemax)
	{
		xy13 = (*mXY_uv + *mXY_vw) * .5;
		if(xy12.Enabled()) // If uv and vw have already been combined the two combination have to be combined again
			*mPos[Hit] = (xy12 + xy13) * .5;
		else 
			*mPos[Hit] = xy13;
	}

	// Combine uw and vw layer
	if(mXY_uw->Distance(*mXY_vw) < fParaPos->distancemax)
	{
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
		
	if(!xy12.Enabled() && !xy13.Enabled() && !xy23.Enabled())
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
	if (fParaReconst->useTsumCheckHits)
	{
		for (Int_t i=0; i<mNumHits; i++)
		{
			fReconstruct->TsumCheckHits(fRawData->TDC[mTdcChanU1], fRawData->TDC[mTdcChanU2], fRawData->TDC[mTdcChanMCP][i], fconTsum_u, i);
			fReconstruct->TsumCheckHits(fRawData->TDC[mTdcChanV1], fRawData->TDC[mTdcChanV2], fRawData->TDC[mTdcChanMCP][i], fconTsum_v, i);
			fReconstruct->TsumCheckHits(fRawData->TDC[mTdcChanW1], fRawData->TDC[mTdcChanW2], fRawData->TDC[mTdcChanMCP][i], fconTsum_w, i);
		}
	}
}

		
ClassImp(TRemiUnpackProcHexAnode);
