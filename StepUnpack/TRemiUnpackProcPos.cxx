//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This is the base class for all position-calculating classes
//----------------------------------------------------------------

#include "TRemiUnpackProcPos.h"

#include <algorithm>

/**
 * \brief Default constructor. Not to be used!
 */
TRemiUnpackProcPos::TRemiUnpackProcPos()
{
}

/**
 * \brief Principal constructor. Uses a configuration file
 */
TRemiUnpackProcPos::TRemiUnpackProcPos(ConfigFile* UnpackConf, TString particle) : 
	TRemiUnpackProcTof(UnpackConf, particle)
{
	TString fieldname, basename="unp_", hname, htitle, folder, basefolder = "Unpack", cname, ctitle, hxtitle, hytitle;
	
	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//
	
	basename = basename + particle + "_";
	
	fieldname = basename + "use_hole";
	mIsHole = fConfigFile->read (fieldname.Data(), false);
	
	fieldname = basename + "hist_xy_min";
	Double_t hist_xy_min = fConfigFile->read (fieldname.Data(), -50);
	fieldname = basename + "hist_xy_max";
	Double_t hist_xy_max = fConfigFile->read (fieldname.Data(), 50);
	fieldname = basename + "hist_xy_bins";
	Int_t hist_xy_bins = fConfigFile->read (fieldname.Data(), 200);
	
	fieldname = basename + "hist_tof_min";
	Double_t hist_tof_min = fConfigFile->read (fieldname.Data(), 0.);
	fieldname = basename + "hist_tof_max";
	Double_t hist_tof_max = fConfigFile->read (fieldname.Data(), 1000.);
	fieldname = basename + "hist_tof_bins";
	Int_t hist_tof_bins = fConfigFile->read (fieldname.Data(), 1000);
	
	//-------------------//
	// Create histograms //
	//-------------------//
	fXY = std::vector<TH2I*> (mNumHits);
	fX = std::vector<TH1I*> (mNumHits);
	fY = std::vector<TH1I*> (mNumHits);
	fXY_ct = std::vector<TH2I*> (mNumHits);
	fX_Tof = std::vector<TH2I*> (mNumHits);
	fY_Tof = std::vector<TH2I*> (mNumHits);
	for (ULong_t i=0; i<mNumHits; i++)
	{
		folder = basefolder + "/" + mShortName + (i+1);
		hname = "XY_" + mShortName + (i+1);
		htitle = mLongName + " position " + (i+1);
		fXY[i] = MakeH2<TH2I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]", "Y [mm]");
		
		hname = "X_" + mShortName + (i+1);
		htitle = mLongName + " X coordinate hit " + (i+1);
		fX[i] = MakeH1<TH1I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]");
		
		hname = "Y_" + mShortName + (i+1);
		htitle = mLongName + " Y coordinate hit " + (i+1);
		fY[i] = MakeH1<TH1I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "Y [mm]");
		
		hname = "XY_ct_" + mShortName + (i+1);
		htitle = mLongName + " position with time-of-flight condition " + (i+1);
		fXY_ct[i] = MakeH2<TH2I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]", "Y [mm]");

		hname = "X_Tof_" + mShortName + (i+1);
		htitle = mLongName + " X vs. time-of-flight " + (i+1);
		fX_Tof[i] = MakeH2<TH2I>(hname, htitle, hist_tof_bins/2, hist_tof_min, hist_tof_max, hist_xy_bins/2, hist_xy_min, hist_xy_max, folder, "Tof [ns]", "X [mm]");
	
		hname = "Y_Tof_" + mShortName + (i+1);
		htitle = mLongName + " Y vs. time-of-flight " + (i+1);
		fY_Tof[i] = MakeH2<TH2I>(hname, htitle, hist_tof_bins/2, hist_tof_min, hist_tof_max, hist_xy_bins/2, hist_xy_min, hist_xy_max, folder, "Tof [ns]", "Y [mm]");
	}
	
	// Histograms to check for lost events
	if (mNumHits>1)
	{
		folder = basefolder + "/" + mShortName + "_check/lost";
		fDxDt = std::vector<TH2I*> (mNumHits-1);
		fDyDt = std::vector<TH2I*> (mNumHits-1);
		for (ULong_t i=0; i<mNumHits-1; i++)
		{
			hname = "DxDt_" + mShortName + (i+1) + (i+2);
			htitle = "X coordinate difference vs. ToF difference " + mLongName + " " + (i+1) + " and " + (i+2);
			hxtitle = "ToF " + mShortName + (i+2) + " - ToF " + mShortName + (i+1) + " [ns]";
			hytitle = "X " + mShortName + (i+2) + " - X " + mShortName + (i+1) + " [mm]";
			fDxDt[i] = MakeH2<TH2I> (hname, htitle, hist_tof_bins/2, 0, hist_tof_max, hist_xy_bins, 2*hist_xy_min, 2*hist_xy_max, folder, hxtitle, hytitle);
			
			hname = "DyDt_" + mShortName + (i+1) + (i+2);
			htitle = "Y coordinate difference vs. ToF difference " + mLongName + " " + (i+1) + " and " + (i+2);
			hxtitle = "ToF " + mShortName + (i+2) + " - ToF " + mShortName + (i+1) + " [ns]";
			hytitle = "Y " + mShortName + (i+2) + " - Y " + mShortName + (i+1) + " [mm]";
			fDyDt[i] = MakeH2<TH2I> (hname, htitle, hist_tof_bins/2, 0, hist_tof_max, hist_xy_bins, 2*hist_xy_min, 2*hist_xy_max, folder, hxtitle, hytitle);
			
		}
	}
	
	if (mUseAll)
	{
		folder = basefolder + "/" + mShortName + "_all";
		
		hname = "XY_" + mShortName + "_all";
		htitle = mLongName + " position all hits";
		fAllXY = MakeH2<TH2I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]", "Y [mm]");
		
		hname = "X_" + mShortName + "_all";
		htitle = mLongName + " X coordinate all hits ";
		fAllX = MakeH1<TH1I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]");
		
		hname = "Y_" + mShortName + "_all";
		htitle = mLongName + " Y coordinate all hits ";
		fAllY = MakeH1<TH1I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "Y [mm]");
		
		hname = "AllXY_ct_" + mShortName + "_all";
		htitle = mLongName + " position all hits with time-of-flight condition ";
		fAllXY_ct = MakeH2<TH2I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]", "Y [mm]");
		
		hname = "X_Tof_" + mShortName + "_all";
		htitle = mLongName + " X vs. time-of-flight all hits";
		fAllX_Tof = MakeH2<TH2I>(hname, htitle, hist_tof_bins/2, hist_tof_min, hist_tof_max, hist_xy_bins/2, hist_xy_min, hist_xy_max, folder, "Tof [ns]", "X [mm]");
		
		hname = "Y_Tof_" + mShortName + "_all";
		htitle = mLongName + " Y vs. time-of-flight all hits";
		fAllY_Tof = MakeH2<TH2I>(hname, htitle, hist_tof_bins/2, hist_tof_min, hist_tof_max, hist_xy_bins/2, hist_xy_min, hist_xy_max, folder, "Tof [ns]", "Y [mm]");
		
		// Histograms to check for lost events
		if (mNumHitsAll>1)
		{
			hname = "DxDt_" + mShortName + "_all";
			htitle = "X coordinate difference vs. ToF difference " + mLongName + " all hits";
			hxtitle = "ToF " + mShortName + "(i) - ToF " + mShortName + "(i-1) [ns]";
			hytitle = "X " + mShortName + "(i) - X " + mShortName + "(i-1) [mm]";
			fAllDxDt = MakeH2<TH2I> (hname, htitle, hist_tof_bins/2, 0, hist_tof_max, hist_xy_bins, 2*hist_xy_min, 2*hist_xy_max, folder, hxtitle, hytitle);
			
			hname = "DyDt_" + mShortName + "_all";
			htitle = "Y coordinate difference vs. ToF difference " + mLongName + " all hits";
			hxtitle = "ToF " + mShortName + "(i) - ToF " + mShortName + "(i-1) [ns]";
			hytitle = "Y " + mShortName + "(i) - Y " + mShortName + "(i-1) [mm]";
			fAllDyDt = MakeH2<TH2I> (hname, htitle, hist_tof_bins/2, 0, hist_tof_max, hist_xy_bins, 2*hist_xy_min, 2*hist_xy_max, folder, hxtitle, hytitle);
		}
	}
	
	// Histograms for sorted hits
	folder = basefolder + "/" + mShortName + "_sort";
	hname = "Tof_" + mShortName + "_sort";
	htitle = mLongName + " time-of-flight sorted hits";
	fSortTof = MakeH1<TH1I> (hname, htitle, hist_tof_bins, hist_tof_min, hist_tof_max, folder, "[ns]");
	
	hname = "XY_" + mShortName + "_sort";
	htitle = mLongName + " position sorted hits";
	fSortXY = MakeH2<TH2I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]", "Y [mm]");
	
	hname = "X_" + mShortName + "_sort";
	htitle = mLongName + " X coordinate sorted hits ";
	fSortX = MakeH1<TH1I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]");
	
	hname = "Y_" + mShortName + "_sort";
	htitle = mLongName + " Y coordinate sorted hits ";
	fSortY = MakeH1<TH1I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "Y [mm]");
	
	hname = "SortXY_ct_" + mShortName + "_sort";
	htitle = mLongName + " position sorted hits with time-of-flight condition ";
	fSortXY_ct = MakeH2<TH2I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]", "Y [mm]");
	
	hname = "X_Tof_" + mShortName + "_sort";
	htitle = mLongName + " X vs. time-of-flight sorted hits";
	fSortX_Tof = MakeH2<TH2I>(hname, htitle, hist_tof_bins/2, hist_tof_min, hist_tof_max, hist_xy_bins/2, hist_xy_min, hist_xy_max, folder, "Tof [ns]", "X [mm]");
	
	hname = "Y_Tof_" + mShortName + "_sort";
	htitle = mLongName + " Y vs. time-of-flight sorted hits";
	fSortY_Tof = MakeH2<TH2I>(hname, htitle, hist_tof_bins/2, hist_tof_min, hist_tof_max, hist_xy_bins/2, hist_xy_min, hist_xy_max, folder, "Tof [ns]", "Y [mm]");
	
	
	//-------------------//
	// Create Conditions //
	//-------------------//
	fcon_pos = std::vector<TGo4PolyCond*> (mNumHits);
	for (ULong_t i=0; i<mNumHits; i++)
	{
		folder = basefolder + "/" + mShortName + "/" + (i+1);
		cname = "Poly_"; cname = cname + mShortName + (i+1);
		ctitle = "Polygon condition for "; ctitle = ctitle + mLongName + " " + (i+1);
		Double_t xvalues[5] = {-hist_xy_min, -hist_xy_min, hist_xy_max, hist_xy_max, -hist_xy_min};
		Double_t yvalues[5] = {-hist_xy_min, hist_xy_max, hist_xy_max, -hist_xy_min, -hist_xy_min};
		hname = "XY_ct_"; hname = hname + mShortName + (i+1);
		fcon_pos[i] = MakePolyCon(cname, ctitle, 5, xvalues, yvalues, hname, folder);
	}
	
	//----------------------------------//
	// Create other objects and std::vectors //
	//----------------------------------//
	mPos = std::vector<TRemiXY> (mNumHitsMax);
	for (UInt_t i=0; i<mNumHitsMax; i++)
	{
		mPos[i] = TRemiXY (kFALSE);
	}
}

