//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		Parameter class for TOF measured with TAC
//----------------------------------------------------------------

#ifndef SPARTAC_H
#define SPARTAC_H

#include "TGo4Parameter.h"

#define __ARRAYSIZE__ 100
#define __MEVX__ 5
#define __MEVY__ 10

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Parameter class for use of the TAC for ion ToF
 */
class TRemiTacParameter : public TGo4Parameter 
{
	
	public:
		TRemiTacParameter();  
		TRemiTacParameter(const char* name); 
		virtual ~TRemiTacParameter();
		void Init();
		
		Int_t PrintParameter(Text_t * n, Int_t);
		Bool_t UpdateFrom(TGo4Parameter *);
		
		Bool_t replaceTof; ///< Replace Tof value with that calculated from TAC?
		Float_t offsetTAC; ///< TAC delay offset
		Float_t scaleTAC; ///< ADC to time scale factor
	
	ClassDef(TRemiTacParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


