//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This is the main header for the ExtractMBS step
//----------------------------------------------------------------

#ifndef SEXTR_H
#define SEXTR_H

#include <vector>

#include "ConfigFile.h"

#include "TH1.h"

#include "TGo4Condition.h"

#include "TRemiIncludeFunctions.h"
#include "TRemiExtracted.h"

/**
 * \brief Basic class for event extraction from TDC and ADC raw data
 */

class TRemiUnpackProcExtract : protected TRemiIncludeFunctions
{
	public :
		TRemiUnpackProcExtract();
		TRemiUnpackProcExtract(ConfigFile* UnpackConf);
		~TRemiUnpackProcExtract();
		void Extract(TGo4MbsEvent* Input, TRemiExtracted* Output);

	private :
		TGo4MbsSubEvent* fSubevt;
		std::vector< std::vector<TH1I*> > fTDCraw; ///< TDC raw data histograms
		std::vector<TH1I*> fADCraw; ///< ADC raw data histograms
		TH1I*	fCounter; ///< Counts the occurence of the pulser

		TGo4WinCond*	fcon_tpulser;	///< Condition to set valid pulser time window

		Int_t mNumTdcChan; ///< No. of TDC channels
		Int_t mNumTdcHits; ///< No. of TDC hits
		Int_t mNumAdcChan; ///< No. of ADC channels

		Int_t mTdcGeoAddress;	///< GEO address of the TDC
		Int_t mAdcGeoAddress;	///< GEO address of the ADC

		Int_t	mTdcChanPulser;	///< No. of the TDC channel of the pulser

	ClassDef(TRemiUnpackProcExtract, 1);
};

#endif
