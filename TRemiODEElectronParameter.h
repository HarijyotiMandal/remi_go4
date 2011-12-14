
#ifndef SPARODEElectron_H
#define SPARODEElectron_H

#include "TGo4Parameter.h"

/**
 * \brief Parameters for the atomic ODE velocity
 */
class TRemiODEElectronParameter : public TGo4Parameter 
{
	
	public:
		TRemiODEElectronParameter() : TGo4Parameter("TRemiODEElectronParameter")	{ Init(); }  
		TRemiODEElectronParameter(const char* name) : TGo4Parameter(name)	{ Init(); } 
		virtual ~TRemiODEElectronParameter() {}
		
		Double_t	Epsilon;	///< When Electron is within [Length,Length*(1+Epsilon)]
		Double_t	Precision; ///< Target precision of RK4 (if distance < 1a.u.this needs to be reduced)
		
	private:
		/**
		* \brief Initialise values
		*/
		void Init()
		{
			Epsilon = 0.00001;
			Precision = 1.e-3;
		}
	
	ClassDef(TRemiODEElectronParameter,1);
};


#endif //SPARODEElectron_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


