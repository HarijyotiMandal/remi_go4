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
TGo4EventSource("no event source")
{
}

/**
* \brief Constructor with text arguments
*/
TRemiAcqirisEventSource::TRemiAcqirisEventSource(const char* name, const char* archivegs, Int_t port) :
TGo4EventSource(name),
TRemiIncludeFunctions(ACQIRISCONFIG)
{
	
	Init();
}

/**
* \brief Constructor invoked with TGo4UserSourceParchiveameter object
* 
* This is the principal constructor called by the GUI framework
*/
TRemiAcqirisEventSource::TRemiAcqirisEventSource(TGo4UserSourceParameter* ParUserSource) :
TGo4EventSource(ParUserSource->GetName()),
TRemiIncludeFunctions("cAcqiris.conf")
{
	mListFileName=ParUserSource->GetName();
	Init();
}

/** \brief Initialise Acqiris Event Source */
void TRemiAcqirisEventSource::Init()
{
	cout << "**** TRemiAcqirisEventSource: Initialise" <<endl;
	Long_t i,j;
	TString fieldname;
	
	// First of all load configuration
	mNumAdcChan = fConfigFile->read ("num_adc_chan", 16);
	mNumTdcChan = fConfigFile->read ("num_tdc_chan", 16);
	mNumTdcHits = fConfigFile->read ("num_tdc_hits", 10);
	mNumAcqChan = fConfigFile->read ("num_acq_chan", 0);
	
	mAdcChanEventId = fConfigFile->read ("acq_adc_chan_eventid", 0);
	mAdcChanMbIndex = fConfigFile->read ("acq_adc_chan_mbindex", 0);
	mAdcChanOffset = fConfigFile->read ("acq_adc_chan_offset", 0);
	
	mTdcBinsPerNs = fConfigFile->read ("acq_tdc_bins_per_ns", 1.);
	
	mUseTdcVeto = vector<Bool_t> (mNumTdcChan);
	mTdcSourceChannel = vector<Int_t> (mNumTdcChan);
	mTdcSourcePolarity = vector<Short_t> (mNumTdcChan);
	for (i=0; i<mNumTdcChan; i++)
	{
		fieldname.Form("tdc_chan_%li_use_veto", i);
		mUseTdcVeto[i] = fConfigFile->read(fieldname.Data(), false);
		fieldname.Form("tdc_chan_%li_acq_channel", i);
		mTdcSourceChannel[i] = fConfigFile->read(fieldname.Data(), 0) - 1;
		fieldname.Form("tdc_chan_%li_acq_polarity", i);
		mTdcSourcePolarity[i] = fConfigFile->read(fieldname.Data(), 0);
	}
	
	mAdcSourceChannel = vector<Int_t> (mNumAdcChan);
	for (i=0; i<mNumAdcChan; i++)
	{
		fieldname.Form("adc_chan_%li_acq_channel", i);
		mAdcSourceChannel[i] = fConfigFile->read(fieldname.Data(), 0) - 1;
	}
	
	// Intialise other variables
	mListFileIsOpen = kFALSE;
	
	mLMAheaderSize = 0;
	mLMAfileActive = kFALSE;
	
	mMinibunchIndex = 0;
	
	fSoftTDC = new TRemiAcqirisSoftTdc(fConfigFile->getFilename());
	fSoftADC = new TRemiAcqirisSoftAdc(fConfigFile->getFilename());
	fLMAfile = new TRemiAcqirisArchive(TRemiAcqirisArchive::ArReading);
	
	fParaSingleShot = MakeParam<TRemiAcqirisSingleShotParameter>("Par SingleShot", "Acq");
	
	fPeakStart = new TRemiAcqirisPeak ();
	fPeakEnd = new TRemiAcqirisPeak ();
	
	// Open List file
	OpenListFile();
	
	
	//-------------------//
	// Create histograms //
	//-------------------//
	
	TString basefolder = "Acq";
	TString folder, hname, htitle;
	
	Double_t hist_tdc_min = fConfigFile->read("acq_hist_tdc_min", 0.);
	Double_t hist_tdc_max = fConfigFile->read("acq_hist_tdc_max", 100000.);
	Int_t hist_tdc_bins = fConfigFile->read("acq_hist_tdc_bins", 1000);
	
	Int_t hist_minibunch_max = fConfigFile->read("acq_hist_minibunch_max", 20);
			
	fHistTdcMinibunch = std::vector<TH1I*> (mNumTdcChan);
	fHistTdcAll = std::vector<TH1I*> (mNumTdcChan);
	fHistTdcHits = std::vector< std::vector<TH1I*> > (mNumTdcChan);
	
	for (i=0; i<mNumTdcChan; i++)
	{
		folder = basefolder + "/TDC/Channel" + i;
		
		hname = "TdcChan"; hname += i;
		htitle = "All hits of TDC Channel "; htitle += i;
		fHistTdcAll[i] = MakeH1<TH1I> (hname, htitle, hist_tdc_bins, hist_tdc_min, hist_tdc_max, folder);
		
		hname = "MinibunchChan"; hname += i;
		htitle = "TDC events per minibunch for channel "; htitle += i;
		fHistTdcMinibunch[i] = MakeH1<TH1I> (hname, htitle, hist_minibunch_max, 0, hist_minibunch_max, folder);
		
		folder += "/Hits";
		
		fHistTdcHits[i] = std::vector<TH1I*> (mNumTdcHits);
		for (j=0; j<mNumTdcHits; j++)
		{
			hname.Form("Tdc_%li_%li", i, j+1);
			htitle.Form("Tdc channel %li hit %li", i, j+1);
			fHistTdcHits[i][j] = MakeH1<TH1I> (hname, htitle, hist_tdc_bins, hist_tdc_min, hist_tdc_max, folder);
		}
	}
	
	fHistAdc = std::vector<TH1I*>(mNumAdcChan);
	for (i=0; i<mNumAdcChan; i++)
	{
		folder = basefolder + "/ADC";
		hname.Form("AdcChan%li", i);
		htitle.Form("Adc channel %li", i);
		fHistAdc[i] = MakeH1<TH1I>(hname, htitle, "acq_hist_adc_bins", "acq_hist_adc_min", "acq_hist_adc_max", folder);
	}
	
	//-------------------//
	// Create conditions //
	//-------------------//
	
	folder = basefolder;
	hname = fConfigFile->read<TString> ("acq_veto_histogram", "Tdc_0_1");
	fConTdcVeto = MakeWinCon("Tdc_veto", "Veto TDC events", hist_tdc_min, hist_tdc_max, hname, folder);
}

