//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This class describes a global parameter class for the Calc step
//----------------------------------------------------------------
#ifndef TREMIANLPARAMETER_ELEC_CAL_H
#define TREMIANLPARAMETER_ELEC_CAL_H

#include "TGo4Parameter.h"

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Global parameter class for the Analysis step
*/
class TRemiCalcParameterElecCal : public TGo4Parameter
{
	public:
		TRemiCalcParameterElecCal();
		TRemiCalcParameterElecCal(const char* name);
		
		~TRemiCalcParameterElecCal();
		
		void Init();
			
		Double_t energy_offset;	///< [eV] Electron offset energy for picture (Mask); put here 1st reliable harmonic band
		Double_t energy_dist;	///< [eV] Electron energy distance for Picture (Mask)
		Double_t height1;	///< [cts] line height
		Double_t height2;	///< [cts] line height

	ClassDef(TRemiCalcParameterElecCal, 1);
};

#endif
