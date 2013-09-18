//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This describes the parameters for a two-layer delayline detector
//----------------------------------------------------------------
#ifndef SPARCEP_H
#define SPARCEP_H

#include "TGo4Parameter.h"

/**
 * \brief Parameter class for Delay line detectors with two layers
 */

class TRemiCEPParameter : public TGo4Parameter 
{

	public:
		
		TRemiCEPParameter() : TGo4Parameter("TRemiCEPParameter")	{ Init(); }
		TRemiCEPParameter(const char* name) : TGo4Parameter(name)	{ Init(); }
		virtual ~TRemiCEPParameter() {}
		
		Float_t scaleX; ///< scaling factor for X potato axis
		Float_t scaleY; ///< scaling factor for Y potato axi 
		Float_t x_shift; ///< translation of x position of the potato
		Float_t y_shift; ///< translation of x position of the potato
		
	private:
		/** \brief Setting default values */
		void Init()
		{
			scaleX=1;
			scaleY=1;
			x_shift=2000;
			y_shift=2000;
		}

	ClassDef(TRemiCEPParameter,1);
};

#endif //SPARCEP_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


