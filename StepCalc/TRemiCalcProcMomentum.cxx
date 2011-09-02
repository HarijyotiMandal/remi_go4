//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This contains the actual momentum calculation class
//----------------------------------------------------------------
#include "TRemiCalcProcMomentum.h"

#include "TMath.h"


/**
 * \brief Principal constructor using configuration file
 * \param CalcConf ConfigFile object of the Analysis step
 * \param Particle String to identify particle group (electron or ion) in configuration file
 * \param Index (Optional) No. to identify a species within a group of particles
 * \param HistTof (Optional) Pointer to a input histogram with the particles' time-of-flight
 * \param HistPost (Optional) Pointer to a input histogram with the particles' position
 */
TRemiCalcProcMomentum::TRemiCalcProcMomentum(ConfigFile *CalcConf, TString Particle, Short_t Index, TH1I* HistTof, TH2I* HistPos) :
	TRemiIncludeFunctions(CalcConf)
{
	TString fieldname, basename="calc_", hname, htitle, folder, basefolder = "Calc", cname, ctitle, hxtitle, hytitle, paraname;
	
	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//

	basename = basename + Particle + "_";

	fieldname.Form( basename + "species_%i_shortname", Index);
	mShortName = CalcConf->read (fieldname.Data(), TString(Particle(0, 3)));
	fieldname.Form( basename + "species_%i_longname", Index);
	mLongName = CalcConf->read<std::string> (fieldname.Data(), Particle.Data());

	// Set identifier for this momentum calculator
	mIdentifier = mShortName.Hash();
	
	fieldname = basename + "hist_plong_min";
	Double_t hist_plong_min = CalcConf->read(fieldname.Data(), -1.);
	fieldname = basename + "hist_plong_max";
	Double_t hist_plong_max = CalcConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_plong_bins";
	Int_t hist_plong_bins = CalcConf->read(fieldname.Data(), 100);

	fieldname = basename + "hist_ptrans_max";
	Double_t hist_ptrans_max = CalcConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_ptrans_bins";
	Int_t hist_ptrans_bins = CalcConf->read(fieldname.Data(), 100);

	fieldname = basename + "hist_newton_bins";
	Int_t hist_newton_bins = CalcConf->read(fieldname.Data(), 21);

	fieldname = basename + "hist_alpha_min";
	Double_t hist_alpha_min = CalcConf->read (fieldname.Data(), 0.);
	fieldname = basename + "hist_alpha_max";
	Double_t hist_alpha_max = CalcConf->read (fieldname.Data(), 1.);
	fieldname = basename + "hist_alpha_bins";
	Int_t hist_alpha_bins = CalcConf->read (fieldname.Data(), 100);
	
	fieldname = basename + "hist_xy_min";
	Double_t hist_xy_min = CalcConf->read (fieldname.Data(), 0.);
	fieldname = basename + "hist_xy_max";
	Double_t hist_xy_max = CalcConf->read (fieldname.Data(), 1.);
	fieldname = basename + "hist_xy_bins";
	Int_t hist_xy_bins = CalcConf->read (fieldname.Data(), 100);
	
	fieldname = basename + "hist_tof_min";
	Double_t hist_tof_min = CalcConf->read (fieldname.Data(), 0.);
	fieldname = basename + "hist_tof_max";
	Double_t hist_tof_max = CalcConf->read (fieldname.Data(), 1.);
	
	
	//-----------------//
	// Make Parameters //
	//-----------------//
	folder = basefolder;
	paraname = "Par " + mShortName + " momentum";
	fParaMom = MakeParam<TRemiMomentumParameter> (paraname, folder);

	//----------------------------//
	// Initialize other constants //
	//----------------------------//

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

	folder = basefolder + "/mom/" + mShortName ;

	hname = "Plong_" + mShortName;
	htitle = "Longitudinal momentum " + mLongName;
	fPlong = MakeH1<TH1I>(hname, htitle, hist_plong_bins, hist_plong_min, hist_plong_max, folder, "P_z [a.u.]");

	hname = "Ptrans_" + mShortName;
	htitle = "Transverse momentum " + mLongName ;
	fPxy = MakeH2<TH2I>(hname, htitle, 2*hist_ptrans_bins, -hist_ptrans_max, hist_ptrans_max, 2*hist_ptrans_bins, -hist_ptrans_max, hist_ptrans_max, folder, "P_x [a.u.]", "P_y [a.u.]");

	hname = "PlongPtrans_" + mShortName;
	htitle = "Transverse (radial) momentum vs. longitudinal momentum " + mLongName;
	fPlongPtrans = MakeH2<TH2I>(hname, htitle, hist_plong_bins, hist_plong_min, hist_plong_max, hist_ptrans_bins, 0, hist_ptrans_max, folder, "P_z [a.u.]", "P_r [a.u.]");

	folder = basefolder + "/mom/" + mShortName + "/check";
	
	hname = "Rad_alpha_" + mShortName;
	htitle = "Radius vs. moved portion of cyclotron trajectory of " + mLongName;
	hxtitle = "Tof_" + mShortName + " / T_c = alpha / (2 Pi)";
	hytitle = "Rad_" + mShortName + " [mm]";
	fRad_alpha = MakeH2<TH2I> (hname, htitle, hist_alpha_bins, hist_alpha_min, hist_alpha_max, hist_xy_bins, 0, hist_xy_max, folder, hxtitle, hytitle);
	
	hname = "XY_shifted_" + mShortName;
	htitle = "Position after shifting and scaling for " + mLongName + " input";
	fXY_shifted = MakeH2<TH2I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]", "Y [mm]");

	hname = "NewtonI_" + mShortName;
	htitle = "Newton iterations to get " + mLongName + " longitudinal momentum";
	fNewtonI = MakeH1<TH1I> (hname, htitle, hist_newton_bins, 0, hist_newton_bins-1, folder);

	//-------------------//
	// Create conditions //
	//-------------------//
	
	folder = basefolder + "/" + mShortName;
	cname = "conTof_" + mShortName;
	ctitle = "Time-of-flight condition to select " + mLongName;
	if (HistTof)
		fConTof = MakeWinCon(cname, ctitle, HistTof->GetName(), folder);
	else 
		fConTof = MakeWinCon(cname, ctitle, hist_tof_min, hist_tof_max, "", folder);
	
	cname = "conPos_" + mShortName;
	ctitle = "Position condition to select " + mLongName;
	if (HistPos)
		hname = HistPos->GetName();
	else
		hname = "";
	Double_t xvalues[5] = {hist_xy_min, hist_xy_min, hist_xy_max, hist_xy_max, hist_xy_min};
	Double_t yvalues[5] = {hist_xy_min, hist_xy_max, hist_xy_max, hist_xy_min, hist_xy_min};
	fConPos = MakePolyCon(cname, ctitle, 5, xvalues, yvalues, hname, folder);
	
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
 * \brief Calculates momentum
 * \param Particles (Output) list of calculated particles
 * \param Hits list of detector hits to start calculation with
 *
 * For the longitudinal momentum the iterative Newton method is used. Its performance can be controlled by the three parameter elements NewtonPo, NewtonEpsilon and NewtonMaxI in the fParaMom parameter element for this kind of particle. If the drift length of the spectrometer is set to zero, the longitudinal momentum is calculated analytically. In this case the Newton parameter elements have no effect.
 * Both the Newton method and the analytic calculation requires a absolute time-of-flight. If this has not been set properly during the unpack step, the additional parameter element shiftT in fParaMom can be used. For further calibration, scaleT and scalePz scale the time-of-flight and the longitudinal momentum, respectively.
 *
 * The transverse momentum is calculated including the magnetic field and the cyclotron movement as described for electrons in Fischer's PhD thesis (2003). However, if the parameter element MagneticField is set to 0, the linear approximation described for ions is used.
 */
