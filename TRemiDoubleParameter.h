
#ifndef SPARDOUBLE_H
#define SPARDOUBLE_H

#include "TGo4Parameter.h"

/**
 * \brief Parameters for the momentum of a pair of ions
 */
class TRemiDoubleParameter : public TGo4Parameter 
{
	
	public:
		TRemiDoubleParameter() : TGo4Parameter("TRemiDoubleParameter")	{ Init(); }  
		TRemiDoubleParameter(const char* name) : TGo4Parameter(name)	{ Init(); } 
		virtual ~TRemiDoubleParameter() {}
		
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
			Momentum = 0;
			Beta = 0;
			Theta = 0;
			Phi = 0;
			Temperature = 10;
		}
	
	ClassDef(TRemiDoubleParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


