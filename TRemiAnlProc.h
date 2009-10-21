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

#include "TRemiXY.h"
#include "TRemiPxyz.h"
#include "TRemiIncludeFunctions.h"
#include "UserFunction.h"
#include "TRemiUnpackEvent.h"
#include "TRemiAnlParameter.h"
#include "TRemiNewtonParameter.h"
#include "TRemiAnlProcMomentum.h"

class TRemiAnlEvent; // This declaration is unavoidable because of a loop inclusion between TRemiAnlProc and TRemiAnlEvent

/**
 * \brief Main class running the Analysis step
 * 
 * \todo Remove dependence from UserFunction, replace AzimuthalAngle() and RotateXY() by the methods provided by TRemiXY and TRemiPxyz
 */
class TRemiAnlProc : public TGo4EventProcessor, protected TRemiIncludeFunctions 
{
      
	public:
		TRemiAnlProc() ;
		TRemiAnlProc(const char * name);
		virtual ~TRemiAnlProc() ;
	
		void AnlProcessor(TRemiAnlEvent* target);
	
	private:
		Int_t 	mNumElec2; 		///< No. of slow (second) electrons to analyse
		Int_t	mNumIon; 		///< No. of ions to analyse
		Int_t	mNumElec1; 		///< No. of fast (first) electron to analyse
		// Some usefull constants
		Double_t 	pe1long_thelp;	///< help constants for old longitudinal momentum calculation (electron1)
		Double_t 	pe2long_thelp;	///< help constants for old longitudinal momentum calculation (electron2)
		Double_t 	prlong_const;	///< help constants for old longitudinal momentum calculation (ion)
		Double_t	n_twomqu_e1;	///< help constant
		Double_t	n_twomqu_e2;	///< help constant
		Double_t 	n_twomqu_r;	///< help constant
		Double_t	EMASS ;		///< Electron rest mass
		Double_t	ECHARGE ;	///< Elementary charge
		Double_t	NANO ;		///< alias for 10^-9
		Double_t	MILLI;		///< alias for 10^-3
		Double_t	PI;		///< alias for pi
		Double_t	AUP;		///< momentum conversion a.u. to SI
		Double_t	AMU;
		// Histograms used in previous version
		TH2I*          	fPhi_ToF;	///< Histogram showing azimuthal angle of positron vs ToF
		TH2I*           fPhie_phir;	///< Histogram showing Mutual angle recoil ion - positron
		TH2I*         	fXy_r;	 	///< Histogram showing ion position picture		
		// Momentum sum histograms
		TH2I*		fPz_Pzsum;	///< Histogram for longitudinal momentum recoil ion vs. momentum sum
		TH1I*   	fPz_sum;   	///< Histogram for longitudinal momentum sum
		TH1I*   	fPz_sum_minusProj;	///< Histogram for longitudinal momentum sum minus Projectile momentum
		TH2I* 		fPx_Pxsum;      ///< Histogram for x-momentum ion vs. sum
		TH1I*           fPx_sum;        ///< Histogram for x-momentum sum
		TH2I*           fPy_Pysum;      ///< Histogram for y-momentum ion vs. sum
		TH1I*           fPy_sum;        ///< Histogram for y-momentum sum
		TH2I*           fPxr_Pxe1e2sum;   ///< Histogram for ion calibration x-direction
		TH2I*           fPyr_Pye1e2sum;   ///< Histogram for ion calibration y-direction
		TH2I*		fPzr_Pze1e2sum;   ///< Histogram for ion calibration z-direction
		TH2I*		fPxe1_Pxr;	///< Histogram x-momentum ion vs. x-momentum positron
		TH2I*		fPye1_Pyr;	///< Histogram y-momentum ion vs. y-momentum positron
		// Energy spectra
		TH1I*		fE_sum;         ///< Histogram showing energy sum
		TH1I*		fE_sum_check;	///< Histogram showing energy sum but only events where Newton Iteration is not stopped by first iteration
		TH2I*		fEn_pz;         ///< Histogram for calibration of electron & positron longitudinal momentum
		TH2I* 		fEn_px;        	///< Histogram showing energy sum vs. electron & positron x momentum
		TH2I* 		fEn_py;        	///< Histogram showing energy sum vs. electron & positron y momentum
		TH2I*           fE_Elec1Elec2;     ///< Histogram showing energy of positron vs. energy of electron
		TH1I*		fE_sum_cpsum;	///< Histogram showing energy sum with longitudinal momentum sum condition fulfilled.	
		std::vector<TH1I*>	fEne1;	///< Showing each fast electron's energy
		std::vector<TH1I*>	fEne2;	///< Showing each slow electron's energy
		// Check histograms
		TH1I*		fTr_input;	///< Display ion time-of-flight as it comes from Unpack step
		TH2I*		fXYr_input;	///< Display ion position picture as it comes from Unpack step
		TH2I*		fXYr_scaled;	///< Histogram showing ion position after scaling and shifting
		std::vector<TH1I*>	fRad_e12;///< Showing radius of fast electrons to check detection efficiency
		std::vector<TH1I*>	fRad_e22;///< Showing radius of slow electrons to check detection efficiency
		TH2I*		fRad_vs_Tof_e1;	///< Histogram showing Radius versus Time-of-Flight for fast electrons
		TH2I*		fRad_vs_Tof_e2;	///< Histogram showing Radius versus Time-of-Flight for slow electrons		
		// Histograms after energy sum condition
		TH2I*		fPxy_con_es; 	///< Ion transversal momentum with energy sum condition
		TH1I*		fPz_con_es; 	///< Ion longitudinal momentum with energy sum condition
		// Histograms of T0 received from Newton's method
		TH1I*            fNewtonTofI; 	///< Histogram showing number of Newton iterations per event for Tof iteration
		TH1F*		 fNewtonTo;	///< Histogram showing T0 spectrum received from Newton's method
		// Particels Time-of-Flight spectra
		TH1F*            fTofSpecElec1; ///< Histogram showing Time-of-Flight spectra for fast electrons
		TH1F*		 fTofSpecElec2;	///< Histogram showing Time-of-Flight spectra for slow electrons
		TH1F*		 fTofSpecIon;	///< Histogram showing Time-of-Flight spectra for recoil ions
		// Time Difference spectra
		TH1F*		 fTdiff_e1e2; 	///< Histogram shwoing time difference spectra fast&slow electrons
		TH1F*		 fTdiff_e1r; 	///< Histogram showing time difference spectra first electron-recoil ion
		TH1F*		 fTdiff_e2r; 	///< Histogram showing time difference spectra second electron-recoil ion
		TH1F*		 fTdiff_e1e2_final;	///< Histogram showing final time difference spectra fast&slow electrons (all conditions applied and only enabled events)
		TH1F*		 fTdiff_e1r_final; 	///< Histogram showing final time difference spectra first electron-recoil ion (all conditions applied and only enabled events)
		TH1F*		 fTdiff_e2r_final; 	///< Histogram showing final time difference spectra recoil ion- second electron (all conditions applied and only enabled events)
		//Time Difference spectra with Condtions
		TH1F*		 fTdiff_e1e2_conXyr;	///< Histogram showing time difference spectra fast&slow electrons with recoil ion PolyCon
		TH1F*		 fTdiff_e1r_conXyr;	///< Histogram showing time difference spectra first electron-recoil ion with recoil ion PolyCon
		TH1F*		 fTdiff_e2r_conXyr;  	///< Histogram showing time difference spectra 2nd electron - recoil ion with recoil ion PolyCon
		TH2I*          	 fXy_conTdiff_r;	///< Histogram showing ion position picture with time difference conditions
		TH2I*          	 fXy_con_r;	///< Histogram showing ion position picture with time difference and position conditions		
		TH2I*          	 fXy_con_e1;	///< Histogram showing 1st electron position picture with time difference and position conditions
		TH2I*          	 fXy_con_e2;	///< Histogram showing 2nd electron position picture with time difference and position conditions
		// Picture
		TGo4Picture    	 *fnewton; 		///< Picture for Newton Iteration calibration
		// Member objects (momentum, position, TOF) of ions
		std::vector<TRemiPxyz*>	mMomIon; 	///< Momenta of the ions
		std::vector<TRemiXY*>	mPosIon;	///< Positions of the ions
		std::vector<Double_t>	mTofIon;	///< Times-of-flight of the ions
		// Member objects (momentum, position, TOF) of  slow electrons
		std::vector<TRemiPxyz*>	mMomElec2;	///< Momenta of electrons
		std::vector<TRemiXY*>	mPosElec2;	///< Positions of the electrons
		std::vector<Double_t>	mTofElec2;	///< Times-of-flight of the electrons
		// Member objects (momentum, position, TOF) of fast electrons
		std::vector<TRemiPxyz*>	mMomElec1;	///< Momenta of fast electrons
		std::vector<TRemiXY*>	mPosElec1;	///< Positions of the fast electrons
		std::vector<Double_t>	mTofElec1;	///< Times-of-flight of fast electrons
		
