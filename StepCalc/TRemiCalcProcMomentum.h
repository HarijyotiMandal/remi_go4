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
#include "../Core/Point/TRemiPxyz.h"
#include "../Core/Point/TRemiXY.h"

#include "../Core/Extern/ConfigFile.h"

#include "TString.h"

#include <vector>

/**
 * \brief Main class to calculate a particle's momentum
*/
class TRemiCalcProcMomentum : protected TRemiIncludeFunctions
{
	public:
		TRemiCalcProcMomentum(ConfigFile *CalcConf, TString Particle);
		TRemiCalcProcMomentum();
		~TRemiCalcProcMomentum();
		
		void	SetInput (std::vector<Double_t> Tof, std::vector<TRemiXY> Pos);
		
		void	CalculateMomentum ();
		void	FillMomentumHistograms ();
		void	GetMomentum (std::vector<TRemiPxyz> &Momentum);
		void	GetPosition (std::vector<TRemiXY> &Position);
		void	GetTime (std::vector<Double_t> &Time);

		
	protected:
		std::vector<TRemiXY>	mPos;	///< XY Positions of current particle
		std::vector<Double_t>	mTof;	///< Time of flights of current particle
		std::vector<TRemiPxyz>	mMomentum;	///< Momentum vectors of current particle
		
		TRemiMomentumParameter*	fParaMom;	///< Parameter for momentum calibration and calculation
		
		std::vector<TH1I*>	fPlong;	///< Histograms for longitudinal momentum
		std::vector<TH2I*>	fPlongPtrans;	///< Histograms to show transverse vs. longitudinal momentum
		std::vector<TH2I*>	fPxy;	///< Histograms to show XY momentum
		
		std::vector<TH1I*>	fNewtonI;	///< Histograms to save number of Newton iterations
		std::vector<TH2I*>	fRad_alpha;	///< Histogram visualising moved portion of cyclotron trajectory

		
		UInt_t	mNumHits;	///< Number of hits to consider
		
		TString	mShortName;	///< Short name to identify particle in internal object namespace
		TString	mLongName;	///< Long name to identify particle in object descriptions
		
		Double_t	mPtrans_const;	///< Constant for the calculation of transverse momentum
		
		Double_t	mMASS;	///< Mass of current particle in SI
		Double_t	mCHARGE;	///< Charge of current particle in SI
		Double_t	mCHARGE_ABS;	///< Absolute value of charge of current particle in SI
		Double_t	mACCEL_DIRECTION;	///< Direction of acceleration
		
	// Constants for all momentum calculators
		static const Double_t	mEMASS = 9.10938215e-31;	///< Electron rest mass
		static const Double_t	mECHARGE;	///< Elementary charge
		static const Double_t	mAUP;	///< Momentum conversion a.u. into SI
		static const Double_t	mNANO;	///< Alias for 1e-9
		static const Double_t	mMILLI;	///< Alias for 1e-3
		static const Double_t	mGS2T;	///< Alias for conversion Gauss to Tesla (1e-4)
	
	ClassDef(TRemiCalcProcMomentum, 1);
};

#endif
