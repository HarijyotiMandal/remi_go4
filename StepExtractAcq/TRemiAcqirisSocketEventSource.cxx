//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		This class provides TDC and ADC raw data archiverays from Acqiris data file
//----------------------------------------------------------------

#include "TRemiAcqirisSocketEventSource.h"

#include "TRemiAcqirisDataStreamError.h"
#include "TRemiAcqirisBuffer.h"
#include "../EventElement/TRemiExtractEvent.h"

#include "TGo4UserSourceParameter.h"

#include "TSocket.h"
#include "TMonitor.h"
#include "TClass.h"
#include "TSystem.h"



/**
* \brief Default constructor. Not to be used
*/
TRemiAcqirisSocketEventSource::TRemiAcqirisSocketEventSource() :
	TRemiAcqirisEventSource()
{
	mServerUrl = "131.169.215.62";
	Init();
	
}

/**
* \brief Constructor with text arguments
*/
TRemiAcqirisSocketEventSource::TRemiAcqirisSocketEventSource(const char* name, const char* archivegs, Int_t port) :
	TRemiAcqirisEventSource(name, archivegs, port)
{
	mServerUrl = name;
	Init();
}

/**
* \brief Constructor invoked with TGo4UserSourceParchiveameter object
* 
* This is the principal constructor called by the GUI framework
*/
TRemiAcqirisSocketEventSource::TRemiAcqirisSocketEventSource(TGo4UserSourceParameter* ParUserSource) :
	TRemiAcqirisEventSource(ParUserSource)
{
	mServerUrl = ParUserSource->GetName();
	Init();
}

/** \brief Initialise Acqiris File Event Source */
void TRemiAcqirisSocketEventSource::Init()
{
	cout << "**** TRemiAcqirisSocketEventSource: Initialise" <<endl;
	
	InitGeneral();
	mEventHasData = kFALSE;
	
	// Intialise other variables
	mBuffer = 0;
	mSizeOfBuffer = 0;
	
	fEventBuffer = vector<TRemiAcqirisEvent*> (0);

	mWaitingProcessesThen = (Long64_t) gSystem->Now();
	
	mReconnectThen = (Long64_t) gSystem->Now();
	mReconnectInterval = fConfigFile->read("acq_reconnect_interval", 1000);
	
	fAcqirisEvent.init(mNumAcqChan, fConfigFile);
	
	// Open Socket
	mServerIsOpen = kFALSE;
/*	if (!fMonitor)
		fMonitor = new TMonitor ();*/
	OpenSocket();
	
	// Enable rescaling of Fill 'n' Go histograms
	EnableRescaleFillToHist();
	
}

/** \brief Destructor */
TRemiAcqirisSocketEventSource::~TRemiAcqirisSocketEventSource()
{
	CloseSocket();
}

Bool_t TRemiAcqirisSocketEventSource::CheckEventClass(TClass* cl)
{
   return cl->InheritsFrom(TRemiExtractEvent::Class());
}

Bool_t TRemiAcqirisSocketEventSource::BuildEvent(TGo4EventElement* dest)
{
	fOutput = dynamic_cast<TRemiExtractEvent*> (dest);
	if (fOutput==0) return kFALSE;
	fOutput->CheckSizes(mNumAdcChan, mNumTdcChan);
	fOutput->Clear();
	
	mValidOutputEvent = kFALSE;
	
	if (!mServerIsOpen)
		CheckForReconnect();

	// Get Event from Buffer if buffer is not empty and no event currently open
	if (!mEventHasData && mServerIsOpen )
	{
		// Whenever a wrong (negative or very large) length for a to-be-made
		// array allocation is read from the datastream an exception is thrown
		// Catch those here, close the socket, restart ...

		try {

			ReceiveDataDirect();

		}
		catch (const TRemiAcqirisDataStreamError & e) {
			std::cout << "Caught: " << e.what() << std::endl;

			fReceiverSocket->Close();
			mServerIsOpen = kFALSE;

			return 0;
		}

	}
	
	// Extract data of one minibunch and copy it into the output event
	if (mEventHasData)
		SingleShotEvent();
	
	FillTo1DHist(mValidOutputEvent, "Valid output", "Valid output event", 2, 0, 2, "Acq");

	// Disable rescaling of Fill 'n' Go histograms
	DisableRescaleFillToHist();
	
	return mValidOutputEvent; // must be set to kTRUE to save output event. This happens in SingleShotEvent()
}

