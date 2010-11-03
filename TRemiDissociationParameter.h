//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This describes the parameters for calculating electron momentum in the molecular frame
//----------------------------------------------------------------
#ifndef TREMIDISSOCIATIONPARAMETER_H
#define TREMIDISSOCIATIONPARAMETER_H

#include "TGo4Parameter.h"

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Parameter class for handling dissociation in the analysis step
*/
class TRemiDissociationParameter : public TGo4Parameter
{
	public:
		TRemiDissociationParameter();
		TRemiDissociationParameter(const char* name);
		
		~TRemiDissociationParameter();
		
		void Init();
		Int_t PrintParameter(Text_t * n, Int_t) const;
		Bool_t UpdateFrom(TGo4Parameter *);
		
		Int_t MOL_MASS;	///< [au] mass of the total molecule
		Double_t SmallDissMom;	///< [au] max. value for "small" dissociation momentum
		
	
	ClassDef(TRemiDissociationParameter, 1);
};

#endif
