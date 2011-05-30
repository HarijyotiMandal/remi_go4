//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This class provides TDC and ADC raw data archiverays from Acqiris data file
//----------------------------------------------------------------

#include "TRemiAcqirisSocketEventSource.h"

#include "TSystem.h"

/**
* \brief Default constructor. Not to be used
*/
TRemiAcqirisSocketEventSource::TRemiAcqirisSocketEventSource() :
	TRemiAcqirisEventSource()
{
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
	
	fEventBuffer = vector<TRemiAcqirisEvent> (0);
	fTempEvent.init(mNumAcqChan, fConfigFile);

	
	mThen = (long long) gSystem->Now();
	
	// Open Socket
	if (!fMonitor)
		fMonitor = new TMonitor ();
	OpenSocket();
	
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
	fOutput->CheckSizes(mNumAdcChan, mNumTdcChan, mNumTdcHits);
	fOutput->Clear();
	
	mValidOutputEvent = kFALSE;
	
	RunWaitingProcesses();

	// Get Event from Buffer if not empty and no event available
	if (!mEventHasData && (fEventBuffer.size()) )
		ProcessEvent();
	
	// Extract data of one minibunch and copy it into the output event
	if (mEventHasData)
		SingleShotEvent();

	return mValidOutputEvent; // must be set to kTRUE to save output event. This happens in SingleShotEvent()
}

/** \brief Open the connection to server */
Int_t TRemiAcqirisSocketEventSource::OpenSocket()
{
	if (fMonitor->IsActive(fSocket))
		cout << "Already connected to: "<<fSocket->GetInetAddress().GetHostName()<<endl;
	else
	{
		//make some status output//
		cout << "Currently trying to connect to:"<<endl;
		cout << mServerUrl <<endl;
		
		//create a socket and connect it to the adress given above
		fSocket = new TSocket(mServerUrl, 9090);
		if (!fSocket->IsValid())
		{
			SetCreateStatus(1);
			SetErrMess(Form("could not connect to: %s", mServerUrl.Data()));
		}
		else
		{
			cout << "Connected to: "<<fSocket->GetInetAddress().GetHostName()<<endl;

			fMonitor->Add(fSocket);
		
			// Connect socket with ReceiveData() function
			fMonitor->Connect("Ready(TSocket*)", "TRemiAcqirisSocketEventSource", this, "ReceiveData(TSocket*)");
		}
		
	}
	return 1;
}

/** \brief Close the connection to server */
Int_t TRemiAcqirisSocketEventSource::CloseSocket()
{
	cout << "**** TRemiAcqirisSocketEventSource: Close connection"<< endl;
	delete fSocket;
	return 0;
}

/** \brief Read data from socket into buffer and fill it into TRemiAcqirisEvent */
Bool_t TRemiAcqirisSocketEventSource::ReceiveData(TSocket *Socket)
{
	mEventHasData = kFALSE;
	
	//read the first 4 bytes (sizeof(long)), which include the length of the total buffer
	int  n;
	long len;
	if ((n = Socket->RecvRaw(&len, sizeof(long))) <= 0) 
	{
		if (n == -5) // Connection reset or broken
		{
			cout << "Connection closed after reading length"<<endl;
			Socket->Close();
		}
		SetCreateStatus(1);
		SetErrMess("something bad happened getting the length ");
	}
	
	//we do not need to read the complete buffer, because we already read the first 4 bytes
	len -= sizeof(long); 
	
	//read the remaining buffer to buf, resize it if it is too small
	if (mSizeOfBuffer < len)
	{
		//cout <<"resize buffer "<<sizeOfBuffer<<"  "<<len<<endl;
		delete [] mBuffer;
		mBuffer = new char[len*2];
		mSizeOfBuffer = len*2;
	}
	
	if ((n = fSocket->RecvRaw(mBuffer, len)) <= 0)
	{
		if (n == -5)// Connection reset or broken
		{
			cout << "Connection closed after reading buffer"<<endl;
			Socket->Close();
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
	
	fTempEvent.readEvent(buffer);
	fEventBuffer.push_back(fTempEvent);
	
	return kTRUE;
}

/**
 * \brief Get the last event from the temporary buffer and process it
 */
Bool_t TRemiAcqirisSocketEventSource::ProcessEvent()
{
	fAcqirisEvent = fEventBuffer.back();
	fEventBuffer.pop_back();
	fSoftTDC->search_for_Peaks(fAcqirisEvent);
	fSoftADC->runAdc(fAcqirisEvent);
	mEventHasData = kTRUE;
	mMinibunchIndex = 0;
	return kTRUE;
}

/**
 * \brief Executes waiting processes every 20 ms
 */
void TRemiAcqirisSocketEventSource::RunWaitingProcesses()
{
	if ( ((long long) gSystem->Now() - mThen) > 20)
	{
		gSystem->ProcessEvents();
		mThen = (long long) gSystem->Now();
	}

}


ClassImp(TRemiAcqirisSocketEventSource);
