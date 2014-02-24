//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		Global parameter class for te Finish step
//----------------------------------------------------------------
#ifndef SPARFDCS_H
#define SPARFDCS_H

#include "TGo4Parameter.h"

#define __ARRAYSIZE__ 100
#define __MEVX__ 5
#define __MEVY__ 10

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Parameter class for the Finish step
 *
 * It is rather empty at the beginning. You can add properties here as you modify the Finish step to your needs.
 */
class TRemiFinishParameter : public TGo4Parameter
{

	public:
		TRemiFinishParameter();
		TRemiFinishParameter(const char* name);
		virtual ~TRemiFinishParameter();
		void Init();

		// This is where you can add more parameters. They are just defined in the following manner:
		// Type	name	///< Description

		Float_t	P_Proj;	///< [a.u.] Momentum of the projectile
		Int_t Ion_mass; ///< [a.u.] mass of ion
		// Int_t Ion_charge; ///< [a.u.] charge of ion

	ClassDef(TRemiFinishParameter,1);
};

#endif //SPARFDCS_H








