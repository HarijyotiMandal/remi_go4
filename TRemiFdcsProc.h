//---------------------------------------------------------------
//        Go4 Release Package v2.8-0 (build 20800) 
//                      23-Sep-2004
//---------------------------------------------------------------
//	 The GSI Online Offline Object Oriented (Go4) Project
//	 Experiment Data Processing at DVEE department, GSI
//---------------------------------------------------------------
//
//Copyright (C) 2000- Gesellschaft f. Schwerionenforschung, GSI
//                    Planckstr. 1, 64291 Darmstadt, Germany
//Contact:            http://go4.gsi.de
//----------------------------------------------------------------
//This software can be used under the license agreements as stated
//in Go4License.txt file which is part of the distribution.
//----------------------------------------------------------------
#ifndef TRemiFDCSPROCESSOR_H
#define TRemiFDCSPROCESSOR_H

#include "TRemiFdcsProcScale.h"
#include "TRemiFdcsParameter.h"
#include "TRemiElasticParameter.h"
#include "TRemiFdcsProcAlign.h"
#include "TRemiFdcsProcCoulomb.h"
#include "TRemiCalcEvent.h"
#include "TRemiIncludeFunctions.h"
#include "TH2Fsmooth.h"
#include "TRemiPxyz.h"

#include "TRemiFdcsProcRandom.h"

#include "TGo4EventProcessor.h"

#include "TArrow.h"
#include "TCrown.h"

#include <vector>

class TRemiFdcsEvent; // This declaration is unavoidable because of a loop inclusion between TRemiFdcsProc and TRemiFdcsEvent

/**
 * \brief Main class running the Fdcs step
 */
class TRemiFdcsProc : public TGo4EventProcessor, protected TRemiIncludeFunctions
{
	public:
		TRemiFdcsProc() ;
		TRemiFdcsProc(const char* name);
		virtual ~TRemiFdcsProc();
		virtual Bool_t BuildEvent(TGo4EventElement* dest);
		/** This method checks if event class is suited for the source */
		virtual Bool_t CheckEventClass(TClass* fl);
	
