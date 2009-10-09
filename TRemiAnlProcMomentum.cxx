#include "TRemiAnlProcMomentum.h"

#include "TMath.h"

/**
 * \brief Principal constructor using configuration file
 * \param AnlConf ConfigFile object of the Analysis step
 * \param Particle String to identify particle in configuration file
 */
TRemiAnlProcMomentum::TRemiAnlProcMomentum(ConfigFile *AnlConf, TString Particle)
{
	TString fieldname, basename="anl_", hname, htitle, folder, basefolder = "Anl", cname, ctitle, hxtitle, hytitle, paraname;
	Long_t i;
	
	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//
	
	fieldname = "num_" + Particle;
	mNumHits = AnlConf->read (fieldname.Data(), 1);

	basename = basename + Particle + "_";
	
	fieldname = basename + "shortname";
	mShortName = AnlConf->read (fieldname.Data(), TString(Particle(0, 3)));
	fieldname = basename + "longname";
	mLongName = AnlConf->read<std::string> (fieldname.Data(), Particle.Data());
	
	fieldname = basename + "hist_plong_min";
	Double_t hist_plong_min = AnlConf->read(fieldname.Data(), -1.);
	fieldname = basename + "hist_plong_max";
	Double_t hist_plong_max = AnlConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_plong_bins";
	Int_t hist_plong_bins = AnlConf->read(fieldname.Data(), 100);
	
	fieldname = basename + "hist_ptrans_max";
	Double_t hist_ptrans_max = AnlConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_ptrans_bins";
	Int_t hist_ptrans_bins = AnlConf->read(fieldname.Data(), 100);
	
	fieldname = basename + "hist_newton_bins";
	Int_t hist_newton_bins = AnlConf->read(fieldname.Data(), 21);
	
	fieldname = basename + "hist_alpha_min";
	Double_t hist_alpha_min = AnlConf->read (fieldname.Data(), 0.);
	fieldname = basename + "hist_alpha_max";
	Double_t hist_alpha_max = AnlConf->read (fieldname.Data(), 1.);
	fieldname = basename + "hist_alpha_bins";
	Int_t hist_alpha_bins = AnlConf->read (fieldname.Data(), 100);

	
	//-----------------//
	// Make Parameters //
	//-----------------//
	folder = basefolder;
	paraname = "Par " + mShortName + " momentum";
	fParaMom = MakeParameter<TRemiMomentumParameter> (paraname, folder);
	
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

  	// Constants for Newton algorithm
	mNewton_dm = fParaMom->DRIFT * static_cast<Float_t> (mMASS / mNANO / mAUP);
	mNewton_twoam = 2 * fParaMom->ACCEL * static_cast<Float_t> (mMASS / mNANO / mAUP);
	mNewton_twomq = 2 * fParaMom->U * static_cast<Float_t> (mMASS * mCHARGE / (mAUP*mAUP) );
	
	// Constant for transverse momentum
	mPtrans_const = mCHARGE_ABS * mMILLI / (2 * mAUP);
	
	//-------------------//
	// Create histograms //
	//-------------------//
	
	fPlong = std::vector<TH1I*> (mNumHits);
	fPlongPtrans = std::vector<TH2I*> (mNumHits);
	fPxy = std::vector <TH2I*> (mNumHits);
	fPx = std::vector<TH1I*> (mNumHits);
	fPy = std::vector<TH1I*> (mNumHits);		
	fNewtonI = std::vector <TH1I*> (mNumHits);
	fRad_alpha = std::vector <TH2I*> (mNumHits);
	for (i=0; i<mNumHits; i++)
	{
		folder = basefolder + "/mom/" + mShortName + (i+1);
		
		hname = "Plong_" + mShortName + (i+1);
		htitle = "Longitudinal momentum " + mLongName + " " + (i+1);
		fPlong[i] = MakeH1<TH1I>(hname, htitle, hist_plong_bins, hist_plong_min, hist_plong_max, folder, "P_z [a.u.]");
		
		hname = "Ptrans_" + mShortName + (i+1);
		htitle = "Transverse momentum " + mLongName + " " + (i+1);
		fPxy[i] = MakeH2<TH2I>(hname, htitle, 2*hist_ptrans_bins, -hist_ptrans_max, hist_ptrans_max, 2*hist_ptrans_bins, -hist_ptrans_max, hist_ptrans_max, folder, "P_x [a.u.]", "P_y [a.u.]");
		
		hname = "Px_" + mShortName + (i+1);
		htitle = "Momentum in X-direction " + mLongName + " " + (i+1);
		fPx[i] = MakeH1<TH1I> (hname, htitle, 2*hist_ptrans_bins, -hist_ptrans_max, hist_ptrans_max, folder, "P_x [a.u.]");
		
		hname = "Py_" + mShortName + (i+1);
		htitle = "Momentum in Y-direction " + mLongName + " " + (i+1);
		fPy[i] = MakeH1<TH1I> (hname, htitle, 2*hist_ptrans_bins, -hist_ptrans_max, hist_ptrans_max, folder, "P_y [a.u.]");
		
		hname = "PlongPtrans_" + mShortName + (i+1);
		htitle = "Transverse (radial) momentum vs. longitudinal momentum " + mLongName + " " + (i+1);
		fPlongPtrans[i] = MakeH2<TH2I>(hname, htitle, hist_plong_bins, hist_plong_min, hist_plong_max, hist_ptrans_bins, 0, hist_ptrans_max, folder, "P_z [a.u.]", "P_r [a.u.]");
		
		hname = "Rad_alpha_" + mShortName + (i+1);
		htitle = "Radius vs. moved portion of cyclotron trajectory of " + mLongName + " " + (i+1);
		hxtitle = "Tof_" + mShortName + (i+1) + " / T_c = alpha / (2 Pi)";
		hytitle = "Rad_" + mShortName + (i+1) + " [mm]";
		fRad_alpha[i] = MakeH2<TH2I> (hname, htitle, hist_alpha_bins, hist_alpha_min, hist_alpha_max, 250, 0, 50, folder, hxtitle, hytitle);
	
		hname = "NewtonI_" + mShortName + (i+1);
		htitle = "Newton iterations to get " + mLongName + " " + (i+1) + " longitudinal momentum";
		fNewtonI[i] = MakeH1<TH1I> (hname, htitle, hist_newton_bins, 0, hist_newton_bins, folder);
		

	}

	//-----------------------//
	// Create member objects //
	//-----------------------//
	mPos = std::vector<TRemiXY*> (mNumHits);
	mTof = std::vector<Double_t> (mNumHits);
	mMomentum = std::vector<TRemiPxyz*> (mNumHits);
	for (Int_t i=0; i<mNumHits; i++)
	{
		mPos[i] = new TRemiXY (kFALSE);
		mMomentum[i] = new TRemiPxyz (kFALSE);
	}

}

