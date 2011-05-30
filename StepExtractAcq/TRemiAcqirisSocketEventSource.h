//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This class provides TDC and ADC raw data arrays from Acqiris data file
//----------------------------------------------------------------

#ifndef TREMIACQIRISSOCKETEVENTSOURCE_H
#define TREMIACQIRISSOCKETEVENTSOURCE_H

#include "TRemiAcqirisEventSource.h"
#include "TRemiAcqirisBuffer.h"
#include "TRemiAcqirisEvent.h"

#include "TGo4UserSourceParameter.h"
#include "TGo4Condition.h"

#include "TMonitor.h"
#include "TSocket.h"
#include "TClass.h"
#include "Riostream.h"
#include "Rtypes.h"

#include <vector>

class TRemiAcqirisSocketEventSource : public TRemiAcqirisEventSource
{
	public:
		TRemiAcqirisSocketEventSource();

		/** Create source specifying values directly */
		TRemiAcqirisSocketEventSource(const char* name, const char* args, Int_t port);

		/** Creat source from setup within usersource parameter object */
		TRemiAcqirisSocketEventSource(TGo4UserSourceParameter* par);

		virtual ~TRemiAcqirisSocketEventSource();


		/** This method checks if event class is suited for the source */
		virtual Bool_t CheckEventClass(TClass* cl);

		/** This methods actually fills the target event class which is passed as pointer.
		* Uses the latest event which is referenced
		* by fxEvent or fxBuffer. Does _not_ fetch a new event
		* from source, therefore one source event may be used
		* to fill several TRemiExtractEvent classes. */
		virtual Bool_t BuildEvent(TGo4EventElement* dest);

		Bool_t ReceiveData(TSocket* Socket);

		
	private:
		void Init();
		Int_t OpenSocket();
		Int_t CloseSocket();

		TMonitor*	fMonitor;	///< Monitor to wait for data
		
		Bool_t	ProcessEvent ();
		
		void	RunWaitingProcesses ();
		Long_t mThen;	///< Time reference
		
		TSocket* 	fSocket;	///< Socket that connects with the data source
		TString 	mServerUrl;	///< name of text file containing list of data files
		Bool_t 	mServerIsOpen;	///< Flag whether text file is open
		
		Char_t*	mBuffer;
		Long_t	mSizeOfBuffer;
		
		TRemiAcqirisEvent fTempEvent;
		
//		Long_t mLMAheaderSize;	///< Size of the file header
//		Bool_t mLMAfileActive;	///< Is there a active LMA file connected to the archive?
		
		vector<TRemiAcqirisEvent>	fEventBuffer;	///< Buffer to temporarily save arrays
		

	ClassDef(TRemiAcqirisSocketEventSource, 1);
};

#endif //TGO4MBSSOURCE_H
