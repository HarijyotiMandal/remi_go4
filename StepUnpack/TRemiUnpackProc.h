
//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This is the main header file for the Unpack step
//----------------------------------------------------------------

#ifndef TRemiUNPACKPROCESSOR_H
#define TRemiUNPACKPROCESSOR_H

#define UNPACKCONFIG "cUnpack.conf"

#include "TRemiUnpackProcTof.h"

#include "TRemiUnpackProcPos.h"
#include "TRemiUnpackProcHexAnodeHole.h"
#include "TRemiUnpackProcTac.h"
#include "TRemiUnpackProcDelay.h"
#include "Parameters/TRemiUnpackParameter.h"
#include "Parameters/TRemiTacParameter.h"
#include "../EventElement/TRemiExtractEvent.h"
#include "../EventElement/TRemiUnpackEvent.h"
#include "../Core/Point/TRemiDetectorHit.h"
#include "../Core/TRemiIncludeFunctions.h"

#include "../Core/Extern/ConfigFile.h"

#include "TGo4EventProcessor.h"

#include "TString.h"


/**
 * \brief Main object for the Unpack step
 */
class TRemiUnpackProc : public TGo4EventProcessor, public TRemiIncludeFunctions
{
	public:
		TRemiUnpackProc() ;
		TRemiUnpackProc(const char* name);
		virtual ~TRemiUnpackProc() ;
		virtual Bool_t BuildEvent(TGo4EventElement* dest);
		/** This method checks if event class is suited for the source */
		virtual Bool_t CheckEventClass(TClass* ul);
		
		Float_t	GetStreakCam();
		Float_t	GetCrossCorr();
		Float_t	GetBam();
		Float_t	GetStreakCamFast();

		
	private:
		TRemiUnpackParameter*	fParaUnpack; ///< Global parameter settings for the Unpack step
		
		TRemiUnpackProcPos* fElectron; ///< Produces time-of-flight and position for electrons
		TRemiUnpackProcPos* fRecoil; ///< Produces time-of-flight and position for electrons
		
		Int_t mNumTdcChan; ///< No. of TDC channels in the Input event
		Int_t mNumTdcHits; ///< No. of TDC hits in the Input event
		Int_t mNumAdcChan; ///< No. of ADC channels in the Input event
		
		Int_t mNumElec;	///< No. of Electrons
		Int_t mNumIon;	///< No. of Ions
		
		TString mDetElec;	///< Type of electron detector
		TString mDetIon;	///< Type of ion detector
		
		Bool_t	mUseTac;	///< Boolean to activate usage of a time-to-amplitude converter for ion time-of-flight
	
	
	
		
	// electron related objects
		std::vector<Double_t>	mTof_e;	///< Time-of-flight of the electrons
		std::vector<TRemiDetectorHit>	mHit_e;	///< Position of the electrons
		std::vector<Bool_t>	mCondTof_e;	///< Is Electron ToF condition fulfilled?
		std::vector<Bool_t>	mCondPos_e;	///< Is Electron position condition fulfilled?
	
	// Ion related objects
		TRemiUnpackProcTac*	fTac;	///< Handling the calculation of a Time-of-Flight with TAC
		
		std::vector<Double_t>	mTof_r;	///< Time-of-flight of the ions
		std::vector<TRemiDetectorHit>	mHit_r;	///< Position of the ions
		std::vector<Bool_t>	mCondTof_r;	///< Is Ion ToF condition fulfilled?
		std::vector<Bool_t>	mCondPos_r;	///< Is Ion position condition fulfilled?
		
	// Delay related objects
		TRemiUnpackProcDelay* fDelay;	///< Handles calibration of Delay stage signal
		Bool_t	mUseDelay;	///< Is a delay stage employed?
		Float_t mDelay;	///< Value of the a.c. delay
		Float_t mDelayPP;	///< Value of the pump-probe delay
		Int_t mMbIndex;		///Value of Minibunch Index

	// other objects
		
		TH1I          *fOutputValid; ///< Count valid output events
		
		TRemiExtractEvent*	fInput;	///< Input event
		TRemiUnpackEvent* fOutput; ///< Output event
		
		Int_t mAdcChanMbIndex; ///Mb-Index of single shot event
		
		TH1I*	fHistMbIndex;	///< Histogram of the Mb-Index of single shot event without any conditions
		TH1I*	fHistMbIndex_eins;	///< Histogram of the Mb-Index_eins of single shot event without any conditions
	
	//Corrections for IR/FEL
	
		Float_t	mStreakCamValue;	///< Value of the streak camera in ?
		Float_t	mCrossCorrValue;	///< Value of the cross correlator in ?
		Float_t	mBamValue;		///< Value of the bam
		Float_t	mStreakCamFastValue;	///< Value of the streak camera fast in ?
		
		Int_t	mAdcChanStreakCam;	///< ADC channel of the streak camera
		Int_t	mAdcChanCrossCorr;	///< ADC channel of the cross correlator
		Int_t	mAdcChanBam;	///< ADC channel of the bam
		Int_t	mAdcChanStreakCamFast;	///< ADC channel of the streak camera fast
		
		TH1F*	fHistStreakCam;	///< Histogram of the Streak Camera without any conditions
		TH1F*	fHistCrossCorr;	///< Histogram of the cross correlator without any conditions
		TH1F*	fHistBam;	///< Histogram of the bam without any conditions
		TH1F*	fHistStreakCamFast;	///< Histogram of the streak camera fast without any conditions
		TH2F*	fHistDelayvsDelayPP;	///< Histogram AC-Delay vs IR(PP)-Delay without any conditions
		TH2F*	fHistCrossCorrvsStreakCamFast;	///< Histogram of the Cross Correlator vs Streak Camera Fast without any conditions

	//Time dependence histograms
	
		TH2F* fTofvsDelayPP_Mb1;	///< Histogram of Tof vs IR-Delay for Minibunch #1
		TH1F* fTof_Mb1_early;	///< Histogram of Tof for Minibunch #1, IR early
		TH1F* fTof_Mb1_late;	///< Histogram of Tof for Minibunch #1, IR late
		TH2F* fTofvsX_Mb1;	///< Histogram of Tof vs X for Minibunch #1
		TH2F* fTofvsY_Mb1;	///< Histogram of Tof vs Y for Minibunch #1
		TH2F* fTofvsX_Mb1_early;	///< Histogram of Tof vs X for Minibunch #1, IR early
		TH2F* fTofvsY_Mb1_early;	///< Histogram of Tof vs Y for Minibunch #1, IR early
		TH2F* fTofvsX_Mb1_late;		///< Histogram of Tof vs X for Minibunch #1, IR late
		TH2F* fTofvsY_Mb1_late;		///< Histogram of Tof vs Y for Minibunch #1, IR late
		TH2F* fTofvsX_Mb4;	///< Histogram of Tof vs X for Minibunch #4
		TH2F* fTofvsY_Mb4;	///< Histogram of Tof vs Y for Minibunch #4
		TH2F* fTofvsX_Mb4_early;	///< Histogram of Tof vs X for Minibunch #4, IR early
		TH2F* fTofvsY_Mb4_early;	///< Histogram of Tof vs Y for Minibunch #4, IR early
		TH2F* fTofvsX_Mb4_late;		///< Histogram of Tof vs X for Minibunch #4, IR late
		TH2F* fTofvsY_Mb4_late;		///< Histogram of Tof vs Y for Minibunch #4, IR late

	
	ClassDef(TRemiUnpackProc,1);
};

#endif //TONLUNPACKPROCESSOR_H

//----------------------------END OF GO4 SOURCE FILE ---------------------
