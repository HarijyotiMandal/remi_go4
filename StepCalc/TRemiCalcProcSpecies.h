//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This is the header of a class holding ion species names
//----------------------------------------------------------------
#ifndef TREMIANLSPECIES_H
#define TREMIANLSPECIES_H

#include "Parameters/TRemiMomentumParameter.h"
#include "../Core/Extern/ConfigFile.h"
#include "TString.h"
#include <vector>

/**
 * \brief Main class 
*/
class TRemiCalcProcSpecies 
{
	public:
		TRemiCalcProcSpecies(ConfigFile *CalcConf);
		TRemiCalcProcSpecies();
		virtual ~TRemiCalcProcSpecies();
		UShort_t	GetNumIonSpecies() const { return mNumIonSpecies; }
		TString		GetIonSpecies(UShort_t i);
		TString		GetIonSpeciesLong(UShort_t i);
		UInt_t		GetIdentifier(UShort_t i);

	protected:
		TRemiMomentumParameter*	fParaMom;	///< Parameter for momentum calibration and calculation
		UInt_t			mIdentifier;
		UShort_t		mNumIonSpecies;
		std::vector<TString*>	mIonSpecies;
		std::vector<TString*>	mIonSpeciesLong;
};


#endif

