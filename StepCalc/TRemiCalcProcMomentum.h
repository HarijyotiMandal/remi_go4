//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This is the header of the actual momentum calculation class
//----------------------------------------------------------------
#ifndef TREMIANLMOMENTUM_H
#define TREMIANLMOMENTUM_H

#include "Parameters/TRemiMomentumParameter.h"
#include "../Core/TRemiIncludeFunctions.h"
#include "../Core/Point/TRemiParticle.h"
#include "../Core/Point/TRemiDetectorHit.h"

#include "TGo4WinCond.h"
#include "TGo4PolyCond.h"

#include "../Core/Extern/ConfigFile.h"

#include "TString.h"

#include <vector>

/**
 * \brief Main class to calculate a particle's momentum
*/
class TRemiCalcProcMomentum : protected TRemiIncludeFunctions
{
	public:
		TRemiCalcProcMomentum(ConfigFile *CalcConf, TString Particle, Short_t Index=0, TH1I* HistTof=0, TH2I* HistPos=0);
		TRemiCalcProcMomentum();
		virtual ~TRemiCalcProcMomentum();
		
		void	CalculateMomentum (std::vector<TRemiParticle> &Particles, std::vector<TRemiDetectorHit> &Hits);
		void	FillMomentumHistograms (std::vector<TRemiParticle> &Particles);
		
		TRemiMomentumParameter*	GetParameter ()	{ return fParaMom; }	///< Returns Parameter object of momentum calculator
		
		TString	GetShortName() const	{ return mShortName; }	///< Returns short name of this particle used for object names
		TString	GetLongName() const	{ return mLongName; }	///< Returns long name of this particle used for object description
		UInt_t	GetIdentifier() const	{ return mIdentifier; }	///< Returns numerical identifier of this particle
		
	protected:
		TRemiMomentumParameter*	fParaMom;	///< Parameter for momentum calibration and calculation
		
		TH1I*	fPlong;	///< Histograms for longitudinal momentum
		TH2I*	fPlongPtrans;	///< Histograms to show transverse vs. longitudinal momentum
		TH2I*	fPxy;	///< Histograms to show XY momentum
		
		TH1I*	fNewtonI;	///< Histograms to save number of Newton iterations
		TH2I*	fRad_alpha;	///< Histogram visualising moved portion of cyclotron trajectory
		TH2I*	fXY_shifted;	///< Position check histogram with applied shifting and scaling
		
		TGo4WinCond*	fConTof;	///< Time-of-flight selection for this species
		TGo4PolyCond*	fConPos;	///< Position selection for this species

		TString	mShortName;	///< Short name to identify particle in internal object namespace
		TString	mLongName;	///< Long name to identify particle in object descriptions
		UInt_t	mIdentifier;	///< Identifier for current species. Identical to the Hash-code of mShortName
		
		TRemiParticle	mNewParticle;	///< Temporary particle object used for new calculation
		
		Double_t	mPtrans_const;	///< Constant for the calculation of transverse momentum
		
		Double_t	mMASS;	///< Mass of current particle in SI
		Double_t	mCHARGE;	///< Charge of current particle in SI
		Double_t	mCHARGE_ABS;	///< Absolute value of charge of current particle in SI
		Float_t	mACCEL_DIRECTION;	///< Direction of acceleration
		
	// Constants for all momentum calculators
		static const Double_t	mEMASS = 9.10938215e-31;	///< Electron rest mass
		static const Double_t	mECHARGE = 1.602176487e-19;	///< Elementary charge
		static const Double_t	mAUP = 1.99285179e-24;	///< Momentum conversion a.u. into SI
		static const Double_t	mNANO = 1e-9;	///< Alias for 1e-9
		static const Double_t	mMILLI = 1e-3;	///< Alias for 1e-3
		static const Double_t	mGS2T = 1e-4;	///< Alias for conversion Gauss to Tesla (1e-4)
	
	ClassDef(TRemiCalcProcMomentum, 1);
};


#endif
