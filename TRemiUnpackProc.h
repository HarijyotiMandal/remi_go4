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
#ifndef TRemiUNPACKPROCESSOR_H
#define TRemiUNPACKPROCESSOR_H

// Global definitions for the analysis


#include "ConfigFile.h"

#include "TString.h"

#include "TGo4EventProcessor.h"

#include "TRemiIncludeFunctions.h"
#include "TRemiUnpackEvent.h"
#include "TRemiUnpackProcExtract.h"
#include "TRemiUnpackProcPos.h"
#include "TRemiUnpackProcHexAnodeHole.h"
#include "TRemiUnpackParameter.h"
#include "TRemiTacParameter.h"
#include "TRemiExtracted.h"


/**
 * \brief Main object for the Unpack step
 */
class TRemiUnpackProc : public TGo4EventProcessor, protected TRemiIncludeFunctions
{
	public:
		TRemiUnpackProc() ;
		TRemiUnpackProc(const char* name);
		virtual ~TRemiUnpackProc() ;
		void UnpackProcessor(TRemiUnpackEvent* target);
		
	private:
		TRemiUnpackParameter*	fParaUnpack; ///< Global parameter settings for the Unpack step
		
		TRemiUnpackProcExtract* fExtractor; ///< Extracts raw data from MBS store
		TRemiUnpackProcPos* fElectron1; ///< Produces time-of-flight and position for fast electrons
		TRemiUnpackProcPos* fElectron2; ///< Produces time-of-flight and position for slow electrons
		TRemiUnpackProcPos* fRecoil; ///< Produces time-of-flight and position for ions
		
		Int_t mNumElec2;	///< No. of slow Electrons
		Int_t mNumElec1;	///< No. of fast Electrons
		Int_t mNumIon;		///< No. of Ions
		
		
		TString mDetElec2;	///< Type of detector for slow electrons 
		TString mDetIon;	///< Type of ion detector
		TString mDetElec1;	///< Type of detector for slow electrons
		
		Bool_t	mUseTac;	///< Boolean to activate usage of a time-to-amplitude converter for ion time-of-flight
		Int_t	mAdcChanTac;	///< No. of the ADC channel which contains the TAC output
		Double_t mTacRange;	///< Range of the TAC values
		
		TRemiExtracted* fExtractedEvent; ///< Contains extracted raw data
	
		
	// related objects for "slow" electrons
		std::vector <TH1I*>	fRade2;	///< Histograms for the electron radii
		std::vector <TH2I*>	fXye2_check_c;	///< Histograms to check slow electron distribution center
		std::vector <TH1I*>	fPhixy_e2;	///< Histograms for azimuthal angle of slow  electron
		std::vector <TH2I*>	fXYe2_ctr;	///< Histogram to show slow  electron where ion fulfils ToF condition
		std::vector <TH2I*>	fRade2t;	///< Histograms showing slow electron radius vs. ToF ("wiggle spectra")
		std::vector<TGo4WinCond*>	fcon_rade2;	///< Conditions for the slow electron radii
		std::vector<Double_t>	mTof_e2;	///< Time-of-flight of the slow electrons
		std::vector<TRemiXY*>	mPos_e2;	///< Position of the slow electrons
		std::vector<Bool_t>	mCondTof_e2;	///< Is slow Electron ToF condition fulfilled?
		std::vector<Bool_t>	mCondPos_e2;	///< Is slow Electron position condition fulfilled?
		std::vector<Bool_t>	mFlagGood_e2;	///< Flag for valid coincidence
		
	// related objects for "fast" electrons
		std::vector <TH1I*>	fRade1;	///< Histograms for the fast electron radii
		std::vector <TH2I*>	fXye1_check_c;	///< Histograms to check fast electron distribution center
		std::vector <TH1I*>	fPhixy_e1;	///< Histograms for azimuthal angle of fast electron
		std::vector <TH2I*>	fXYe1_ctr;	///< Histogram to show fast electron where ion fulfils ToF condition
		std::vector <TH2I*>	fRade1t;	///< Histograms showing fast electron radius vs. ToF ("wiggle spectra")
		std::vector<TGo4WinCond*>	fcon_rade1;	///< Conditions for the fast electron radii
		std::vector<Double_t>	mTof_e1;	///< Time-of-flight of the fast electrons
		std::vector<TRemiXY*>	mPos_e1;	///< Position of the fast electrons
		std::vector<Bool_t>	mCondTof_e1;	///< Is fast Electron ToF condition fulfilled?
		std::vector<Bool_t>	mCondPos_e1;	///< Is fast Electron position condition fulfilled?
		std::vector<Bool_t>	mFlagGood_e1;	///< Flag for valid coincidence
	
	// Ion related objects
		TH2I          *fTr_TAC; ///< Histogram for TAC calibration
		TRemiTacParameter        *fParaTac; ///< Parameter for TAC
		std::vector <TH1I*>	fPhixy_r;
		std::vector<Double_t>	mTof_r;	///< Time-of-flight of the ions
		std::vector<TRemiXY*>	mPos_r;	///< Position of the ions
		std::vector<Bool_t>	mCondTof_r;	///< Is Ion ToF condition fulfilled?
		std::vector<Bool_t>	mCondPos_r;	///< Is Ion position condition fulfilled?
		
	// other objects
		
		TH2I          *fXYr_triple;	///< XY recoil with triple coincidence
		TH1I          *fTr_triple; 	///< Recoil ToF with triple coincidence
		TH2I          *fXr_Tr_triple; 
		TH2I          *fYr_Tr_triple;
		TH2I          *fTr1_Te2;
		TH2I          *fTe2Tr1_Te2;
		//TH2I          *fTe2Tr1_Te2;
		TH1I          *fOutputValid;	///< Count valid output events
		TH2I          *fTr1_Te1;	///< positron ToF vs. recoil ion ToF
		TH2I          *fTe1Tr1_Te1e2;
		TH2I		*fTe1Tr1_Te1;	///< Histogram shwoing ToF electron 1 vs. ToF recoil ion minus electron 1
		
		TGo4MbsEvent  *fInput;	///< Input event
	
	
	ClassDef(TRemiUnpackProc,1);
};

#endif //TONLUNPACKPROCESSOR_H

//----------------------------END OF GO4 SOURCE FILE ---------------------
