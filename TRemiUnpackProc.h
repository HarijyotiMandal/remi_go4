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
#include "TRemiTaCParameter.h"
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
		
		TRemiExtracted* fExtractedEvent; ///< Contains extracted raw data
	
		// global constants for input data, minimum is 1 for all numbers
		static const Int_t    num_chan=16;  	// number of TDC channels, maximum 16
		static const Int_t    num_adc_chan=16; 	// number of ADC channels, maximum 16
		static const Int_t    num_hit=10; 		// Total number of TDC hits to be considered. This should be larger or equal than both NUM_ELEC and NUM_ION
	
	// constants to connect TDC channels
		static const Int_t	tdc_pulser=0; 	// channel containing pulser
		static const Int_t	tdc_e_mcp=7; 	// channel containing electron MCP signal
		static const Int_t tdc_u1=1; // channels containing electron delayline signals
		static const Int_t tdc_u2=2;
		static const Int_t tdc_v1=3;
		static const Int_t tdc_v2=4;
		static const Int_t tdc_w1=5;
		static const Int_t tdc_w2=6;
		static const Int_t	tdc_r_mcp=8; 	// channel containing ion MCP signal
		static const Int_t tdc_a1=9; // channels containing ion delayline signals
		static const Int_t tdc_a2=10;
		static const Int_t tdc_b1=11;
		static const Int_t tdc_b2=12;
		static const Int_t tdc_c1=13;
		static const Int_t tdc_c2=14;
		
	// electron related objects
		TH1F          *fTusum[NUM_ELEC];
		TH1F          *fTvsum[NUM_ELEC];
		TH1F          *fTwsum[NUM_ELEC];
		TH1I          *fPate[NUM_ELEC];
		TH1I          *fRade[NUM_ELEC];
		TH2I          *fUv[NUM_ELEC];
		TH2I          *fUw[NUM_ELEC];
		TH2I          *fVw[NUM_ELEC];
		TH1I          *fTe[NUM_ELEC];
		TH2I          *fYuv_yuw;
		TH2I          *fYuv_yvw;
		TH2I          *fYuw_yvw;
		TH2I          *fXye_check_c[NUM_ELEC];
		TH1I          *fPhixy_e[NUM_ELEC];
		TH2I          *fXYe[NUM_ELEC];
		TH2I          *flXYe[NUM_ELEC];
		TH2I          *fXYe_ctr[NUM_ELEC];
		TH2I          *fRadet[NUM_ELEC];
		TH2I          *fDuDt;
		TH2I          *fDvDt;
		TH2I          *fDwDt;
		TH2I          *fUTusum[NUM_ELEC];
		TH2I          *fVTvsum[NUM_ELEC];
		TH2I          *fWTwsum[NUM_ELEC];
		TH1I          *fCounter;
		TH1I          *fReconstruct;
		TH1I          *fU[NUM_ELEC];
		TH1I          *fV[NUM_ELEC];
		TH1I          *fW[NUM_ELEC];
		TGo4WinCond   *fcon_tstart;
		TGo4WinCond   *fcon_tusum;
		TGo4WinCond   *fcon_tvsum;
		TGo4WinCond   *fcon_twsum;
		TGo4WinCond   *fcon_te[NUM_ELEC];
		TGo4WinCond   *fcon_rade[NUM_ELEC];
		TGo4PolyCond   *fPolyCone;
		TRemiHexAnodeParameter  *fParame;
		TRemiRecoDParameter      *fParamDuerr;
		TRemiRecoRParameter      *fParamRen;
	
	// Ion related objects
#ifdef HEX_ION_DETECTOR
		TH1F          *fTasum[NUM_ION];
		TH1F          *fTbsum[NUM_ION];
		TH1F          *fTcsum[NUM_ION];
		TH2I          *fATasum[NUM_ION];
		TH2I          *fBTbsum[NUM_ION];
		TH2I          *fCTcsum[NUM_ION];
		TH1I          *fA[NUM_ION];
		TH1I          *fB[NUM_ION];
		TH1I          *fC[NUM_ION];
		TH2I          *fAb[NUM_ION];
		TH2I          *fAc[NUM_ION];
		TH2I          *fBc[NUM_ION];
		TH2I          *fYab_yac;
		TH2I          *fYbc_yab;
		TH2I          *fYac_ybc;
		TH2I          *fXab_xac;
		TH2I          *fXbc_xab;
		TH2I          *fXac_xbc;
		TGo4WinCond   *fcon_tasum;
		TGo4WinCond   *fcon_tbsum;
		TGo4WinCond   *fcon_tcsum;
		TRemiHexAnodeParameter  *fParamr; /**< \brief Parameter for ion detector */
		TRemiUnpackProcHexAnodeHole  *fHole; /**< \brief Handles hole in the detector */
		TRemiXY*  XYr;
		TRemiXY*  XY_ab;
		TRemiXY*  XY_ac;
		TRemiXY*  XY_bc;
#else
		TH2F          *fTr_TAC;
		TH2I          *fScalefactor;
		TRemiTaCParameter        *fParamt;
		TRemiWaSParameter  *fParamr;
#endif
		TH1I          *fPatr[NUM_ION];
		TH2I          *fXYr[NUM_ION];
		TH2I          *fXYr_ctr[NUM_ION];
		TH1I          *fXr[NUM_ION];
		TH1I          *fYr[NUM_ION];
		TH1I          *fTr[NUM_ION];
		TH2I          *fYr_Tr[NUM_ION];
		TH2I          *fXr_Tr[NUM_ION];
		TGo4WinCond   *fcon_tr[NUM_ION];
		TGo4PolyCond   *fPolyConr[NUM_ION];
		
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
		
	// constants
		Float_t	e_det_pixel2mm, r_det_pixel2mm;
	
	ClassDef(TRemiUnpackProc,1);
};

#endif //TONLUNPACKPROCESSOR_H

//----------------------------END OF GO4 SOURCE FILE ---------------------
