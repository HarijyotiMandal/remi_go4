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

#include "TRemiIncludeFunctions.h"
#include "TRemiCalcEvent.h"
#include "TRemiFinishParameter.h"
#include "TRemiFinishProcAlign.h"
#include "TH2Fsmooth.h"
#include "TRemiPxyz.h"

#include "TGo4EventProcessor.h"

#include <vector>

class TRemiFinishEvent; // This declaration is unavoidable because of a loop inclusion between TRemiFinishProc and TRemiFinishEvent

/**
 * \brief Main class running the Fin step
 */
class TRemiFinishProc : public TGo4EventProcessor, protected TRemiIncludeFunctions
{
public:
    TRemiFinishProc() ;
    TRemiFinishProc(const char* name);
    virtual ~TRemiFinishProc() ;
		virtual Bool_t BuildEvent(TGo4EventElement* dest);

private:
    TH2F*		fKarte; ///< Momentum transfer vs. second electron energy
    TH2F*		fScatE2; ///< Scattering angle vs. second electron energy
    TH2F*		fPxy_estreu; ///< Transverse second electron momentum in scattering plane
    TH1F*		fPhi_k; ///< Azimuthal angle of momentum transfer
    TH2F*		fPzr_estreu; ///< Second electron momentum in scattering plane
    TH2F*		fPzr_overl; ///< Second electron momenta overlayed
    std::vector<TH1F*>		fPzr_cut; ///< Cuts through fPzr_overl
    TH1F*		fKk; ///< Magnitude of momentum transfer
    TH1F*		fScat; ///< Scattering angle;
    TH1F*		fscale; ///< Applied scale factors
    TH1F*		fPsi_all;	///< Angle between projectile beam and electron-electron plane
    std::vector<TH1F*>		fEn_e; ///< Energy of electrons
    std::vector<TH1F*>		fPerpEn_e; ///< Energy of electrons
    std::vector< std::vector<TH1F*> >		fFin; ///< Fin in scattering plane
    std::vector< std::vector<TH1F*> >		fPerp; ///< Fin in perpendicular plane
    std::vector< std::vector<TH1F*> >		fNorm; ///< Fin in normal plane
    std::vector< std::vector<TH2F*> >		f3dplot; ///< 3d plots
    std::vector< std::vector<TH2Fsmooth*> >		f3dplotS; ///< 3d plots smoothed
    std::vector< std::vector<TH1F*> >		fQmag; ///< Magnitude of momentum transfer for this condition
    std::vector< std::vector<TH1F*> >		fQtheta; ///< Polar angle of momentum transfer for this condition
    std::vector< std::vector<TH2F*> >		fPe_copl;	///< Second electron momentum in scattering plane
    std::vector< std::vector<TH2F*> >		fPxy_recoil;	///< transverse momentum of recoil ion
    std::vector< std::vector<TH2F*> >		fPxz_recoil;	///< Scattering plane momentum of recoil ion
    std::vector< std::vector<TH2F*> >		fPyz_recoil;	///< Perpendicular plane momentum of recoil ion
    std::vector< std::vector<TH2F*> >		fPxy_kick;	///< transverse momentum kick of recoil ion
    std::vector< std::vector<TH2F*> >		fPxz_kick;	///< Scattering plane momentum kick of recoil ion
    std::vector< std::vector<TH2F*> >		fPyz_kick;	///< Perpendicular plane momentum kick of recoil ion
    std::vector< std::vector<TH1F*> >		fP_recoil;	///< Absolute value of ion momentum
    std::vector< std::vector<TH1F*> >		fPsi;	///< Angle between projectile beam and electron-electron plane
    std::vector< std::vector< std::vector <TH1F*> > >		fFin_psi;	///< Fcds spectra for a fixed psi angle

    /////////
    TRemiCalcEvent		*fInput; ///< Input event
    TRemiFinishEvent	*poutevt; ///< Output event
    TGo4CondArray		*fconar_en_e2; ///< condition array for second electron energy
    TGo4CondArray		*fconar_th_e1; ///< Condition array for scattering angle
    TGo4CondArray		*fconar_polycut; ///< Condition array of polyconditions to select momentum space for each measurement
    TGo4CondArray		*fconar_pr_e2; ///< Condition array defining cuts in fPzr_overl
    TGo4CondArray		*fconar_psi;	///< Condition array for Psi angles
    TGo4WinCond		*fcon_mom;	///< Condition on the absolute momentum value to choose for aligned analysis

    Int_t mNumScat;	///< No. of scattering angle conditions
    Int_t mNumEnE2;	///< No. of second electron energy conditions
    Int_t mNumElec;	///< No. of electrons
    Int_t mNumIon;	///< No. of ions
    Int_t mNumPzrCuts;	///< No. of cuts through fPzr_overl
    Int_t mNumPsi;	///< No. of Psi angle conditions

    TRemiFinishParameter *fParafdcs; ///< Parameter Object for Fin step

    bool	mUseAligned;	///< Do analysis for aligned molecules
    TRemiFinishProcAlign *fAligned; ///< handles all spectra related to aligned molecules

    std::vector <TRemiPxyz*> Pr; ///< Ion momentum vectors
    std::vector <TRemiPxyz*> Pe; ///< Electron momentum vectors
    std::vector <Double_t> mRadiusE;	///< Electron radius on detector
    TRemiPxyz *Pq; ///< Momentum transfer
    TRemiPxyz *mPkick; ///< Momentum transfer to ionic system
    TRemiPxyz *Po; ///< Initial momentum std::vector of the projectile;
    TRemiPxyz *mNormal;	///< Normal vector of the electron-electron plane
    TRemiPxyz *mNormalScat;	///< Normal vector of the scattering plane


    ClassDef(TRemiFinishProc,1);
};
#endif //TRemiFDCSPROCESSOR_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

