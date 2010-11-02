//
// C++ Interface: TRemiFdcsProcAlign
//
// Description: 
//
//
// Author: Arne Senftleben <arne.senftleben@mpi-hd.mpg.de>, (C) 2008
//
// Copyright: See COPYING file that comes with this distribution
//
//
#ifndef TE2EFDCSORIENT_H
#define TE2EFDCSORIENT_H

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
class TRemiFdcsProcAlign : protected TRemiIncludeFunctions
{
	
	public:

		TRemiFdcsProcAlign();
		TRemiFdcsProcAlign(ConfigFile *FdcsConf);
		~TRemiFdcsProcAlign();
		
		void AnalyseEvent(TRemiPxyz *Pr, TRemiPxyz *Pe1, TRemiPxyz *Pe2, TRemiPxyz *Pq, TRemiFdcsParameter *ParaFdcs, Float_t scale_current=1);
		
	protected:
		void Init(ConfigFile *FdcsConfig = 0);
		
		TGo4CondArray *fconar_theta_m; ///< Condition Array for molecular axis polar angle
		TGo4CondArray *fconar_scat; ///< Condition Array for scattering angle
		TGo4CondArray *fconar_en_e2; ///< Condition Array for second electron energy
		TGo4CondArray *fconar_theta_e2;	///< Condition array for second electron polar angle
		
		TGo4WinCond	*fcon_mom;	///< Condition on the absolute momentum value to choose for aligned analysis
		
		TH1F *fPhiM; ///< Azimuthal angle of molecular axis
		TH1F *fMomM;	///< Absolute momentum of fragment ion
		TH1F	*fMomXCut;	///< Cut of momentum distribution along x-axis
		TH1F	*fMomYCut;	///< Cut of momentum distribution along y-axis
		TH1F	*fMomZCut;	///< Cut of momentum distribution along z-axis
		TH2F *fEnI_EnE2;	///< Ion energy vs. emitted electron energy
		
		std::vector<TH1F*>	fMomM_e2;	///< Absolute ion momentum in dependence of second electron energy
		
		TH1F *fThetaM_pav; ///< Polar angle of molecular axis for averaged phi_M
		std::vector<TH1F*>	fThetaE1_pav; ///< Angular distribution of first electron for averaged phi_M and varied theta_M
		std::vector<TH1F*>	fEnE1_pav; ///< Energy distribution of first electron for averaged phi_M and varied theta_M
		std::vector<TH1F*>	fEnE2_pav; ///< Energy distribution of second electron for averaged phi_M and varied theta_M
		
		std::vector< std::vector< std::vector<TH1F*> > > fCopl_pav; ///< Coplanar hdcs for averaged phi angles
		std::vector< std::vector< std::vector<TH1F*> > > fPerp_pav; ///< Perpendicular hdcs for averaged phi angles
		
		Int_t	mNumAlign;	///< No. of alignments to study
		
		std::vector<Double_t>	mAlignPhi;	///< Phi angles of molecular axis
		std::vector<Double_t>	mAlignTheta;	///< Theta angles of molecular axis
		
		std::vector<TH1F*>	fThetaE1_Align; ///< Angular distribution of first electron for aligned molecules
		std::vector<TH1F*>	fEnE1_Align; ///< Energy distribution of first electron for aligned molecules
		std::vector<TH1F*>	fEnE2_Align; ///< Energy distribution of second electron for aligned molecules
		std::vector<TH2F*>	fEnI_EnE2_Align; ///< Emergy of ion vs. second electron energy for aligned molecules
		
		std::vector< std::vector<TH1F*> >	fThetaE1_En_Align; ///< Angular distribution of first electron for aligned molecules at different energies
		
		std::vector< std::vector< std::vector<TH1F*> > > fCopl_Align;	///< Coplanar fdcs for aligned molecules
		std::vector< std::vector< std::vector<TH1F*> > > fPerp_Align;	///< Perpendicular plane fdcs for for aligned molecules
		std::vector< std::vector< std::vector<TH1F*> > > fNorm_Align;	///< Normal plane fdcs for aligned molecules
		std::vector< std::vector< std::vector<TH2F*> > > f3dplot_Align;	///< 3D plots for aligned molecules
		std::vector< std::vector< std::vector<TH2F*> > > f3dplotSchulz_Align;	///< 3D plots for aligned molecules
		
		std::vector<TH1F*>	fThetaE1_qAlign; ///< Angular distribution of first electron for aligned molecules with respect to q
		std::vector<TH1F*>	fEnE1_qAlign; ///< Energy distribution of first electron for aligned molecules with respect to q
		std::vector<TH1F*>	fEnE2_qAlign; ///< Energy distribution of second electron for aligned molecules with respect to q
		std::vector<TH2F*>	fEnI_EnE2_qAlign; ///< Emergy of ion vs. second electron energy for aligned molecules with respect to q
		
		std::vector< std::vector<TH1F*> >	fThetaE1_En_qAlign; ///< Angular distribution of first electron for aligned molecules at different energies
		
		std::vector< std::vector< std::vector<TH1F*> > > fCopl_qAlign;	///< Coplanar fdcs for aligned molecules with respect to q
		std::vector< std::vector< std::vector<TH1F*> > > fPerp_qAlign;	///< Perpendicular plane fdcs for for aligned molecules with respect to q
		std::vector< std::vector< std::vector<TH1F*> > > fNorm_qAlign;	///< Normal plane fdcs for aligned molecules with respect to q
		std::vector< std::vector< std::vector<TH2F*> > > f3dplot_qAlign;	///< 3D plots for aligned molecules with respect to q
		std::vector< std::vector< std::vector<TH2F*> > > f3dplotSchulz_qAlign;	///< 3D plots for aligned molecules with respect to q
		
