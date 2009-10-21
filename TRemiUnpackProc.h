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
		TRemiUnpackProcPos* fElectron; ///< Produces time-of-flight and position for electrons
		TRemiUnpackProcPos* fRecoil; ///< Produces time-of-flight and position for ions
		TRemiUnpackProcPos* fPositron; ///< Produces time-of-flight and position for positrons
		
		Int_t mNumElec;	///< No. of Electrons
		Int_t mNumIon;	///< No. of Ions
		Int_t mNumPos;	///< No. of Positrons
		
		TString mDetElec;	///< Type of electron detector
		TString mDetIon;	///< Type of ion detector
		TString mDetPos;	///< Type of positron detector
		
		Bool_t	mUseTac;	///< Boolean to activate usage of a time-to-amplitude converter for ion time-of-flight
		Int_t	mAdcChanTac;	///< No. of the ADC channel which contains the TAC output
		Double_t mTacRange;	///< Range of the TAC values
		
		TRemiExtracted* fExtractedEvent; ///< Contains extracted raw data
	
		
	// electron related objects
		std::vector <TH1I*>	fRade;	///< Histograms for the electron radii
		std::vector <TH1I*>	fRade_bdp;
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
		
	// positron related objects
		std::vector <TH1I*>	fRadp;	///< Histograms for the positron radii
		std::vector <TH2I*>	fXyp_check_c;	///< Histograms to check positron distribution center
		std::vector <TH1I*>	fPhixy_p;	///< Histograms for azimuthal angle of positron
		std::vector <TH2I*>	fXYp_ctr;	///< Histogram to show positron where ion fulfils ToF condition
		std::vector <TH2I*>	fRadpt;	///< Histograms showing positron radius vs. ToF ("wiggle spectra")
		std::vector<TGo4WinCond*>	fcon_radp;	///< Conditions for the positron radii
		std::vector<Double_t>	mTof_p;	///< Time-of-flight of the positron
		std::vector<TRemiXY*>	mPos_p;	///< Position of the positron
		std::vector<Bool_t>	mCondTof_p;	///< Is positron ToF condition fulfilled?
		std::vector<Bool_t>	mCondPos_p;	///< Is positron position condition fulfilled?
		std::vector<Bool_t>	mFlagGood_p;	///< Flag for valid coincidence
	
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
		TH2I          *fTr1_Te1;
		TH2I          *fTe1Tr1_Te1;
		TH2I          *fTe1Tr1_Te;
		TH1I          *fOutputValid;	///< Count valid output events
		TH2I          *fTr1_Tp1;	///< positron ToF vs. recoil ion ToF
		TH2I	      *fTp1Tr1_Tp1;
		TH2I          *fTp1Tr1_Tep;
		TGo4CondArray	*fconar_poly_bad_bins;	///< Condition array of poly conditions defining cuts to exclude "bad data points" in electron detector
		Int_t mNumBadBins;	///< No. condtions applied for exclusion of "bad data points" in electron detector (dirty hack!!!!)
		Bool_t		bad_data_point;	///< Boolean variable to check if bad data point or not
		TH2I		*fXYe_conpolyarr; ///< Histogram to check if bad data points are selected correctly
		
		TGo4MbsEvent  *fInput;	///< Input event
	
	
	ClassDef(TRemiUnpackProc,1);
};

#endif //TONLUNPACKPROCESSOR_H

//----------------------------END OF GO4 SOURCE FILE ---------------------
