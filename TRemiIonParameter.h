
#ifndef SPARION_H
#define SPARION_H

#include "TGo4Parameter.h"

/**
 * \brief Parameters for classifying an ion species
 */
class TRemiIonParameter : public TGo4Parameter 
{
	
	public:
		TRemiIonParameter() : TGo4Parameter("TRemiIonParameter")	{ Init(); }  
		TRemiIonParameter(const char* name) : TGo4Parameter(name)	{ Init(); } 
		virtual ~TRemiIonParameter() {}
		
		Int_t	Mass;
		Int_t	Charge;
		Double_t  Position; ///< Deviation (sigma) from mean position [a.u.]
		
	private:
		/**
		* \brief Initialise values
		*/
		void Init()
		{
			Mass = 1;
			Charge = 1;
			Position = 0.;
		}
	
	ClassDef(TRemiIonParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