/** \brief Open the connection to server */
Int_t TRemiAcqirisSocketEventSource::OpenSocket()
{
/*	if ((fSocket) && (fMonitor->IsActive(fSocket)) && (fSocket->IsValid()) )
		cout << "**** TRemiAcqirisSocketEventSource: Already connected to: "<<fSocket->GetInetAddress().GetHostName()<<endl;
	else
	{*/
		//make some status output//
		cout << "**** TRemiAcqirisSocketEventSource: Currently trying to connect to:" << mServerUrl <<endl;
		
		//create a socket and connect it to the adress given above
		fReceiverSocket = new TSocket(mServerUrl, 9090);
		if (!fReceiverSocket->IsValid())
		{
			SetCreateStatus(1);
			SetErrMess(Form("**** TRemiAcqirisSocketEventSource: could not connect to: %s", mServerUrl.Data()));
			cout << "**** TRemiAcqirisSocketEventSource: could not connect to:" << mServerUrl.Data() << endl;
			mServerIsOpen = kFALSE;
			return 0;
		}
		else
		{
			cout << "**** TRemiAcqirisSocketEventSource: Connected to: " << fReceiverSocket->GetInetAddress().GetHostName()<<endl;

// 			if (!fMonitor)
			{
				fMonitor = new TMonitor();
// 			if (!fMonitor->IsActive(Socket))
// 			{
// 				fMonitor->Add(fReceiverSocket);
			
				// Connect socket with ReceiveData() function
// 				fMonitor->Connect("Ready(TSocket*)", "TRemiAcqirisSocketEventSource", this, "ReceiveData(TSocket*)");
			}
		}
		
// 	}
	mServerIsOpen = kTRUE;
	return 1;
}

/** \brief Close the connection to server */
Int_t TRemiAcqirisSocketEventSource::CloseSocket()
{
	//cout << "**** TRemiAcqirisSocketEventSource: Close connection"<< endl;
//	if (fMonitor)
//		delete fMonitor;
	if (fReceiverSocket)
		delete fReceiverSocket;
	// clear event buffer
	while (fEventBuffer.size())
	{
		delete fEventBuffer.back();
		fEventBuffer.pop_back();
	}
	return 0;
}

/** \brief Read data from socket into buffer and fill it into TRemiAcqirisEvent */
Bool_t TRemiAcqirisSocketEventSource::ReceiveData(TSocket *Socket)
{
	if (Socket && Socket->IsValid())
	{
		//read the first 4 bytes (sizeof(long)), which include the length of the total buffer
		Int_t  n;
		Int_t len;
		if ((n = Socket->RecvRaw(&len, sizeof(Int_t))) <= 0) 
		{
			if (n == -5) // Connection reset or broken
			{
				cout << "Connection closed after reading length"<<endl;
				Socket->Close();
				mServerIsOpen = kFALSE;
			}
			SetCreateStatus(1);
			SetErrMess("something bad happened getting the length ");
		}
		
		//we do not need to read the complete buffer, because we already read the first 4 bytes
		len -= sizeof(Int_t); 
		
		//read the remaining buffer to buf, resize it if it is too small
		if (mSizeOfBuffer < len)
		{
			//cout <<"resize buffer "<<sizeOfBuffer<<"  "<<len<<endl;
			delete [] mBuffer;
			mBuffer = new char[len*2];
			mSizeOfBuffer = len*2;
		}
		
		if ((n = Socket->RecvRaw(mBuffer, len)) <= 0)
		{
			if (n == -5)// Connection reset or broken
			{
				cout << "Connection closed after reading buffer"<<endl;
				Socket->Close();
				mServerIsOpen = kFALSE;
			}
			SetCreateStatus(1);
			SetErrMess("something bad happened reading the buffer ");
		}
		if (n != len)
		{
			cout << "We have not received the right amount of Data: " << len<<" "<<n<<endl;
			return 0;
		}
		
		
		//give the buffer to the mybuffer class to help serialize it//
		TRemiAcqirisBuffer* buffer = new TRemiAcqirisBuffer(mBuffer,len);
		
		fTempEvent = new TRemiAcqirisEvent(mNumAcqChan, fConfigFile);
		fTempEvent->readEvent(buffer);
		fEventBuffer.push_back(fTempEvent);
	}
	
	return kTRUE;
}

