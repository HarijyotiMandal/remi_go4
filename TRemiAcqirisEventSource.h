//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This class provides TDC and ADC raw data arrays from Acqiris data file
//----------------------------------------------------------------

#ifndef TREMIACQIRISEVENTSOURCE_H
#define TREMIACQIRISEVENTSOURCE_H

#include "TRemiIncludeFunctions.h"
#include "TRemiExtractEvent.h"
#include "TRemiAcqirisArchive.h"
#include "TRemiAcqirisEvent.h"
#include "TRemiAcqirisSoftTDC.h"
#include "TRemiAcqirisDetector.h"

#include "TGo4EventSource.h"
#include "TGo4UserSourceParameter.h"

#include "TClass.h"
#include "Riostream.h"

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
		/** Open the file or connection. */
		virtual Int_t Open();

		/** Close the file or connection. */
		virtual Int_t Close();

		Bool_t 	AnalyzeFile (TString FileName);
		
		TRemiExtractEvent* 	fOutput;	///< Output event
		
		Int_t 	mNumAdcChan;	///< number of ADC channels
		Int_t 	mNumTdcChan;	///< number of TDC channels
		Int_t 	mNumTdcHits;	///< number of TDC hits per channel
		
		TString 	mFileName;	///< name of text file containing list of data files
		Bool_t 	mFileIsOpen;	///< Flag whether text file is open
		std::ifstream* 	fFile;	///< file that contains the list of data files in ascii format.
		
		TRemiAcqirisEvent	fAcqirisEvent;	///< Containing and processing the full Event for each pulse train
		SoftTDC	fSoftTDC;	///< Software TDC to determine time of signals
		TRemiAcqirisDetector*	fIonDet;
		

	ClassDef(TRemiAcqirisEventSource, 1);
};

#endif //TGO4MBSSOURCE_H