	private:
		void ElasticScattering (TRemiPxyz* pvec, Double_t &theta, Double_t &phi);
		// --------------------------------------------------------------------------------------------------------------
		TH2F*		fKarte; ///< Momentum transfer vs. second electron energy
		TH2F*		fScatE2; ///< Scattering angle vs. second electron energy
		TH2F*		fPxy_estreu; ///< Transverse second electron momentum in scattering plane
		TH1F*		fPhi_k; ///< Azimuthal angle of momentum transfer
		TH2F*		fPzr_estreu; ///< Second electron momentum in scattering plane
		TH2F*		fPzr_eperp; ///< Second electron momentum in perpendicular plane
		TH2F*		fPzr_overl; ///< Second electron momenta overlayed
		TH1F*		fKk; ///< Magnitude of momentum transfer
		TH1F*		fScat; ///< Scattering angle;
		TH2F*		fScatPzion; ///< Scattering angle vs. ion longitudinal momentum
		TH1F*		fscale; ///< Applied scale factors
		TH1F*		fPsi_all;	///< Angle between projectile beam and electron-electron plane
		TH1F*		fNTheta;	///< Theta distribution for elastic scattering simulation
		TH1F*		fNPhi;	///< Phi distribution for elastic scattering simulation
		TH1F*		fCrossNorm; ///< Cross normalization factors
		TH3F*		fFDCSall;
		std::vector<TH1F*>		fEn_e; ///< Energy of electrons
		std::vector<TH1F*>		fPerpEn_e; ///< Energy of electrons
		std::vector<TH1F*>		fDdcs;	///< Ddcs integrated over E2
		std::vector< std::vector<TH1F*> >		fFdcs; ///< Fdcs in scattering plane
		std::vector< std::vector<TH1F*> >		fPerp; ///< Fdcs in perpendicular plane
		std::vector< std::vector<TH1F*> >		fNorm; ///< Fdcs in normal plane
		std::vector< std::vector<TH1F*> >		fqNorm; ///< Fdcs in plane perpendicular to momentum transfer
		std::vector< std::vector<TH1F*> >		fqPerp; ///< Fdcs in plane coplanar to momentum transfer, perpendicular to scat. plane
		std::vector< std::vector<TH1F*> >		fNormPhi; ///< Phi angle between electrons in normal plane
		std::vector< std::vector<TH2F*> >		f3dplot; ///< 3d plots
		std::vector< std::vector<TH2F*> >		f3dplotSchulz; ///< 3d plots Schulz's method
		std::vector< std::vector<TH2Fsmooth*> >		f3dplotS; ///< 3d plots smoothed
		std::vector< std::vector<TH1F*> >		fQmag; ///< Magnitude of momentum transfer for this condition
		std::vector< std::vector<TH1F*> >		fQtheta; ///< Polar angle of momentum transfer for this condition
		std::vector< std::vector<TH2F*> >		fPe_copl;	///< Second electron momentum in scattering plane
		std::vector< std::vector<TH2F*> >		fPe_plane;	///< Second electron plane map
		std::vector< std::vector<TH2F*> >		fPxy_recoil;	///< transverse momentum of recoil ion
		std::vector< std::vector<TH2F*> >		fPxz_recoil;	///< Scattering plane momentum of recoil ion
		std::vector< std::vector<TH2F*> >		fPyz_recoil;	///< Perpendicular plane momentum of recoil ion
		std::vector< std::vector<TH2F*> >		fPxy_kick;	///< transverse momentum kick of recoil ion
		std::vector< std::vector<TH2F*> >		fPxz_kick;	///< Scattering plane momentum kick of recoil ion
		std::vector< std::vector<TH2F*> >		fPyz_kick;	///< Perpendicular plane momentum kick of recoil ion
		std::vector< std::vector<TH1F*> >		fP_recoil;	///< Absolute value of ion momentum
		std::vector< std::vector<TH1F*> >		fPsi;	///< Angle between projectile beam and electron-electron plane
		std::vector< std::vector< std::vector <TH1F*> > >		fFdcs_psi;	///< Fcds spectra for a fixed psi angle 
		// --------------------------------------------------------------------------------------------------------------
		Int_t mNumScat; ///< No. of scattering angle conditions
		Int_t mNumEnE2; ///< No. of second electron energy conditions 
		Int_t mNumElec; ///< No. of electrons
		Int_t mNumIon; ///< No. of electrons
		Int_t mNumPzrCuts; ///< No. of cuts through fPzr_overl
		Int_t mNumPsi;	///< No. of Psi angle conditions
		Int_t mNumTheta; ///< No. of Theta bins in Perp plane map
		Double_t theta_inc; ///< Theta increments
		std::vector<Double_t> energy_width; ///< widths of energy conditions
		std::vector<Double_t> scat_width;	///< width of scattering angle condition
		// --------------------------------------------------------------------------------------------------------------
		TRemiCalcEvent		*fInput; ///< Input event
		TGo4CondArray		*fconar_en_e2; ///< condition array for second electron energy
		TGo4CondArray		*fconar_th_e1; ///< Condition array for scattering angle
		TGo4CondArray		*fconar_polycut; ///< Condition array of polyconditions to select momentum space for each measurement
		TGo4CondArray		*fconar_psi;	///< Condition array for Psi angles
		TGo4WinCond			*fcon_mom;	///< Condition on the absolute momentum value to choose for aligned analysis
		// --------------------------------------------------------------------------------------------------------------
		std::vector<TGo4Picture*>	fPzx_coplS; 	///< Picture for coplanar e2 momenta per scattering angle
		std::vector<TGo4Picture*>	fPzx_coplE; 	///< Picture for coplanar e2 momenta per ejection energy
		std::vector<TGo4Picture*>	fPic_copl_S; 	///< Picture for coplanar fdcs per scattering angle
		std::vector<TGo4Picture*>	fPic_perp_S; 	///< Picture for perpendicular fdcs per scattering angle
		std::vector<TGo4Picture*>	fPic_norm_S; 	///< Picture for normal fdcs per scattering angle
		std::vector<TGo4Picture*>	fPic_norm_phi_S; 	///< Picture for phi angle per scattering angle
		std::vector<TGo4Picture*>	fPic_perp_all_S; 	///< Picture for all perpendicular maps
		std::vector<TGo4Picture*>	fPic_copl_E; 	///< Picture for coplanar fdcs per ejection energy
		std::vector<TGo4Picture*>	fPic_perp_E; 	///< Picture for perpendicular fdcs per ejection energy
		std::vector<TGo4Picture*>	fPic_norm_E; 	///< Picture for normal fdcs per ejection energy
		std::vector<TGo4Picture*>	fPic_norm_phi_E; 	///< Picture for phi angle per ejection energy
		std::vector<TGo4Picture*>	fPic_perp_all_E; 	///< Picture for all perpendicular maps
		TGo4Picture			*fPzrTotPic;		///< Pzr overlay with en_e2 condition visualisation
		TArrow 				*line[18];			///< Lines for angle bins
		std::vector<TCrown*> arc;				///< arcs for energy conditions
		// --------------------------------------------------------------------------------------------------------------
		TRemiFdcsParameter *fParafdcs; ///< Parameter Object for Fdcs step
		TRemiElasticParameter *fParaElastic; ///< Parameter Object for Fdcs step
		// --------------------------------------------------------------------------------------------------------------
		bool	mUseAligned;	///< Do analysis for aligned molecules
		TRemiFdcsProcAlign *fAligned; ///< handles all spectra related to aligned molecules
		// --------------------------------------------------------------------------------------------------------------
		bool	mUseCoulomb;	///< Do analysis for coulomb explosion
		TRemiFdcsProcCoulomb *fCoulomb; ///< handles all spectra related to coulomb explosion
		// --------------------------------------------------------------------------------------------------------------
		bool	mUseRndm;	///< Do rndm distribution test
		TRemiFdcsProcRandom *fRndm; ///< handles all spectra related to rndm distribution
		// --------------------------------------------------------------------------------------------------------------
		TRemiPxyz *Pr; ///< Ion momentum vector
		std::vector <TRemiPxyz*> Pe; ///< Electron momentum vectors
		std::vector <Double_t> mRadiusE;	///< Electron radius on detector
		TRemiPxyz *Pq; ///< Momentum transfer
		TRemiPxyz *mPkick; ///< Momentum transfer to ionic system
		TRemiPxyz *Po; ///< Initial momentum std::vector of the projectile;
		TRemiPxyz *mNormal;	///< Normal vector of the electron-electron plane
		TRemiPxyz *mNormalScat;	///< Normal vector of the scattering plane
		// --------------------------------------------------------------------------------------------------------------
		bool	mUseScale;	///< Fill cut histograms for scaling of different measurement sets
		TRemiFdcsProcScale *fScaleCuts;	///< Object handling the scale cut histograms
	
	ClassDef(TRemiFdcsProc,1);   
};
#endif //TRemiFDCSPROCESSOR_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

