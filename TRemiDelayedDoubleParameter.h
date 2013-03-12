
#ifndef SPARDELAYEDDOUBLE_H
#define SPARDELAYEDDOUBLE_H

#include "TGo4Parameter.h"

/**
 * \brief Parameters for the momentum of a pair of ions
 */
class TRemiDelayedDoubleParameter : public TGo4Parameter 
{
	
	public:
		TRemiDelayedDoubleParameter() : TGo4Parameter("TRemiDelayedDoubleParameter")	{ Init(); }  
		TRemiDelayedDoubleParameter(const char* name) : TGo4Parameter(name)	{ Init(); } 
		virtual ~TRemiDelayedDoubleParameter() {}
		
		Double_t	RelativeIntensity;	///< Relative production rate of this species
		Double_t	Distance;	///< Ion Distance in [a.u.]. 0 is interpreted as infinite distance!
		Double_t	Sigma;		///< Variance of gaussian distribution of Distance.
		Double_t 	Halflife;	///< Halflife in [ns] of mother
		Double_t	TimeFixed;	///< For 1, decay in steps of halflife, for 0 decay exponential decay
		Double_t	TimeMax;	///< Decay time is varied uo ti TimeMax for TimeFix=1
		Double_t	Beta;	///< Beta parameter (anisotropy)
		Double_t	Theta; ///<Theta in [deg]
		Double_t	Phi;	///<Phi in [deg]
		Double_t 	Temperature;	///< [K] Target temperature
		Double_t 	Time;	///< Decay time of last particle (for TimeFix=1 only)
	
		
	private:
		/**
		* \brief Initialise values
		*/
		void Init()
		{
			RelativeIntensity = 1.;
			Distance = 1.;
			Sigma = 0.;
			Halflife = 1.;
			TimeFixed = 0;
			TimeMax = 500;
			Beta = 0.;
			Theta = 0.;
			Phi = 0.;
			Temperature = 10.;
			Time = 0;
		}
	
	ClassDef(TRemiDelayedDoubleParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


