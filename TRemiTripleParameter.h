
#ifndef SPARTRIPLE_H
#define SPARTRIPLE_H

#include "TGo4Parameter.h"

/**
 * \brief Parameters for the momentum of a pair of ions
 */
class TRemiTripleParameter : public TGo4Parameter 
{
	
	public:
		TRemiTripleParameter() : TGo4Parameter("TRemiTripleParameter")	{ Init(); }  
		TRemiTripleParameter(const char* name) : TGo4Parameter(name)	{ Init(); } 
		virtual ~TRemiTripleParameter() {}
		
		Double_t	RelativeIntensity;	///< Relative production rate of this species
		Double_t	Distance1;	///< Ion Distance 1-2 in [a.u.]. 0 is interpreted as infinite distance!
		Double_t	Distance2;	///< Ion Distance 1-3 in [a.u.]. 0 is interpreted as infinite distance!
		Double_t	Alpha;		///< Rotation of 3 around y-axis [deg]. 1 is in (0,0,0), 2 in (0,0,D1).
		Double_t	Gamma;	///< Rotation of 3 around z-axis [deg].
		Double_t	Theta; ///< Rotation of angle bisection between 2 and 3 around y-axis [deg]
		Double_t	Phi;	///< Rotation of angle bisection between 2 and 3 around z-axis [deg]
		Double_t 	Temperature;	///< [K] Target temperature
		Double_t	Anisotrop;	///< Use anisotropic orientration for beta=0 and alpha != 180.
		Double_t	Beta;		///< Beta parameter for linear molecule
		Double_t	StepSize;	///< Is used for ODE solving and adapted by program
		
	private:
		/**
		* \brief Initialise values
		*/
		void Init()
		{
			RelativeIntensity = 1.;
			Distance1 = 1.;
			Distance2 = 1.;
			Alpha = 90.;
			Gamma = 0.;
			Theta = 0.;
			Phi = 0.;
			Temperature = 10.;
			Beta = 0;
			Anisotrop = 0;
			StepSize = 1.;
		}
	
	ClassDef(TRemiTripleParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


