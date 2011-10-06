
#ifndef SPARODE_H
#define SPARODE_H

#include "TGo4Parameter.h"

/**
 * \brief Parameters for the atomic ODE velocity
 */
class TRemiODEParameter : public TGo4Parameter 
{
	
	public:
		TRemiODEParameter() : TGo4Parameter("TRemiODEParameter")	{ Init(); }  
		TRemiODEParameter(const char* name) : TGo4Parameter(name)	{ Init(); } 
		virtual ~TRemiODEParameter() {}
		
		Double_t	Kappa;	///< Stop when coulombEnergy = kappa * kineticEnergy (0.01 is resonable)
		Double_t	Precision; ///< Target precision of RK4 (if distance < 1a.u.this needs to be reduced)
		
	private:
		/**
		* \brief Initialise values
		*/
		void Init()
		{
			Kappa = 0.01;
			Precision = 0.1;
		}
	
	ClassDef(TRemiODEParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