		TRemiPxyz*	mMomSum; 		///< Total momentum sum
		TRemiPxyz*	mMomSum_minusProj;	///< Total momentum sum minus projectile momentum
		TRemiPxyz*	mMomSumElec1Elec2;		///< Electron momentum sum
		TRemiPxyz*	mMomProj;		///< Momentum of projectile
		TRemiAnlProcMomentum*	fMomElec2;	///< Object handling slow electron momentum calculation
		TRemiAnlProcMomentum*	fMomElec1;		///< Object handling positron momentum calculation
		TRemiAnlProcMomentum*	fMomIon;	///< Object handling ion momentum calculation	
	  	
	  	//TRemiAnlProcDiss		*fDissociation; ///< Object to calculated momentum from dissociation
      
		TRemiUnpackEvent  *fInput; ///< Input event
		
		// Conditions
		TGo4WinCond      *fcon_psum; 		///< Condition on Z momentum sum
		TGo4WinCond      *fcon_esum; 		///< Condition on energy sum
		TGo4WinCond      *fcon_tdiffe1r; 	///< Condition on time difference (1st electron-ion)
		TGo4WinCond      *fcon_tdiffe2r; 	///< Condition on time difference (2nd electron-ion)
		TGo4PolyCond	 *fcon_ionXY; 		///< Condition for recoil position in Analysis step (time difference condition already applied)
		TGo4PolyCond	 *fcon_ionXYpos;	///< Condition for recoil position for ion position (time difference condition already applied)
		std::vector<TGo4WinCond*>	fcon_ene1;	///< Conditions on fast electron energies
		std::vector<TGo4WinCond*>	fcon_ene2;	///< Conditions on slow electron energies
		// Parameter
		TRemiAnlParameter*      fParaAnl;       ///< Global parameter for analysis step
                TRemiMomentumParameter* fParaMomElec2;  	///< Parameter object for electron momentum calculation
                TRemiMomentumParameter* fParaMomIon;   	///< Parameter object for ion momentum calculation
                TRemiMomentumParameter* fParaMomElec1; 	///< Parameter object for positron momentum calculation
		TRemiNewtonParameter *fParaNewtIter;	///< Parameter object for time origin with Newton's method
		
		UserFunction *fFunction;
	
		bool mUseDissociation;
		
		Double_t mHistPsumMax; ///< Maximum momentum value in transverse sum plots
		
	ClassDef(TRemiAnlProc,1);
};
#endif //TRemiANLPROCESSOR_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