/** \brief Destructor */
TRemiAcqirisEventSource::~TRemiAcqirisEventSource()
{
	CloseListFile();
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
	fOutput->Clear();
	
	mValidOutputEvent = kFALSE;

	// process next line from list file if no active LMA file
	if (!mLMAfileActive)
		ProcessListFile();
	
	// process Acqiris event from LMA file if no data is left to be used from current
	if (mLMAfileActive && !mEventHasData)
		ProcessLMAFile();
	
	// Extract data of one minibunch and copy it into the output event
	if (mLMAfileActive && mEventHasData)
		SingleShotEvent();

	return mValidOutputEvent; // must be set to kTRUE to save output event. This happens in SingleShotEvent()
}

/** \brief Open the list file */
Int_t TRemiAcqirisEventSource::OpenListFile()
{
	if(mListFileIsOpen) return -1;
	cout << "**** TRemiAcqirisEventSource: Open file "<< mListFileName << endl;
	// open connection/file
	fListFile = new std::ifstream(mListFileName);
	if(( fListFile==0) || !fListFile->good()) {
		delete fListFile; fListFile = 0;
		SetCreateStatus(1);
		SetErrMess(Form("Eror opening user file: %s", mListFileName.Data()));
	}
	mListFileIsOpen=kTRUE;
	return 0;
}

/** \brief Close the list file */
Int_t TRemiAcqirisEventSource::CloseListFile()
{
	if(!mListFileIsOpen) return -1;
	cout << "**** TRemiAcqirisEventSource: Close file"<< endl;
	Int_t status=0; // closestatus of source
	delete fListFile;
	mListFileIsOpen=kFALSE;
	return status;
}