		Int_t	mNumOrien;	///< No. of orientations to study
		
		std::vector<Double_t>	mOrienPhi;	///< Phi angles of molecular axis
		std::vector<Double_t>	mOrienTheta;	///< Theta angles of molecular axis
		
		std::vector<TH1F*>	fThetaE1_Orien; ///< Angular distribution of first electron for oriented molecules
		std::vector<TH1F*>	fEnE1_Orien; ///< Energy distribution of first electron for oriented molecules
		std::vector<TH1F*>	fEnE2_Orien; ///< Energy distribution of second electron for oriented molecules
		
		std::vector< std::vector< std::vector<TH1F*> > > fCopl_Orien;	///< Coplanar fdcs for oriented molecules
		std::vector< std::vector< std::vector<TH1F*> > > fPerp_Orien;	///< Perpendicular plane fdcs for for oriented molecules
		std::vector< std::vector< std::vector<TH1F*> > > fNorm_Orien;	///< Normal plane fdcs for oriented molecules
		std::vector< std::vector< std::vector<TH2F*> > > f3dplot_Orien;	///< 3D plots for oriented molecules
		std::vector< std::vector< std::vector<TH2F*> > > f3dplotSchulz_Orien;	///< 3D plots for oriented molecules
		
		std::vector<TH1F*>	fThetaE1_qOrien; ///< Angular distribution of first electron for oriented molecules with respect to q
		std::vector<TH1F*>	fEnE1_qOrien; ///< Energy distribution of first electron for oriented molecules with respect to q
		std::vector<TH1F*>	fEnE2_qOrien; ///< Energy distribution of second electron for oriented molecules with respect to q
		
		std::vector< std::vector< std::vector<TH1F*> > > fCopl_qOrien;	///< Coplanar fdcs for oriented molecules with respect to q
		std::vector< std::vector< std::vector<TH1F*> > > fPerp_qOrien;	///< Perpendicular plane fdcs for for oriented with respect to q molecules
		std::vector< std::vector< std::vector<TH1F*> > > fNorm_qOrien;	///< Normal plane fdcs for oriented molecules with respect to q
		std::vector< std::vector< std::vector<TH2F*> > > f3dplot_qOrien;	///< 3D plots for oriented molecules with respect to q
		std::vector< std::vector< std::vector<TH2F*> > > f3dplotSchulz_qOrien;	///< 3D plots for oriented molecules with respect to q
		
		std::vector< std::vector< std::vector<TH2F*> > >	fMol_Theta2;	///< 3d Plots of molecular alignment for different kinematics including different second electron emission angles
		
		std::vector< std::vector<TH1F*> >	fMol_Theta;	///< Plots of molecular polar angle for different kinematics
		std::vector< std::vector<TH1F*> >	fMol_Phi;	///< Plots of molecular azimuthal angle for different kinematics
		std::vector< std::vector<TH2F*> >	fMol;	///< 3d Plots of molecular alignment for different kinematics
		std::vector< std::vector<TH1F*> >	fMol_Qangle;	///< Plots of angle between molecular axis and q for different kinematics
		std::vector< std::vector<TH1F*> >	fMol_QangleSym;	///< Plots of angle between molecular axis and q for different kinematics

		std::vector<TH1F*>	fMol_Theta_scat;	///< Plots of molecular polar angle for different scattering angles
		std::vector<TH1F*>	fMol_Phi_scat;	///< Plots of molecular azimuthal angle for different scattering angles
		std::vector<TH2F*>	fMol_scat;	///< 3d Plots of molecular alignment for different scattering angles
		std::vector<TH1F*>	fMol_Qangle_scat;	///< Plots of angle between molecular axis and q for different scattering angles
		std::vector<TH1F*>	fMol_QangleSym_scat;	///< Plots of angle between molecular axis and q for different scattering angles

		std::vector<TH1F*>	fMol_Theta_en;	///< Plots of molecular polar angle for different second electron energies
		std::vector<TH1F*>	fMol_Phi_en;	///< Plots of molecular azimuthal angle for different second electron energies
		std::vector<TH2F*>	fMol_en;	///< 3d Plots of molecular alignment for different second electron energies
		std::vector<TH1F*>	fMol_Qangle_en;	///< Plots of angle between molecular axis and q for different second electron energies
		std::vector<TH1F*>	fMol_QangleSym_en;	///< Plots of angle between molecular axis and q for different second electron energies
		
		std::vector<TH1F*>	fTheta_en;

		TH1F*	fMol_Theta_all;	///< Plots of molecular polar angle 
		TH1F*	fMol_Phi_all;	///< Plots of molecular azimuthal angle 
		TH2F*	fMol_all;	///< 3d Plots of molecular alignment 
		TH1F*	fMol_Qangle_all;	///< Plots of angle between molecular axis and q
		TH1F*	fMol_QangleSym_all;	///< Plots of angle between molecular axis and q
		
		TH1F*	fTheta_e2;	///< Plot of second electron coplanar polar angle

		
		Int_t mNumThetaM;	///< No. of molecular axis azimuthal angle conditions
		Int_t mNumScat;	///< No. of scattering angle conditions
		Int_t mNumEn2;	///< No. of second electron energy conditions
		Int_t mNumTheta2;	///< No. of second electorn polar angle conditions
		
		Int_t mIonMass;	///< Mass of the ion in au


	ClassDef(TRemiFdcsProcAlign, 1);
};

#endif
