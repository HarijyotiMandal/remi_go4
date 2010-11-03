//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		Global Parameter class for the Unpack step
//----------------------------------------------------------------

#ifndef SPARUNPACK_H
#define SPARUNPACK_H

#include "TGo4Parameter.h"

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Parameter class for global Unpack step settings
 */
class TRemiUnpackParameter : public TGo4Parameter 
{
	
	public:
		TRemiUnpackParameter();  
		TRemiUnpackParameter(const char* name); 
		virtual ~TRemiUnpackParameter();
		Int_t PrintParameter(Text_t * n, Int_t);
		Bool_t UpdateFrom(TGo4Parameter *);
		
		Double_t	to;	///< [ns] Global time origin. This is substracted from all Time-of-flights
		
	private:
		void Init();
	
	ClassDef(TRemiUnpackParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


