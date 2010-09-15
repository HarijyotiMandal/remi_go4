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

#include "TRemiDelaylineParameter.h"
#include "TRemiUnpackEvent.h"
#include "TRemiUnpackProcExtract.h"
#include "TRemiUnpackProcPos.h"
#include "TRemiUnpackProcHexAnodeHole.h"
#include "TRemiUnpackProcTac.h"
#include "TRemiUnpackParameter.h"
#include "TRemiTacParameter.h"
#include "TRemiExtracted.h"
#include "TRemiIncludeFunctions.h"

#include "ConfigFile.h"

#include "TGo4EventProcessor.h"
#include "TGo4Condition.h"

#include "TString.h"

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
		TRemiDelaylineParameter*	fParaIon;	///< Ion position parameter
		
		TRemiUnpackProcExtract* fExtractor; ///< Extracts raw data from MBS store
		TRemiUnpackProcPos* fElectron; ///< Produces time-of-flight and position for electrons
		TRemiUnpackProcPos* fRecoil; ///< Produces time-of-flight and position for electrons
		
		Int_t mNumElec;	///< No. of Electrons
		Int_t mNumIon;	///< No. of Ions
		
		TString mDetElec;	///< Type of electron detector
		TString mDetIon;	///< Type of ion detector
		
		Bool_t	mUseTac;	///< Boolean to activate usage of a time-to-amplitude converter for ion time-of-flight
		
		TRemiExtracted* fExtractedEvent; ///< Contains extracted raw data
	
		
	// electron related objects
	
		std::vector<Double_t>	mTof_e;	///< Time-of-flight of the electrons
		std::vector<TRemiXY*>	mPos_e;	///< Position of the electrons
		std::vector<Bool_t>	mCondTof_e;	///< Is Electron ToF condition fulfilled?
		std::vector<Bool_t>	mCondPos_e;	///< Is Electron position condition fulfilled?
		std::vector<Bool_t>	mFlagGood_e;	///< Flag for valid coincidence
	
	// Ion related objects
		TRemiUnpackProcTac*	fTac;	///< Handling the calculation of a Time-of-Flight with TAC
		
		std::vector<Double_t>	mTof_r;	///< Time-of-flight of the ions
		std::vector<TRemiXY*>	mPos_r;	///< Position of the ions
		std::vector<Bool_t>	mCondTof_r;	///< Is Ion ToF condition fulfilled?
		std::vector<Bool_t>	mCondPos_r;	///< Is Ion position condition fulfilled?
		

	// CE-Phase related objects and values
		std::vector<Double_t>	mPhase_x;	///< CEP x coordinate
		std::vector<Double_t>	mPhase_y;	///< CEP y coordinate
		Double_t	mAdcChanPhaseX; 
		Double_t	mAdcChanPhaseY; 
		Double_t	mAdcChanPhaseXshift;	
		Double_t	mAdcChanPhaseYshift;
		std::vector<Double_t>	mDelay;   ///<delay

	// other objects
		
		TGo4PolyCond*	fcon_Coincidence; ///< COndition for coincidence between first and second ion
		
		TH1I          *fOutputValid; ///< Count valid output events
		
		TGo4MbsEvent  *fInput;	///< Input event
		
		Int_t	mAdcChanDelay;
	
	
	ClassDef(TRemiUnpackProc,1);
};

#endif //TONLUNPACKPROCESSOR_H

//----------------------------END OF GO4 SOURCE FILE ---------------------
