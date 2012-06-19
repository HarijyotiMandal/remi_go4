//
// C++ Interface: TRemiFdcsProcCoulomb
//
// Description: 
//
//
// Author: Arne Senftleben <arne.senftleben@mpi-hd.mpg.de>, (C) 2008
//
// Copyright: See COPYING file that comes with this distribution
//
//
#ifndef TE2EFDCSCOULO_H
#define TE2EFDCSCOULO_H

#include "TRemiIncludeFunctions.h"
#include "TRemiPxyz.h"
#include "TRemiFdcsParameter.h"
#include "TH2Fsmooth.h"

#include "ConfigFile.h"

#include <vector>


/**
 * \brief Handles special Fdcs spectra for the oriented molecule case
 * 
 */
class TRemiFdcsProcCoulomb : protected TRemiIncludeFunctions
{
	
	public:

		TRemiFdcsProcCoulomb();
		TRemiFdcsProcCoulomb(ConfigFile *FdcsConf);
		~TRemiFdcsProcCoulomb();
		
		void AnalyseEvent(TRemiPxyz *Pr, TRemiPxyz *Pe1, TRemiPxyz *Pq, TRemiFdcsParameter *ParaFdcs, Float_t scale_current=1);
		
	protected:
		void Init(ConfigFile *FdcsConfig = 0);
		
		// --- conditions ---
		TGo4CondArray *fconar_theta_m; ///< Condition Array for molecular axis polar angle
		TGo4CondArray *fconar_scat; ///< Condition Array for scattering angle
		TGo4CondArray *fconar_en_e1; ///< Condition Array for first electron energy
		TGo4CondArray *fconar_KER; ///< Condition Array for KER
		// --- histograms ---
		TH1F	*fPhiM; ///< Azimuthal angle of molecular axis
		TH1F	*fEn_E1; 		///< Electron 1 energy
		TH1F	*fQ; 		///< Momentum transfer
		TH1F	*fQ_Theta; 	///< Momentum transfer polar angle
		TH2F 	*fQ_KER; 		///< Momentum transfer vs. KER
		TH1F 	*fKER; ///< KER of fragment ion
		TH1F 	*fMomM; ///< Momentum of fragment ion
		TH1F 	*fThetaM; ///< Theta of fragment ion
		TH1F 	*fScat_C; ///< Theta of electron
		TH2F 	*fThetaM_Scat; ///< Theta of fragment ion vs. e1 scattering angle
		TH2F 	*fEnI_EnE1;	///< Ion energy vs. emitted electron energy
		
		std::vector< std::vector<TH2F*> >	fMol_Scat; ///< Angular dist. of 1st electron for aligned molecules
		std::vector< std::vector<TH2F*> >	fMol_KER; ///< Angular dist. of 1st electron for aligned molecules
		std::vector< std::vector<TH1F*> >	fTheta_KER;		///< Molecular Theta for different KER
		std::vector< std::vector<TH1F*> >	fTheta_e1_KER;		///< 1st electron theta in molecular frame
		std::vector< std::vector<TH1F*> >	fTheta_e1_Mol;		///< 1st electron theta in molecular frame
		std::vector< std::vector<TH1F*> >	fTheta_Scat;		///< Molecular Theta for different scat angle
		std::vector< std::vector<TH1F*> >	fQTheta;		///< Theta q for KER cond
		std::vector< std::vector<TH1F*> >	fQMag;		///< Magitude q for KER cond
		std::vector<TH1F*>	fThetaE1_Coulomb; ///< Angular dist. of 1st electron for aligned molecules
		std::vector<TH1F*>	fEnE1_Coulomb; ///< Energy dist. of 1st electron for aligned molecules
		std::vector<TH1F*>	fTheta_en;

		TH1F*	fMol_Theta_all;	///< Plots of molecular polar angle 
		TH1F*	fMol_Phi_all;	///< Plots of molecular azimuthal angle 
		TH2F*	fMol_all;	///< 3d Plots of molecular alignment 
		TH1F*	fMol_Qangle_all;	///< Plots of angle between molecular axis and q
		TH1F*	fMol_QangleSym_all;	///< Plots of angle between molecular axis and q
		
		// --- pictures ---
		std::vector<TGo4Picture*>	fPic_Mol_Theta;	///< Pic for molecular theta angle w/ scat cond.
		std::vector<TGo4Picture*>	fPic_Mol_AxisS;	///< Pic for 2D molecular axis w/ scat cond.
		std::vector<TGo4Picture*>	fPic_Mol_Ker;		///< Pic for moecular axis w/ KER cond.
		std::vector<TGo4Picture*>	fPic_Mol_AxisK;	///< Pic for 2D molecular axis w/ KER cond.

		// --- variables ---
		Int_t	mNumCoulomb;	///< No. of alignments to study
		Int_t mNumThetaM;	///< No. of molecular axis azimuthal angle conditions
		Int_t mNumScat;	///< No. of scattering angle conditions
		Int_t mNumKer;	///< No. of KER conditions
		Int_t mNumEn1;	///< No. of En1 conditions
		std::vector<Double_t>	mCoulombPhi;	///< Phi angles of molecular axis
		std::vector<Double_t>	mCoulombTheta;	///< Theta angles of molecular axis

		Int_t mIonMass;	///< Mass of the ion in au
		
		TRemiPxyz *Pini; ///< Initial momentum std::vector of the projectile;

	ClassDef(TRemiFdcsProcCoulomb, 1);
};

#endif