TRemiUnpackProcPos::~TRemiUnpackProcPos()
{
}

/**
 * \brief Fills position histograms
 */
void TRemiUnpackProcPos::FillPosHistograms() const
{
	for (UInt_t i=0; i<mNumHits; i++)
	{
		if (mPos[i].Enabled())
		{
			fXY[i]->Fill(mPos[i].X(), mPos[i].Y());
			fX[i]->Fill(mPos[i].X());
			fY[i]->Fill(mPos[i].Y());
			fX_Tof[i]->Fill(mTof[i], mPos[i].X());
			fY_Tof[i]->Fill(mTof[i], mPos[i].Y());
			if (mFlagTof[i]) // If time-of-flight condition is fulfilled
			{
				fXY_ct[i]->Fill(mPos[i].X(), mPos[i].Y());
			}
		}
	}
	
	// Fill histograms with coordinate difference to see how many events are lost due to dead-time
	for (UInt_t i=0; i<mNumHits-1; i++)
	{
		if (mPos[i].Enabled() && mPos[i+1].Enabled())
		{
			fDxDt[i]->Fill(mTof[i+1]-mTof[i], mPos[i+1].X()-mPos[i].X());
			fDyDt[i]->Fill(mTof[i+1]-mTof[i], mPos[i+1].Y()-mPos[i].Y());
		}
	}
	
	if (mUseAll)
	{
		for (UInt_t i=0; i<mNumHitsAll; i++)
		{
			if (mPos[i].Enabled())
			{
				fAllXY->Fill(mPos[i].X(), mPos[i].Y());
				fAllX->Fill(mPos[i].X());
				fAllY->Fill(mPos[i].Y());
				fAllX_Tof->Fill(mTof[i], mPos[i].X());
				fAllY_Tof->Fill(mTof[i], mPos[i].Y());
				if (mFlagTofAll[i]) // If time-of-flight condition is fulfilled
				{
					fAllXY_ct->Fill(mPos[i].X(), mPos[i].Y());
				}
			}
		}
		
		// Fill histograms with coordinate difference to see how many events are lost due to dead-time
		for (UInt_t i=0; i<mNumHitsAll-1; i++)
		{
			if (mPos[i].Enabled() && mPos[i+1].Enabled())
			{
				fAllDxDt->Fill(mTof[i+1]-mTof[i], mPos[i+1].X()-mPos[i].X());
				fAllDyDt->Fill(mTof[i+1]-mTof[i], mPos[i+1].Y()-mPos[i].Y());
			}
		}
	}
		
	// Sorted hits histograms 
	for (std::vector<TRemiDetectorHit>::const_iterator HitsIt = mDetectorHits.begin(); HitsIt != mDetectorHits.end(); ++HitsIt)
	{
		fSortTof->Fill(HitsIt->Tof());
		fSortX->Fill(HitsIt->X());
		fSortY->Fill(HitsIt->Y());
		fSortXY->Fill(HitsIt->X(), HitsIt->Y());
		fSortX_Tof->Fill(HitsIt->Tof(), HitsIt->X());
		fSortY_Tof->Fill(HitsIt->Tof(), HitsIt->Y());
	}

}


