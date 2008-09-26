#ifndef SEXTR_H
#define SEXTR_H

#include "Te2eExtractParameter.h"
#include "TH1.h"
#include "TGo4EventProcessor.h"

/**
 * \brief Basic class for event extraction from TDC and ADC raw data
 */

class Te2eUnpackExtract
{
	public :
		Te2eUnpackExtract();
		~Te2eUnpackExtract();
		Int_t** Extract(TGo4MbsEvent* fInput); 
		Te2eExtractParameter* fParaExtract; /**< User parameter for VME event extraction */
	
	private :
		TH1I*** fTDCraw; /**< TDC raw data histograms */
		TH1I** fADCraw; /**< ADC raw data histograms */
};

#endif
