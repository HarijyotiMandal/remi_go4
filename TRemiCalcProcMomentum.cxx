//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This contains the actual momentum calculation class
//----------------------------------------------------------------
#include "TRemiCalcProcMomentum.h"

#include "TMath.h"

/**
 * \brief Principal constructor using configuration file
 * \param CalcConf ConfigFile object of the Analysis step
 * \param Particle String to identify particle in configuration file
 */
TRemiCalcProcMomentum::TRemiCalcProcMomentum(ConfigFile *CalcConf, TString Particle)
{
	TString fieldname, basename="calc_", hname, htitle, folder, basefolder = "Calc", cname, ctitle, hxtitle, hytitle, paraname;
	ULong_t i;

	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//

	fieldname = "num_" + Particle;
	mNumHits = CalcConf->read (fieldname.Data(), 1);

	basename = basename + Particle + "_";

	fieldname = basename + "shortname";
	mShortName = CalcConf->read (fieldname.Data(), TString(Particle(0, 3)));
	fieldname = basename + "longname";
	mLongName = CalcConf->read<std::string> (fieldname.Data(), Particle.Data());

	fieldname = basename + "hist_plong_min";
	Double_t hist_plong_min = CalcConf->read(fieldname.Data(), -1.);
	fieldname = basename + "hist_plong_max";
	Double_t hist_plong_max = CalcConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_plong_bins";
	Int_t hist_plong_bins = CalcConf->read(fieldname.Data(), 100);
  
        //inserted by KS for additional zoomed view of ion longitudinal momentum

	fieldname = basename + "zoomed_hist_plong_min";
	Double_t zoomed_hist_plong_min = CalcConf->read(fieldname.Data(), -1.);
	fieldname = basename + "zoomed_hist_plong_max";
	Double_t zoomed_hist_plong_max = CalcConf->read(fieldname.Data(), 1.);
	fieldname = basename + "zoomed_hist_plong_bins";
	Int_t zoomed_hist_plong_bins = CalcConf->read(fieldname.Data(), 100);

	// end of insertion

        //inserted by KS for additional coarse view of ion longitudinal momentum

	Double_t coarse_hist_plong_min = hist_plong_min * 50;		// TODO: * 50 ist unschön, da config Datei ignoriert wird	
        Double_t coarse_hist_plong_max = hist_plong_max * 50;		// TODO: * 50 ist unschön, da config Datei ignoriert wird

	// end of insertion

	fieldname = basename + "hist_ptrans_max";
	Double_t hist_ptrans_max = CalcConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_ptrans_bins";
	Int_t hist_ptrans_bins = CalcConf->read(fieldname.Data(), 100);

        //inserted by KS for additional zoomed view of ion transversal momentum

	fieldname = basename + "zoomed_hist_ptrans_max";
	Double_t zoomed_hist_ptrans_max = CalcConf->read(fieldname.Data(), 1.);
	fieldname = basename + "zoomed_hist_ptrans_bins";
	Int_t zoomed_hist_ptrans_bins = CalcConf->read(fieldname.Data(), 100);

	// end of insertion

	fieldname = basename + "hist_newton_bins";
	Int_t hist_newton_bins = CalcConf->read(fieldname.Data(), 21);

	fieldname = basename + "hist_alpha_min";
	Double_t hist_alpha_min = CalcConf->read (fieldname.Data(), 0.);
	fieldname = basename + "hist_alpha_max";
	Double_t hist_alpha_max = CalcConf->read (fieldname.Data(), 1.);
	fieldname = basename + "hist_alpha_bins";
	Int_t hist_alpha_bins = CalcConf->read (fieldname.Data(), 100);

	// insertion by sperl 02.12.2010
	fieldname = basename + "hist_energy_min";
	Double_t electron_hist_energy_min = CalcConf->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_energy_max";
	Double_t electron_hist_energy_max = CalcConf->read(fieldname.Data(), 200.);
	fieldname = basename + "hist_energy_bins";
	Int_t electron_hist_energy_bins = CalcConf->read(fieldname.Data(), 100);
	// end of insertion sperl 02.12.2010

	//-----------------//
	// Make Parameters //
	//-----------------//
	folder = basefolder;
	paraname = "Par " + mShortName + " momentum";
	fParaMom = MakeParam<TRemiMomentumParameter> (paraname, folder);

	//----------------------------//
	// Initialize other constants //
	//----------------------------//

  	// Physical constants
	mEMASS = 9.10938215e-31;
	mECHARGE = 1.602176487e-19;
	mAUP = 1.99285179e-24; // momentum conversion au to SI
	mNANO = 1e-9;
	mMILLI = 1e-3;
	mGS2T = 1e-4;

	// Constants of current particle
	mMASS = mEMASS * static_cast<Double_t>(fParaMom->MASS);
	mCHARGE = mECHARGE * static_cast<Double_t>(fParaMom->CHARGE);
	mCHARGE_ABS = TMath::Abs(mCHARGE);
	mACCEL_DIRECTION = TMath::Sign(1, fParaMom->ACCEL_DIRECTION);

	// Constant for transverse momentum
	mPtrans_const = mCHARGE_ABS * mMILLI / (2 * mAUP);

	//-------------------//
	// Create histograms //
	//-------------------//

	fPlong = std::vector<TH1I*> (mNumHits);
	fCoPlong = std::vector<TH1I*> (mNumHits);

	// inserted by KS 29.10.2010

	fPx = std::vector<TH1I*> (mNumHits);	
	fPy = std::vector<TH1I*> (mNumHits);
	fPr = std::vector<TH1I*> (mNumHits);

	// end of insertion

	fPxPy = std::vector <TH2I*> (mNumHits);
	fZoomPxPy = std::vector <TH2I*> (mNumHits);

	// inserted by KS 29.10.2010	
	
	fPxPlong = std::vector<TH2I*> (mNumHits);
	fZoomPxPlong = std::vector<TH2I*> (mNumHits);
	fPyPlong = std::vector<TH2I*> (mNumHits);
	fZoomPyPlong = std::vector<TH2I*> (mNumHits);
	fPtransPlong = std::vector<TH2I*> (mNumHits);
	fZoomPtransPlong = std::vector<TH2I*> (mNumHits);
	fZoomSinCorrPtransPlong = std::vector<TH2D*> (mNumHits);
	fTheta = std::vector<TH1D*> (mNumHits);
	fThetaSin = std::vector<TH1D*> (mNumHits);
	fThetaSinOdial = std::vector<TH1D*> (mNumHits);

	// end of insertion

	// inserted by sperl 02.12.2010
	fThetaEne = std::vector<TH2D*> (mNumHits);
	// end of insertion sperl 02.12.2010


	fNewtonI = std::vector <TH1I*> (mNumHits);
	fRad_alpha = std::vector <TH2I*> (mNumHits);
	for (i=0; i<mNumHits; i++)
	{
		folder = basefolder + "/mom/" + mShortName + (i+1);

		// inserted by KS 19.10.2010 for coarse view of ion longitudinal momentum (Pz)

		hname = "CoarsePlong_" + mShortName + (i+1); 
		htitle = "Coarse Longitudinal momentum " + mLongName + " " + (i+1);
		fCoPlong[i] = MakeH1<TH1I>(hname, htitle, hist_plong_bins, coarse_hist_plong_min, coarse_hist_plong_max, folder, "P_z [a.u.]");

		// end of insertion

		hname = "Plong_" + mShortName + (i+1);
		htitle = "Longitudinal momentum " + mLongName + " " + (i+1);
		fPlong[i] = MakeH1<TH1I>(hname, htitle, hist_plong_bins, hist_plong_min, hist_plong_max, folder, "P_z [a.u.]");

		// inserted by KS-AS-MS 29.10.2010

		hname = "Px_" + mShortName + (i+1);
		htitle = "X momentum " + mLongName + " " + (i+1);
		fPx[i] = MakeH1<TH1I>(hname, htitle, 2*hist_ptrans_bins, -hist_ptrans_max, hist_ptrans_max, folder, "P_x [a.u.]");

		hname = "Py_" + mShortName + (i+1);
		htitle = "Y momentum " + mLongName + " " + (i+1);
		fPy[i] = MakeH1<TH1I>(hname, htitle, 2*hist_ptrans_bins, -hist_ptrans_max, hist_ptrans_max, folder, "P_y [a.u.]");

		hname = "Pr_" + mShortName + (i+1);
		htitle = "Transverse (radial) momentum" + mLongName + " " + (i+1);
		fPr[i] = MakeH1<TH1I>(hname, htitle, hist_ptrans_bins, 0, hist_ptrans_max, folder, "P_r [a.u.]");

		// end of insertion

		hname = "PxPy_" + mShortName + (i+1);
		htitle = "Transverse momentum " + mLongName + " " + (i+1);
		fPxPy[i] = MakeH2<TH2I>(hname, htitle, 2*hist_ptrans_bins, -hist_ptrans_max, hist_ptrans_max, 2*hist_ptrans_bins, -hist_ptrans_max, hist_ptrans_max, folder, "P_x [a.u.]", "P_y [a.u.]");

		hname = "ZoomPxPy_" + mShortName + (i+1);
		htitle = "zoomed Transverse momentum " + mLongName + " " + (i+1);
		fZoomPxPy[i] = MakeH2<TH2I>(hname, htitle, 2*zoomed_hist_ptrans_bins, -zoomed_hist_ptrans_max, zoomed_hist_ptrans_max, 2*zoomed_hist_ptrans_bins, -zoomed_hist_ptrans_max, zoomed_hist_ptrans_max, folder, "P_x [a.u.]", "P_y [a.u.]");

		// inserted by KS 29.10.2010

		hname = "PxPlong_" + mShortName + (i+1);
		htitle = "X momentum vs. longitudinal momentum " + mLongName + " " + (i+1);
		fPxPlong[i] = MakeH2<TH2I>(hname, htitle, hist_plong_bins, hist_plong_min, hist_plong_max, 2*hist_ptrans_bins, -hist_ptrans_max, hist_ptrans_max, folder, "P_z [a.u.]", "P_x [a.u.]");

		hname = "ZoomPxPlong_" + mShortName + (i+1);
		htitle = "zoomed X momentum vs. longitudinal momentum " + mLongName + " " + (i+1);
		fZoomPxPlong[i] = MakeH2<TH2I>(hname, htitle, zoomed_hist_plong_bins, zoomed_hist_plong_min,zoomed_hist_plong_max, 2*zoomed_hist_ptrans_bins, -zoomed_hist_ptrans_max, zoomed_hist_ptrans_max, folder, "P_z [a.u.]", "P_x [a.u.]");

		//** This adds lines and circles to the above Histogram (eases up alignment)
		hname = "Mask_" + hname;
		htitle = mLongName + " zoomed X momentum vs. longitudinal momentum ";
		fMaskZoomPxPlong = MakePicture(hname, htitle, folder, 1, 1); ///< has to be defined in .h as TGo4Picture*
		ClearPicture(fMaskZoomPxPlong);
		AddHistToPicture(fZoomPxPlong[0], fMaskZoomPxPlong, 0, 0);
		AddCircleToPicture(0, 0, 0.125, fMaskZoomPxPlong);
		AddCircleToPicture(0, 0, 0.25, fMaskZoomPxPlong);
		AddCircleToPicture(0, 0, 0.375, fMaskZoomPxPlong);
		AddCircleToPicture(0, 0, 0.5, fMaskZoomPxPlong);
		AddCircleToPicture(0, 0, 0.625, fMaskZoomPxPlong);
		AddCircleToPicture(0, 0, 0.75, fMaskZoomPxPlong);
		AddCircleToPicture(0, 0, 0.875, fMaskZoomPxPlong);
		AddCircleToPicture(0, 0, 1, fMaskZoomPxPlong);
		AddCircleToPicture(0, 0, 1.125, fMaskZoomPxPlong);
		AddCircleToPicture(0, 0, 1.25, fMaskZoomPxPlong);
		AddCircleToPicture(0, 0, 1.375, fMaskZoomPxPlong);
		AddCircleToPicture(0, 0, 1.5, fMaskZoomPxPlong);
		AddTF1LineToPicture(0, -1.5, 0, 1.5, fMaskZoomPxPlong);
		AddTF1LineToPicture(-1.5, 0, 1.5, 0, fMaskZoomPxPlong);
		AddTF1LineToPicture(-2, 0.5, 2, -0.5, fMaskZoomPxPlong);
		AddTF1LineToPicture(-2, -0.5, 2, 0.5, fMaskZoomPxPlong);
		AddTF1LineToPicture(-2, 1, 2, -1, fMaskZoomPxPlong);
		AddTF1LineToPicture(-2, -1, 2, 1, fMaskZoomPxPlong);
		AddTF1LineToPicture(-2, 1.5, 2, -1.5, fMaskZoomPxPlong);
		AddTF1LineToPicture(-2, -1.5, 2, 1.5, fMaskZoomPxPlong);
		AddTF1LineToPicture(-2, 2, 2, -2, fMaskZoomPxPlong);
		AddTF1LineToPicture(-2, -2, 2, 2, fMaskZoomPxPlong);
		//** End of MakePicture environment


		hname = "PyPlong_" + mShortName + (i+1);
		htitle = "Y momentum vs. longitudinal momentum " + mLongName + " " + (i+1);
		fPyPlong[i] = MakeH2<TH2I>(hname, htitle, hist_plong_bins, hist_plong_min, hist_plong_max, 2*hist_ptrans_bins, -hist_ptrans_max, hist_ptrans_max, folder, "P_z [a.u.]", "P_y [a.u.]");

	
		hname = "ZoomPyPlong_" + mShortName + (i+1);
		htitle = "zoomed Y momentum vs. longitudinal momentum " + mLongName + " " + (i+1);
		fZoomPyPlong[i] = MakeH2<TH2I>(hname, htitle, zoomed_hist_plong_bins, zoomed_hist_plong_min, zoomed_hist_plong_max, 2*zoomed_hist_ptrans_bins, -zoomed_hist_ptrans_max, zoomed_hist_ptrans_max, folder, "P_z [a.u.]", "P_y [a.u.]");

		//** This adds lines and circles to the above Histogram (eases up alignment)
		hname = "Mask_" + hname;
		htitle = mLongName + " zoomed Y momentum vs. longitudinal momentum ";
		fMaskZoomPyPlong = MakePicture(hname, htitle, folder, 1, 1); ///< has to be defined in .h as TGo4Picture*
		ClearPicture(fMaskZoomPyPlong);
		AddHistToPicture(fZoomPyPlong[0], fMaskZoomPyPlong, 0, 0);
		AddCircleToPicture(0, 0, 0.125, fMaskZoomPyPlong);
		AddCircleToPicture(0, 0, 0.25, fMaskZoomPyPlong);
		AddCircleToPicture(0, 0, 0.375, fMaskZoomPyPlong);
		AddCircleToPicture(0, 0, 0.5, fMaskZoomPyPlong);
		AddCircleToPicture(0, 0, 0.625, fMaskZoomPyPlong);
		AddCircleToPicture(0, 0, 0.75, fMaskZoomPyPlong);
		AddCircleToPicture(0, 0, 0.875, fMaskZoomPyPlong);
		AddCircleToPicture(0, 0, 1, fMaskZoomPyPlong);
		AddCircleToPicture(0, 0, 1.125, fMaskZoomPyPlong);
		AddCircleToPicture(0, 0, 1.25, fMaskZoomPyPlong);
		AddCircleToPicture(0, 0, 1.375, fMaskZoomPyPlong);
		AddCircleToPicture(0, 0, 1.5, fMaskZoomPyPlong);
		AddTF1LineToPicture(0, -1.5, 0, 1.5, fMaskZoomPyPlong);
		AddTF1LineToPicture(-1.5, 0, 1.5, 0, fMaskZoomPyPlong);
		AddTF1LineToPicture(-2, 0.5, 2, -0.5, fMaskZoomPyPlong);
		AddTF1LineToPicture(-2, -0.5, 2, 0.5, fMaskZoomPyPlong);
		AddTF1LineToPicture(-2, 1, 2, -1, fMaskZoomPyPlong);
		AddTF1LineToPicture(-2, -1, 2, 1, fMaskZoomPyPlong);
		AddTF1LineToPicture(-2, 1.5, 2, -1.5, fMaskZoomPyPlong);
		AddTF1LineToPicture(-2, -1.5, 2, 1.5, fMaskZoomPyPlong);
		AddTF1LineToPicture(-2, 2, 2, -2, fMaskZoomPyPlong);
		AddTF1LineToPicture(-2, -2, 2, 2, fMaskZoomPyPlong);
		//** End of MakePicture environment


		// end of insertion

		hname = "PrPlong_" + mShortName + (i+1);
		htitle = "Transverse (radial) momentum vs. longitudinal momentum " + mLongName + " " + (i+1);
		fPtransPlong[i] = MakeH2<TH2I>(hname, htitle, hist_plong_bins, hist_plong_min, hist_plong_max, hist_ptrans_bins, 0, hist_ptrans_max, folder, "P_z [a.u.]", "P_r [a.u.]");

		// inserted by KS 29.10.2010

		hname = "ZoomPrPlong_" + mShortName + (i+1);
		htitle = "zoomed Transverse (radial) momentum vs. longitudinal momentum " + mLongName + " " + (i+1);
		fZoomPtransPlong[i] = MakeH2<TH2I>(hname, htitle, zoomed_hist_plong_bins, zoomed_hist_plong_min, zoomed_hist_plong_max, zoomed_hist_ptrans_bins, 0, zoomed_hist_ptrans_max, folder, "P_z [a.u.]", "P_r [a.u.]");

		hname = "ZoomSinCorrPrPlong_" + mShortName + (i+1);
		htitle = "zoomed sin-corrected Transverse (radial) momentum vs. longitudinal momentum " + mLongName + " " + (i+1);
		fZoomSinCorrPtransPlong[i] = MakeH2<TH2D>(hname, htitle, zoomed_hist_plong_bins, zoomed_hist_plong_min, zoomed_hist_plong_max, zoomed_hist_ptrans_bins, 0, zoomed_hist_ptrans_max, folder, "P_z [a.u.]", "P_r [a.u.]");

		//** This adds lines and circles to the above Histogram (eases up alignment)
		hname = "Mask_" + hname;
		htitle = mLongName + " zoomed sin-corrected Transverse (radial) momentum vs. longitudinal momentum ";
		fMaskZoomSinCorrPtransPlong = MakePicture(hname, htitle, folder, 1, 1); ///< has to be defined in .h as TGo4Picture*
		ClearPicture(fMaskZoomSinCorrPtransPlong);
		AddHistToPicture(fZoomSinCorrPtransPlong[0], fMaskZoomSinCorrPtransPlong, 0, 0);
		AddArcToPicture(0, 0, 0.125, 0, 180, fMaskZoomSinCorrPtransPlong);
		AddArcToPicture(0, 0, 0.25, 0, 180, fMaskZoomSinCorrPtransPlong);
		AddArcToPicture(0, 0, 0.375, 0, 180, fMaskZoomSinCorrPtransPlong);
		AddArcToPicture(0, 0, 0.5, 0, 180, fMaskZoomSinCorrPtransPlong);
		AddArcToPicture(0, 0, 0.625, 0, 180, fMaskZoomSinCorrPtransPlong);
		AddArcToPicture(0, 0, 0.75, 0, 180, fMaskZoomSinCorrPtransPlong);
		AddArcToPicture(0, 0, 0.875, 0, 180, fMaskZoomSinCorrPtransPlong);
		AddArcToPicture(0, 0, 1, 0, 180, fMaskZoomSinCorrPtransPlong);
		AddArcToPicture(0, 0, 1.125, 0, 180, fMaskZoomSinCorrPtransPlong);
		AddArcToPicture(0, 0, 1.25, 0, 180, fMaskZoomSinCorrPtransPlong);
		AddArcToPicture(0, 0, 1.375,  0, 180,fMaskZoomSinCorrPtransPlong);
		AddArcToPicture(0, 0, 1.5, 0, 180, fMaskZoomSinCorrPtransPlong);
		AddTF1LineToPicture(0, 0, 0, 1.5, fMaskZoomSinCorrPtransPlong);

		//** End of MakePicture environment


		hname = "Theta_" + mShortName + (i+1);
		htitle = "Angular distribution Pr/Plong " + mLongName + " " + (i+1);
		fTheta[i] = MakeH1<TH1D>(hname, htitle, zoomed_hist_plong_bins,0, 180, folder, "Theta [Deg]", "counts");

		hname = "ThetaSin_" + mShortName + (i+1);
		htitle = "sin-corrected Angular distribution Pr/Plong " + mLongName + " " + (i+1);
		fThetaSin[i] = MakeH1<TH1D>(hname, htitle, zoomed_hist_plong_bins, 0, 180, folder, "Theta [Deg]", "counts");

		hname = "ThetaSinOdial_" + mShortName + (i+1);
		htitle = "sin-corrected Angular distribution Pr/Plong " + mLongName + " " + (i+1);
		fThetaSinOdial[i] = MakeSinusoidalH1<TH1D>(hname, htitle, zoomed_hist_plong_bins, 0, 180, folder, "Theta [Deg]", "counts");

		// insertion sperl 02.12.2010
		hname = "ThetaEne_" + mShortName + (i+1);
		htitle = "Energy vs. Theta " + mLongName + " " + (i+1);
		fThetaEne[i] = MakeH2<TH2D>(hname, htitle, zoomed_hist_plong_bins, 0, 180, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "Theta [Deg]", "En [eV]");
		// end of insertion sperl 02.12.2010

		// end of insertion

		hname = "Rad_alpha_" + mShortName + (i+1);
		htitle = "Radius vs. moved portion of cyclotron trajectory of " + mLongName + " " + (i+1);
		hxtitle = "Tof_" + mShortName + (i+1) + " / T_c = alpha / (2 Pi)";
		hytitle = "Rad_" + mShortName + (i+1) + " [mm]";
		fRad_alpha[i] = MakeH2<TH2I> (hname, htitle, hist_alpha_bins, hist_alpha_min, hist_alpha_max, 820, 0, 41, folder, hxtitle, hytitle);

		hname = "NewtonI_" + mShortName + (i+1);
		htitle = "Newton iterations to get " + mLongName + " " + (i+1) + " longitudinal momentum";
		fNewtonI[i] = MakeH1<TH1I> (hname, htitle, hist_newton_bins, 0, hist_newton_bins, folder);

	}

	//-----------------------//
	// Create member objects //
	//-----------------------//
	mPos = std::vector<TRemiXY> (mNumHits);
	mTof = std::vector<Double_t> (mNumHits);
	mMomentum = std::vector<TRemiPxyz> (mNumHits);
	for (UInt_t i=0; i<mNumHits; i++)
	{
		mPos[i] = TRemiXY (kFALSE);
		mMomentum[i] = TRemiPxyz (kFALSE);
	}

}

