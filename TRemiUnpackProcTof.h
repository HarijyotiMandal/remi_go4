#ifndef STOF_H
#define STOF_H

#include <vector.h>

#include "ConfigFile.h"

#include "TString.h"
#include "TH1I.h"

#include "TGo4WinCond.h"

#include "TRemiIncludeFunctions.h"
#include "TRemiExtracted.h"
#include "TRemiUnpackParameter.h"
#include "TRemiTacParameter.h"

/**
 * \brief Basic class for event extraction from raw data of one detector
 * 
 * Provides method for time of flight calculation.
 * 
 * If only time-of-flight information is needed, one can directly make an object of this class
 * 
 * For particles where position is detected together with time-of-flight extended classes through TRemiUnpackProcPos.
 */

class TRemiUnpackProcTof : protected TRemiIncludeFunctions
{
	public :
		TRemiUnpackProcTof(); 
		TRemiUnpackProcTof(ConfigFile* UnpackConf, TString particle); 
		virtual ~TRemiUnpackProcTof();
		void SetInput (TRemiExtracted *Input);
		void CalculateTof();
		vector<Double_t> GetTof() const;
		Double_t GetTof(Int_t index) const;
		Bool_t GetFlagTof(Int_t index) const;
	
	protected :
		TString	mShortName; //!< Is added to the internal name of all created analysis objects for this detector 
		TString	mLongName; //!< Is added to the internal descripton of all created analysis objects for this detector 
		
		Int_t	mNumHits;	///< No. of hits to be considered for this detector
		Int_t	mTdcChanMCP;	///< No. of the TDC channel containing this particle's MCP signal
		Int_t	mAdcChanTac;	///< No. of the ADC channel which contains the TAC output
		Double_t	mTdcBins2ns;	///< Conversion factor of Tdc bins to nanoseconds
		
		Bool_t mUseTAC; ///< If the TAC was used for time of flight information

		vector<Double_t> mTof; //!< Current time-of-flight
		vector<Bool_t> mFlagTof; //!< Current flags for good time-of-flight
		
		TRemiExtracted	*fRawData; ///< Contains raw data as collected by TRemiUnpackProcExtract
		TRemiUnpackParameter	*fParaGlobal; ///< Global parameter for the unpack step
		TRemiTacParameter	*fParaTac; ///< Parameter handling time-of-flight calculation with TAC
		TGo4WinCond	*fcon_tstart;	///< Global condition to identify a good TDC channel contents
		vector <TGo4WinCond*>	fcon_Tof;	///< Time-of-flight conditions
		
		vector<TH1I*> 	fTof;	//!< Basic histograms for time-of-flight 
		vector<TH2I*>	fTof_TAC;	///< Histogram to check TAC calibration
		
	ClassDef(TRemiUnpackProcTof, 1);
};

#endif
