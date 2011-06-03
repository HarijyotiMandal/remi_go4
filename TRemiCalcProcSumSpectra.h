//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This class generates some spectra containing momentum and energy sums
//----------------------------------------------------------------
#ifndef TREMICALCSUMSPECTRA_H
#define TREMICALCSUMSPECTRA_H

#include "TRemiIncludeFunctions.h"
#include "TRemiPxyz.h"

#include "ConfigFile.h"

#include "TGo4WinCond.h"
#include "TGo4Picture.h"

#include "TH2.h"
#include "TH1.h"
#include "TString.h"

#include <vector>

/**
 * \brief Class to generate and fill Momentum and Energy sum spectra in the Calculate step
 */
class TRemiCalcProcSumSpectra : public TRemiIncludeFunctions
{
	public:
		TRemiCalcProcSumSpectra();
		TRemiCalcProcSumSpectra(ConfigFile *CalcConf, TString IonString, TString ElectronString);
	
		~TRemiCalcProcSumSpectra();
		
		void FillMomentumSumSpectra(TRemiPxyz MomSumElec, TRemiPxyz MomSum, TRemiPxyz MomIon);
		void FillMomentumSumSpectraNoElec (TRemiPxyz MomSum, TRemiPxyz MomIon);
		void FillEnergySumSpectra(Double_t EnergySum, TRemiPxyz MomSum, vector <TRemiPxyz> MomElec);
		
	protected:

		TH2I*	fPz_Pzsum;	///< Histogram for longitudinal momentum ion vs. sum
		TH1I*	fPz_sum;	///< Histogram for longitudinal momentum sum
		TH2I*	fPx_Pxsum;	///< Histogram for x-momentum ion vs. sum
		TH1I*	fPx_sum;	///< Histogram for x-momentum sum
		TH2I*	fPy_Pysum;	///< Histogram for y-momentum ion vs. sum
		TH1I*	fPy_sum;	///< Histogram for y-momentum sum
		TH2I*	fPxr_Pxesum;	///< Histogram for ion calibration x-direction
		TH2I*	fPyr_Pyesum;	///< Histogram for ion calibration y-direction
		TH2I*	fPzr_Pzesum;	///< Histogram for ion calibration z-direction
		TH1I*	fE_sum;	///< Histogram showing energy sum
		TH1I*	fE_sum_cpsum;	///< Histogram showing energt sum with longitudinal momentum sum condition fulfilled.
		TH2I*	fEn_pz;	///< Histogram for calibration of electron longitudinal momentum
		TH2I*	fEn_px;	///< Histogram showing energy sum vs. electron x momentum
		TH2I*	fEn_py;	///< Histogram showing energy sum vs. electron y momentum
		
		/** \name Pictures */
		//@{
		TGo4Picture*	fPicPxSums;	///< Picture for X momentum sum histogram
		TGo4Picture*	fPicPySums;	///< Picture for Y momentum sum histogram
		TGo4Picture*	fPicPzSums;	///< Picture for Z momentum sum histogram
		//@}
			
		Int_t	mNumIon;	///< Number of ions in the Calculation
		Int_t	mNumElec;	///< Number of electrons in the Calculation
		
		/** \name Conditions */
		//@{
		TGo4WinCond*	fcon_PxSum;	///< X Momentum sum condition
		TGo4WinCond*	fcon_PySum;	///< Y Momentum sum condition
		TGo4WinCond*	fcon_PzSum;	///< Z Momentum sum condition
		//@}

	
	ClassDef(TRemiCalcProcSumSpectra, 1);
};

#endif
