
#ifndef SPARSINGLE_H
#define SPARSINGLE_H

#include "TGo4Parameter.h"

/**
 * \brief Parameters for the momentum of a single ion
 */
class TRemiSingleParameter : public TGo4Parameter 
{
	
	public:
		TRemiSingleParameter() : TGo4Parameter("TRemiSingleParameter")	{ Init(); }  
		TRemiSingleParameter(const char* name) : TGo4Parameter(name)	{ Init(); } 
		virtual ~TRemiSingleParameter() {}
		
		Double_t	RelativeIntensity;	///< Relative production rate of this species
		Double_t	Momentum;	///< [a.u.] nominal momentum of observed channel
		Double_t	Beta;	///< Beta parameter (anisotropy)
		Double_t	Theta; ///<Theta in [deg]
		Double_t	Phi;	///<Phi in [deg]
		Double_t 	Temperature;	///< [K] Target temperature
		
	private:
		/**
		* \brief Initialise values
		*/
		void Init()
		{
			RelativeIntensity = 1.;
			Momentum = 0.;
			Beta = 0.;
			Theta = 0.;
			Phi = 0.;
			Temperature = 10.;
		}
	
	ClassDef(TRemiSingleParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


