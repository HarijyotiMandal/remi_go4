//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This class calculates the position of a hit on a hexanode
//----------------------------------------------------------------

#ifndef SDELAYHEX_H
#define SDELAYHEX_H

#include "TRemiUnpackProcPos.h"
#include "Parameters/TRemiHexAnodeParameter.h"
#include "Parameters/TRemiReconstructParameter.h"
#include "TRemiUnpackProcHexAnodeHole.h"
#include "TRemiUnpackProcReconstruct.h"
#include "../Core/Point/TRemiXY.h"

#include "../Core/Extern/ConfigFile.h"

#include "TGo4WinCond.h"
#include "TGo4Picture.h"

#include "TString.h"
#include "TH1I.h"

#include <vector>

/**
 * \brief Extended class to get event information from a single 3-wire hexagonal delayline detector
 * 
 * Provides method for position calculation and inherits method for time-of-flight calculation from class TRemiUnpackProcTof
 */

class TRemiUnpackProcHexAnode : public TRemiUnpackProcPos
{
	public :
		TRemiUnpackProcHexAnode(); 
		TRemiUnpackProcHexAnode(ConfigFile* UnpackConf, TString particle);
		virtual ~TRemiUnpackProcHexAnode();
		void CalculatePosition();
		
	protected :
		void GetXYwithUVWlayer (TRemiXY &result);
		
		void ReconstructRaw ();
		
		void SwapEvents (Int_t hit1, Int_t hit2);
		void SwapNumbers (Float_t &one, Float_t &two);
		
		void FindBestScalefactors(Int_t hit);
		
		TString mUlabel; /**< label for U layer in internal names */
		TString mVlabel; /**< label for V layer in internal names */
		TString mWlabel; /**< label for W layer in internal names */
		
		Int_t mTdcChanU1; ///< Tdc channel of delay-line signal u1
		Int_t mTdcChanU2; ///< Tdc channel of delay-line signal u2
		Int_t mTdcChanV1; ///< Tdc channel of delay-line signal v1
		Int_t mTdcChanV2; ///< Tdc channel of delay-line signal v2
		Int_t mTdcChanW1; ///< Tdc channel of delay-line signal w1
		Int_t mTdcChanW2; ///< Tdc channel of delay-line signal w2
		
		TRemiHexAnodeParameter* fParaPos; /**< User parameter for the position calculation */
		
		TRemiUnpackProcHexAnodeHole* fHole; /**< Object handling hole effects. Will only be initialised when mIsHole is true. */
		
		TRemiXY	mXY_uv;	///< Object to save current co-ordinates from UV layer
		TRemiXY	mXY_uw;	///< Object to save current co-ordinates from UW layer
		TRemiXY	mXY_vw;	///< Object to save current co-ordinates from VW layer
		
		TGo4Picture*	fPicOverlap;	///< Picture for HexAnode layer overlap check
		TGo4Picture*	fPicTimeSums;	///< Picture for Time Sums
	
		TH2I*	fYuv_yuw;	///< Spectrum to check overlap of different layers
		TH2I*	fYvw_yuv;	///< Spectrum to check overlap of different layers
		TH2I*	fYuw_yvw;	///< Spectrum to check overlap of different layers
		TH2I*	fXuv_xuw;	///< Spectrum to check overlap of different layers
		TH2I*	fXvw_xuv;	///< Spectrum to check overlap of different layers
		TH2I*	fXuw_xvw;	///< Spectrum to check overlap of different layers
		
		// Reconstruction histograms
		TH1I*	fRecoSortEvents;	///< Histogram to count event sorts after reconstruction
		
		// Hex anode scale factor optimisation
		Bool_t	mUseScalef;	///< Use scale factor optimisation?
		Float_t	mScalefMin;	///< Minimum value to look for best scale factors
		Float_t	mScalefMax;	///< Maxmimum value to look for best scale factors
		Float_t	mScalefStepsize;	///< Stepsize when looking for best scale factors
		Float_t	mScalefMinerror;	///< Minimal error achieved with scale factors
		TH2I*	fScalefactors;	///< Histograms showing optimal scale factors for each event
		
		TGo4WinCond*	fcon_tstart;	///< condition to identify good TDC channel contents
		TGo4WinCond*	fconTsum_u;	///< Time sum condition u wire
		TGo4WinCond*	fconTsum_v;	///< Time sum condition v wire
		TGo4WinCond*	fconTsum_w;	///< Time sum condition w wire

		Bool_t	mUseReconstruct;	///< Saves if reconstruction is used for events
		TRemiUnpackProcReconstruct*	fReconstruct;	///< Contains functions used for reconstruction
		TRemiReconstructParameter*	fParaReconst;	///< Parameter object for reconstruction

};

#endif
