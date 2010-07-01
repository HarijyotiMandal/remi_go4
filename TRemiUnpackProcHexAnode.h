#ifndef SDELAYHEX_H
#define SDELAYHEX_H

#include "TRemiUnpackProcTimesumCor.h"
#include "TRemiUnpackProcPos.h"
#include "TRemiHexAnodeParameter.h"
#include "TRemiReconstructParameter.h"
#include "TRemiUnpackProcHexAnodeHole.h"
#include "TRemiUnpackProcReconstruct.h"
#include "TRemiXY.h"

#include "ConfigFile.h"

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
		void GetXYwithUVWlayer (Int_t Hit);
		
		void ReconstructRaw ();
		
		void SwapEvents (Int_t hit1, Int_t hit2);
		void SwapNumbers (Int_t &one, Int_t &two);
		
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
		
		Bool_t mUseTimesumCor;	///< Use time sum correction?
		
		TRemiUnpackProcTimesumCor*	fTimesumCorU;	///< Time sum correction for U wire
		TRemiUnpackProcTimesumCor*	fTimesumCorV;	///< Time sum correction for V wire
		TRemiUnpackProcTimesumCor*	fTimesumCorW;	///< Time sum correction for W wire
		
		TRemiHexAnodeParameter* fParaPos; /**< User parameter for the position calculation */
		
		TRemiUnpackProcHexAnodeHole* fHole; /**< Object handling hole effects. Will only be initialised when mIsHole is true. */
		
		TRemiXY*	mXY_uv;	///< Object to save current co-ordinates from UV layer
		TRemiXY*	mXY_uw;	///< Object to save current co-ordinates from UW layer
		TRemiXY*	mXY_vw;	///< Object to save current co-ordinates from VW layer
		
		std::vector<Bool_t>	mFlag_Tsum_u;	///< Flag if U wire time sum is fulfilled
		std::vector<Bool_t>	mFlag_Tsum_v;	///< Flag if V wire time sum is fulfilled
		std::vector<Bool_t>	mFlag_Tsum_w;	///< Flag if W wire time sum is fulfilled
		
		std::vector<Double_t> mU;	///< U coordinate values
		std::vector<Double_t> mV;	///< V coordinate values
		std::vector<Double_t> mW;	///< W coordinate values
		
		TGo4Picture*	fPicOverlap;	///< Picture for HexAnode layer overlap check
		TGo4Picture*	fPicTimeSums;	///< Picture for Time Sums
	
		std::vector<TH1I*>	fTsum_u;	///< Time sum spectra U-wire
		std::vector<TH1I*>	fTsum_v;	///< Time sum spectra V-wire
		std::vector<TH1I*>	fTsum_w;	///< Time sum spectra W-wire
		std::vector<TH2I*>	fU_Tsum_u;	///< Time sum vs. coordinate U-wire
		std::vector<TH2I*>	fV_Tsum_v;	///< Time sum vs. coordinate V-wire
		std::vector<TH2I*>	fW_Tsum_w;	///< Time sum vs. coordinate W-wire
		
		std::vector<TH1I*>	fUwire;	///< U wire spectra
		std::vector<TH1I*>	fVwire;	///< V wire spectra
		std::vector<TH1I*>	fWwire; ///< W wire spectra
		std::vector<TH1I*>	fPattern;	///< Signal pattern 
		std::vector<TH2I*>	fXY_uv;	///< Two dimensional spectra from UV layer
		std::vector<TH2I*>	fXY_uw;	///< Two dimensional spectra from UW layer
		std::vector<TH2I*>	fXY_vw;	///< Two dimensional spectra from VW layer
		TH2I*	fYuv_yuw;	///< Spectrum to check overlap of different layers
		TH2I*	fYvw_yuv;	///< Spectrum to check overlap of different layers
		TH2I*	fYuw_yvw;	///< Spectrum to check overlap of different layers
		TH2I*	fXuv_xuw;	///< Spectrum to check overlap of different layers
		TH2I*	fXvw_xuv;	///< Spectrum to check overlap of different layers
		TH2I*	fXuw_xvw;	///< Spectrum to check overlap of different layers
		std::vector<TH2I*>	fDuDt;	///< Histogram to show time difference of adjacent hits vs. their U-coordinate difference
		std::vector<TH2I*>	fDvDt;	///< Histogram to show time difference of adjacent hits vs. their V-coordinate difference
		std::vector<TH2I*>	fDwDt;	///< Histogram to show time difference of adjacent hits vs. their W-coordinate difference
		
		vector<TH1I*>	fDistancemaxPattern;	///< Pattern spectrum to show which coordinate difference fulfill the maximum distance
		
		// Reconstruction histograms
		std::vector<TH1I*>	fRecoSwapU;	///< Histograms to count swapped signals for U wire
		std::vector<TH1I*>	fRecoSwapV;	///< Histograms to count swapped signals for V wire
		std::vector<TH1I*>	fRecoSwapW;	///< Histograms to count swapped signals for W wire
		std::vector<TH1I*>	fRecoDelayU;	///< Histograms to count reconstructed delayline signals for U wire
		std::vector<TH1I*>	fRecoDelayV;	///< Histograms to count reconstructed delayline signals for V wire
		std::vector<TH1I*>	fRecoDelayW;	///< Histograms to count reconstructed delayline signals for W wire
		std::vector<TH1I*>	fRecoMcp;	///< Histograms to count reconstructed MCP signals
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
