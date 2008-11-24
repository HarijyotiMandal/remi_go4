#ifndef SPARTOF_H
#define SPARTOF_H

#include "TGo4Parameter.h"
#include "TString.h"

/**
 * \brief Parameter class for Time-of-flight extraction from raw data
 */

class Te2eTofParameter : public TGo4Parameter 
{
	public:
		Te2eTofParameter();  
		Te2eTofParameter(TString name); 
		virtual ~Te2eTofParameter();
		Int_t PrintParameter(Text_t * n, Int_t);
		Bool_t UpdateFrom(TGo4Parameter *); 

		int NUM_HIT; /**< number of hits to be considered */
		int TDC_CHANNEL2NS; /**< conversion factor channels to ns */
		double TOF_START; /**< [ns] start value for TOF histograms */
		double TOF_END; /**< [ns] end value for TOF histograms */
		int TOF_BINS1; /**< Nr of bins for histograms with 'big' bins */
		int TOF_BINS2; /**< Nr of bins for histograms with 'smal' bins */
		
	private:
		void Init();

ClassDef(Te2eTofParameter,1)
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