/**
 * \brief Default constructor. Not to be used.
 */
TRemiCalcProcMomentum::TRemiCalcProcMomentum()
{
}


TRemiCalcProcMomentum::~TRemiCalcProcMomentum()
{
}

/**
 * \brief Set input values
 * \param Tof Vector with time-of-flight values of particles
 * \param Pos Vector with position information of particles
 *
 * The size of both std::vectors must be at least the value specified by "num_hits" for the corresponding particle in the analysis step configure file
 */
void TRemiCalcProcMomentum::SetInput(std::vector<Double_t> Tof, std::vector<TRemiXY> Pos)
{
	for (UInt_t i=0; i<mNumHits; i++)
	{
		mPos[i] = Pos[i];
		mTof[i] = Tof[i];
	}
}

/**
 * \brief Calculates momentum
 *
 * For the longitudinal momentum the iterative Newton method is used. Its performance can be controlled by the three parameter elements NewtonPo, NewtonEpsilon and NewtonMaxI in the fParaMom parameter element for this kind of particle. If the drift length of the spectrometer is set to zero, the longitudinal momentum is calculated analytically. In this case the Newton parameter elements have no effect.
 * Both the Newton method and the analytic calculation requires a absolute time-of-flight. If this has not been set properly during the unpack step, the additional parameter element shiftT in fParaMom can be used. For further calibration, scaleT and scalePz scale the time-of-flight and the longitudinal momentum, respectively.
 *
 * The transverse momentum is calculated including the magnetic field and the cyclotron movement as described for electrons in Fischer's PhD thesis (2003). However, if the parameter element MagneticField is set to 0, the linear approximation described for ions is used.
 */
