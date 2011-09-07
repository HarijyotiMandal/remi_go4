//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		Base class for time-of-flight retrieval of a hit. This is the base class for position calculation
//----------------------------------------------------------------

#ifndef STOF_H
#define STOF_H

#include "../Core/TRemiIncludeFunctions.h"
#include "../EventElement/TRemiExtractEvent.h"
#include "Parameters/TRemiUnpackParameter.h"
#include "Parameters/TRemiTacParameter.h"

#include "../Core/Extern/ConfigFile.h"

#include "TGo4WinCond.h"

#include "TString.h"
#include "TH1I.h"
#include "TRandom3.h"

#include <vector>

/**
 * \brief Basic class for event extraction from raw data of one detector
 * 
 * Provides method for time of flight calculation.
 * 
 * If only time-of-flight information is needed, one can directly make an object of this class
 * 
 * For particles where position is detected together with time-of-flight extended classes through TRemiUnpackProcPos.
 */

class TRemiUnpackProcTof : public TRemiIncludeFunctions
{
	public :
		TRemiUnpackProcTof(); 
		TRemiUnpackProcTof(ConfigFile* UnpackConf, TString particle); 
		virtual ~TRemiUnpackProcTof();
		void SetInput (TRemiExtractEvent *Input);
		void CalculateTof();
		void TestTofCond();
		void FillTofHistograms();
		void GetTof(std::vector<Double_t> &Tof) const;
		void GetCondTof(std::vector<Bool_t> &CondTof) const;
		void SetTof(std::vector<Double_t> tof);
		void SetDelay(Float_t delay); 
		void SetDelayPP(Float_t delay); 
		UInt_t GetNumTofHits();

	
	protected :
		void FillSingleVector(std::vector<Float_t> &Vector, Int_t Chan);
		Double_t CalculateSingleTof(Float_t McpTime);
		
		TString	mShortName; //!< Is added to the internal name of all created analysis objects for this detector 
		TString	mLongName; //!< Is added to the internal descripton of all created analysis objects for this detector 
		
		Bool_t	mUsePulser;	///< Is a external pulser used as timing reference
		Int_t	mTdcChanMCP;	///< No. of the TDC channel containing this particle's MCP signal
		
		UInt_t	mNumTofHits;	///< No. of Tof hits in the current event
		
		std::vector<Double_t>	mTof;	//!< Current time-of-flight
		std::vector<Bool_t>	mFlagTofAll;	//!< Current flags for good time-of-flight in "all" condition
		
		TRemiExtractEvent	*fRawData; ///< Contains raw data as collected by TRemiUnpackProcExtract
		TRemiUnpackParameter	*fParaGlobal; ///< Global parameter for the unpack step
		TGo4WinCond	*fcon_tstart;	///< Global condition to identify a good TDC channel contents

		TH1I*	fMcpHits;	///< No. of MCP hits per shot

		TH1I* 	fTofAll;	//!< Histogram for all times-of-flight
		
		TH1I* 	fTofAll_early;	//!< Histogram for all times-of-flight for IR early
		TH1I* 	fTofAll_late;	//!< Histogram for all times-of-flight for IR late
		 
		TGo4WinCond* 	fcon_TofAll;	//!< Time-of-flight condition for "all" histogram
		
		Bool_t	mUseDelay;		///< Generate spectra with delay stage?
		Float_t mDelayValue;		///< Delay stage value
		TH2I*	fDelayTofAll;		///< Delay vs. Tof spectrum for all hits
		TH1I*	fDelayCTofAll;		///< Delay spectrum with Time-of-flight condition
		Float_t mDelayPPValue;		///< Pump-probe Delay stage value
		TH2I*	fDelayPPTofAll;		///< Pump-probe Delay vs. Tof spectrum for all hits
		TH1I*	fDelayPPCTofAll;	///< Pump-probe Delay spectrum with Time-of-flight condition
			
	
		TRandom3	fRandom;	///< Random number generator
		Bool_t	mUseRandomizer;	///< Flag if randomizer is used
		
		std::vector<Float_t>	mVectorMcp;	///< Vector with Mcp signals
		
		ClassDef(TRemiUnpackProcTof, 1);
};

#endif
