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

// use this to activate delayline hex-anode as iondetector. If HEX_ION_DETECTOR is not defined, the wedge-and-strip will be used instead
#define HEX_ION_DETECTOR

// number of electrons detected
#define NUM_ELEC 2

// number of ions detected
#define NUM_ION 1

#include "ConfigFile.h"

#include "TGo4EventProcessor.h"

#include "TString.h"

#include "TRemiIncludeFunctions.h"
#include "TRemiUnpackEvent.h"
#include "TRemiUnpackProcExtract.h"
#include "TRemiUnpackProcPos.h"
#include "TRemiUnpackProcHexAnodeHole.h"
#include "TRemiUnpackParameter.h"
#include "TRemiHexAnodeParameter.h"
#include "TRemiRecoDParameter.h"
#include "TRemiRecoRParameter.h"
#include "TRemiWaSParameter.h"
#include "TRemiTacParameter.h"
#include "TRemiExtracted.h"

#include "UserFunction.h"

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
		TRemiUnpackProcPos* fRecoil; ///< Produces time-of-flight and position for electrons
		
		Int_t mNumElec;	///< No. of Electrons
		Int_t mNumIon;	///< No. of Ions
		
		TString mDetElec;	///< Type of electron detector
		TString mDetIon;	///< Type of ion detector
		
		Bool_t	mUseTac;	///< Boolean to activate usage of a time-to-amplitude converter for ion time-of-flight
		Int_t	mAdcChanTac;	///< No. of the ADC channel which contains the TAC output
		Double_t mTacRange;	///< Range of the TAC values
		
		TRemiExtracted* fExtractedEvent; ///< Contains extracted raw data
	
		
	// electron related objects
		vector <TH1I*>	fRade;
		vector <TH2I*>	fXye_check_c;
		vector <TH1I*>	fPhixy_e;
		vector <TH2I*>	fXYe_ctr;
		vector <TH2I*>	fRadet;
		TH2I          *fDuDt;
		TH2I          *fDvDt;
		TH2I          *fDwDt;
		vector<TGo4WinCond*>	fcon_rade;
		vector<Double_t>	mTof_e;
		vector<TRemiXY*>	mPos_e;
	
	// Ion related objects
		TH2I          *fTr_TAC; ///< Histogram for TAC calibration
		TRemiTacParameter        *fParaTac; ///< Parameter for TAC
		vector<Double_t>	mTof_r;
		vector<TRemiXY*>	mPos_r;
		
	// other objects
		TH2I          *fXYr_triple; ///< XY recoil with triple coincidence
		TH1I          *fTr_triple; ///< Recoil ToF with triple coincidence
		TH2I          *fXr_Tr_triple; 
		TH2I          *fYr_Tr_triple;
		TH2I          *fTr1_Te1;
		TH2I          *fTe1Tr1_Te1;
		TH2I          *fTe1Tr1_Te;
		TH1I          *fOutputValid; ///< Count valid output events
		
		TGo4MbsEvent  *fInput;
		UserFunction  *fFunction;
	
	
	ClassDef(TRemiUnpackProc,1);
};

#endif //TONLUNPACKPROCESSOR_H

//----------------------------END OF GO4 SOURCE FILE ---------------------
