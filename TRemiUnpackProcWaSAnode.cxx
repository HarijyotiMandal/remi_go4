#include "TRemiUnpackProcWaSAnode.h"

#include "TRandom3.h"

/**
 * \brief Default constructor. Not to be used!
 */
TRemiUnpackProcWaSAnode::TRemiUnpackProcWaSAnode()
{
}

/**
 * \brief Constructor to directly build an object of this class using configuration file
 */
TRemiUnpackProcWaSAnode::TRemiUnpackProcWaSAnode(ConfigFile* UnpackConf, TString particle) : TRemiUnpackProcPos(UnpackConf, particle)
{
	TString fieldname, basename="unp_", hname, htitle, folder, basefolder = "Unpack", cname, ctitle, paraname, hxtitle, hytitle;
	
	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//
	
	basename = basename + particle + "_";
	
	fieldname  = basename + "adc_we";
	mAdcChanWe = UnpackConf->read (fieldname.Data(), 0);
	fieldname  = basename + "adc_st";
	mAdcChanSt = UnpackConf->read (fieldname.Data(), 1);
	fieldname  = basename + "adc_me";
	mAdcChanMe = UnpackConf->read (fieldname.Data(), 2);
		
	fieldname = basename + "hist_xy_min";
	Double_t hist_xy_min = UnpackConf->read (fieldname.Data(), -50);
	fieldname = basename + "hist_xy_max";
	Double_t hist_xy_max = UnpackConf->read (fieldname.Data(), 50);
	fieldname = basename + "hist_xy_bins";
	Int_t hist_xy_bins = UnpackConf->read (fieldname.Data(), 200);
	
	//-----------------//
	// Make Parameters //
	//-----------------//
	folder = basefolder + "/" + mShortName;
	paraname = "Par "; paraname = paraname + mShortName + " WaS";
	fParaPos = MakeParam<TRemiWaSParameter>(paraname, folder);
	
	//-------------------//
	// Create histograms //
	//-------------------//
	fXY_ctr = std::vector<TH2I*> (mNumHits);
	fRad = std::vector<TH1I*> (mNumHits);
	fPattern = std::vector<TH1I*> (mNumHits);
	for (Long_t i=0; i<mNumHits; i++)
	{
		folder = basefolder + "/" + mShortName + (i+1);
		
		hname = "XY_"; hname = hname + "crad_" + mShortName + (i+1);
		htitle = "Ion pos "; htitle = htitle + mLongName + " hit " + (i+1) + " with Rad condition";
		fXY_ctr[i] = MakeH2<TH2I> (hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]", "Y [mm]");
		
		hname = "Rad_"; hname = hname + mShortName + (i+1);
		htitle = "Rad "; htitle = htitle + mLongName + " hit " + (i+1);
		fRad[i] = MakeH1<TH1I> (hname, htitle, hist_xy_bins, 0, hist_xy_max, folder);
		
		hname = "Pat_"; hname = hname + mShortName + (i+1);
		htitle = "Pattern "; htitle = htitle + mLongName + " hit " + (i+1);
		fPattern[i] = MakeH1<TH1I> (hname, htitle, 8, 0, 8, folder);
	}
	
	//-------------------//
	// Create conditions //
	//-------------------//
	fcond_rad = std::vector<TGo4WinCond*> (mNumHits);
	for (Long_t i=0; i<mNumHits; i++)
	{
		folder = basefolder + "/" + mShortName + (i+1);
		
		cname = "c_Rad_"; cname = cname + mShortName + (i+1);
		ctitle = "Condition on " + mLongName + " " + (i+1) + " radius";
		hname = "Rad_" + mShortName + (i+1);
		folder = basefolder + "/" + mShortName + "/" + (i+1);
		fcond_rad[i] = MakeWinCon(cname, ctitle, 0, 50, hname, folder);
	}
	
}

/**
 * \brief Destructor
 */
TRemiUnpackProcWaSAnode::~TRemiUnpackProcWaSAnode()
{
}

/**
 * \brief calculate positions of current event
 * 
 */
