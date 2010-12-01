//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This class provides TDC and ADC raw data archiverays from Acqiris data file
//----------------------------------------------------------------

#include "TRemiAcqirisEventSource.h"


/**
* \brief Default constructor. Not to be used
*/
TRemiAcqirisEventSource::TRemiAcqirisEventSource() :
TGo4EventSource("no event source"),
mFileIsOpen(kFALSE),
        fFile(0)
{
}

/**
* \brief Constructor with text archiveguments
*/
TRemiAcqirisEventSource::TRemiAcqirisEventSource(const char* name, const char* archivegs, Int_t port) :
TGo4EventSource(name),
TRemiIncludeFunctions("Acqiris.conf"),
mFileIsOpen(kFALSE),
        fFile(0)
{
	Open();
}

/**
* \brief Constructor invoked with TGo4UserSourceParchiveameter object
* 
* This is the principal constructor called by the GUI framework
*/
TRemiAcqirisEventSource::TRemiAcqirisEventSource(TGo4UserSourceParameter* parchive) :
TGo4EventSource(parchive->GetName()),
TRemiIncludeFunctions("Acqiris.conf"),
mFileIsOpen(kFALSE),
        fFile(0)
{
	mFileName=parchive->GetName();
	Open();
}

TRemiAcqirisEventSource::~TRemiAcqirisEventSource()
{
	Close();
}

Bool_t TRemiAcqirisEventSource::CheckEventClass(TClass* cl)
{
   return cl->InheritsFrom(TRemiExtractEvent::Class());
}

Bool_t TRemiAcqirisEventSource::BuildEvent(TGo4EventElement* dest)
{
	fOutput = dynamic_cast<TRemiExtractEvent*> (dest);
	if (fOutput==0) return kFALSE;
	fOutput->CheckSizes(mNumAdcChan, mNumTdcChan, mNumTdcHits);

	TString buffer;

	// Go through input file and look for a .lma file in each line
	do 
	{
		buffer.ReadLine(*fFile); // read whole line into buffer
		if( fFile->eof() || !fFile->good()) 
		{
			// reached last line or read error?
			cout << "**** TRemiAcqirisEventSource: End of input file " << mFileName << endl;
			ThrowEOF( 1, 1, Form("**** TRemiAcqirisEventSource: End of input file %s", mFileName.Data()) );
		}
		if (buffer.Contains(".lma"))
			AnalyzeFile(buffer);
	} 
	while ( buffer.Contains("#") || buffer.Contains("!") ); // skip any comments


	return kTRUE;
}

Int_t TRemiAcqirisEventSource::Open()
{
	cout << "**** TRemiAcqirisEventSource: Initialise" <<endl;
	// First of all load configuration
	mNumAdcChan = fConfigFile->read ("num_adc_chan", 16);
	mNumTdcChan = fConfigFile->read ("num_tdc_chan", 16);
	mNumTdcHits = fConfigFile->read ("num_tdc_hits", 10);
	
	if(mFileIsOpen) return -1;
	cout << "**** TRemiAcqirisEventSource: Open file "<< mFileName << endl;
	// open connection/file
	fFile = new std::ifstream(mFileName);
	if(( fFile==0) || !fFile->good()) {
		delete fFile; fFile = 0;
		SetCreateStatus(1);
		SetErrMess(Form("Eror opening user file: %s", mFileName.Data()));
	}
	mFileIsOpen=kTRUE;
	return 0;
}

Int_t TRemiAcqirisEventSource::Close()
{
	if(!mFileIsOpen) return -1;
	cout << "**** TRemiAcqirisEventSource: Close file"<< endl;
	Int_t status=0; // closestatus of source
	delete fFile;
	mFileIsOpen=kFALSE;
	return status;
}

Bool_t TRemiAcqirisEventSource::AnalyzeFile ( TString FileName )
{
	cout << "**** TRemiAcqirisEventSource: Analysing data file " << FileName << endl;
	
	//--open an Archive with filename and check wether the file was opened correctly--//
	TRemiAcqirisArchive archive(FileName, TRemiAcqirisArchive::ArReading);
	if(!archive.fileIsOpen())
	{
		std::cout << "**** TRemiAcqirisEventSource: Error opening file " << FileName << std::endl;
		return kFALSE;
	}
	
	//--reset the event counter--//
// 	EventCounter=0;
	
	//--do some output--//
	std::cout <<"working on File: "<<FileName<<std::endl;
	
	
	//--read file Header--//
	Long_t headersize=0;
	archive >> headersize;	//size of header
	Short_t nbrChans=0;
	archive >> nbrChans;		//nbr of Channels in Instrument
	
	//--create an Event with the right amount of Channels--//
	fAcqirisEvent.init(nbrChans);
	fAcqirisEvent.readFileHeader(archive);	//let the event read the rest of the header
	
	
	//###############################  main file processing loop  #############################################		
	
	//--go through file an analyze the data--//
	
	while (!archive.EndOfFile())
	{
		fAcqirisEvent.serialize(archive);	// Datei einlesen
		fSoftTDC.search_for_Peaks(fAcqirisEvent);
		ionDet->submit(&fAcqirisEvent);	// Signale sortieren
		elecDet->submit(&fAcqirisEvent);
		an->analyze_IonDetector(ionDet);	// Detektoreigenschaften analysieren
		an->analyze_ElecDetector(elecDet);
		se.set_DetHits(ionDet);
		se.set_DetHits(elecDet);
		an->analyze_Physics(se); // Physik analysieren
		++EventCounter;
		fAcqirisEvent.clearchive();
		se.clearchive();
	}
	
	//###########################################################################################################
	
	return kTRUE;
}

