//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This is the header of the actual momentum calculation class
//----------------------------------------------------------------
#ifndef TREMIANLMOMENTUM_H
#define TREMIANLMOMENTUM_H

#include "TRemiMomentumParameter.h"
#include "TRemiIncludeFunctions.h"
#include "TRemiPxyz.h"
#include "TRemiXY.h"

#include "ConfigFile.h"

#include "TGo4Picture.h"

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


        private:
		TGo4Picture* fMaskZoomSinCorrPtransPlong; ///< Mask for Histogram for alignment ease
		TGo4Picture* fMaskZoomPxPlong; ///< Mask for Histogram for alignment ease
		TGo4Picture* fMaskZoomPyPlong; ///< Mask for Histogram for alignment ease
		
	protected:
		std::vector<TRemiXY>	mPos;	///< XY Positions of current particle
		std::vector<Double_t>	mTof;	///< Time of flights of current particle
		std::vector<TRemiPxyz>	mMomentum;	///< Momentum std::vectors of current particle
		
		TRemiMomentumParameter*	fParaMom;	///< Parameter for momentum calibration and calculation
		
		// inserted by KS 29.10.2010

		std::vector<TH1I*>	fCoPlong;	///< Coarse Histograms for longitudinal momentum
		
		// end of insertion

		std::vector<TH1I*>	fPlong;	///< Histograms for longitudinal momentum

		// inserted by KS 29.10.2010

		std::vector<TH2I*>	fPxPlong;	///< Histograms to show X mom vs. longitudinal momentum
		std::vector<TH2I*>	fZoomPxPlong;	///< zoomed Histograms to show X mom vs. longitudinal momentum
		std::vector<TH2I*>	fPyPlong;	///< Histograms to show Y mom vs. longitudinal momentum
		std::vector<TH2I*>	fZoomPyPlong;	///< zoomed Histograms to show Y mom vs. longitudinal momentum
		std::vector<TH2I*>	fPtransPlong;	///< Histograms to show transverse vs. longitudinal momentum
		std::vector<TH2I*>	fZoomPtransPlong;	///< Histograms to show transverse vs. longitudinal momentum
		std::vector<TH2D*>	fZoomSinCorrPtransPlong;	///< Histograms to show transverse vs. longitudinal momentum
	        std::vector<TH1D*>      fTheta;         /// Angular distribution
 		std::vector<TH1D*>      fThetaSin;      /// Angular Dist. devided by sin(Theta)
 		std::vector<TH1D*>      fThetaSinOdial;      /// Angular Dist. devided by sin(Theta) generated with dedicated Make
		// inserted by Alex 02.12.2010
		std::vector<TH2D*>	fThetaEne;	///< Histograms to show Theta (Energy vs Theta)
		// end of insertion Alex
		std::vector<TH1I*>	fPx;	///< Histograms to show X momentum
		std::vector<TH1I*>	fPy;	///< Histograms to show X momentum
		std::vector<TH1I*>	fPr;	///< Histograms to show r momentum

		// end of insertion

		std::vector<TH2I*>	fPxPy;	///< Histograms to show XY momentum
		std::vector<TH2I*>	fZoomPxPy;	///< zoomed Histograms to show XY momentum
		std::vector<TH1I*>	fNewtonI;	///< Histograms to save number of Newton iterations
		std::vector<TH2I*>	fRad_alpha;	///< Histogram visualising moved portion of cyclotron trajectory

		
		UInt_t	mNumHits;	///< Number of hits to consider
		
		TString	mShortName;	///< Short name to identify particle in internal object namespace
		TString	mLongName;	///< Long name to identify particle in object descriptions
		
		Double_t	mPtrans_const;	///< Constant for the calculation of transverse momentum
		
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
