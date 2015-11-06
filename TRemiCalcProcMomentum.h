//
// C++ Interface: TRemiCalcProcMomentum
//
// Description: 
//
//
// Author: Arne Senftleben <arne.senftleben@mpi-hd.mpg.de>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//
#ifndef TREMIANLMOMENTUM_H
#define TREMIANLMOMENTUM_H

#include "TRemiMomentumParameter.h"
#include "TRemiIncludeFunctions.h"
#include "TRemiPxyz.h"
#include "TRemiXY.h"

#include "ConfigFile.h"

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
		std::vector<TRemiPxyz>	GetMomentum ();
		
		/**
		 * \brief Returns the positions currently in use by class
		 * 
		 * Can be used to get revised positions after corrections were applied in CalculateMomentum()
		 */
		std::vector<TRemiXY>	GetPosition () { return mPos; } 
		
		/**
		 * \brief Returns the times currently in use by class
		 * 
		 * Can be used to get revised times after corrections were applied in CalculateMomentum()
		 */
		std::vector<Double_t>	GetTime () { return mTof; } 

		
	protected:
		std::vector<TRemiXY>	mPos;	///< XY Positions of current particle
		std::vector<Double_t>	mTof;	///< Time of flights of current particle
		std::vector<TRemiPxyz>	mMomentum;	///< Momentum std::vectors of current particle
		TRemiPxyz	cache; ///< momentum cache
		
		TRemiMomentumParameter*	fParaMom;	///< Parameter for momentum calibration and calculation
		
		std::vector<TH1I*>	fPlong;	///< Histograms for longitudinal momentum
		std::vector<TH2I*>	fPlongPtrans;	///< Histograms to show transverse vs. longitudinal momentum
		std::vector<TH2I*>	fPxy;	///< Histograms to show XY momentum
		
		std::vector<TH1I*>	fNewtonI;	///< Histograms to save number of Newton iterations
		std::vector<TH2I*>	fRad_alpha;	///< Histogram visualising moved portion of cyclotron trajectory
		
		std::vector<TGo4Picture*>	fMomPic;	///< Picture for momentum overview of particles

		
		Int_t	mNumHits;	///< Number of hits to consider
		
		TString	mShortName;	///< Short name to identify particle in internal object namespace
		TString	mLongName;	///< Long name to identify particle in object descriptions
		
		Double_t	mPtrans_const;	///< Constant for the calculation of transverse momentum
		
		Double_t	mMassFactor;	///< mass factor for conversion to SI
		Double_t	mEMASS;	///< Electron rest mass
		Double_t	mECHARGE;	///< Elementary charge
		Double_t	mAUP;	///< Momentum conversion a.u. into SI
		Double_t	mNANO;	///< Alias for 1e-9
		Double_t	mMILLI;	///< Alias for 1e-3
		Double_t	mGS2T;	///< Alias for conversion Gauss to Tesla (1e-4)
		
		Double_t	mMASS;	///< Mass of current particle in SI
		Double_t	mCHARGE;	///< Charge of current particle in SI
		Double_t	mCHARGE_ABS;	///< Absolute value of charge of current particle in SI
		Double_t	mACCEL_DIRECTION;	///< Direction of acceleration
	
	ClassDef(TRemiCalcProcMomentum, 1);
};

#endif