void TRemiCalcProcMomentum::CalculateMomentum()
{
	// Variables used in Newton algorithm
	Float_t n_epsilon, n_tof, n_dtof, n_tof_input, n_pz, n_arg, n_sqrtarg;
	Int_t n_i;

	// Variables for transverse momentum
	Float_t omega, alpha, pr, phi, b_field;

	// Constants for Newton algorithm
	Double_t n_dm = fParaMom->drift * static_cast<Float_t> (mMASS / mNANO / mAUP);
	Double_t n_twoam = 2 * fParaMom->accel * static_cast<Float_t> (mMASS / mNANO / mAUP);
	Double_t n_twomq = 2 * fParaMom->u * static_cast<Float_t> (mMASS * mCHARGE / (mAUP*mAUP) );


	for(UInt_t i=0; i<mNumHits; i++)
	{


		if((mPos[i].Enabled()) && (mPos[i].R() >= fParaMom->MinRadius) )
		{
			mMomentum[i].Enable();

		// Longitudinal momentum in au

			mTof[i] = (mTof[i] - fParaMom->shiftT);
			n_tof_input = mTof[i] * fParaMom->scaleT;
			if (fParaMom->drift == 0.)
			{ // if drift length is 0, calculate momentum analytically
			n_pz = -mACCEL_DIRECTION * ( n_tof_input*mNANO*n_tof_input*mNANO*fParaMom->u*mCHARGE - 2*mMASS*fParaMom->accel*fParaMom->accel ) / (2*n_tof_input*mNANO*fParaMom->accel) / mAUP;
			}
			else
			{ // use Newton iteration
				n_epsilon = n_tof_input * fParaMom->NewtonEpsilon; // threshold value at which the equation should be fulfilled
				n_pz = fParaMom->NewtonPo; // set momentum to start value;
				n_arg = n_pz*n_pz + n_twomq;
				n_sqrtarg = sqrt(n_arg);
				n_tof = - n_tof_input + n_dm / n_sqrtarg + n_twoam / ( mACCEL_DIRECTION * n_pz + n_sqrtarg ); // value of the function tof at initial pz
				n_i = 0;
				while ( (n_i < fParaMom->NewtonMaxI) && (n_epsilon < fabs(n_tof) ) )
				{
					n_dtof = - n_dm * n_pz / pow(n_arg, 1.5) - mACCEL_DIRECTION * n_twoam / (n_arg + mACCEL_DIRECTION * n_pz * n_sqrtarg); // value of the derivative dtof/dpz at current pz
					n_pz = n_pz - n_tof / n_dtof; // Newton step to get new pz
					n_i++;
					n_arg = n_pz*n_pz + n_twomq;
					n_sqrtarg = sqrt(n_arg);
					n_tof = - n_tof_input + n_dm / n_sqrtarg + n_twoam / ( mACCEL_DIRECTION * n_pz + n_sqrtarg ); // value of the funktion tof at current pz
				}
				fNewtonI[i]->Fill(n_i); // iterations spectrum
			}

		// Transverse momentum in au

			mPos[i].SetXY ( (mPos[i].X() - fParaMom->shiftX) * fParaMom->scaleX, (mPos[i].Y() - fParaMom->shiftY) * fParaMom->scaleY ); // First shift, than scale position according to parameters
			if (fParaMom->MagneticField == 0.) // don't use magnetic field -> linear approximation
			{
				pr = mPos[i].R() / mTof[i] * static_cast<Float_t>( mMILLI * mMASS / (mNANO * mAUP) );
				phi = mPos[i].Phi(); // phi is in degrees
			}
			else // full calculation using magnetic field
			{
				b_field = TMath::Abs(mGS2T * fParaMom->MagneticField); // get absolute value of magnetic field in Tesla
				omega = mCHARGE_ABS * b_field / mMASS;	// Cyclotron angular frequency
				alpha = mTof[i] * mNANO * omega;	// moved angular portion of cyclotron trajectory
				alpha = fmod(alpha, TMath::TwoPi()); // NOTE: Alpha is in radians
				if (alpha == 0.) alpha = 0.001;
				pr = mPtrans_const * b_field * mPos[i].R() / ( TMath::Abs(TMath::Sin(0.5*alpha)) );
				phi = fmod(mPos[i].Phi() +  TMath::RadToDeg() * TMath::Sign( alpha / 2,  fParaMom->MagneticField * static_cast<Float_t>(fParaMom->CHARGE) ), 360); // calculation of phi (in degrees). The sign in front of alpha/2 is determined by the rotational direction of the cyclotron trajectory, which we derive from the product of B * q

			}
			mMomentum[i].SetRhoPhiZ(pr, phi, n_pz);

			// Final scaling of momenta
			Float_t scalePall = TMath::Sqrt(fParaMom->scaleEn);
			mMomentum[i].SetXYZ(
			mMomentum[i].X() * fParaMom->scalePx * scalePall - fParaMom->shiftV_x * fParaMom->MASS,
			mMomentum[i].Y() * fParaMom->scalePy * scalePall - fParaMom->shiftV_y * fParaMom->MASS,
			mMomentum[i].Z() * fParaMom->scalePz * scalePall
					    );
		}
		else
		{
			mMomentum[i].Disable();
			mMomentum[i].SetXYZ(0, 0, 0);
		}
	}

}

