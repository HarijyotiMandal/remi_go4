#ifndef SPAREX_H
#define SPAREX_H

#include "TGo4Parameter.h"
#include "TString.h"

/**
 * \brief Parameter class for event extraction from TDC and ADC raw data
 */

class Te2eExtractParameter : public TGo4Parameter 
{

	public:
		Te2eExtractParameter(); 
		Te2eExtractParameter(TString name); 
		virtual ~Te2eExtractParameter();
		Int_t PrintParameter(Text_t * n, Int_t); 
		Bool_t UpdateFrom(TGo4Parameter *); 

		int NUM_HIT; /**< number of hits to be considered */
		int NUM_TDC_CHAN; /**< number of TDC channels to be considered */
		int NUM_ADC_CHAN; /**< number of ADC channels to be considered */

	private:
		void Init();
		
ClassDef(Te2eExtractParameter,1)
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


