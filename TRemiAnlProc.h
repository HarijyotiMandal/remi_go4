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
#include "TRemiAnlParameter.h"
#include "TRemiPelectronParameter.h"
#include "TRemiPpositronParameter.h"
#include "TRemiPionParameter.h"
#include "TRemiNewtonParameter.h"
#include "TRemiAnlProcMomentum.h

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
		// Histograms used in previous version
		TH2I*    	fQ_value;	///< Histogram showing Q-Value 
		TH2I*          	fPhi_ToF;	///< Histogram showing azimuthal angle of positron vs ToF
		TH2I*           fPhie_phir;	///< Histogram showing Mutual angle recoil ion - positron
		TH2I*         	fXy_r;	 	///< Histogram showing ion position picture		
		// Momentum sum histograms
		TH2I*		fPz_Pzsum;	///< Histogram for longitudinal momentum recoil ion vs. momentum sum
		TH1I*   	fPz_sum;   	///< Histogram for longitudinal momentum sum
		TH2I* 		fPx_Pxsum;      ///< Histogram for x-momentum ion vs. sum
		TH1I*           fPx_sum;        ///< Histogram for x-momentum sum
		TH2I*           fPy_Pysum;      ///< Histogram for y-momentum ion vs. sum
		TH1I*           fPy_sum;        ///< Histogram for y-momentum sum
		TH2I*           fPxr_Pxepsum;   ///< Histogram for ion calibration x-direction
		TH2I*           fPyr_Pyepsum;   ///< Histogram for ion calibration y-direction
		TH2I*		fPzr_Pzepsum;   ///< Histogram for ion calibration z-direction
		// Energy spectra
		TH1I*		fE_sum;         ///< Histogram showing energy sum
		TH2I*		fEn_pz;         ///< Histogram for calibration of electron & positron longitudinal momentum
		TH2I* 		fEn_px;        	///< Histogram showing energy sum vs. electron & positron x momentum
		TH2I* 		fEn_px;        	///< Histogram showing energy sum vs. electron & positron y momentum
		TH2I*           fE_PosElec;     ///< Histogram showing energy of positron vs. energy of electron
		TH1I*		fE_sum_cpsum;	///< Histogram showing energy sum with longitudinal momentum sum condition fulfilled.	
		std::vector<TH1I*>	fEne;	///< Showing each electron's energy
		std::vector<TH1I*>	fEnp;	///< Showing each positron's energy
		// Check histograms
		TH1I*		fTr_input;	///< Display ion time-of-flight as it comes from Unpack step
		TH2I*		fXYr_input;	///< Display ion position picture as it comes from Unpack step
		TH2I*		fXYr_scaled;	///< Histogram showing ion position after scaling and shifting
		std::vector<TH1I*>	fRad_e2;///< Showing radius of electrons to check detection efficiency
		std::vector<TH1I*>	fRad_p2;///< Showing radius of positrons to check detection efficiency		
		// Histograms after energy sum condition
		TH2I*		fPxy_con_es; 	///< Ion transversal momentum with energy sum condition
		TH1I*		fPz_con_es; 	///< Ion longitudinal momentum with energy sum condition
		// Histograms of T0 received from Newton's method
		TH1I*            fNewtonTofI; 	///< Histogram showing number of Newton iterations per event for Tof iteration
		TH1F*		 fNewtonTo;	///< Histogram showing T0 spectrum received from Newton's method
		// Time Difference spectra
		TH1F*		 fTdiffpe; 	///< Histogram shwoing time difference spectra positron-electron
		TH1F*		 fTdiffpr; 	///< Histogram showing time difference spectra positron-recoil ion
		TH1F*		 fTdiffre; 	///< Histogram showing time difference spectra recoil ion-electron
		//Time Difference spectra with Condtions
		TH1F*		 fTdiffpe_conXyr;	///< Histogram showing time difference spectra positron-electron with recoil ion PolyCon
		TH1F*		 fTdiffpr_conXyr;	///< Histogram showing time difference spectra positron-recoil ion with recoil ion PolyCon
		TH1F*		 fTdiffre_conXyr;  	///< Histogram showing time difference spectra recoil ion-electron with recoil ion PolyCon
		TH2I*          	 fXy_conTdiff_r;	///< Histogram showing ion position picture with time difference conditions		
		// Picture
		TGo4Picture    	 *fnewton; 		///< Picture for Newton Iteration calibration
		
		// Momentum objects
		std::vector<TRemiPxyz*>	Pr; ///< Momenta of the ions
		std::vector<TRemiPxyz*>	Pe; ///< Momenta of electrons
		std::vector<TRemiPxyz*>	Pp; ///< Momenta of positrons
	  
		TRemiAnlProcDiss		*fDissociation; ///< Object to calculated momentum from dissociation
      
		TRemiUnpackEvent  *fInput; ///< Input event
		
		//Conditions
		TGo4WinCond      *fcon_psum; ///< Condition on Z momentum sum
		TGo4WinCond      *fcon_esum; ///< Condition on energy sum
		TGo4WinCond      *fcon_tdiffpr; ///< Condition on time difference (positron-ion)
		TGo4WinCond      *fcon_tdiffre; ///< Condition on time difference (electron-ion)
		TGo4PolyCond	 *fcon_ionXY; ///< Condition for recoil position in Analysis step (time difference condition already applied)
		
		TRemiAnlParameter*      fParaAnl;       
                TRemiMomentumParameter* fParaMomElec;  ///< Parameter object for electron momentum calculation
                TRemiMomentumParameter* fParaMomIon;   ///< Parameter object for ion momentum calculation
                TRemiMomentumParameter* fParaMomPosi;  ///< Parameter object for positron momentum calculation
		TRemiNewtonParameter *fParanewt;       ///< Parameter object for time origin with Newton's method
		
		UserFunction *fFunction;
	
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
		
		Double_t mHistPsumMax;  ///< maximum value to plot transverse momentum sum

	ClassDef(TRemiAnlProc,1);
};
#endif //TRemiANLPROCESSOR_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

