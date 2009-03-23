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

	
	//-----------------//
	// Make Parameters //
	//-----------------//
	folder = basefolder;
	paraname = "Par " + mShortName + " momentum";
	fParaMom = MakeParameter<TRemiMomentumParameter> (paraname, folder);
	
	//----------------------------//
	// Initialize other constants //
	//----------------------------//
  
  // physical constants
	mEMASS = 9.10938215e-31;
	mECHARGE = 1.602176487e-19;
	mAUP = 1.99285179e-24; // momentum conversion au to SI
	mNANO = 1e-9;
	mMILLI = 1e-3;

  // constants for Newton algorithm
	mNewton_dm = fParaMom->DRIFT * static_cast<Float_t> (static_cast<Double_t>(fParaMom->MASS) * mEMASS / mNANO / mAUP);
	mNewton_twoam = 2 * fParaMom->ACCEL * static_cast<Float_t> (static_cast<Double_t>(fParaMom->MASS) * mEMASS / mNANO / mAUP);
	mNewton_twomq = 2 * fParaMom->U * static_cast<Float_t> (static_cast<Double_t>(fParaMom->MASS * fParaMom->CHARGE) * mEMASS * mECHARGE / (mAUP*mAUP) );
	
	
  // constant for transverse momentum
	mPtrans_const = TMath::Pi() * mMILLI * static_cast<Float_t> (static_cast<Double_t>(fParaMom->MASS) * mEMASS / (mNANO * mAUP));
	
	//-----------------------//
	// Create member objects //
	//-----------------------//
	mPos = vector<TRemiXY*> (mNumHits);
	mTof = vector<Double_t> (mNumHits);
	mMomentum = vector<TRemiPxyz*> (mNumHits);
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
 * The size of both vectors must be at least the value specified by "num_hits" for the corresponding particle in the analysis step configure file
 */
void TRemiAnlProcMomentum::SetInput(vector<Double_t> Tof, vector<TRemiXY*> Pos)
{
	for (Int_t i=0; i<mNumHits; i++)
	{
		mPos[i] = Pos[i];
		mTof[i] = Tof[i];
	}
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

	for(Int_t i=0; i<mNumHits; i++)
	{
		mMomentum[i]->Disable();
		
		if(mPos[i]->Enabled())
		{
		
		// Longitudinal momentum in au
		
			n_tof_input = (mTof[i] - fParaMom->shiftT) * fParaMom->scaleT;
			n_epsilon = n_tof_input * fParaMom->NewtonEpsilon; // threshold value at which the equation should be fulfilled
			n_pz = fParaMom->NewtonPo; // set momentum to start value;
			n_arg = n_pz*n_pz + mNewton_twomq;
			n_sqrtarg = sqrt(n_arg);
			n_tof = n_tof_input - mNewton_dm / n_sqrtarg - mNewton_twoam / ( n_pz + n_sqrtarg ); // value of the function tof at initial pz
			n_i = 0;
			while ( (n_i < fParaMom->NewtonMaxI) && (n_epsilon < fabs(n_tof) ) )
			{
				n_dtof = mNewton_dm * n_pz / pow(n_arg, 1.5) + mNewton_twoam / (n_arg + n_pz * n_sqrtarg); // value of the derivative dtof/dpz at current pz
				n_pz = n_pz - n_tof / n_dtof; // Newton step to get new pz
				n_i++;
				n_arg = n_pz*n_pz + mNewton_twomq;
				n_sqrtarg = sqrt(n_arg);
				n_tof = n_tof_input - mNewton_dm / n_sqrtarg - mNewton_twoam / ( n_pz + n_sqrtarg ); // value of the funktion tof at current pz
			}
			n_pz *= fParaMom->scalePz; // final scaling of Pz
			fNewtonI[i]->Fill(n_i); // iterations spectrum

		// Transversalimpus in au
				
			if (mPos[i]->R() >= fParaMom->MinRadius )
			{
				alpha = TWOPI * mTof[i] / (fParaMom->cyclotron);				  // durchlaufener Winkel in rad
				alpha = fmod((Double_t)alpha, TWOPI);
				if (alpha == 0) alpha = alpha + 0.001;
				pr_e[i] = mPtrans_const * rade[i] / ((fParaMom->cyclotron) * fabs(sin(0.5*alpha)));
				phi_h = fFunction->AzimuthalAngle(xe[i],ye[i],0,0);
				phi_e[i] = fFunction->Modulo( (Double_t)phi_h-0.5*alpha, TWOPI);     // azimuthwinkel in rad
				px_e[i] = fParaMom->scalePx * pr_e[i] * cos(phi_e[i]);
				py_e[i] = fParaMom->scalePy * pr_e[i] * sin(phi_e[i]);			
			}
				//else return;
		}
	}//for(i=0; i<3; i++)

}

/**
 * \brief Fills momentum related histograms
 */
void TRemiAnlProcMomentum::FillMomentumHistograms()
{
}

/**
 * \brief Returns a vector of the 3-D momenta for this kind of particle
 */
vector<TRemiPxyz*> TRemiAnlProcMomentum::GetMomentum()
{
	return mMomentum;
}

ClassImp(TRemiAnlProcMomentum);