/** \brief Read next line from List file */
Bool_t TRemiAcqirisEventSource::ProcessListFile()
{

	TString buffer;
	
	// Go through input file and look for a .lma file in each line
	do 
	{
		buffer.ReadLine(*fListFile); // read whole line into buffer
		if( fListFile->eof() || !fListFile->good()) 
		{
			// reached last line or read error?
			cout << "**** TRemiAcqirisEventSource: End of input file " << mListFileName << endl;
			ThrowEOF( 1, 1, Form("**** TRemiAcqirisEventSource: End of input file %s", mListFileName.Data()) );
			return 0;
		}
		else if (buffer.BeginsWith("@")) // Enables the execution of Root commands from the List Files
		{
			buffer.Remove(0, 1); // Remove leading @
			gROOT->ProcessLine(buffer.Data());
		}
		else if (buffer.Contains(".lma"))
		{
			if (buffer.EndsWith("\n") || buffer.EndsWith("\r"))
				buffer.Chop();
			OpenLMAFile(buffer);
		}
	} 
	while ( (buffer.Length() == 0) || buffer.Contains("#") || buffer.Contains("!") ); // skip any comments
	
	return 1;
}


Bool_t TRemiAcqirisEventSource::OpenLMAFile ( TString FileName )
{
	cout << "**** TRemiAcqirisEventSource: Analysing data file " << FileName << endl;
	
	//--open an Archive with filename and check wether the file was opened correctly--//
	fLMAfile->newFile(FileName);
	if(!fLMAfile->fileIsOpen())
	{
		std::cout << "**** TRemiAcqirisEventSource: Error opening file " << FileName << std::endl;
		return kFALSE;
	}
	
	//--reset the event counter--//
// 	EventCounter=0;
	
	Short_t numChan;
	//--read file Header--//
	*fLMAfile >> mLMAheaderSize;	//size of header
	*fLMAfile >> numChan;		//nbr of Channels in Instrument
	
	if (numChan > mNumAcqChan)
		cout << "**** TRemiAcqirisEventSource: Data source has more channels (" << numChan << ") than set in the Config File (" << mNumAcqChan << ")" << endl;
	
	//--create an Event with the right amount of Channels--//
	fAcqirisEvent.init(numChan, fConfigFile);
	fAcqirisEvent.readFileHeader(*fLMAfile);	//let the event read the rest of the header
	
	fPeakStart->setSampDistNs(fAcqirisEvent.getSampleInterval() * 1e9);
	fPeakEnd->setSampDistNs(fAcqirisEvent.getSampleInterval() * 1e9);
	mLMAfileActive = kTRUE;
	return kTRUE;
}

/**
 * \brief Main data file processing step
 * Reads data from the current LMA file into fAcqirisEvent and runs the Software TDC
 */
Bool_t TRemiAcqirisEventSource::ProcessLMAFile()
{
	if (fLMAfile->EndOfFile())
	{
		mLMAfileActive = kFALSE;
		return kFALSE;
	}
	else
	{
		fAcqirisEvent.clear();
		fAcqirisEvent.serialize(*fLMAfile);	// Datei einlesen
		fSoftTDC->search_for_Peaks(fAcqirisEvent);
		fSoftADC->runAdc(fAcqirisEvent);
		mEventHasData = kTRUE;
		mMinibunchIndex = 0;
	}
	return kTRUE;
}

/**
 * \brief Extracts the data for a single shot from the Acqiris raw event
 */
