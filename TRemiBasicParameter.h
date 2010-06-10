
#ifndef SPARBASIC_H
#define SPARBASIC_H

#include "TGo4Parameter.h"

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Basic parameter class for a generic parameter object
 * 
 * This class allows the creation of simple parameter objects in the analysis that contain a single adjustable value. To build such a parameter object use the function MakeBasicParameter() in TRemiIncludeFunctions
 */
class TRemiBasicParameter : public TGo4Parameter 
{
	
	public:
		TRemiBasicParameter();  
		TRemiBasicParameter(const char* name, const char* title); 
		virtual ~TRemiBasicParameter();
		Int_t PrintParameter(Text_t * n, Int_t);
		Bool_t UpdateFrom(TGo4Parameter *);
		
		Double_t	Value;	///< Value of this parameter
		
	private:
		void Init();
	
	ClassDef(TRemiBasicParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