/**
 * \brief Default constructor. Not to be used.
 */
TRemiAnlProcMomentum::TRemiAnlProcMomentum()
{
}


TRemiAnlProcMomentum::~TRemiAnlProcMomentum()
{
}

/**
 * \brief Set input values
 * \param Tof Vector with time-of-flight values of particles
 * \param Pos Vector with position information of particles
 * 
 * The size of both std::vectors must be at least the value specified by "num_hits" for the corresponding particle in the analysis step configure file
 */
void TRemiAnlProcMomentum::SetInput(std::vector<Double_t> Tof, std::vector<TRemiXY*> Pos)
{
	for (Int_t i=0; i<mNumHits; i++)
	{
		if ((Pos[i]) && (Pos[i]->Enabled()))
		{
			mPos[i]->Enable();
			mPos[i]->SetXY (Pos[i]->X() , Pos[i]->Y()); /// <fixme try to fix an issue .. 
// 			mPos[i]->SetXY (Pos[i]->X() - fParaMom->shiftX, Pos[i]->Y() - fParaMom->shiftY);
		}
		else
			mPos[i]->Disable();
		mTof[i] = (Tof[i] - fParaMom->shiftT);
		
	}
}

/**
	* \brief Returns the positions currently in use by class
	* 
	* Can be used to get revised positions after corrections were applied in CalculateMomentum()
	*/
std::vector<TRemiXY*>	TRemiAnlProcMomentum::GetPosition () { return mPos; }

/**
	* \brief Returns the value of the positions currently in use by class
	* \param i Index for the current object
	* 
	* Can be used to get revised positions after corrections were applied in CalculateMomentum().
	*/
TRemiXY	TRemiAnlProcMomentum::GetValueOfPosition (Int_t i) 
{ 	
	if (i<mNumHits)	
		return *mPos[i]; 
	else
		return 0;
}



/**
 * \brief Calculates momentum
 * 
 * For the longitudinal momentum the iterative Newton method is used. Its performance can be controlled by the three parameter elements NewtonPo, NewtonEpsilon and NewtonMaxI in the fParaMom parameter element for this kind of particle. The Newton method requires a absolute time-of-flight. If this has not been set properly during the unpack step, the additional parameter element shiftT in fParaMom can be used. For further calibration, scaleT and scalePz scale the time-of-flight and the longitudinal momentum, respectively.
 * 
 * The transverse momentum is calculated including the magnetic field and the cyclotron movement as described for electrons in Fischer's PhD thesis (2003). However, if the parameter element MagneticField is set to 0, the linear approximation described for ions is used. 
 */
