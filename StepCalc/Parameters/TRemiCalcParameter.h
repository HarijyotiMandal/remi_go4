//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		This class describes a global parameter class for the Calc step
//----------------------------------------------------------------
#ifndef TREMIANLPARAMETER_H
#define TREMIANLPARAMETER_H

#include "TGo4Parameter.h"

/**
 * \brief Global parameter class for the Calc step
*/
class TRemiCalcParameter : public TGo4Parameter
{
	public:
		TRemiCalcParameter() : TGo4Parameter("RemiCalcParameter")	{ Init(); }
		TRemiCalcParameter(const char* name) : TGo4Parameter(name)	{ Init(); }
		
		~TRemiCalcParameter()	{}
		
		Float_t	P_Proj;	///< [a.u.] Momentum of the projectile (in z-direction)
	
	private:
		/** \brief Setting default values */
		void Init()
		{
			P_Proj = 0.;
		}
	
	ClassDef(TRemiCalcParameter, 1);
};

#endif
