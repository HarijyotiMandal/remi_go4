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
#include <vector>

class Te2eAnlEvent;
class Te2eFdcsEvent;
class Te2eParameter;
class Te2eFdcsParameter;

/**
 * \brief Main class running the Fdcs step
 */
class Te2eFdcsProc : public TGo4EventProcessor 
{
	public:
		Te2eFdcsProc() ;
		Te2eFdcsProc(const char* name);
		void e2eFdcsAnalysis(Te2eFdcsEvent* target);
		virtual ~Te2eFdcsProc() ;
	
		TH1F             *fFdcs[15][15];
		TH1F             *fPerp[15][15];
		TH1F             *fFdcs_ion[15][15];
		TH1F             *fPerp_ion[15][15];
		TH2F             *fKarte;
		TH2F			 *fScatE2;
		TH2F             *fPxy_estreu;
		TH1F             *fPhi_k;
		TH2F             *fPzr_estreu;
		TH2F             *fPzr_overl;
		TH1F             *fPzr_cut[5];
		TH2F             *fPzr_en;
		TH2F             *fDx_dt;
		TH1F             *fKk;
		TH1F             *fScat;
		TH1F             *fEn_e[2];
		TH2F             *f3dplot[15][15];
		TH2F             *f3dplot_ion[15][15];
		TH1F             *fQmag[15][15];
		TH1F             *fQtheta[15][15];
		TH2F             *fPxy_recoil[15][15];
		TH2F             *fFdcs_vs_q[15];
		TH2F             *fPerp_vs_q[15];
		/////////
		Te2eAnlEvent  *fInput;
		TGo4CondArray    *fconar_kk;
		TGo4CondArray    *fconar_en_e2;
		TGo4CondArray    *fconar_th_e1;
		TGo4CondArray    *fconar_polycut;
		TGo4CondArray    *fconar_pr_e2;
	
		Int_t	angles, energies;
		
		Te2eFdcsParameter *fParafdcs;
	
		UserFunction *fFunction;
		
		Te2ePxyz *Pr; ///< Contains ion momenta
		
		// Members related with dissociation and recoil-ion dependent electron spectra
		TH1F			*fTheta_i; ///< Polar angle of recoil ion in molecular frame
		TGo4CondArray	*fConar_th_i; ///< Window Condition array to select different ion angles
		Int_t			ion_angles; ///< No. of ion angles selected by fConar_th_i
		vector<TH1F*>	fTheta_e1_ci; ///< Angular distribution of first electron depending on ion angle conditions
		vector<TH1F*>	fEn_e1_ci; ///< Energy distribution of first electron depending on ion angle conditions
		vector<TH1F*>	fEn_e2_ci; ///< Energy distribution of second electron depending on ion angle conditions
	
		TH1F *fSinustest;
	
	
	ClassDef(Te2eFdcsProc,1);   
};
#endif //Te2eFDCSPROCESSOR_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