Bool_t TRemiAcqirisEventSource::SingleShotEvent()
{
	Int_t hitstdc=0, hitsadc=0;
	fPeakStart->setPosition(fParaSingleShot->Offset + mMinibunchIndex * fParaSingleShot->MinibunchDistance);
	fPeakEnd->setPosition(fParaSingleShot->Offset + (mMinibunchIndex+1) * fParaSingleShot->MinibunchDistance + fParaSingleShot->Overlap);
	
	// go through all possible output channels
	for (Int_t chan=0; chan<mNumTdcChan; chan++) // TDC channels
		if (fAcqirisEvent.getUsedChannels() & (0x1<<mTdcSourceChannel[chan])) 
		{
			TRemiAcqirisChannel* channel = fAcqirisEvent.getChannel(mTdcSourceChannel[chan]);
			if  (channel->getTdcMethod() != TRemiAcqirisSoftTdc::kNone) 
				hitstdc += FillTdcChannel(chan);
		}
	for (Int_t chan=0; chan<mNumAdcChan; chan++) // ADC channels
		if (fAcqirisEvent.getUsedChannels() & (0x1<<mAdcSourceChannel[chan])) 
		{
			TRemiAcqirisChannel* channel = fAcqirisEvent.getChannel(mAdcSourceChannel[chan]);
			if (channel->getAdcMethod() != TRemiAcqirisSoftAdc::kNone) 
				hitsadc += FillAdcChannel(chan);
		}

	if ( (hitsadc + hitstdc) > 0 )
	{
		// Write Acqiris properties to ADC channels WARNING: will overwrite existing channel contents
		if (mAdcChanEventId)
			fOutput->fiADC[mAdcChanEventId] = fAcqirisEvent.getEventID();
		if (mAdcChanMbIndex)
			fOutput->fiADC[mAdcChanMbIndex] = mMinibunchIndex;
		if (mAdcChanOffset)
			fOutput->fiADC[mAdcChanOffset] = fPeakStart->getPosition();
		mValidOutputEvent = kTRUE;	// Save event if at least one value has been transferred to Output object
		
		// Fill ADC Histograms
		for (Int_t i=0; i<mNumAdcChan; i++)
			fHistAdc[i]->Fill(fOutput->fiADC[i]);
	}
	
	// At the end increase current Minibunch index and check if end of puls train is reached
	mMinibunchIndex++;
	if (mMinibunchIndex >= fParaSingleShot->NumMinibunches)
		mEventHasData = kFALSE;
	return kTRUE;
}

/**
 * \brief Fills a Tdc channel of the output event 
 * \param tdctarget Output TDC channel number
 */
Int_t TRemiAcqirisEventSource::FillTdcChannel(Int_t tdctarget)
{
	// get Pointers 
	TRemiAcqirisChannel* Channel = fAcqirisEvent.getChannel(mTdcSourceChannel[tdctarget]);
	std::vector<TRemiAcqirisPeak*> *peaks = Channel->getPeaks();
	std::vector<TRemiAcqirisPeak*>::iterator peak = lower_bound(peaks->begin(), peaks->end(), fPeakStart, TRemiAcqirisPeakSorter());
	
	Int_t outputcounter = 0, value;
	while ( (peak != peaks->end()) && TRemiAcqirisPeakSorter()(*peak, fPeakEnd) )
	{
		if (outputcounter >= mNumTdcHits)
		{
			cout << "**** TRemiAcqirisEventSource: Event " << fAcqirisEvent.getEventID() << ", minibunch " << mMinibunchIndex << ", channel " << Channel->getChannelNbr() << " has at least one hit more than reserved in the Extract Event (" << mNumTdcHits << ")" << endl;
			return outputcounter;
		}
		// retrieve current peak position into "value" to copy it into output and use for histograms
		value = static_cast<Int_t> ( ((*peak)->getPosition() - fPeakStart->getPosition()) * mTdcBinsPerNs );
		// Fill some histograms
		
		if ((*peak)->getPolarity() == mTdcSourcePolarity[tdctarget]) // test polarity
		{
			fHistTdcAll[tdctarget]->Fill(value);
			fHistTdcHits[tdctarget][outputcounter]->Fill(value);
			fHistTdcMinibunch[tdctarget]->Fill(mMinibunchIndex);
			
			if ( (mUseTdcVeto[tdctarget] == kFALSE) || (fConTdcVeto->Test( value % static_cast<Int_t>(fParaSingleShot->MinibunchDistance * mTdcBinsPerNs) ) == kFALSE) )// Test veto
			{
				fOutput->fiTDC[tdctarget][outputcounter] = value;
				outputcounter++; // Increase hit counter
			}
		}
		++peak; // move to next peak
	}
	return outputcounter;
}

/**
* \brief Fills a Adc channel of the output event 
* \param adctarget Output ADC channel number
*/
Int_t TRemiAcqirisEventSource::FillAdcChannel(Int_t adctarget)
{
	TRemiAcqirisChannel* Channel = fAcqirisEvent.getChannel(mAdcSourceChannel[adctarget]);
	fOutput->fiADC[adctarget] = Channel->getAdcValue();
	return 1;
}

