
#ifndef SPARELECTRON_H
#define SPARELECTRON_H

#include "TGo4Parameter.h"

/**
 * \brief Parameters for classifying an ion species
 */
class TRemiElectronParameter : public TGo4Parameter 
{
	
	public:
		TRemiElectronParameter() : TGo4Parameter("TRemiElectronParameter")	{ Init(); }  
		TRemiElectronParameter(const char* name) : TGo4Parameter(name)	{ Init(); } 
		virtual ~TRemiElectronParameter() {}
		
		Double_t	RelativeIntensity;	///< Relative production rate of this species
		Double_t	Energy;	///< [a.u.] nominal energy of observed channel
		Double_t	Beta;	///< Beta parameter (anisotropy)
		Double_t	Theta; ///<Theta in [deg]
		Double_t	Phi;	///<Phi in [deg]
		
	private:
		/**
		* \brief Initialise values
		*/
		void Init()
		{
			RelativeIntensity = 1.;
			Energy = 0.;
			Beta = 0.;
			Theta = 0.;
			Phi = 0.;
		}
	
	ClassDef(TRemiElectronParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


