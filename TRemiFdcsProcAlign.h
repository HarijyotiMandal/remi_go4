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
		
		void AnalyseEvent(TRemiPxyz *Pr, TRemiPxyz *Pe1, TRemiPxyz *Pe2, TRemiFdcsParameter *ParaFdcs, Float_t scale_current=1);
		
	protected:
		void Init(ConfigFile *FdcsConfig = 0);
		
		TGo4CondArray *fconar_theta_m; ///< Condition Array for molecular axis polar angle
		TGo4CondArray *fconar_phi_m; ///< Condition Array for molecular axis azimuthal angle
		TGo4CondArray *fconar_scat; ///< Condition Array for scattering angle
		TGo4CondArray *fconar_en_e2; ///< Condition Array for second electron energy
		
		TGo4WinCond	*fcon_mom;	///< Condition on the absolute momentum value to choose for aligned analysis
		
		TH1F *fPhiM; ///< Azimuthal angle of molecular axis
		TH1F *fMomM;	///< Absolute momentum of fragment ion
		
		TH1F *fThetaM_pav; ///< Polar angle of molecular axis for averaged phi_M
		vector<TH1F*>	fThetaE1_pav; ///< Angular distribution of first electron for averaged phi_M and varied theta_M
		vector<TH1F*>	fEnE1_pav; ///< Energy distribution of first electron for averaged phi_M and varied theta_M
		vector<TH1F*>	fEnE2_pav; ///< Energy distribution of second electron for averaged phi_M and varied theta_M
		
		vector< vector< vector<TH1F*> > > fCopl_pav; ///< Coplanar hdcs for averaged phi angles
		vector< vector< vector<TH1F*> > > fPerp_pav; ///< Perpendicular hdcs for averaged phi angles
		
		vector<TH1F*>	fThetaE1_3A; ///< Angular distribution of first electron for 3 axes orientations
		vector<TH1F*>	fEnE1_3A; ///< Energy distribution of first electron for 3 axes orientations
		vector<TH1F*>	fEnE2_3A; ///< Energy distribution of second electron for 3 axes orientations
		
		vector< vector< vector<TH1F*> > > fCopl_3A; ///< Coplanar fdcs for 3 axes orientations
		vector< vector< vector<TH1F*> > > fPerp_3A; ///< Perpendicular fdcs for 3 axes orientations

		vector<TH1F*>	fThetaM; ///< Polar angle of molecular axis for each phi_M
		vector< vector<TH1F*> >	fThetaE1; ///< Angular distribution of first electron for varied phi_M and theta_M
		vector< vector<TH1F*> >	fEnE1; ///< Energy distribution of first electron for varied phi_M and theta_M
		vector< vector<TH1F*> >	fEnE2; ///< Energy distribution of second electron for varied phi_M and theta_M
		
		Int_t	mNumAlign;	///< No. of alignments to study
		
		vector<Double_t>	mAlignPhi;	///< Phi angles of molecular axis
		vector<Double_t>	mAlignTheta;	///< Theta angles of molecular axis
		
		vector< vector< vector<TH1F*> > > fCopl_Align;	///< Coplanar fdcs for aligned molecules
		vector< vector< vector<TH1F*> > > fPerp_Align;	///< Perpendicular plane fdcs for for aligned molecules
		vector< vector< vector<TH1F*> > > fNorm_Align;	///< Normal plane fdcs for aligned molecules
		vector< vector< vector<TH2F*> > > f3dplot_Align;	///< 3D plots for aligned molecules

		vector< vector< vector< vector<TH1F*> > > > fCopl; ///< Coplanar fdcs 
		vector< vector< vector< vector<TH1F*> > > > fPerp; ///< Perpendicular fdcs 
		
		Int_t mNumThetaM;	///< No. of molecular axis polar angle conditions
		Int_t mNumPhiM;	///< No. of molecular axis azimuthal angle conditions
		Int_t mNumScat;	///< No. of scattering angle conditions
		Int_t mNumEn2;	///< No. of second electron energy conditions
		


	ClassDef(TRemiFdcsProcAlign, 1);
};

#endif
