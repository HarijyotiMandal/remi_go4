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

#include "TRemiCalcProcMomentum.h"
#include "TRemiCalcProcDiss.h"
#include "TRemiCalcProcSumSpectra.h"
#include "TRemiCalcEvent.h"
#include "TRemiCalcParameter.h"
#include "TRemiMomentumParameter.h"
#include "TRemiUnpackEvent.h"
#include "TRemiIncludeFunctions.h"
#include "TRemiPxyz.h"

#include "TGo4EventProcessor.h"
#include "TGo4WinCond.h"

#include "TString.h"

#include <vector>

class TRemiCalcEvent; // This declaration is unavoidable because of a loop inclusion between TRemiCalcProc and TRemiCalcEvent

/**
 * \brief Main class running the Analysis step
 */
class TRemiCalcProc : public TGo4EventProcessor, protected TRemiIncludeFunctions 
{
      
	public:
		TRemiCalcProc() ;
		TRemiCalcProc(const char * name);
		virtual ~TRemiCalcProc() ;
		virtual Bool_t BuildEvent(TGo4EventElement* dest);
		/** This method checks if event class is suited for the source */
		virtual Bool_t CheckEventClass(TClass* cl);
	
	private:
		
		TH2I*	fEn1_En2;		///< Histogram showing energy of first electron vs. energy of second electron
		TH2I*	fXYr_input;	///< Display ion position picture as it comes from Unpack step
		TH2I*	fXYr_scaled;	///< Histogram showing ion position after scaling and shifting
		TH1I*	fTr_input;	///< Display ion time-of-flight as it comes from Unpack step
		std::vector<TH1I*>	fEne;	///< Showing each electron's energy
	  
	  // Histograms after energy sum condition
		TH2I*	fPxy_con_es; ///< Ion transversal momentum with energy sum condition
		TH1I*	fPz_con_es; ///< Ion longitudinal momentum with energy sum condition
		
		// Momentum objects
		std::vector<TRemiPxyz*>	mMomIon; ///< Momenta of the ions
		std::vector<TRemiPxyz*>	mMomElec; ///< Momenta of electrons
		
		TRemiPxyz*	mMomSum; ///< Total momentum sum
		TRemiPxyz*	mMomSumElec;	///< Electron momentum sum
		TRemiPxyz*	mMomProj;	///< Momentum of projectile
		
		// Input objects
		std::vector<TRemiXY*>	mPosIon;	///< Positions of the ions
		std::vector<TRemiXY*>	mPosElec;	///< Positions of the electrons
		std::vector<Double_t>	mTofIon;	///< Times-of-flight of the ions
		std::vector<Double_t>	mTofElec;	///< Times-of-flight of the electrons
	  
		TRemiCalcProcMomentum*	fMomIon;	///< Object handling ion momentum calculation
		TRemiCalcProcMomentum*	fMomElec;	///< Object handling electron momentum calculation
		
		TRemiCalcProcDiss*	fDissociation; ///< Object to calculated momentum from dissociation
		
		TRemiCalcParameter*	fParaCalc;	///< Global parameter for analysis step
		TRemiMomentumParameter*	fParaMomElec;	///< Electron momentum calculation parameter
		TRemiMomentumParameter*	fParaMomIon;	///< Ion momentum calculation parameter
      
		TRemiUnpackEvent  *fInput; ///< Input event
		TRemiCalcEvent		*poutevt; ///< Output event
		
		TGo4WinCond		*fcon_psum; ///< Condition on Z momentum sum
		TGo4WinCond		*fcon_esum; ///< Condition on energy sum
		std::vector<TGo4WinCond*>	fcon_ene;	///< Conditions on electron energies
	
		bool mUseDissociation;	///< Specifies if Dissociation is analysed or not
		
		TRemiCalcProcSumSpectra*	fSumSpectra;	///< Handling of momentum and energy sum spectra
	
		Int_t 	mNumElec; ///< No. of electrons to analyse
		Int_t	mNumIon; ///< No. of ions to analyse
		
		

	ClassDef(TRemiCalcProc,1);
};
#endif //TRemiANLPROCESSOR_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

