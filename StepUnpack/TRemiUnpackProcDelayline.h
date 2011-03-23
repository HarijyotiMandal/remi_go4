//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This class calculates the position of a hit on a delayline
//----------------------------------------------------------------

#ifndef SDELAY_H
#define SDELAY_H

#include "TRemiUnpackProcPos.h"
#include "Parameters/TRemiDelaylineParameter.h"
#include "Parameters/TRemiReconstructParameter.h"
#include "TRemiUnpackProcReconstruct.h"
#include "../Core/Point/TRemiXY.h"

#include "../Core/Extern/ConfigFile.h"

#include "TGo4WinCond.h"
#include "TGo4Picture.h"

#include "TString.h"
#include "TH1I.h"

#include <vector>

/**
 * \brief Extended class to get event information from single 2-wire delayline detector
 * 
 * Provides method for position calculation and inherits method for time-of-flight calculation from class TRemiUnpackProcTof
 */

class TRemiUnpackProcDelayline : public TRemiUnpackProcPos
{
	public :
		TRemiUnpackProcDelayline(); 
		TRemiUnpackProcDelayline(ConfigFile* UnpackConf, TString particle);
		virtual ~TRemiUnpackProcDelayline();
		void CalculatePosition();
		
	protected :
		void FillDelaylineSpectra ();
		
		void ReconstructRaw ();
		
		void SwapEvents (Int_t hit1, Int_t hit2);
		void SwapNumbers (Int_t &one, Int_t &two);
		
		TString mXlabel; /**< label for U layer in internal names */
		TString mYlabel; /**< label for V layer in internal names */
		
		Int_t mTdcChanX1; ///< Tdc channel of delay-line signal x1
		Int_t mTdcChanX2; ///< Tdc channel of delay-line signal x2
		Int_t mTdcChanY1; ///< Tdc channel of delay-line signal y1
		Int_t mTdcChanY2; ///< Tdc channel of delay-line signal y2
		
		TRemiDelaylineParameter* fParaPos; /**< User parameter for the position calculation */
		
		std::vector<Bool_t>	mFlag_Tsum_x;	///< Flag if x wire time sum is fulfilled
		std::vector<Bool_t>	mFlag_Tsum_y;	///< Flag if y wire time sum is fulfilled
		
		std::vector<TH1I*>	fTsum_x;	///< Time sum spectra x-wire
		std::vector<TH1I*>	fTsum_y;	///< Time sum spectra y-wire
		std::vector<TH2I*>	fX_Tsum_x;	///< Time sum vs. coordinate X-wire
		std::vector<TH2I*>	fY_Tsum_y;	///< Time sum vs. coordinate Y-wire
		std::vector<TH1I*>	fPattern;	///< Signal pattern 
		
		// Histograms including all hits
		TH1I*	fAllTsum_x;	///< Time sum spectra x-wire
		TH1I*	fAllTsum_y;	///< Time sum spectra y-wire
		TH2I*	fAllX_Tsum_x;	///< Time sum vs. coordinate X-wire
		TH2I*	fAllY_Tsum_y;	///< Time sum vs. coordinate Y-wire
		TH1I*	fAllPattern;	///< Signal pattern 
		
		// Reconstruction histograms
		std::vector<TH1I*>	fRecoSwapX;	///< Histograms to count swapped signals for X wire
		std::vector<TH1I*>	fRecoSwapY;	///< Histograms to count swapped signals for Y wire
		std::vector<TH1I*>	fRecoDelayX;	///< Histograms to count reconstructed delayline signals for X wire
		std::vector<TH1I*>	fRecoDelayY;	///< Histograms to count reconstructed delayline signals for Y wire
		std::vector<TH1I*>	fRecoMcp;	///< Histograms to count reconstructed MCP signals
		TH1I*	fRecoSortEvents;	///< Histogram to count event sorts after reconstruction
		
		// Reconstruction histograms including all hits
		TH1I*	fAllRecoSwapX;	///< Histograms to count swapped signals for X wire
		TH1I*	fAllRecoSwapY;	///< Histograms to count swapped signals for Y wire
		TH1I*	fAllRecoDelayX;	///< Histograms to count reconstructed delayline signals for X wire
		TH1I*	fAllRecoDelayY;	///< Histograms to count reconstructed delayline signals for Y wire
		TH1I*	fAllRecoMcp;	///< Histograms to count reconstructed MCP signals
		
		TGo4WinCond*	fcon_tstart;	///< condition to identify good TDC channel contents
		TGo4WinCond*	fconTsum_x;	///< Time sum condition x wire
		TGo4WinCond*	fconTsum_y;	///< Time sum condition y wire
		
		TGo4Picture*	fPicTimeSums;	///< Picture showing both time sum conditions

		Bool_t	mUseReconstruct;	///< Saves if reconstruction is used for events
		TRemiUnpackProcReconstruct*	fReconstruct;	///< Contains functions used for reconstruction
		TRemiReconstructParameter*	fParaReconst;	///< Parameter object for reconstruction
		
		std::vector<Short_t> mPattern;	///< Binary pattern of valid input signals
		std::vector<Int_t> mTsumX;	///< Time sum for X coordinate
		std::vector<Int_t> mTsumY;	///< Time sum for Y coordinate
		
};

#endif
