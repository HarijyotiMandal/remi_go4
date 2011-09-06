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
#include "Parameters/TRemiDelaylineSortParameter.h"
#include "Parameters/TRemiReconstructParameter.h"
#include "TRemiUnpackProcReconstruct.h"
#include "../Core/Point/TRemiDetectorHit.h"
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
		
		void SortDetecor();
		
	protected :
		void InitVectors();
		void FillVectors();
		
		void ReconstructRaw ();
		
		void SwapEvents (Int_t hit1, Int_t hit2);
		void SwapNumbers (Float_t &one, Float_t &two);
		
		TString mXlabel; /**< label for U layer in internal names */
		TString mYlabel; /**< label for V layer in internal names */
		
		Int_t mTdcChanX1; ///< Tdc channel of delay-line signal x1
		Int_t mTdcChanX2; ///< Tdc channel of delay-line signal x2
		Int_t mTdcChanY1; ///< Tdc channel of delay-line signal y1
		Int_t mTdcChanY2; ///< Tdc channel of delay-line signal y2
		
		TRemiDelaylineParameter* fParaPos; /**< User parameter for the position calculation */
		
		// Histograms including all hits
		TH1I*	fAllTsum_x;	///< Time sum spectra x-wire
		TH1I*	fAllTsum_y;	///< Time sum spectra y-wire
		TH1I*	fX1Hits;	///< No. of X1 hits per shot
		TH1I*	fX2Hits;	///< No. of X2 hits per shot
		TH1I*	fY1Hits;	///< No. of Y1 hits per shot
		TH1I*	fY2Hits;	///< No. of Y2 hits per shot
		TH2I*	fX1McpHits;	///< No. of X1 hits vs. MCP hits per shot
		TH2I*	fX2McpHits;	///< No. of X2 hits vs. MCP hits per shot
		TH2I*	fY1McpHits;	///< No. of Y1 hits vs. MCP hits per shot
		TH2I*	fY2McpHits;	///< No. of Y2 hits vs. MCP hits per shot
		
		// Histograms for sorted hits
		TH1I*	fSortTsum_x;	///< Time sum spectra x-wire
		TH1I*	fSortTsum_y;	///< Time sum spectra y-wire
		TH2I*	fSortX_Tsum_x;	///< Time sum vs. coordinate X-wire
		TH2I*	fSortY_Tsum_y;	///< Time sum vs. coordinate Y-wire
		TH2I*	fSortvsMcpHits;	///< No. of sorted events vs. Mcp hits
		TH1I*	fSortedYield;	///< Sorted Events yield as a quotient
		
		TH1I*	fSortX1Mcp;	///< Plots X1 minus MCP signal
		TH1I*	fSortX2Mcp;	///< Plots X2 minus MCP signal
		TH1I*	fSortY1Mcp;	///< Plots Y1 minus MCP signal
		TH1I*	fSortY2Mcp;	///< Plots Y1 minus MCP signal
		
		// Reconstruction histograms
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
		
		TRemiDelaylineSortParameter*	fParaSortX;	///< Sorting parameter for X layer
		TRemiDelaylineSortParameter*	fParaSortY;	///< Sorting parameter for Y layer
		
		std::vector<Float_t> mVectorX1;	///< List of X1 times
		std::vector<Float_t> mVectorX2;	///< List of X2 times
		std::vector<Float_t> mVectorY1;	///< List of Y1 times
		std::vector<Float_t> mVectorY2;	///< List of Y2 times
		
};

#endif
