#ifndef SPAREX_H
#define SPAREX_H

#include "TGo4Parameter.h"
#include "TString.h"

/**
 * \brief Parameter class for event extraction from TDC and ADC raw data
 */

class TRemiExtractParameter : public TGo4Parameter 
{

	public:
		TRemiExtractParameter(); 
		TRemiExtractParameter(TString name); 
		virtual ~TRemiExtractParameter();
		Int_t PrintParameter(Text_t * n, Int_t); 
		Bool_t UpdateFrom(TGo4Parameter *); 

		int NUM_HIT; /**< number of hits to be considered */
		int NUM_TDC_CHAN; /**< number of TDC channels to be considered */
		int NUM_ADC_CHAN; /**< number of ADC channels to be considered */

	private:
		void Init();
		
	ClassDef(TRemiExtractParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