/**
 * \brief Fills momentum related histograms
 */
void TRemiCalcProcMomentum::FillMomentumHistograms()
{
	for (UInt_t i=0; i<mNumHits; i++)
	{
		if (mMomentum[i].Enabled())
		{
			fCoPlong[i]->Fill(mMomentum[i].Z());
			fPlong[i]->Fill(mMomentum[i].Z());

			// inserted by KS 29.10.2010

			fPx[i]->Fill(mMomentum[i].X());
			fPy[i]->Fill(mMomentum[i].Y());
			fPr[i]->Fill(mMomentum[i].Rho());

			// end of insertion

			// inserted by KS 29.10.2010

			fPxPlong[i]->Fill(mMomentum[i].Z(), mMomentum[i].X());
			fZoomPxPlong[i]->Fill(mMomentum[i].Z(), mMomentum[i].X());
			fPyPlong[i]->Fill(mMomentum[i].Z(), mMomentum[i].Y());
			fZoomPyPlong[i]->Fill(mMomentum[i].Z(), mMomentum[i].Y());
			fPtransPlong[i]->Fill(mMomentum[i].Z(), mMomentum[i].Rho());
			fZoomPtransPlong[i]->Fill(mMomentum[i].Z(), mMomentum[i].Rho());
			fZoomSinCorrPtransPlong[i]->Fill(mMomentum[i].Z(), mMomentum[i].Rho(), (1/(mMomentum[i].Rho())));
			fTheta[i]->Fill(mMomentum[i].Theta());
			fThetaSin[i]->Fill(mMomentum[i].Theta(), (1/(sin((mMomentum[i].Theta())*3.141592654/180))));
			fThetaSinOdial[i]->Fill(mMomentum[i].Theta());

			// insertion by sperl 02.12.2010  
			fThetaEne[i]->Fill(mMomentum[i].Theta(), mMomentum[i].Energy());
			// end of insertion sperl 02.12.2010

			// end of insertion

			fPxPy[i]->Fill(mMomentum[i].X(), mMomentum[i].Y());
			fZoomPxPy[i]->Fill(mMomentum[i].X(), mMomentum[i].Y());
		}
		fRad_alpha[i]->Fill( (mTof[i] * mNANO * mCHARGE_ABS * TMath::Abs(mGS2T * fParaMom->MagneticField))/TMath::TwoPi() / mMASS, mPos[i].R());
	}
}