void TRemiAnlProcMomentum::CalculateMomentum()
{
	// Variables used in Newton algorithm
	Float_t n_epsilon, n_tof, n_dtof, n_tof_input, n_pz, n_arg, n_sqrtarg;
	Int_t n_i;
	
	// Variables for transverse momentum
	Float_t omega, alpha, pr, phi, b_field;
	
	for(Int_t i=0; i<mNumHits; i++)
	{
		
		
		if((mPos[i]->Enabled()) && (mPos[i]->R() >= fParaMom->MinRadius) )
		{
			mMomentum[i]->Enable();
		
		// Longitudinal momentum in au
		
			n_tof_input = mTof[i] * fParaMom->scaleT;
			n_epsilon = n_tof_input * fParaMom->NewtonEpsilon; // threshold value at which the equation should be fulfilled
			n_pz = fParaMom->NewtonPo; // set momentum to start value;
			n_arg = n_pz*n_pz + mNewton_twomq;
			n_sqrtarg = sqrt(n_arg);
			n_tof = - n_tof_input + mNewton_dm / n_sqrtarg + mNewton_twoam / ( mACCEL_DIRECTION * n_pz + n_sqrtarg ); // value of the function tof at initial pz
			n_i = 0;
			while ( (n_i < fParaMom->NewtonMaxI) && (n_epsilon < fabs(n_tof) ) )
			{
				n_dtof = - mNewton_dm * n_pz / pow(n_arg, 1.5) - mACCEL_DIRECTION * mNewton_twoam / (n_arg + mACCEL_DIRECTION * n_pz * n_sqrtarg); // value of the derivative dtof/dpz at current pz
				n_pz = n_pz - n_tof / n_dtof; // Newton step to get new pz
				n_i++;
				n_arg = n_pz*n_pz + mNewton_twomq;
				n_sqrtarg = sqrt(n_arg);
				n_tof = - n_tof_input + mNewton_dm / n_sqrtarg + mNewton_twoam / ( mACCEL_DIRECTION * n_pz + n_sqrtarg ); // value of the funktion tof at current pz
			}
			fNewtonI[i]->Fill(n_i); // iterations spectrum

		// Transverse momentum in au
				
			if (fParaMom->MagneticField == 0.) // don't use magnetic field -> linear approximation
			{
				pr = mPos[i]->R() / mTof[i] * static_cast<Float_t>( mMILLI * mMASS / (mNANO * mAUP) );
				phi = mPos[i]->Phi(); // phi is in degrees
			}
			else // full calculation using magnetic field
			{	
				b_field = TMath::Abs(mGS2T * fParaMom->MagneticField); // get absolute value of magnetic field in Tesla
				omega = mCHARGE_ABS * b_field / mMASS;	// Cyclotron angular frequency
				alpha = mTof[i] * mNANO * omega;	// moved angular portion of cyclotron trajectory
				fRad_alpha[i]->Fill(alpha/TMath::TwoPi(), mPos[i]->R());
				alpha = fmod(alpha, TMath::TwoPi()); // NOTE: Alpha is in radians
				if (alpha == 0.) alpha = 0.001;
				pr = mPtrans_const * b_field * mPos[i]->R() / ( TMath::Abs(TMath::Sin(0.5*alpha)) );
				phi = fmod(mPos[i]->Phi() +  TMath::RadToDeg() * TMath::Sign( alpha / 2,  fParaMom->MagneticField * static_cast<Float_t>(fParaMom->CHARGE) ), 360); // calculation of phi (in degrees). The sign in front of alpha/2 is determined by the rotational direction of the cyclotron trajectory, which we derive from the product of B * q
				
			}
			mMomentum[i]->SetRhoPhiZ(pr, phi, n_pz);
			
			// Final scaling of momenta
			mMomentum[i]->SetXYZ(mMomentum[i]->X() * fParaMom->scalePx - fParaMom->shiftV_x * fParaMom->MASS,
								 mMomentum[i]->Y() * fParaMom->scalePy - fParaMom->shiftV_y * fParaMom->MASS,
								 mMomentum[i]->Z() * fParaMom->scalePz);
		}
		else
			mMomentum[i]->Disable();
	}

}

/**
 * \brief Fills momentum related histograms
 */
void TRemiAnlProcMomentum::FillMomentumHistograms()
{
	for (Int_t i=0; i<mNumHits; i++)
	{
		if (mMomentum[i]->Enabled())
		{
			fPlong[i]->Fill(mMomentum[i]->Z());
			fPlongPtrans[i]->Fill(mMomentum[i]->Z(), mMomentum[i]->Rho());
			fPxy[i]->Fill(mMomentum[i]->X(), mMomentum[i]->Y());
			fPx[i]->Fill(mMomentum[i]->X());
			fPy[i]->Fill(mMomentum[i]->Y());
		}
// 		fRad_alpha[i]->Fill(mTof[i]/(TMath::TwoPi() * mMASS / (mCHARGE_ABS * fParaMom->MagneticField * mGS2T)), mPos[i]->R());
	}
}

/**
 * \brief Returns a vector of the 3-D momenta for this kind of particle
 */
std::vector<TRemiPxyz*> TRemiAnlProcMomentum::GetMomentum()
{
	return mMomentum;
}

ClassImp(TRemiAnlProcMomentum);
