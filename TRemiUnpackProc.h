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
#include "TRemiSimParameter.h"
#include "TRemiExtracted.h"

#include "TEllipse.h"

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
		TRemiUnpackProcPos* fRecoil; ///< Produces time-of-flight and position for electrons
		
		Int_t mNumElec;	///< No. of Electrons
		Int_t mNumIon;	///< No. of Ions
		
		TString mDetIon;	///< Type of ion detector
		
		Int_t	mAdcChanTac;	///< No. of the ADC channel which contains the TAC output
		Double_t mTacRange;	///< Range of the TAC values
		
		Bool_t mUseConparOnline; ///< Specifies if conpar_online is read
		
		TRemiExtracted* fExtractedEvent; ///< Contains extracted raw data
	
			
	// Ion related objects
		TRemiSimParameter        *fParaSim; ///< Parameter for Sim
		std::vector<TRemiXY*>	mPos_r;	///< Position of the ions
		
		TH2F*	fDetInp; ///< Detector input histogram raw
		TH2F*	fDetPos; ///< Detector input histogram positions
		TH2F*	fCentPos; ///< Centered position histogram
		TH1F*	fCentPos_X; ///< Centered position histogram - X projection
		TH1F*	fCentPos_Y; ///< Centered position histogram - Y projection
		TH2F*	fDev_X; ///< X deviation
		TH2F*	fDev_Y; ///< Y deviation
		TH1F*	fChargeDist; ///< Charge distribution
		
		TGo4Picture*	fInpPic; ///< Picture for input event positioning
		TEllipse*	circle;
		
	// other objects
		TGo4CondArray* 	fPolyWaSH; ///< WaS electrode condition
		
		TGo4MbsEvent  *fInput;	///< Input event
	
	
	ClassDef(TRemiUnpackProc,1);
};

#endif //TONLUNPACKPROCESSOR_H

//----------------------------END OF GO4 SOURCE FILE ---------------------
