//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This describes the parameter object for a CFD channel
//----------------------------------------------------------------
#ifndef SPARACQIRISCFD_H
#define SPARACQIRISCFD_H

#include "TGo4Parameter.h"

#include "Rtypes.h"

/**
 * \brief Parameter class for a CFD channel
 */
class TRemiAcqirisCfdParameter : public TGo4Parameter 
{
	
	public:
		TRemiAcqirisCfdParameter();  
		TRemiAcqirisCfdParameter(const char* name, const char* title); 
		virtual ~TRemiAcqirisCfdParameter();
		
		Float_t	Threshold;	///< CFD threshold
		Float_t	Delay;	///< CFD internal delay
		Float_t	Fraction;	///< CFD fraction
		Float_t	Walk;	///< CFD walk
		
	private:
		void Init();
	
	ClassDef(TRemiAcqirisCfdParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


