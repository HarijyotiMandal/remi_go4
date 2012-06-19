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

#include "TRemiCoincParameter.h"


class TRemiUnpackEvent; // This declaration is unavoidable because of a loop inclusion between TRemiUnpackProc and TRemiUnpackEvent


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
		TRemiUnpackProcPos* fElectron; ///< Produces time-of-flight and position for electrons
		TRemiUnpackProcPos* fRecoil; ///< Produces time-of-flight and position for ions
		
		Int_t mNumElec;	///< No. of Electrons
		Int_t mNumIon;	///< No. of Ions
		
		TString mDetElec;	///< Type of electron detector
		TString mDetIon;	///< Type of ion detector
		
		Bool_t	mUseTac;	///< Boolean to activate usage of a time-to-amplitude converter for ion time-of-flight
		Int_t	mAdcChanTac;	///< No. of the ADC channel which contains the TAC output
		Double_t mTacRange;	///< Range of the TAC values
		Bool_t mUseCoinc;		///< Ion coincidences
		
		Bool_t mUseConparOnline; ///< Specifies if conpar_online is read
		
		TRemiExtracted* fExtractedEvent; ///< Contains extracted raw data
	
		
	// electron related objects
		std::vector <TH1I*>	fRade;	///< Histograms for the electron radii
		std::vector <TH2I*>	fXye_check_c;	///< Histograms to check electron distribution center
		std::vector <TH1I*>	fPhixy_e;	///< Histograms for azimuthal angle of electron
		std::vector <TH2I*>	fXYe_ctr;	///< Histogram to show electron where ion fulfils ToF condition
		std::vector <TH2I*>	fRadet;	///< Histograms showing electron radius vs. ToF ("wiggle spectra")
		std::vector<TGo4WinCond*>	fcon_rade;	///< Conditions for the electron radii
		std::vector<Double_t>	mTof_e;	///< Time-of-flight of the electrons
		std::vector<TRemiXY*>	mPos_e;	///< Position of the electrons
		std::vector<Bool_t>	mCondTof_e;	///< Is Electron ToF condition fulfilled?
		std::vector<Bool_t>	mCondPos_e;	///< Is Electron position condition fulfilled?
		std::vector<Bool_t>	mFlagGood_e;	///< Flag for valid coincidence
	
	// Ion related objects
		TH2I          *fTr_TAC; ///< Histogram for TAC calibration
		TRemiTacParameter        *fParaTac; ///< Parameter for TAC
		TRemiCoincParameter			 *fParaCoinc; ///< Coincidence Parameter
		std::vector<Double_t>	mTof_r;	///< Time-of-flight of the ions
		std::vector<Double_t>	mTof_dump;	///< Time-of-flight dump of the ions
		std::vector<Double_t>	mTof_prev;	///< Time-of-flight of the ions of previous event
		std::vector<TRemiXY*>	mPos_r;	///< Position of the ions
		std::vector<Bool_t>	mCondTof_r;	///< Is Ion ToF condition fulfilled?
		std::vector<Bool_t>	mCondPos_r;	///< Is Ion position condition fulfilled?
		
	// other objects
		TGo4WinCond		*fcon_tofr; /// Ion Tof object
		TGo4WinCond		*fcon_tdiffr; /// Ion Tof difference
		TGo4CondArray	*fcon_poly_coinc; /// Ion coinc poly condition
		TH2I          *fXYr_poly_cond; ///< XY recoil with ion-ion coincidence
		TH2I          *fXYr_triple; ///< XY recoil with triple coincidence
		TH1I          *fTr_triple; ///< Recoil ToF with triple coincidence
		TH2I          *fXr_Tr_triple; 
		TH2I          *fYr_Tr_triple;
		TH2I          *fTr1_Te1;
		TH2I          *fTe1Tr1_Te1;
		TH2I          *fTe1Tr1_Te;
		TH1I          *fOutputValid; ///< Count valid output events
		TH1I          *fThreeEl_IonTOF;
		TH2I		  		*fXYr_ThreeEl;
	// ion coincidence
		TH2I          *fTr1_Tr2;			///< Ion hit_1/hit_2 coinc
		TH2I					*fTr1_Tr2_ctd;	///< Ion hit_1/hit_2 coinc w/ TOF diff cond
		TH1I					*fTr2Tr1;				///< Ion hit_2 - hit_1
		TH1I					*fTr2Tr1sum;		///< Ion hit_2 + hit_1
		TH1I					*fTr2Tr1poly;		///< Ion hit_2 - hit_1 w/ poly cond
		TH1I					*fTr1poly;			///< Ion hit_1 with poly cond
		TH1I					*fTr1polycal;		///< Ion hit_1 with poly cond - calculation
		TH1I					*fTr2Tr1polycal;			///< Ion diff with poly cond - calculation
		// triple ions
		TH2F					*fTr1_Tr2_3;		///< two ion coinc - uncorr event
		TH2I					*fTr12d_Tr3;		///< Ion t_diff 1 and 2 vs 3
		TH2I					*fTr13d_Tr2;		///< Ion t_diff 1 and 3 vs 2
		TH2I					*fTr23d_Tr1;		///< Ion t_diff 2 and 3 vs 1
		TH2F					*fTr1_Tr2w3;		///< Ion TOF 1 vs Ion TOF 2 w third ion
		TH2F					*fTr1_Tr3w2;		///< Ion TOF 1 vs Ion TOF 3 w third ion
		TH2F					*fTr2_Tr3w1;		///< Ion TOF 2 vs Ion TOF 3 w third ion
		TH2I					*fTrdalitz;			///< dalitz plot
		TH2I					*fTrdalitz2;		///< dalitz plot

		
		TGo4MbsEvent  *fInput;	///< Input event
	
	
	ClassDef(TRemiUnpackProc,1);
};

#endif //TONLUNPACKPROCESSOR_H

//----------------------------END OF GO4 SOURCE FILE ---------------------