void TRemiUnpackProcWaSAnode::CalculatePosition()
{
	// Definitions
	Float_t xr, yr, q[3], qsum;
	Int_t pattern[mNumHits];
	Bool_t flag_pos[mNumHits];
	TRandom3 random(0);
	
	Double_t det_px2mm = fParaPos->size_mm / fParaPos->size_pixel;
	
	for(Int_t i=0; i<mNumHits; i++)
	{
		mPos[i]->Disable();
		flag_pos[i] = kFALSE;
		// Create pattern
		pattern[i]=
				(fRawData->ADC[0]>fParaPos->ADCoffset && fRawData->ADC[0]<3840 ? 0x1 : 0) +
				(fRawData->ADC[1]>fParaPos->ADCoffset && fRawData->ADC[1]<3840 ? 0x2 : 0) +
				(fRawData->ADC[2]>fParaPos->ADCoffset && fRawData->ADC[2]<3840 ? 0x4 : 0);
		if( pattern[i]==7 ) flag_pos[i] = kTRUE;
		fPattern[i]->Fill(pattern[i]);
		
		// Calculate position
		if ( flag_pos[i] )
		{
			q[mAdcChanWe] = fParaPos->ADCscale[mAdcChanWe] * ((Float_t)fRawData->ADC[mAdcChanWe] + static_cast<Float_t>(random.Rndm()) - 0.5 );
			q[mAdcChanSt] = fParaPos->ADCscale[mAdcChanSt] * ((Float_t)fRawData->ADC[mAdcChanSt] + static_cast<Float_t>(random.Rndm()) - 0.5 );
			q[mAdcChanMe] = fParaPos->ADCscale[mAdcChanMe] * ((Float_t)fRawData->ADC[mAdcChanMe] + static_cast<Float_t>(random.Rndm()) - 0.5 );
			if ( fParaPos->useCR ) CrossTalkComp(q[mAdcChanWe],q[mAdcChanSt],q[mAdcChanMe]);
			qsum = q[mAdcChanWe]+q[mAdcChanSt]+q[mAdcChanMe];
			xr = fParaPos->scalex * det_px2mm * q[mAdcChanWe]/qsum - ( fParaPos->xo*TMath::Cos(TMath::DegToRad()*fParaPos->phi) + fParaPos->yo*TMath::Sin(TMath::DegToRad()*fParaPos->phi) );
			yr = fParaPos->scaley * det_px2mm * q[mAdcChanSt]/qsum - ( fParaPos->yo*TMath::Cos(TMath::DegToRad()*fParaPos->phi) - fParaPos->xo*TMath::Sin(TMath::DegToRad()*fParaPos->phi)  );
			mPos[i]->SetX(xr);
			mPos[i]->SetY(yr);
			mPos[i]->Rotate(fParaPos->phi);
			mPos[i]->Enable();
			fRad[i]->Fill(mPos[i]->R());
			if( fcond_rad[i]->Test(mPos[i]->R()) )
				fXY_ctr[i]->Fill( mPos[i]->X(), mPos[i]->Y() );
		}
	}
}

/**
 * \brief Cross-Talk compensation routine (after RoentDek)
 */
void TRemiUnpackProcWaSAnode::CrossTalkComp(Float_t &wedge, Float_t &strip, Float_t &meander)
{
	Float_t a, b, det, msCS, mwCS, wsCS, norm=1;
	Float_t nwedge, nstrip, nmeander;
	// get cross-talk strengths
	msCS = fParaPos->ms;
	mwCS = fParaPos->mw;
	wsCS = fParaPos->ws;
	
	a = mwCS + msCS + wsCS;
	b = (mwCS*msCS) + (mwCS*wsCS) + (msCS*wsCS);
	det = 1. - 2.*a + 3.*b;
	if (det!=0) norm = 1./det;
	// rescale charges
	nmeander = norm*(meander*(1.-wsCS-a+b)+wedge*(b-mwCS)+strip*(b-msCS));
	nwedge   = norm*(wedge*(1.-msCS-a+b)+strip*(b-wsCS)+meander*(b-mwCS));
	nstrip   = norm*(strip*(1.-mwCS-a+b)+meander*(b-msCS)+wedge*(b-wsCS));
	// put back to initial variables
	meander	= nmeander;
	strip	= nstrip;
	wedge	= nwedge;
}
		
ClassImp(TRemiUnpackProcWaSAnode);
