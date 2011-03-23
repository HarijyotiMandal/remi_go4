//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		Parameter class for TOF measured with TAC
//----------------------------------------------------------------

#ifndef SPARTAC_H
#define SPARTAC_H

#include "TGo4Parameter.h"

/**
 * \brief Parameter class for use of the TAC for ion ToF
 */
class TRemiTacParameter : public TGo4Parameter 
{
	
	public:
		TRemiTacParameter() : TGo4Parameter("RemiTacParameter")	{ Init(); }
		TRemiTacParameter(const char* name) : TGo4Parameter()	{ Init(); }
		virtual ~TRemiTacParameter() {}
		
		Bool_t replaceTof; ///< Replace Tof value with that calculated from TAC?
		Float_t offsetTAC; ///< TAC delay offset
		Float_t scaleTAC; ///< ADC to time scale factor
	
	private:
		/** \brief Setting default values */
		void Init()
		{
			replaceTof = kFALSE;
			offsetTAC = 0;
			scaleTAC = 1;
		}
		
	ClassDef(TRemiTacParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


