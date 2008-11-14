//
// C++ Interface: Te2eAnlDiss
//
// Description: 
//
//
// Author: Arne Senftleben <arne.senftleben@mpi-hd.mpg.de>, (C) 2008
//
// Copyright: See COPYING file that comes with this distribution
//
//
#ifndef TE2EANLDISS_H
#define TE2EANLDISS_H

#include <vector>

#include "TString.h"
#include "TH1.h"
#include "TH2.h"

#include "Te2eIncludeFunctions.h"
#include "Te2ePxyz.h"
#include "Te2ePionParameter.h"
#include "Te2ePelectronParameter.h"

#include "ConfigFile.h"

/**
 * \brief Handles momentum of dissociated molecules
 *
 */
class Te2eAnlDiss : protected Te2eIncludeFunctions
{
	public:
		Te2eAnlDiss();
		Te2eAnlDiss(ConfigFile *AnlConf, Te2ePionParameter *ParaMomIon, Te2ePelectronParameter *ParaMomElec, TString NameAdd = "");
	
		~Te2eAnlDiss();
		
		void AnalyseDissociation(Te2ePxyz *Pr, vector<Te2ePxyz*> Pe);
		
	protected:
		Te2ePionParameter	*fParaMomIon; ///< Ion momentum parameter object;
		
		TH1*	fPz_i; ///< longitudinal momentum
		TH2*	fPxy_i; ///< transversal momentum
		
		Te2ePxyz	Po; ///< Projectile momentum
		Te2ePxyz	Pq; ///< temporary momentum object for momentum transfer
		
		Double_t mMASS_RATIO; ///< Ratio of the ion mass to the total molecule
		Int_t mNumElec; ///< No. of electrons
		
		TString mNameAdd; ///< String to add to histogram names etc
	
	ClassDef(Te2eAnlDiss, 1);
};

#endif
