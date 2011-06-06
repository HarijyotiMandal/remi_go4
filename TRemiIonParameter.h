
#ifndef SPARGAUSS_H
#define SPARGAUSS_H

#include "TGo4Parameter.h"

/**
 * \brief Parameters for calculation a gauss function
 */
class TRemiIonParameter : public TGo4Parameter 
{
	
	public:
		TRemiIonParameter();  
		TRemiIonParameter(const char* name); 
		virtual ~TRemiIonParameter();
		
		Int_t	Mass;
		Int_t	Charge;
		
	private:
		void Init();
	
	ClassDef(TRemiIonParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


