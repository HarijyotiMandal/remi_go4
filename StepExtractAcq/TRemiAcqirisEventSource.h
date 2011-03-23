//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This class provides TDC and ADC raw data arrays from Acqiris data file
//----------------------------------------------------------------

#ifndef TREMIACQIRISEVENTSOURCE_H
#define TREMIACQIRISEVENTSOURCE_H

#include "TRemiExtractAcqProc.h"
#include "Parameters/TRemiAcqirisSingleShotParameter.h"
#include "../Core/TRemiIncludeFunctions.h"
#include "../EventElement/TRemiExtractEvent.h"
#include "TRemiAcqirisChannel.h"
#include "TRemiAcqirisPeak.h"
#include "TRemiAcqirisArchive.h"
#include "TRemiAcqirisEvent.h"
#include "TRemiAcqirisSoftTdc.h"
#include "TRemiAcqirisSoftAdc.h"

#include "TGo4EventSource.h"
#include "TGo4UserSourceParameter.h"
#include "TGo4Condition.h"

#include "TH1.h"
#include "TClass.h"
#include "Riostream.h"
#include "Rtypes.h"

#include <algorithm>
#include <vector>

class TRemiAcqirisEventSource : public TGo4EventSource, public TRemiIncludeFunctions
{
	public:

		TRemiAcqirisEventSource();

		/** Create source specifying values directly */
		TRemiAcqirisEventSource(const char* name, const char* args, Int_t port);

		/** Creat source from setup within usersource parameter object */
		TRemiAcqirisEventSource(TGo4UserSourceParameter* par);

		virtual ~TRemiAcqirisEventSource();


		/** This method checks if event class is suited for the source */
		virtual Bool_t CheckEventClass(TClass* cl);

		/** This methods actually fills the target event class which is passed as pointer.
		* Uses the latest event which is referenced
		* by fxEvent or fxBuffer. Does _not_ fetch a new event
		* from source, therefore one source event may be used
		* to fill several TRemiExtractEvent classes. */
		virtual Bool_t BuildEvent(TGo4EventElement* dest);

		
	private:
		void Init();
		Int_t OpenListFile();
		Int_t CloseListFile();
		Bool_t ProcessListFile();

		Bool_t 	OpenLMAFile (TString FileName);
		Bool_t	ProcessLMAFile ();
		
		Bool_t SingleShotEvent();
		Int_t FillTdcChannel(Int_t tdctarget);
		Int_t FillAdcChannel(Int_t adctarget);
		
		TRemiExtractEvent* 	fOutput;	///< Output event
		
		Int_t 	mNumAdcChan;	///< number of ADC channels
		Int_t 	mNumTdcChan;	///< number of TDC channels
		Int_t 	mNumTdcHits;	///< number of TDC hits per channel
		
		Int_t	mAdcChanEventId;	///< ADC channel for event ID
		Int_t	mAdcChanMbIndex;	///< ADC channel for minibunch index
		Int_t	mAdcChanOffset;	///< ADC channel for the offset of the current minibunch window
		
		std::ifstream* 	fListFile;	///< file that contains the list of data files in ascii format.
		TString 	mListFileName;	///< name of text file containing list of data files
		Bool_t 	mListFileIsOpen;	///< Flag whether text file is open
		
		TRemiAcqirisArchive*	fLMAfile;	///< Archive object that handles the communication with the LMA data file
		Long_t mLMAheaderSize;	///< Size of the file header
		Short_t mNumAcqChan;	///< Number of channels on the Acqiris instrument
		Bool_t mLMAfileActive;	///< Is there a active LMA file connected to the archive?
		
		TRemiAcqirisSoftTdc*	fSoftTDC;	///< Software TDC to determine timing of signals
		TRemiAcqirisSoftAdc*	fSoftADC;	///< Software ADC 
		
		TRemiAcqirisEvent	fAcqirisEvent;	///< Containing and processing the full Event for each pulse train
		Bool_t	mEventHasData; ///< Is there still data in fAcqirisEvent that has not been converted into an Output event?
		
		TRemiAcqirisSingleShotParameter*	fParaSingleShot;	///< Parameters for the extraction of the single shot events
		Int_t mMinibunchIndex;	///< Current minibunch index with in a pulse traun
		TRemiAcqirisPeak*	fPeakStart;	///< Peak that represents the start of the range to extract into final object
		TRemiAcqirisPeak*	fPeakEnd;	///< Peak that represents the end of the range to extract into final object
		
		Float_t	mTdcBinsPerNs;	///< Conversion factor from nanosecond to "TDC-bins" in the Extract Event
		
		Bool_t mValidOutputEvent;	///< Flag to activate if a valid output event has been produced
		
		std::vector<TH1I*>	fHistTdcAll;	///< Histograms showing all peaks per TDC output channel
		std::vector< std::vector<TH1I*> >	fHistTdcHits;	///< Histograms showing all peaks per TDC output channel per hit
		std::vector<TH1I*>	fHistTdcMinibunch;	///< Histogram showing total number of hits per channel for each minibunch
		
		std::vector<TH1I*>	fHistAdc;	///< Histogram showing ADC results
		
		TGo4WinCond*	fConTdcVeto;	///< Condition to veto hits from a certain time range
		vector<Bool_t>	mUseTdcVeto;	///< List of booleans that define if vetoeing is used for a channel
		vector<Int_t>	mTdcSourceChannel;	///< List of Source channel for each TDC channel
		vector<Short_t>	mTdcSourcePolarity;	///< List of source polarity for each TDC channel
		
		vector<Int_t>	mAdcSourceChannel;	///< List of Source channel for each ADC channel
		

	ClassDef(TRemiAcqirisEventSource, 1);
};

#endif //TGO4MBSSOURCE_H
