#include "TRemiUnpackProcPos.h"

/**
 * \brief Default constructor. Not to be used!
 */
TRemiUnpackProcPos::TRemiUnpackProcPos()
{
}

/**
 * \brief Principal constructor. Uses a configuration file
 */
TRemiUnpackProcPos::TRemiUnpackProcPos(ConfigFile* UnpackConf, TString particle): TRemiUnpackProcTof(UnpackConf, particle)
{
	TString fieldname, basename="unp_", hname, htitle, folder, basefolder = "Unpack", cname, ctitle;
	
	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//
	
	basename = basename + particle + "_";
	
	fieldname = basename + "use_hole";
	mIsHole = UnpackConf->read (fieldname.Data(), false);
	
	fieldname = basename + "hist_xy_min";
	Double_t hist_xy_min = UnpackConf->read (fieldname.Data(), -50);
	fieldname = basename + "hist_xy_max";
	Double_t hist_xy_max = UnpackConf->read (fieldname.Data(), 50);
	fieldname = basename + "hist_xy_bins";
	Int_t hist_xy_bins = UnpackConf->read (fieldname.Data(), 200);
	
	fieldname = basename + "hist_tof_min";
	Double_t hist_tof_min = UnpackConf->read (fieldname.Data(), 0.);
	fieldname = basename + "hist_tof_max";
	Double_t hist_tof_max = UnpackConf->read (fieldname.Data(), 1000.);
	fieldname = basename + "hist_tof_bins";
	Int_t hist_tof_bins = UnpackConf->read (fieldname.Data(), 1000);
	
	//-------------------//
	// Create histograms //
	//-------------------//
	fXY = vector<TH2I*> (mNumHits);
	fXY_ct = vector<TH2I*> (mNumHits);
	fX_Tof = vector<TH2I*> (mNumHits);
	fY_Tof = vector<TH2I*> (mNumHits);
	for (Long_t i=0; i<mNumHits; i++)
	{
		folder = basefolder + "/" + mShortName + (i+1);
		hname = "XY_" + mShortName + (i+1);
		htitle = mLongName + " position " + (i+1);
		fXY[i] = MakeH2<TH2I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]", "Y [mm]");
		
		hname = "XY_ct_" + mShortName + (i+1);
		htitle = mLongName + " position with time-of-flight condition " + (i+1);
		fXY_ct[i] = MakeH2<TH2I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]", "Y [mm]");

		hname = "X_Tof_" + mShortName + (i+1);
		htitle = mLongName + " X vs. time-of-flight " + (i+1);
		fX_Tof[i] = MakeH2<TH2I>(hname, htitle, hist_tof_bins/2, hist_tof_min, hist_tof_max, hist_xy_bins/2, hist_xy_min, hist_xy_max, folder, "Tof [ns]", "radius [mm]");
	
		hname = "Y_Tof_" + mShortName + (i+1);
		htitle = mLongName + " Y vs. time-of-flight " + (i+1);
		fY_Tof[i] = MakeH2<TH2I>(hname, htitle, hist_tof_bins/2, hist_tof_min, hist_tof_max, hist_xy_bins/2, hist_xy_min, hist_xy_max, folder, "Tof [ns]", "radius [mm]");
	}
	
	//-------------------//
	// Create Conditions //
	//-------------------//
	fcon_pos = vector<TGo4PolyCond*> (mNumHits);
	for (Long_t i=0; i<mNumHits; i++)
	{
		folder = basefolder + "/" + mShortName + "/" + (i+1);
		cname = "poly_"; cname = cname + mShortName + (i+1);
		ctitle = "Polygon condition for "; ctitle = ctitle + mLongName + " " + (i+1);
		Double_t xvalues[5] = {hist_xy_min, hist_xy_min, hist_xy_max, hist_xy_max, hist_xy_min};
		Double_t yvalues[5] = {hist_xy_min, hist_xy_max, hist_xy_max, hist_xy_min, hist_xy_min};
		hname = "XY_ct_"; hname = hname + mShortName + (i+1);
		fcon_pos[i] = MakePolyCond(cname, ctitle, 5, xvalues, yvalues, hname, folder);
	}
	
	//----------------------------------//
	// Create other objects and vectors //
	//----------------------------------//
	mPos = vector<TRemiXY*> (mNumHits);
	for (Int_t i=0; i<mNumHits; i++)
	{
		mPos[i] = new TRemiXY (kFALSE);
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
	for (Int_t i=0; i<mNumHits; i++)
	{
		if (mPos[i]->Enabled())
		{
			fXY[i]->Fill(mPos[i]->X(), mPos[i]->Y());
			if (mFlagTof[i]) // If time-of-flight condition is fulfilled
			{
				fXY_ct[i]->Fill(mPos[i]->X(), mPos[i]->Y());
				fX_Tof[i]->Fill(mTof[i], mPos[i]->X());
				fY_Tof[i]->Fill(mTof[i], mPos[i]->Y());
			}
		}
	}
}

/**
 * \brief Returns positions of current event
 */
vector<TRemiXY*> TRemiUnpackProcPos::GetPosition() const
{ return mPos; }

/**
 * \brief Returns position flags (depending on polygon conditions) of current event
 */
vector<Bool_t> TRemiUnpackProcPos::GetCondPos() const
{ 
	vector<Bool_t> flags (mNumHits);
	// first check polygon conditions
	for (Int_t i=0; i<mNumHits; i++)
	{
		if (mPos[i]->Enabled())
			flags[i] = fcon_pos[i]->Test(mPos[i]->X(), mPos[i]->Y());
		else
			flags[i] = kFALSE;
	}
	// then return vector of booleans
	return flags; 
}


ClassImp(TRemiUnpackProcPos);