/**
 * \brief Returns a valid (good time sum) hit on a single layer for a given MCP value
 */
Bool_t TRemiUnpackProcPos::FindSingleLayerEvent(Int_t& Value1, Int_t& Value2, Int_t& TimeSum, std::vector< Int_t >& List1, std::vector< Int_t >& List2, Int_t McpValue, TGo4WinCond* ConTimeSum, TRemiDelaylineSortParameter* ParaSort, TH1I* SumHist)
{
	if (List1.empty() || List2.empty())
		return kFALSE;
	
	std::vector<Int_t>::iterator List1It, List2It, List2Start;
	
	// Find iterator for first list
	List1It = upper_bound(List1.begin(), List1.end(), McpValue - ParaSort->Time1BeforeMcp);
	if (List1It == List1.end())
		return kFALSE;
	
	// Find iterator for second list
	List2Start = upper_bound(List2.begin(), List2.end(), McpValue - ParaSort->Time2BeforeMcp);
	if (List2Start == List2.end())
		return kFALSE;
	
	Int_t sum;
	Int_t EndValue1 = McpValue + ParaSort->Time1AfterMcp;
	Int_t EndValue2 = McpValue + ParaSort->Time2AfterMcp;
	do
	{
		List2It = List2Start;
		do 
		{
			sum = *List1It + *List2It - 2*McpValue;
			SumHist->Fill(sum);
			if (ConTimeSum->Test(sum)) // We have found an event
			{
				TimeSum = sum;
				Value1 = *List1It;
				Value2 = *List2It;
				List1.erase(List1It);
				List2.erase(List2It);
				return kTRUE;
			}
			++ List2It;
		}
		while ( (List2It != List2.end()) && (*List2It < EndValue2));
		++ List1It;
	}
	while ( (List1It != List1.end()) && (*List1It < EndValue1));
	
	// If we have reached this point, no event was found
	return kFALSE;
}


/**
 * \brief Returns positions of current event
 * \param Position Output vector for the conditions
 */
void TRemiUnpackProcPos::GetPosition(std::vector<TRemiXY> &Position) const
{ 
	for (UInt_t i=0; i<mNumHits; i++)
	{
		if (i < Position.size())
			Position[i]=mPos[i];
		else
			Position.push_back(mPos[i]);
	}
}

/**
 * \brief Returns position flags (depending on polygon conditions) of current event
 * 
 * This does not check if the position object itself has been "enabled".
 */
void TRemiUnpackProcPos::GetCondPos(std::vector<Bool_t> &CondPos) const
{ 
	for (UInt_t i=0; i<mNumHits; i++)
	{
		if (i < CondPos.size())
			CondPos[i]= fcon_pos[i]->Test(mPos[i].X(), mPos[i].Y());
		else
			CondPos.push_back(fcon_pos[i]->Test(mPos[i].X(), mPos[i].Y()));
	}
}


ClassImp(TRemiUnpackProcPos);