void TRemiCalcProcMomentum::CalculateMomentum(std::vector<TRemiParticle> &Particles, std::vector<TRemiDetectorHit> &Hits)
{
	// Variables used in Newton algorithm
	Float_t n_epsilon, n_tof, n_dtof, n_tof_input, n_pz, n_arg, n_sqrtarg, scalePall;
	Int_t n_i;

	// Variables for transverse momentum
	Float_t omega, alpha, pr, phi, b_field;

	// Constants for Newton algorithm
	Float_t n_dm = fParaMom->drift * static_cast<Float_t> (mMASS / mNANO / mAUP);
	Float_t n_twoam = 2 * fParaMom->accel * static_cast<Float_t> (mMASS / mNANO / mAUP);
	Float_t n_twomq = 2 * TMath::Abs(fParaMom->u) * static_cast<Float_t> (mMASS * mCHARGE_ABS / (mAUP*mAUP) );
	


	for(std::vector<TRemiDetectorHit>::iterator HitsIt = Hits.begin(); HitsIt != Hits.end(); ++HitsIt)
	{

		if((HitsIt->Enabled()) && (fConTof->Test(HitsIt->Tof())) && (fConPos->Test(HitsIt->X(), HitsIt->Y())) )
		{
			mNewParticle = *HitsIt;
			mNewParticle.Mom()->Enable();
			mNewParticle.SetIdentifier(mIdentifier);
			
			// Scaling and shifting of input values
			mNewParticle.SetTof( mNewParticle.Tof() - fParaMom->shiftT );
			mNewParticle.SetX( (mNewParticle.X() - fParaMom->shiftX) * fParaMom->scaleX );
			mNewParticle.SetY( (mNewParticle.Y() - fParaMom->shiftY) * fParaMom->scaleY );
			mNewParticle.SetIsScaled(kTRUE);

		// Longitudinal momentum in au

			n_tof_input = mNewParticle.Tof() * fParaMom->scaleT;
			if (fParaMom->drift == 0.)
			{ // if drift length is 0, calculate momentum analytically
				n_pz = -mACCEL_DIRECTION * ( n_tof_input*mNANO*n_tof_input*mNANO * TMath::Abs(fParaMom->u*mCHARGE) - 2*mMASS*fParaMom->accel*fParaMom->accel ) / (2*n_tof_input*mNANO*fParaMom->accel) / mAUP;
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
				fNewtonI->Fill(n_i); // iterations spectrum
			}

		// Transverse momentum in au

			if (fParaMom->MagneticField == 0.) // don't use magnetic field -> linear approximation
			{
				pr = mNewParticle.R() / mNewParticle.Tof() * static_cast<Float_t>( mMILLI * mMASS / (mNANO * mAUP) );
				phi = mNewParticle.Phi(); // phi is in degrees
			}
			else // full calculation using magnetic field
			{
				b_field = TMath::Abs(mGS2T * fParaMom->MagneticField); // get absolute value of magnetic field in Tesla
				omega = mCHARGE_ABS * b_field / mMASS;	// Cyclotron angular frequency
				alpha = mNewParticle.Tof() * mNANO * omega;	// moved angular portion of cyclotron trajectory
				alpha = fmod(alpha, TMath::TwoPi()); // NOTE: Alpha is in radians
				if (alpha == 0.) alpha = 0.001;
				pr = mPtrans_const * b_field * mNewParticle.R() / ( TMath::Abs(TMath::Sin(0.5*alpha)) );
				phi = fmod(mNewParticle.Phi() +  TMath::RadToDeg() * TMath::Sign( alpha / 2,  fParaMom->MagneticField * static_cast<Float_t>(fParaMom->CHARGE) ), 360); // calculation of phi (in degrees). The sign in front of alpha/2 is determined by the rotational direction of the cyclotron trajectory, which we derive from the product of B * q

			}
			mNewParticle.Mom()->SetRhoPhiZ(pr, phi, n_pz);

			// Final scaling of momenta
			scalePall = TMath::Sqrt(fParaMom->scaleEn);
			mNewParticle.Mom()->SetXYZ(mNewParticle.Mom()->X() * fParaMom->scalePx * scalePall - fParaMom->shiftV_x * fParaMom->MASS, mNewParticle.Mom()->Y() * fParaMom->scalePy * scalePall - fParaMom->shiftV_y * fParaMom->MASS, mNewParticle.Mom()->Z() * fParaMom->scalePz * scalePall);
			
			// Add new particle to list
			Particles.push_back(mNewParticle);
		}
	}

}

/**
 * \brief Fills momentum related histograms
 */
void TRemiCalcProcMomentum::FillMomentumHistograms(std::vector<TRemiParticle> &Particles)
{
	for (std::vector<TRemiParticle>::iterator PartIt = Particles.begin(); PartIt != Particles.end(); ++PartIt)
	{
		if ( PartIt->Mom()->Enabled() && (PartIt->GetIdentifier() == mIdentifier) )
		{
			fPlong->Fill(PartIt->Mom()->Z());
			fPlongPtrans->Fill(PartIt->Mom()->Z(), PartIt->Mom()->Rho());
			fPxy->Fill(PartIt->Mom()->X(), PartIt->Mom()->Y());
			
			// Also fill some check histograms with the scaled and shifted position values
			fRad_alpha->Fill( (PartIt->Tof()  * mNANO * mCHARGE_ABS * TMath::Abs(mGS2T * fParaMom->MagneticField))/TMath::TwoPi() / mMASS, PartIt->R() );
			fXY_shifted->Fill( PartIt->X(), PartIt->Y() );
		}
	}
}



ClassImp(TRemiCalcProcMomentum);
