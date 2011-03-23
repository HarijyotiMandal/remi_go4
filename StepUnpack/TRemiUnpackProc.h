
//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This is the main header file for the Unpack step
//----------------------------------------------------------------

#ifndef TRemiUNPACKPROCESSOR_H
#define TRemiUNPACKPROCESSOR_H

#define UNPACKCONFIG "cUnpack.conf"


#include "TRemiUnpackProcPos.h"
#include "TRemiUnpackProcHexAnodeHole.h"
#include "TRemiUnpackProcTac.h"
#include "TRemiUnpackProcDelay.h"
#include "Parameters/TRemiUnpackParameter.h"
#include "Parameters/TRemiTacParameter.h"
#include "../EventElement/TRemiExtractEvent.h"
#include "../EventElement/TRemiUnpackEvent.h"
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
		std::vector <TH1I*>	fRade;	///< Histograms for the electron radii
		std::vector <TH2I*>	fXYe_ctr;	///< Histogram to show electron where ion fulfils ToF condition
		std::vector <TH1I*>	fTofe_ctr;	///< Histogram to show electron where ion fulfils ToF condition
		std::vector <TH2I*>	fRadet;	///< Histograms showing electron radius vs. ToF ("wiggle spectra")
		
		std::vector<Double_t>	mTof_e;	///< Time-of-flight of the electrons
		std::vector<TRemiXY>	mPos_e;	///< Position of the electrons
		std::vector<Bool_t>	mCondTof_e;	///< Is Electron ToF condition fulfilled?
		std::vector<Bool_t>	mCondPos_e;	///< Is Electron position condition fulfilled?
		std::vector<Bool_t>	mFlagGood_e;	///< Flag for valid coincidence
	
	// Ion related objects
		TRemiUnpackProcTac*	fTac;	///< Handling the calculation of a Time-of-Flight with TAC
		
		std::vector<Double_t>	mTof_r;	///< Time-of-flight of the ions
		std::vector<TRemiXY>	mPos_r;	///< Position of the ions
		std::vector<Bool_t>	mCondTof_r;	///< Is Ion ToF condition fulfilled?
		std::vector<Bool_t>	mCondPos_r;	///< Is Ion position condition fulfilled?
		
		std::vector<TH2I*>	fXYr_e;	///< Histogram for Ion position when an electron is detected
		
	// Delay related objects
		TRemiUnpackProcDelay* fDelay;	///< Handles calibration of Delay stage signal
		Bool_t	mUseDelay;	///< Is a delay stage employed?
		Float_t mDelay;	///< Value of the pump-probe delay

	// other objects
		
		TH2I*	fTr1_Te1;	///< Histogram for Ion Tof vs. 1st electron Tof
		TH2I*	fTr1_Te2;	///< Histogram for Ion Tof vs. 2nd electron Tof
		TH1I          *fOutputValid; ///< Count valid output events
		
		TRemiExtractEvent*	fInput;	///< Input event
		TRemiUnpackEvent* fOutput; ///< Output event
	
	ClassDef(TRemiUnpackProc,1);
};

#endif //TONLUNPACKPROCESSOR_H

//----------------------------END OF GO4 SOURCE FILE ---------------------
