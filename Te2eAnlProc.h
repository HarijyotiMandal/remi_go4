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
#ifndef Te2eANLPROCESSOR_H
#define Te2eANLPROCESSOR_H

#include "TGo4EventProcessor.h"
#include "UserFunction.h"

// Global definitions for the analysis

// use this to activate delayline hex-anode as iondetector. If HEX_ION_DETECTOR is not defined, the wedge-and-strip will be used instead
#define HEX_ION_DETECTOR

// number of electrons detected
#define NUM_ELEC 2

// number of ions detected
#define NUM_ION 1




class Te2eUnpackEvent;
class Te2eParameter;
class Te2ePelectronParameter;
class Te2ePionParameter;
class Te2eAnlEvent;
class Te2eAnlConstants;

/**
 * \brief Main class running the Analysis step
 */
class Te2eAnlProc : public TGo4EventProcessor {
      
public:
      Te2eAnlProc() ;
      Te2eAnlProc(const char * name);
      virtual ~Te2eAnlProc() ;

      void e2eEventAnalysis(Te2eAnlEvent* target);

      TH1I             *fSum1;
      TH1I             *fSum2;
      TH1I             *fSum3;
      TH1I             *fCaliSum1;
      TH1I             *fPz_e[3];
      TH2I             *fPzr_e[3];
      TH2I             *fPxy_e[3];
      TH1I             *fPz_r;
      TH2I             *fPxy_r;
      TH2I             *fQ_value;
      TH2I             *fPz_sum;
      TH1I             *fPzsum;
      TH2I             *fPx_Pxsum;
      TH1I             *fPx_sum;
      TH2I             *fPy_Pysum;
      TH1I             *fPy_sum;
      TH2I             *fPxr_esum;
      TH2I             *fPyr_esum;
      TH2I             *fPhi_ToF;
      TH2I             *fPhie_phir;
      TH2I             *fRad_alpha;
      TH1I             *fE_sum;
      TH1I             *fE_sum_cpsum;
      TH2I             *fEn_pz;
      TH2I             *fE_e;
      TH2I             *fXy_r;
	  TH2I             *fXYr_input; ///< Display ion position picture as it comes from Unpack step
      TH1I             *fNewtonI;
	  
	  // Histograms after energy sum condition
		TH2I			*fPxy_con_es;
		TH1I			*fPz_con_es;
	  
      TGraph           *fCaligraph;
      //////e2e
      TGraph		*fxGraph1;
      TGraph		*fxGraph2;
      TMultiGraph*	fxMultiGraph;
      TGo4Picture      *fPicPsum;
      /////////
      Te2eUnpackEvent  *fInput;
      Te2ePionParameter    *fParam1;
      Te2eParameter    *fParam2;
      TGo4WinCond      *fcon_psum;
      TGo4WinCond      *fcon_esum;

      Te2ePelectronParameter *fParamome;
      Te2ePionParameter *fParamomr;
      UserFunction *fFunction;
	  
	  Double_t	PR_MAX; ///< [a.u.] Maximum momentum value for recoil ion spectra (all directions)
	  Double_t	PEZ_MIN; ///< [a.u.] Minimum momentum value for electron spectra Z direction
	  Double_t	PEZ_MAX; ///< [a.u.] Maximum momentum value for electron spectra Z direction
	  Double_t	PET_MAX; ///< [a.u.] Maximum momentum value for electron spectra transversal directions

      Double_t	EMASS, ECHARGE, AUP, NANO, MILLI, PI, TWOPI, RAD2DEG, AMU; // physical constants and conversions
      Float_t	EP2EV; // physical constants and conversions
      Float_t	n_twoam, n_twomqu, n_dm, n_arg, n_sqrtarg; // constants for Newton method
      Float_t	petrans_const; // constant for transversial electron momentum calculation
      Float_t	pelong_thelp, pelong_p; // constants for old longitudinal electron momentum calculation
      Float_t	prtrans_const; // constant for transversial ion momentum calculation
      Float_t	prlong_const; // constant for longitudinal ion momentum calculation

   ClassDef(Te2eAnlProc,1);
};
#endif //Te2eANLPROCESSOR_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

