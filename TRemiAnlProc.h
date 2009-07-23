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
#ifndef TRemiANLPROCESSOR_H
#define TRemiANLPROCESSOR_H

#include <vector>

#include "TGo4EventProcessor.h"

#include "TRemiPxyz.h"
#include "TRemiAnlProcDiss.h"
#include "TRemiIncludeFunctions.h"
#include "UserFunction.h"
#include "TRemiUnpackEvent.h"
#include "TRemiPelectronParameter.h"
#include "TRemiPpositronParameter.h"
#include "TRemiPionParameter.h"
#include "TRemiNewtonParameter.h"

// Global definitions for the analysis

// use this to activate delayline hex-anode as iondetector. If HEX_ION_DETECTOR is not defined, the wedge-and-strip will be used instead
#define HEX_ION_DETECTOR

// number of electrons detected
#define NUM_ELEC 1

// number of ions detected
#define NUM_ION 1

// number of positrons detected
#define NUM_POS 1

class TRemiAnlEvent; // This declaration is unavoidable because of a loop inclusion between TRemiAnlProc and TRemiAnlEvent

/**
 * \brief Main class running the Analysis step
 * 
 * \todo Remove dependence from UserFunction, replace AzimuthalAngle() and RotateXY() by the methods provided by TRemiXY and TRemiPxyz
 * \todo move particle number declaration from preprocessor statements to config file, as done in Hexion branch.
 */
class TRemiAnlProc : public TGo4EventProcessor, protected TRemiIncludeFunctions 
{
      
	public:
		TRemiAnlProc() ;
		TRemiAnlProc(const char * name);
		virtual ~TRemiAnlProc() ;
	
		void AnlProcessor(TRemiAnlEvent* target);
	
	private:
		
		TH1I             *fSum1;
		TH1I             *fSum2;
		TH1I             *fSum3;
		TH1I             *fCaliSum1;
		TH1I             *fPz_e[3];
		TH2I             *fPzr_e[3];
		TH2I             *fPxy_e[3];
		TH1I             *fPz_p[3];
		TH2I             *fPzr_p[3];
		TH2I             *fPxy_p[3];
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
		TH2I             *fXy_r; ///< Ion position picture
		TH2I             *fXYr_input; ///< Display ion position picture as it comes from Unpack step
		TH2I             *fXy_conTdiff_r; ///< Ion position picture with time difference conditions
		TH1I             *fNewtonMomEi; ///< Number of Newton iterations per event for momentum calculation
		TH1I             *fNewtonMomRi; ///< Number of Newton iterations per event for momentum calculation
		TH1I             *fNewtonMomPi; ///< Number of Newton iterations per event for momentum calculation
		TH1I             *fNewtonTofI; ///< Number of Newton iterations per event for Tof iteration
		TH1F		 *fNewtonTo;
		TH1F		 *fTdiffpe; ///< Time difference spectra positron-electron
		TH1F		 *fTdiffpr; ///< Time difference spectra positron-recoil ion
		TH1F		 *fTdiffre; ///< Time difference spectra recoil ion-electron	
		TH1F		 *fTdiffpe_conXyr;  ///< Time difference spectra positron-electron polyCon for position picutre of recoil ion applied
		TH1F		 *fTdiffpr_conXyr;  ///< Time difference spectra positron-recoil ion polyCon for position picutre of recoil ion applied
		TH1F		 *fTdiffre_conXyr;  ///< Time difference spectra recoil ion-electron polyCon for position picutre of recoil ion applied	
		
		// Picture
		TGo4Picture		 *fnewton; ///< Picture for Newton Iteration calibration
		
		// Histograms after energy sum condition
		TH2I			*fPxy_con_es; ///< Ion transversal momentum with energy sum condition
		TH1I			*fPz_con_es; ///< Ion longitudinal momentum with energy sum condition
		
		// Momentum objects
		std::vector<TRemiPxyz*>	Pr; ///< Momenta of the ions
		std::vector<TRemiPxyz*>	Pe; ///< Momenta of electrons
		std::vector<TRemiPxyz*>	Pp; ///< Momenta of positrons
	  
		TRemiAnlProcDiss		*fDissociation; ///< Object to calculated momentum from dissociation
      
		TRemiUnpackEvent  *fInput; ///< Input event
		
		TGo4WinCond      *fcon_psum; ///< Condition on Z momentum sum
		TGo4WinCond      *fcon_esum; ///< Condition on energy sum
		TGo4WinCond      *fcon_tdiffpr; ///< Condition on time difference (positron-ion)
		TGo4WinCond      *fcon_tdiffre; ///< Condition on time difference (electron-ion)
		TGo4PolyCond	 *fcon_ionXY; ///< Condition for recoil position in Analysis step (time difference condition already applied)
	
		TRemiPelectronParameter *fParamome; ///< Parameter object for electron momentum calculation
		TRemiPpositronParameter *fParamomp; ///< Parameter object for positron momentum calculation 
		TRemiPionParameter *fParamomr; ///< Parameter object for ion momentum calculation
		TRemiNewtonParameter *fParanewt; ///< Parameter object for time origin with NI
		UserFunction *fFunction;
		
		Double_t	mHistPionMax; ///< [a.u.] Maximum momentum value for recoil ion spectra (all directions)
		Double_t	PEZ_MIN; ///< [a.u.] Minimum momentum value for electron spectra Z direction
		Double_t	PEZ_MAX; ///< [a.u.] Maximum momentum value for electron spectra Z direction
		Double_t	PET_MAX; ///< [a.u.] Maximum momentum value for electron spectra transversal directions
		
		bool mUseDissociation;
	
		Double_t	EMASS, IMASS, ECHARGE, ICHARGE, AUP, NANO, MILLI, PI, TWOPI, RAD2DEG, AMU; // physical constants and conversions
		Float_t		EP2EV; // physical constants and conversions
		Float_t		np_twoam, np_twomqu, np_dm, ne_twoam, ne_twomqu, ne_dm, n_arg, n_sqrtarg; // constants for Newton method
		Double_t 	ni_twoam, ni_twomqu, ni_dm, ni_arg, ni_sqrtarg; // constants for Newton method
		Float_t		petrans_const; ///< constant for transversial electron momentum calculation
		Float_t 	pptrans_const; ///< constant for transversial positron momentum calculation
		Float_t		pelong_thelp, pelong_p; // constants for old longitudinal electron momentum calculation
		Float_t		prtrans_const; ///< constant for transversial ion momentum calculation
		Float_t		prlong_const; ///< constant for longitudinal ion momentum calculation
		
		Int_t 	mNumElec; ///< No. of electrons to analyse
		Int_t	mNumIon; ///< No. of ions to analyse
		Int_t	mNumPos; ///< No. of positrons to analyse

	ClassDef(TRemiAnlProc,1);
};
#endif //TRemiANLPROCESSOR_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

