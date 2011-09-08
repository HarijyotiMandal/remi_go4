
#ifndef SPARBEAM_H
#define SPARBEAM_H

#include "TGo4Parameter.h"

/**
 * \brief Parameters for the momentum of a single ion
 */
class TRemiBeamParameter : public TGo4Parameter 
{
	
	public:
		TRemiBeamParameter() : TGo4Parameter("TRemiBeamParameter")	{ Init(); }  
		TRemiBeamParameter(const char* name) : TGo4Parameter(name)	{ Init(); } 
		virtual ~TRemiBeamParameter() {}
		
		Double_t	Velocity;	///< Beam velocity in [m/s]
		Double_t	Theta; ///<Theta in [deg]
		Double_t	Phi;	///<Phi in [deg]
		
	private:
		/**
		* \brief Initialise values
		*/
		void Init()
		{
			Velocity = 0;
			Theta = 90;
			Phi = 270;
		}
	
	ClassDef(TRemiBeamParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


