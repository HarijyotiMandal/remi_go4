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
	fParaPos1 = MakeParam<TRemiWaSParameter>(paraname, folder);
	
	//-------------------//
	// Create histograms //
	//-------------------//
	fXr = std::vector<TH1I*> (mNumHits);
	fYr = std::vector<TH1I*> (mNumHits);
	fPattern = std::vector<TH1I*> (mNumHits);
	for (Long_t i=0; i<mNumHits; i++)
	{
		folder = basefolder + "/" + mShortName + (i+1);
		
		// Histograms for position from WaS anode
		hname = "Xr_"; hname += (i+1);
		htitle = mLongName + " x-position " + (i+1);
		fXr[i] = MakeH1<TH1I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "[mm]");
		
		hname = "Yr_"; hname += (i+1);
		htitle = mLongName + " y-position " + (i+1);
		fYr[i] = MakeH1<TH1I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "[mm]");
		
		hname = "Pat_"; hname = hname + mShortName + (i+1);
		htitle = "Pattern "; htitle = htitle + mLongName + " hit " + (i+1);
		fPattern[i] = MakeH1<TH1I> (hname, htitle, 8, 0, 8, folder);
	}
	
<<<<<<< .mine
	//----------------------//
	// Initialise constants //
	//----------------------//
	mDET_PX2MM = fParaPos1->SIZE_MM / fParaPos1->SIZE_PIXEL;
=======
	
>>>>>>> .r658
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
	
	mPos[0]->Disable();
	
	// Create pattern
	pattern[0]=
			(fRawData->ADC[0]>0 && fRawData->ADC[0]<3840 ? 0x1 : 0) +
			(fRawData->ADC[1]>0 && fRawData->ADC[1]<3840 ? 0x2 : 0) +
			(fRawData->ADC[2]>0 && fRawData->ADC[2]<3840 ? 0x4 : 0);
	if( pattern[0]==7 ) flag_pos[0] = kTRUE;
	fPattern[0]->Fill(pattern[0]);
	
	// Calculate position
	if ( flag_pos[0] )
	{
		q[mAdcChanWe] = fParaPos1->ADCscale[mAdcChanWe] * ((Float_t)fRawData->ADC[mAdcChanWe] + static_cast<Float_t>(random.Rndm()) - 0.5 );
		q[mAdcChanSt] = fParaPos1->ADCscale[mAdcChanSt] * ((Float_t)fRawData->ADC[mAdcChanSt] + static_cast<Float_t>(random.Rndm()) - 0.5 );
		q[mAdcChanMe] = fParaPos1->ADCscale[mAdcChanMe] * ((Float_t)fRawData->ADC[mAdcChanMe] + static_cast<Float_t>(random.Rndm()) - 0.5 );
		if ( fParaPos1->useCR ) CrossTalkComp(q[mAdcChanWe],q[mAdcChanSt],q[mAdcChanMe]);
		qsum = q[mAdcChanWe]+q[mAdcChanSt]+q[mAdcChanMe];
<<<<<<< .mine
		xr = fParaPos1->scalex * mDET_PX2MM * q[mAdcChanWe]/qsum - fParaPos1->xo;
		yr = fParaPos1->scaley * mDET_PX2MM * q[mAdcChanSt]/qsum - fParaPos1->yo;
=======
		xr = det_px2mm*q[mAdcChanWe]*fParaPos->scalex/qsum - fParaPos->xo;
		yr = det_px2mm*q[mAdcChanSt]*fParaPos->scaley/qsum - fParaPos->yo;
>>>>>>> .r658
		mPos[0]->SetX(xr);
		mPos[0]->SetY(yr);
<<<<<<< .mine
		
		mPos[0]->Rotate(fParaPos1->phi);
		mPos[0]->Enable();
		fXr[0]->Fill(xr);
		fYr[0]->Fill(yr);
=======
		mPos[0]->Rotate(fParaPos->phi);
		if ( pow(xr,2)+pow(yr,2)-pow((fParaPos->size_mm-5)/2,2)<0 ) {
			mPos[0]->Enable();
			fXr[0]->Fill(xr);
			fYr[0]->Fill(yr);
		}
>>>>>>> .r658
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
	msCS = fParaPos1->ms;
	mwCS = fParaPos1->mw;
	wsCS = fParaPos1->ws;
	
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
