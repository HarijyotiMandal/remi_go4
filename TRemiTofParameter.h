#ifndef SPARTOF_H
#define SPARTOF_H

#include "TGo4Parameter.h"
#include "TString.h"

/**
 * \brief Parameter class for Time-of-flight extraction from raw data
 */

class TRemiTofParameter : public TGo4Parameter 
{
	public:
		TRemiTofParameter();  
		TRemiTofParameter(TString name); 
		virtual ~TRemiTofParameter();
		Int_t PrintParameter(Text_t * n, Int_t);
		Bool_t UpdateFrom(TGo4Parameter *); 

		int TDC_CHANNEL2NS; /**< conversion factor channels to ns */
		
	private:
		void Init();

	ClassDef(TRemiTofParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


