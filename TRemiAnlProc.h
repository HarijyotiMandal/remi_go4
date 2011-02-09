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

#include "TRemiAnlProcMomentum.h"
#include "TRemiPxyz.h"
#include "TRemiAnlProcDiss.h"
#include "TRemiIncludeFunctions.h"
#include "TRemiUnpackEvent.h"
#include "TRemiAnlEvent.h"
#include "TRemiAnlParameter.h"
#include "TRemiMomentumParameter.h"

#include "TGo4EventProcessor.h"
#include "TGo4WinCond.h"

#include "TString.h"

#include <vector>

class TRemiAnlEvent; // This declaration is unavoidable because of a loop inclusion between TRemiAnlProc and TRemiAnlEvent

/**
 * \brief Main class running the Analysis step
 */
class TRemiAnlProc : public TGo4EventProcessor, protected TRemiIncludeFunctions 
{
      
	public:
		TRemiAnlProc() ;
		TRemiAnlProc(const char * name);
		virtual ~TRemiAnlProc() ;
	
		void AnlProcessor(TRemiAnlEvent* target);
	
	private:
		
		TH2I*	fPz_Pzsum;	///< Histogram for longitudinal momentum ion vs. sum
		TH1I*	fPz_sum;	///< Histogram for longitudinal momentum sum
		TH2I*	fPx_Pxsum;	///< Histogram for x-momentum ion vs. sum
		TH1I*	fPx_sum;	///< Histogram for x-momentum sum
		TH2I*	fPy_Pysum;	///< Histogram for y-momentum ion vs. sum
		TH1I*	fPy_sum;	///< Histogram for y-momentum sum
		TH2I*	fPxr_Pxesum;	///< Histogram for ion calibration x-direction
		TH2I*	fPyr_Pyesum;	///< Histogram for ion calibration y-direction
		TH2I*	fPzr_Pzesum;	///< Histogram for ion calibration z-direction
		TH1I*	fE_sum;	///< Histogram showing energy sum
		TH1I*	fE_sum_cres;	///< Histogram showing energt sum with longitudinal momentum sum condition fulfilled.
		TH1I*	fE_sum_cpsum;	///< Histogram showing energt sum with resolution condition fulfilled.
		TH2I*	fPz_en;	///< Histogram for calibration of electron longitudinal momentum
		TH2I*	fEn_pz;	///< Histogram for calibration of electron longitudinal momentum
		TH2I*	fEn_px;	///< Histogram showing energy sum vs. electron x momentum
		TH2I*	fEn_py;	///< Histogram showing energy sum vs. electron y momentum
		TH2I*	fEn1_En2;		///< Histogram showing energy of first electron vs. energy of second electron
		TH2I*	fXYr_input;	///< Display ion position picture as it comes from Unpack step
		TH2I*	fXYr_scaled;	///< Histogram showing ion position after scaling and shifting
		TH1I*	fTr_input;	///< Display ion time-of-flight as it comes from Unpack step
		std::vector<TH1I*>	fRad_e2;	///< Showing radius of electrons to check detection efficiency
		std::vector<TH1I*>	fEne;	///< Showing each electron's energy
		std::vector<TH1I*>	fEne_con_es;	///< Showing each electron's energy with energy sum condition
		
	  // Histograms added for 3rd electron
		TH1I*	fE_sum_triple;
		TH2I*	fEn1_En2_En3;
	  
	  // Histograms after energy sum condition
		TH2I*	fPxy_con_es; ///< Ion transversal momentum with energy sum condition
		TH1I*	fPz_con_es; ///< Ion longitudinal momentum with energy sum condition
		TH1I*	fPz_con_es_diff; ///< Difference spectrum ion longitudinal momentum w-w/o energy sum condition
		
		// Momentum objects
		std::vector<TRemiPxyz>	mMomIon; ///< Momenta of the ions
		std::vector<TRemiPxyz>	mMomElec; ///< Momenta of electrons
		
		TRemiPxyz*	mMomSum; ///< Total momentum sum
		TRemiPxyz*	mMomSumElec;	///< Electron momentum sum
		TRemiPxyz*	mMomProj;	///< Momentum of projectile
		
		// Pictures
		TGo4Picture*	fPi_Esum_Pic; ///< Picture for 1D ion momentum vs energy sum
		
		// Input objects
		std::vector<TRemiXY>	mPosIon;	///< Positions of the ions
		std::vector<TRemiXY>	mPosElec;	///< Positions of the electrons
		std::vector<Double_t>	mTofIon;	///< Times-of-flight of the ions
		std::vector<Double_t>	mTofElec;	///< Times-of-flight of the electrons
	  
		TRemiAnlProcMomentum*	fMomIon;	///< Object handling ion momentum calculation
		TRemiAnlProcMomentum*	fMomElec;	///< Object handling electron momentum calculation
		
		TRemiAnlProcDiss*	fDissociation; ///< Object to calculated momentum from dissociation
		
		TRemiAnlParameter*	fParaAnl;	///< Global parameter for analysis step
		TRemiMomentumParameter*	fParaMomElec;	///< Electron momentum calculation parameter
		TRemiMomentumParameter*	fParaMomIon;	///< Ion momentum calculation parameter
      
		TRemiUnpackEvent  *fInput; ///< Input event
		
		TGo4WinCond		*fcon_psum; ///< Condition on Z momentum sum
		TGo4WinCond		*fcon_esum; ///< Condition on energy sum
		TGo4CondArray	*fcon_res;	///< Condition array to filter low resolution from energy sum
		std::vector<TGo4WinCond*>	fcon_ene;	///< Conditions on electron energies
	
		bool mUseDissociation;	///< Specifies if Dissociation is analysed or not
		bool mUseConparOnline;	///< Specifies if conpar_online is read
	
		Int_t 	mNumElec; ///< No. of electrons to analyse
		Int_t	mNumIon; ///< No. of ions to analyse
		
		Double_t mHistPsumMax; ///< Maximum momentum value in transverse sum plots
		

	ClassDef(TRemiAnlProc,1);
};
#endif //TRemiANLPROCESSOR_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

