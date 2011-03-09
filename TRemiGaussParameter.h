
#ifndef SPARGAUSS_H
#define SPARGAUSS_H

#include "TGo4Parameter.h"

/**
 * \brief Parameters for calculation a gauss function
 */
class TRemiGaussParameter : public TGo4Parameter 
{
	
	public:
		TRemiGaussParameter();  
		TRemiGaussParameter(const char* name); 
		virtual ~TRemiGaussParameter();
		
		Double_t	Center;	///< Center position
		Double_t	Sigma;	///< Standard deviation
		Double_t	Amplitude;	///< peak height
		Double_t	Offset;	///< Constant offset
		
	private:
		void Init();
	
	ClassDef(TRemiGaussParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


