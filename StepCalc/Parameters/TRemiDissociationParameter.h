//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This describes the parameters for calculating electron momentum in the molecular frame
//----------------------------------------------------------------
#ifndef TREMIDISSOCIATIONPARAMETER_H
#define TREMIDISSOCIATIONPARAMETER_H

#include "TGo4Parameter.h"

/**
 * \brief Parameter class for handling dissociation in the analysis step
*/
class TRemiDissociationParameter : public TGo4Parameter
{
	public:
		TRemiDissociationParameter() : TGo4Parameter("RemiDissociationParameter")	{ Init(); }
		TRemiDissociationParameter(const char* name): TGo4Parameter(name)	{ Init(); }
		
		~TRemiDissociationParameter()	{}
		
		Int_t MOL_MASS;	///< [au] mass of the total molecule
		
	private:
		/** \brief Setting default values */
		void Init()
		{
			MOL_MASS = 2*1823;
		}
		
	ClassDef(TRemiDissociationParameter, 1);
};

#endif
