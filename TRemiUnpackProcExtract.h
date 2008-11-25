#ifndef SEXTR_H
#define SEXTR_H

#include <vector.h>

#include "ConfigFile.h"

#include "TH1.h"

#include "TGo4EventProcessor.h"

#include "TRemiIncludeFunctions.h"
#include "TRemiExtractParameter.h"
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
		TRemiExtractParameter* fParaExtract; ///< User parameter for VME event extraction 
	
	private :
		vector< vector<TH1I*> > fTDCraw; ///< TDC raw data histograms 
		vector<TH1I*> fADCraw; ///< ADC raw data histograms 
		
		Int_t mNumTdcChan; ///< No. of TDC channels
		Int_t mNumTdcHits; ///< No. of TDC hits
		Int_t mNumAdcChan; ///< No. of ADC channels
		
	ClassDef(TRemiUnpackProcExtract, 1);
};

#endif