/**
 * \brief Returns a vector of the 3-D momenta for this kind of particle
 * \param Momentum Output vector for the momenta
 */
void TRemiCalcProcMomentum::GetMomentum(std::vector< TRemiPxyz >& Momentum)
{
	for (UInt_t i=0; i<mNumHits; i++)
	{
		if (i < Momentum.size())
			Momentum[i] = mMomentum[i];
		else
			Momentum.push_back(mMomentum[i]);
	}
}

/**
* \brief Returns the positions currently in use by class
* \param Position Output vector for the shifted positions
*
* Can be used to get revised positions after corrections were applied in CalculateMomentum()
*/
void TRemiCalcProcMomentum::GetPosition(std::vector< TRemiXY >& Position)
{
	for (UInt_t i=0; i<mNumHits; i++)
	{
		if (i < Position.size())
			Position[i] = mPos[i];
		else
			Position.push_back(mPos[i]);
	}
}

/**
* \brief Returns the times currently in use by class
* \param 
* 
* Can be used to get revised times after corrections were applied in CalculateMomentum()
*/
void TRemiCalcProcMomentum::GetTime(std::vector< Double_t >& Time)
{
	for (UInt_t i=0; i<mNumHits; i++)
	{
		if (i < Time.size())
			Time[i] = mTof[i];
		else
			Time.push_back(mTof[i]);
	}
}



ClassImp(TRemiCalcProcMomentum);
