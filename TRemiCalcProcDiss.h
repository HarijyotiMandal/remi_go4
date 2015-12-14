//
// C++ Interface: TRemiCalcProcDiss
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

#include "TRemiIncludeFunctions.h"
#include "TRemiPxyz.h"
#include "TRemiMomentumParameter.h"
#include "TRemiDissociationParameter.h"
#include "TRemiCalcParameter.h"

#include "ConfigFile.h"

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
		
		void AnalyseDissociation(std::vector<TRemiPxyz> Pr, std::vector<TRemiPxyz> Pe);
		
	protected:
		TRemiMomentumParameter*	fParaMomIon; 	///< Ion momentum parameter object;
		TRemiDissociationParameter*	fParaDiss;	///< Parameter object for dissociation
		TRemiCalcParameter*	fParaCalc;	///< Global parameter object for analysis step
		
		TH1I*	fPz_i; ///< longitudinal momentum
		TH2I*	fPxy_i; ///< transversal momentum
		TH2I*	fPlongPtrans_i;	///< Transverse vs. longitudinal momentum
		TH2I* fPzrPze; ///< Electron vs. Ion longitudinal momentum
		TH2I*	fPion_esum; ///< Momentum of the ion plotted versus energy sum
		TH1I*	fPion; ///< ion momentum absolute
		TH1I*	fPzi_sum; ///< ionic longitudinal momentum sum
		TH1I*	fKer; ///< kinetic energy release
		std::vector<TH2I*>	fKer_En; ///< kinetic energy release vs electron energy
		TH2I*	fKer_En2; ///< kinetic energy release vs electron 2 energy
		TH2I*	fKer_esum; ///< kinetic energy release vs electron energy sum
		std::vector<TH1I*>	fMolTheta; ///< molecular orientation
		std::vector< std::vector<TH1I*> >	fEn_wKER; ///< En w KER condition
		std::vector< std::vector<TH1I*> >	feTheta; ///< electron polar angle
		std::vector< std::vector<TH1I*> >	feThetaMol; ///< electron polar angle w theta_mol cond
		std::vector<TH1F*>	fMolCosTheta; ///< molecular Cos theta
		TH2F*	fKerTheta; ///< kinetic energy release vs ion theta
		
		TRemiPxyz	Po; ///< Projectile momentum
		TRemiPxyz	Pq; ///< Momentum object for momentum transfer
		TRemiPxyz	Pr_original;	///< Contains the uncorrected ion momentum
		TRemiPxyz	Pesum;	///< Momentum sum of the electrons
		
		Double_t	mHistPsumMax;	///< MAximum value in momentum sum (calibration) plots
		Double_t mMASS_RATIO; 		///< Ratio of the ion mass to the total molecule
		Double_t mMASS_FACTOR;		///< inverse reduced mass
		Int_t mNumElec; 			///< No. of electrons
		Int_t mNumIons; 			///< No. of ions
		Int_t mNumKERcond;		///< No. of KER conditions
		Double_t DissEsum;			///< Energy sum for number of electrons
		Double_t Pzsum;				///< Ion longitudinal momentum sum
		Double_t KER;					///< Kinetic Energy Release
		Double_t Theta;				///< Azimuthal angle
		
		TString mNameAdd; ///< String to add to histogram names etc
		
		TGo4WinCond *fcon_przsum; ///< ion longitudinal momentum sum
		TGo4CondArray *fcon_ker; ///< KER condition for molecular orientation
		TGo4WinCond *fcon_thetamol; ///< condition for molecular orientation
		std::vector<TGo4WinCond*>	fcon_en;	///< Conditions on electron energies
	
	ClassDef(TRemiCalcProcDiss, 1);
};

#endif
