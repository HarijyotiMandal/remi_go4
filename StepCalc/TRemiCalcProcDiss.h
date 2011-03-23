//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This class moves electron momenta from impact ionization into a molecular frame if this is defined by a fragment ion
//----------------------------------------------------------------
#ifndef TE2EANLDISS_H
#define TE2EANLDISS_H

#include "Parameters/TRemiMomentumParameter.h"
#include "Parameters/TRemiDissociationParameter.h"
#include "Parameters/TRemiCalcParameter.h"
#include "../Core/TRemiIncludeFunctions.h"
#include "../Core/Point/TRemiPxyz.h"

#include "../Core/Extern/ConfigFile.h"

#include "TString.h"
#include "TH1.h"
#include "TH2.h"

#include <vector>

/**
 * \brief Handles momentum of dissociated molecules
 *
 */
class TRemiCalcProcDiss : protected TRemiIncludeFunctions
{
	public:
		TRemiCalcProcDiss();
		TRemiCalcProcDiss(ConfigFile *CalcConf, TString NameAdd = "");
	
		~TRemiCalcProcDiss();
		
		void AnalyseDissociation(TRemiPxyz Pr, std::vector<TRemiPxyz> Pe);
		
	protected:
		TRemiMomentumParameter*	fParaMomIon; 	///< Ion momentum parameter object;
		TRemiDissociationParameter*	fParaDiss;	///< Parameter object for dissociation
		TRemiCalcParameter*	fParaCalc;	///< Global parameter object for analysis step
		
		TH1*	fPz_i; ///< longitudinal momentum
		TH2*	fPxy_i; ///< transversal momentum
		TH2I*	fPion_esum; ///< Momentum of the ion plotted versus energy sum
		
		TH2I*	fPcal_Diss_x;	///< Calibration histogram in x for dissociative events
		TH2I*	fPcal_Diss_y;	///< Calibration histogram in x for dissociative events
		TH2I*	fPcal_Diss_z;	///< Calibration histogram in x for dissociative events
		
		TRemiPxyz	Po; ///< Projectile momentum
		TRemiPxyz	Pq; ///< Momentum object for momentum transfer
		TRemiPxyz	Pr_original;	///< Contains the uncorrected ion momentum
		TRemiPxyz	Pesum;	///< Momentum sum of the electrons
		
		Double_t	mHistPsumMax;	///< MAximum value in momentum sum (calibration) plots
		Double_t mMASS_RATIO; ///< Ratio of the ion mass to the total molecule
		Int_t mNumElec; ///< No. of electrons
		
		TString mNameAdd; ///< String to add to histogram names etc
	
	ClassDef(TRemiCalcProcDiss, 1);
};

#endif
