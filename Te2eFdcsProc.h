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
#ifndef Te2eFDCSPROCESSOR_H
#define Te2eFDCSPROCESSOR_H

#include "TGo4EventProcessor.h"

#include "UserFunction.h"
#include "Te2ePxyz.h"
#include "Te2eFdcsOrient.h"
#include "Te2eIncludeFunctions.h"

#include <vector>

class Te2eAnlEvent;
class Te2eFdcsEvent;
class Te2eParameter;
class Te2eFdcsParameter;

/**
 * \brief Main class running the Fdcs step
 */
class Te2eFdcsProc : public TGo4EventProcessor, protected Te2eIncludeFunctions
{
	public:
		Te2eFdcsProc() ;
		Te2eFdcsProc(const char* name);
		void e2eFdcsAnalysis(Te2eFdcsEvent* target);
		virtual ~Te2eFdcsProc() ;
	
		vector< vector<TH1F*> >		fFdcs; ///< Fdcs in scattering plane
		vector< vector<TH1F*> >		fPerp; ///< Fdcs in perpendicular plae
		TH2F*		fKarte; ///< Momentum transfer vs. second electron energy
		TH2F*		fScatE2; ///< Scattering angle vs. second electron energy
		TH2F*		fPxy_estreu; ///< Transverse second electron momentum in scattering plane
		TH1F*		fPhi_k; ///< Azimuthal angle of momentum transfer
		TH2F*		fPzr_estreu; ///< Second electron momentum in scattering plane
		TH2F*		fPzr_overl; ///< Second electron momenta overlayed
		vector<TH1F*>		fPzr_cut; ///< Cuts through fPzr_overl
		TH1F*		fKk; ///< Magnitude of momentum transfer
		TH1F*		fScat; ///< Scattering angle;
		vector<TH1F*>		fEn_e; ///< Energy of electrons
		vector< vector<TH2F*> >		f3dplot; ///< 3d plots
		vector< vector<TH1F*> >		fQmag; ///< Magnitude of momentum transfer for this condition
		vector< vector<TH1F*> >		fQtheta; ///< Polar angle of momentum transfer for this condition
		vector< vector<TH2F*> >		fPxy_recoil; ///< transverse momentum of recoil ion
		
		/////////
		Te2eAnlEvent		*fInput; ///< Input event
		TGo4CondArray		*fconar_en_e2; ///< condition array for second electron energy
		TGo4CondArray		*fconar_th_e1; ///< Condition array for scattering angle
		TGo4CondArray		*fconar_polycut; ///< Condition array of polyconditions to select momentum space for each measurement
		TGo4CondArray		*fconar_pr_e2; ///< Condition array defining cuts in fPzr_overl
	
		Int_t mNumScat; ///< No. of scattering angle conditions
		Int_t mNumEnE2; ///< No. of second electron energy conditions 
		Int_t mNumElec; ///< No. of electrons
		Int_t mNumPzrCuts; ///< No. of cuts through fPzr_overl
		
		Te2eFdcsParameter *fParafdcs;
	
		UserFunction *fFunction;
		
		Te2eFdcsOrient *fOriented; ///< handles all spectra related to oriented molecules
		
		Te2ePxyz *Pr; ///< Ion momentum vector
		vector <Te2ePxyz*> Pe; ///< Electron momentum vectors
		Te2ePxyz *Pq; ///< Momentum transfer
		Te2ePxyz *Po; ///< Initial momentum vector of the projectile;
	
	
	ClassDef(Te2eFdcsProc,1);   
};
#endif //Te2eFDCSPROCESSOR_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

