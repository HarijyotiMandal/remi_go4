
#ifndef SPARSPEC_H
#define SPARSPEC_H

#include "TGo4Parameter.h"

/**
 * \brief Parameters for the spectrometer
 */
class TRemiSpectParameter : public TGo4Parameter 
{
	
	public:
		TRemiSpectParameter() : TGo4Parameter("TRemiSpectParameter")	{ Init(); }  
		TRemiSpectParameter(const char* name) : TGo4Parameter(name)	{ Init(); } 
		virtual ~TRemiSpectParameter() {}
		
		Float_t	AccelLength;	///< [cm]
		Float_t	DriftLength;	///< [cm]
		Float_t Voltage;	///< [V]
		Float_t MagneticField;	///< [Gs]
		Float_t MagneticTheta;	///< Theta of magnetic field
		Float_t MagneticPhi;	///< Phi of magnetic field
		
	private:
		/**
		* \brief Initialise values
		*/
		void Init()
		{
			AccelLength = 10;
			DriftLength = 0;
			Voltage = 1;
			MagneticField = 0;
			MagneticTheta =0;
			MagneticPhi = 0.;
		}
	
	ClassDef(TRemiSpectParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


