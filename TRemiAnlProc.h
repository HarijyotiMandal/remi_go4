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
		Int_t 	mNumElec; 		///< No. of electrons to analyse
		Int_t	mNumIon; 		///< No. of ions to analyse
		Int_t	mNumPos; 		///< No. of positrons to analyse
		// Some usefull constants
		Double_t 	pelong_thelp;	///< help constants for old longitudinal momentum calculation (electron)
		Double_t 	pplong_thelp;	///< help constants for old longitudinal momentum calculation (positron)
		Double_t 	prlong_const;	///< help constants for old longitudinal momentum calculation (ion)
		Double_t	n_twomqu_e;	///< help constant
		Double_t	n_twomqu_p;	///< help constant
		Double_t 	n_twomqu_r;	///< help constant
		Double_t	EMASS ;		///< Electron rest mass
		Double_t	ECHARGE ;	///< Elementary charge
		Double_t	NANO ;		///< alias for 10^-9
		Double_t	MILLI;		///< alias for 10^-3
		Double_t	PI;		///< alias for pi
		Double_t	AUP;		///< momentum conversion a.u. to SI
		Double_t	AMU;
		// Histograms 
		TH2I*         	fXy_r;	 	///< Histogram showing ion position picture		
		// Momentum sum histograms
		TH2I*		fPz_Pzsum;	///< Histogram for longitudinal momentum recoil ion vs. momentum sum
		TH1I*   	fPz_sum;   	///< Histogram for longitudinal momentum sum
		TH1I*   	fPz_sum_minusProj;	///< Histogram for longitudinal momentum sum minus Projectile momentum
		TH2I* 		fPx_Pxsum;      ///< Histogram for x-momentum ion vs. sum
		TH1I*           fPx_sum;        ///< Histogram for x-momentum sum
		TH2I*           fPy_Pysum;      ///< Histogram for y-momentum ion vs. sum
		TH1I*           fPy_sum;        ///< Histogram for y-momentum sum
		TH2I*           fPxr_Pxepsum;   ///< Histogram for ion calibration x-direction
		TH2I*           fPyr_Pyepsum;   ///< Histogram for ion calibration y-direction
		TH2I*		fPzr_Pzepsum;   ///< Histogram for ion calibration z-direction
		TH2I*		fPxp_Pxr;	///< Histogram x-momentum ion vs. x-momentum positron
		TH2I*		fPxp_Pxe;	///< Histogram x-momentum electron vs. x-momentum positron
		TH2I*		fPxe_Pxr;	///< Histogram x-momentum ion vs. x-momentum electron
		TH2I*		fPyp_Pyr;	///< Histogram y-momentum ion vs. y-momentum positron
		TH2I*		fPzp_Pzr;	///< Histogram z-momentum ion vs. x-momentum positron
		TH2I*		fPzp_Pze;	///< Histogram z-momentum electron vs. x-momentum positron
		TH2I*		fPze_Pzr;	///< Histogram z-momentum ion vs. x-momentum electron
		// Energy spectra
		TH1I*		fE_sum;         ///< Histogram showing energy sum
		TH1I*		fE_sum_check;	///< Histogram showing energy sum but only events where Newton Iteration is not stopped by first iteration
		TH1I*		fE_sum_pe;         ///< Histogram showing energy sum (but only of positrons and electrons)
		TH2I*		fEn_pz;         ///< Histogram for calibration of electron & positron longitudinal momentum
		TH2I* 		fEn_px;        	///< Histogram showing energy sum vs. electron & positron x momentum
		TH2I* 		fEn_py;        	///< Histogram showing energy sum vs. electron & positron y momentum
		TH2I*           fE_PosElec;     ///< Histogram showing energy of positron vs. energy of electron
		TH1I*		fE_sum_cpsum;	///< Histogram showing energy sum with longitudinal momentum sum condition fulfilled.	
		TH2I*		fEnSumPosElec_MomSumIon;	///< Histogram showing momentum sum of recoil ion vs energy sum of electron and positron
		std::vector<TH1I*>	fEne;	///< Showing each electron's energy
		std::vector<TH1I*>	fEnp;	///< Showing each positron's energy
		std::vector<TH1I*>	fEnr;	///< Showing each recoil ion's energy
		// Check histograms
		TH1I*		fTr_input;	///< Display ion time-of-flight as it comes from Unpack step
		TH2I*		fXYr_input;	///< Display ion position picture as it comes from Unpack step
		TH2I*		fXYr_scaled;	///< Histogram showing ion position after scaling and shifting
		std::vector<TH1I*>	fRad_e2;///< Showing radius of electrons to check detection efficiency
		std::vector<TH1I*>	fRad_p2;///< Showing radius of positrons to check detection efficiency
		TH2I*		fRad_vs_Tof_p;	///< Histogram showing Radius versus Time-of-Flight for positrons
		TH2I*		fRad_vs_Tof_e;	///< Histogram showing Radius versus Time-of-Flight for electrons		
		// Histograms after energy sum condition
		TH2I*		fPxy_con_es; 	///< Ion transversal momentum with energy sum condition
		TH1I*		fPz_con_es; 	///< Ion longitudinal momentum with energy sum condition
		// Histograms of T0 received from Newton's method
		TH1I*            fNewtonTofI; 	///< Histogram showing number of Newton iterations per event for Tof iteration
		TH1F*		 fNewtonTo;	///< Histogram showing T0 spectrum received from Newton's method
		// Particels Time-of-Flight spectra
		TH1F*            fTofSpecPos; 	///< Histogram showing Time-of-Flight spectra for positrons
		TH1F*		 fTofSpecElec;	///< Histogram showing Time-of-Flight spectra for electrons
		TH1F*		 fTofSpecIon;	///< Histogram showing Time-of-Flight spectra for recoil ions
		// Time Difference spectra
		TH1F*		 fTdiff_pe; 	///< Histogram showing time difference spectra positron-electron
		TH1F*		 fTdiff_pr; 	///< Histogram showing time difference spectra positron-recoil ion
		TH1F*		 fTdiff_er; 	///< Histogram showing time difference spectra recoil ion-electron
		TH1F*		 fTdiff_pe_final;	///< Histogram showing final time difference spectra positron-electron (all conditions applied and only enabled events)
		TH1F*		 fTdiff_pr_final; 	///< Histogram showing final time difference spectra positron-recoil ion (all conditions applied and only enabled events)
		TH1F*		 fTdiff_er_final; 	///< Histogram showing final time difference spectra recoil ion-electron (all conditions applied and only enabled events)
		TH2I*		 fTdiff_er_vs_pr_final; ///< Histogram showing final time difference spectra recoil ion-electron vs final time difference spectra positron-recoil ion
		TH2I*		fTdiff_pe_vs_pr_final;  ///< Histogram showing final time difference spectra positron-electron vs final time difference spectra positron-recoil ion
		TH2I*		 fTdiff_er_vs_pr; ///< Histogram showing time difference spectra recoil ion-electron vs time difference spectra positron-recoil ion
		TH2I*		 fTdiff_pe_vs_pr;  ///< Histogram showing time difference spectra positron-electron vs time difference spectra positron-recoil ion
		TH2I*		 fTdiff_pe_vs_pr_conXyr;  ///< Histogram showing time difference spectra positron-electron vs time difference spectra positron-recoil ion with position condtion for recoil ion applied
		//Time Difference spectra with Condtions 
		TH1F*		 fTdiff_pe_conXyr;	///< Histogram showing time difference spectra positron-electron with recoil ion PolyCon
		TH1F*		 fTdiff_pr_conXyr;	///< Histogram showing time difference spectra positron-recoil ion with recoil ion PolyCon
		TH1F*		 fTdiff_er_conXyr;  	///< Histogram showing time difference spectra recoil ion-electron with recoil ion PolyCon
		TH2I*          	 fXy_conTdiff_r;	///< Histogram showing ion position picture with time difference conditions
		TH2I*          	 fXy_con_r;	///< Histogram showing ion position picture with time difference and position conditions		
		TH2I*          	 fXy_con_p;	///< Histogram showing positron position picture with time difference and position conditions
		TH2I*          	 fXy_con_e;	///< Histogram showing electron position picture with time difference and position conditions
		// Picture
		TGo4Picture	*fPicCalibration;	///< Picture for calibration of the measurement	
		TH1I*		fPlong_p1;		///< Histogram necessary for calibration picture	
		TH1I*		fPlong_e1;		///< Histogram necessary for calibration picture
		TH1I*		fPlong_r1;		///< Histogram necessary for calibration picture
		TH2I*		fDummy_rad_alpha_e1;	///< Histogram necessary for calibration picture
		// Member objects (momentum, position, TOF) of ions
		std::vector<TRemiPxyz*>	mMomIon; 	///< Momenta of the ions
		std::vector<TRemiXY*>	mPosIon;	///< Positions of the ions
		std::vector<Double_t>	mTofIon;	///< Times-of-flight of the ions
		// Member objects (momentum, position, TOF) of electrons
		std::vector<TRemiPxyz*>	mMomElec;	///< Momenta of electrons
		std::vector<TRemiXY*>	mPosElec;	///< Positions of the electrons
		std::vector<Double_t>	mTofElec;	///< Times-of-flight of the electrons
		// Member objects (momentum, position, TOF) of positrons
		std::vector<TRemiPxyz*>	mMomPos;	///< Momenta of positrons
		std::vector<TRemiXY*>	mPosPos;	///< Positions of the positrons
		std::vector<Double_t>	mTofPos;	///< Times-of-flight of the positrons
		
		TRemiPxyz*	mMomSum; 		///< Total momentum sum
		TRemiPxyz*	mMomSum_minusProj;	///< Total momentum sum minus projectile momentum
		TRemiPxyz*	mMomSumElecPos;		///< Momentum sum for positron and electron hit
		TRemiPxyz*	mMomProj;		///< Momentum of projectile
		TRemiAnlProcMomentum*	fMomElec;	///< Object handling electron momentum calculation
		TRemiAnlProcMomentum*	fMomPos;		///< Object handling positron momentum calculation
		TRemiAnlProcMomentum*	fMomIon;	///< Object handling ion momentum calculation	
	  	
	  	//TRemiAnlProcDiss		*fDissociation; ///< Object to calculated momentum from dissociation
      
		TRemiUnpackEvent  *fInput; ///< Input event
		
		// Conditions
		TGo4WinCond      *fcon_psum; 		///< Condition on Z momentum sum
		TGo4WinCond      *fcon_esum; 		///< Condition on energy sum
		TGo4WinCond      *fcon_tdiffpr; 	///< Condition on time difference (positron-ion)
		TGo4WinCond      *fcon_tdiffer; 	///< Condition on time difference (electron-ion)
		TGo4PolyCond	 *fcon_ionXY; 		///< Condition for recoil position in Analysis step (time difference condition already applied)
		TGo4PolyCond	 *fcon_ionXYpos;	///< Condition for recoil position for ion position (time difference condition already applied)
		std::vector<TGo4WinCond*>	fcon_ene;	///< Conditions on electron energies
		std::vector<TGo4WinCond*>	fcon_enp;	///< Conditions on positron energies
		// Parameter
		TRemiAnlParameter*      fParaAnl;       ///< Global parameter for analysis step
                TRemiMomentumParameter* fParaMomElec;  	///< Parameter object for electron momentum calculation
                TRemiMomentumParameter* fParaMomIon;   	///< Parameter object for ion momentum calculation
                TRemiMomentumParameter* fParaMomPos; 	///< Parameter object for positron momentum calculation
		TRemiNewtonParameter *fParaNewtIter;	///< Parameter object for time origin with Newton's method
		
		UserFunction *fFunction;
	
		bool mUseDissociation;
		
		Double_t mHistPsumMax; ///< Maximum momentum value in transverse sum plots
		
	ClassDef(TRemiAnlProc,1);
};
#endif //TRemiANLPROCESSOR_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

