//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This class describes a global parameter class for the Calc step
//----------------------------------------------------------------
#ifndef TREMIANLPARAMETER_H
#define TREMIANLPARAMETER_H

#include "TGo4Parameter.h"

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Global parameter class for the Analysis step
*/
class TRemiCalcParameter : public TGo4Parameter
{
	public:
		TRemiCalcParameter();
		TRemiCalcParameter(const char* name);
		
		~TRemiCalcParameter();
		
		void Init();
		
		Float_t	P_Proj;	///< [a.u.] Momentum of the projectile (in z-direction)
	
	ClassDef(TRemiCalcParameter, 1);
};

#endif
