#ifndef STOF_H
#define STOF_H

#include <vector.h>

#include "ConfigFile.h"

#include "TString.h"
#include "TH1I.h"

#include "TRemiIncludeFunctions.h"
#include "TRemiExtracted.h"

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
		void CalculateTof();
		vector<Double_t> GetTof() const;
		TRemiTofParameter *fParaTof; //!< User parameter for the Tof calculation 
	
	protected :
		TString	mShortName; //!< Is added to the internal name of all created analysis objects for this detector 
		TString	mLongName; //!< Is added to the internal descripton of all created analysis objects for this detector 
		
		Int_t	mNumHits;	///< No. of hits to be considered for this detector
		Int_t	mTdcChanMCP;	///< No. of the TDC channel containing this particle's MCP signal
		Double_t	mTdcBins2ns;	///< Conversion factor of Tdc bins to nanoseconds
		
		vector<Double_t> mTof; //!< Current time-of-flight
		
		TRemiExtracted	*fRawData; ///< Contains raw data as collected by TRemiUnpackProcExtract
		
		vector<TH1I*> fTof; //!< Basic histograms for time-of-flight 
		
	ClassDef(TRemiUnpackProcTof, 1);
};

#endif
