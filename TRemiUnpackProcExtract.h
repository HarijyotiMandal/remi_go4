#ifndef SEXTR_H
#define SEXTR_H

#include "TRemiExtractParameter.h"
#include "TH1.h"
#include "TGo4EventProcessor.h"

/**
 * \brief Basic class for event extraction from TDC and ADC raw data
 */

class TRemiUnpackProcExtract
{
	public :
		TRemiUnpackProcExtract();
		~TRemiUnpackProcExtract();
		Int_t** Extract(TGo4MbsEvent* fInput); 
		TRemiExtractParameter* fParaExtract; /**< User parameter for VME event extraction */
	
	private :
		TH1I*** fTDCraw; /**< TDC raw data histograms */
		TH1I** fADCraw; /**< ADC raw data histograms */
};

#endif
