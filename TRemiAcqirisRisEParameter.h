//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This describes a parameter object for the risng-edge Soft TDC method
//----------------------------------------------------------------
#ifndef SPARRISE_H
#define SPARRISE_H

#include "TGo4Parameter.h"

/**
 * \brief Parameter class for the Rising edge TDC method
 */
class TRemiAcqirisRisEParameter : public TGo4Parameter 
{
	
	public:
		TRemiAcqirisRisEParameter(): TGo4Parameter("TRemiAcqirisRisEParameter")	{ Init(); }
		TRemiAcqirisRisEParameter(const char* name, const char* title): TGo4Parameter(name, title) { Init(); }
		virtual ~TRemiAcqirisRisEParameter() {}
		
		Int_t	MinPoints;	///< Minimum no. of points to define a rising edge
		Float_t	Fraction;	///< Fraction of peak height at which the trigger should come
		Short_t Noise;	///< Manually defined noise level if positive
		
	private:
		void Init()
		{
			
			MinPoints = 4;
			Fraction = .5;
			Noise = -1;
		}
		

	
	ClassDef(TRemiAcqirisRisEParameter,1);
};



#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


