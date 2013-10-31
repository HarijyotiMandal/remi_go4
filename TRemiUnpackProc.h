
//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This is the main header file for the Unpack step
//----------------------------------------------------------------

#ifndef TRemiUNPACKPROCESSOR_H
#define TRemiUNPACKPROCESSOR_H


#include "TRemiUnpackEvent.h"
#include "TRemiUnpackProcExtract.h"
#include "TRemiUnpackProcPos.h"
#include "TRemiUnpackProcHexAnodeHole.h"
#include "TRemiUnpackProcTac.h"
#include "TRemiUnpackParameter.h"
#include "TRemiTacParameter.h"
#include "TRemiBasicParameter.h"
#include "TRemiExtracted.h"
#include "TRemiIncludeFunctions.h"
#include "TRemiTofRelatedParameter.h"
#include "TGo4WinCond.h"


#include "ConfigFile.h"

#include "TGo4EventProcessor.h"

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
		virtual Bool_t BuildEvent(TGo4EventElement* dest);
		/** This method checks if event class is suited for the source */
		virtual Bool_t CheckEventClass(TClass* ul);

	private:
		TRemiUnpackParameter*	fParaGlobal; 	///< Global parameter settings for the Unpack step

		TRemiUnpackProcExtract* fExtractor; 	///< Extracts raw data from MBS store
		TRemiUnpackProcPos* fElectron; 		///< Produces time-of-flight and position for electrons
		TRemiUnpackProcPos* fRecoil; 		///< Produces time-of-flight and position for electrons

		Int_t mNumElec;		///< No. of Electrons
		Int_t mNumIon;		///< No. of Ions

		TString mDetElec;	///< Type of electron detector
		TString mDetIon;	///< Type of ion detector

		Bool_t	mUseTac;	///< Boolean to activate usage of a time-to-amplitude converter for ion time-of-flight

		TRemiExtracted* fExtractedEvent; 	///< Contains extracted raw data


// KS 16.05.2011
                std::vector<TH2I*>      fTof_delay_e;     	//!< Basic histograms for time-of-flight vs optical delay

                std::vector<TH2I*>      fZoomTof_delay_e; 	//!< Zoomed Basic histograms for time-of-flight vs optical delay
                std::vector<TH2I*>      fTof_delay_r;     	//!< Basic histograms for time-of-flight vs optical delay

                std::vector<TH2I*>      fZoomTof_delay_r; 	//!< Zoomed Basic histograms for time-of-flight vs optical delay

		TRemiTofRelatedParameter* fParaTofRel_delay_e; 	//!< parameter class for tof related stuff
		TRemiTofRelatedParameter* fParaTofRel_delay_r; 	//!< parameter class for tof related stuff

// end

	// ADC related Objects
		TH1I*			fADC_delay;		///< Counts vs. delay plot
		TGo4WinCond*		fcon_ADC_delay;		///< ADC_delay condition



	// electron related objects
		std::vector <TH1I*>	fRade;			///< Histograms for the electron radii
		std::vector <TH2I*>	fXYe_ctr;		///< Histogram to show electron where ion fulfils ToF condition
		std::vector <TH1I*>	fTofe_ctr;		///< Histogram to show electron where ion fulfils ToF condition
		std::vector <TH2I*>	fRadet;			///< Histograms showing electron radius vs. ToF ("wiggle spectra")

		std::vector<TGo4WinCond*>	fcon_rade;	///< Conditions for the electron radii

		std::vector<Double_t>	mTof_e;			///< Time-of-flight of the electrons
		std::vector<TRemiXY>	mPos_e;			///< Position of the electrons
		std::vector<Bool_t>	mCondTof_e;		///< Is Electron ToF condition fulfilled?
		std::vector<Bool_t>	mCondPos_e;		///< Is Electron position condition fulfilled?
		std::vector<Bool_t>	mFlagGood_e;		///< Flag for valid coincidence

	// Ion related objects
		TRemiUnpackProcTac*	fTac;			///< Handling the calculation of a Time-of-Flight with TAC

		std::vector<Double_t>	mTof_r;			///< Time-of-flight of the ions
		std::vector<TRemiXY>	mPos_r;			///< Position of the ions
		std::vector<Bool_t>	mCondTof_r;		///< Is Ion ToF condition fulfilled?
		std::vector<Bool_t>	mCondPos_r;		///< Is Ion position condition fulfilled?

		std::vector<TH2I*>	fXYr_e;			///< Histogram for Ion position when an electron is detected

	// other objects

		TH2I*	fTr1_Te1;	///< Histogram for Ion Tof vs. 1st electron Tof
		TH2I*	fTr1_Te2;	///< Histogram for Ion Tof vs. 2nd electron Tof
		TH2I*	fTr1_Tr2;	///< Histogram for Ion Tof vs. 2nd Ion Tof	
		TGo4PolyCond*		fcon_Tr1_Tr2;		///< Polygon Condition on Tof of ion1 vs Tof of ion 2 for coincidences
		TH1I*	fOutputValid; ///< Count valid output events

		TGo4MbsEvent  *fInput;	///< Input event
		TRemiUnpackEvent* poutevt; ///< Output event

		Int_t adc_chan_opticaldelay;
		Int_t adc_chan_opticaldelay_ref1;
		Int_t adc_chan_opticaldelay_ref2;
		Int_t adc_chan_opticaldelay_ref3;
		Int_t adc_chan_opticaldelay_ref4;
		Int_t adc_chan_opticaldelay_ref5;
		Int_t adc_chan_opticaldelay_ref6;
		Int_t adc_chan_opticaldelay_ref7;
		Int_t adc_chan_opticaldelay_ref8;
		Int_t adc_chan_opticaldelay_ref9;
		Int_t adc_chan_opticaldelay_ref10;
		Int_t adc_chan_opticaldelay_ref11;
		Int_t adc_chan_opticaldelay_ref12;


	ClassDef(TRemiUnpackProc,1);
};

#endif //TONLUNPACKPROCESSOR_H

//----------------------------END OF GO4 SOURCE FILE ---------------------