Int_t TRemiAcqirisSocketEventSource::ReceiveDataDirect()
{
	if (fReceiverSocket && fReceiverSocket->IsValid())
	{
		Int_t length;
		Int_t answer = fReceiverSocket->RecvRaw(&length, sizeof(Int_t));

		if ((length <= 0) || (MAX_ARRAY_LENGTH < length))
		{
			throw TRemiAcqirisDataStreamError(length, "length", __func__, __FILE__, __LINE__);
		}

		if (answer <= 0)
		{
			fReceiverSocket->Close();
			mServerIsOpen = kFALSE;
			std::cout << "**** TRemiAcqirisSocketEventSource: Server " << mServerUrl << " failed to send the length of the buffer " << std::endl;
			return 0;
		}
		else	// We got the buffer length
		{

			// we do not need to read the complete buffer, because we already read the first 4 bytes
			length -= sizeof(Int_t); 
			
			// resize mBuffer if it is too small
			if (mSizeOfBuffer < length)
			{
				delete [] mBuffer;
				mBuffer = new char[length*2];
				mSizeOfBuffer = length*2;
			}
			
			// read stream into buffer
			answer = fReceiverSocket->RecvRaw(mBuffer, length);
			if (answer <= 0)
			{
				fReceiverSocket->Close();
				mServerIsOpen = kFALSE;
				std::cout << "**** TRemiAcqirisSocketEventSource: Server " << mServerUrl << " failed to send the buffer " << std::endl;
				return 0;
			}
			else // We have a buffer
			{
				TRemiAcqirisBuffer* BufferHandler = new TRemiAcqirisBuffer(mBuffer,length);
				fAcqirisEvent.clear();
				fAcqirisEvent.readEvent(BufferHandler);
				mEventHasData = kTRUE;
				mMinibunchIndex = 0;
				return 1;
			}
		}
	} 
	else	// Socket not active
	{
		mServerIsOpen = kFALSE;
		return 0;
	}
}


/**
 * \brief Get the last event from the temporary buffer and process it
 */
Bool_t TRemiAcqirisSocketEventSource::GetEventFromBuffer()
{
	fAcqirisEvent = *fEventBuffer.back();
	delete fEventBuffer.back();
	fEventBuffer.pop_back();
	mEventHasData = kTRUE;
	mMinibunchIndex = 0;
	return kTRUE;
}

/**
 * \brief Executes waiting processes every 5 ms
 */
void TRemiAcqirisSocketEventSource::RunWaitingProcesses()
{
	if ( ((Long64_t) gSystem->Now() - mWaitingProcessesThen) > 5)
	{
		gSystem->ProcessEvents();
		mWaitingProcessesThen = (Long64_t) gSystem->Now();
	}
}

/**
 * \brief Checks for reconnection in the defined interval
 */
void TRemiAcqirisSocketEventSource::CheckForReconnect()
{
	if ( ((Long64_t) gSystem->Now() - mReconnectThen) > mReconnectInterval)
	{
		OpenSocket();
		mReconnectThen = (Long64_t) gSystem->Now();
	}
}



ClassImp(TRemiAcqirisSocketEventSource);
