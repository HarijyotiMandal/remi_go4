//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This class provides TDC and ADC raw data archiverays from Acqiris data file
//----------------------------------------------------------------

#include "TRemiAcqirisEventSource.h"

/**
* \brief Default constructor. Not to be used
*/
TRemiAcqirisEventSource::TRemiAcqirisEventSource() :
TGo4EventSource("no event source"),
			 TRemiIncludeFunctions(ACQIRISCONFIG)
{
	InitGeneral();
}

/**
* \brief Constructor with text arguments
*/
TRemiAcqirisEventSource::TRemiAcqirisEventSource(const char* name, const char* archivegs, Int_t port) :
	TGo4EventSource(name),
	TRemiIncludeFunctions(ACQIRISCONFIG)
{
	InitGeneral();
}

/**
* \brief Constructor invoked with TGo4UserSourceParchiveameter object
* 
* This is the principal constructor called by the GUI framework
*/
TRemiAcqirisEventSource::TRemiAcqirisEventSource(TGo4UserSourceParameter* ParUserSource) :
	TGo4EventSource(ParUserSource->GetName()),
	TRemiIncludeFunctions(ACQIRISCONFIG)
{
	InitGeneral();
}

/** \brief Initialise Acqiris Event Source */
void TRemiAcqirisEventSource::InitGeneral()
{
	cout << "**** TRemiAcqirisEventSource: Initialise" <<endl;
	Long_t i,j;
	TString fieldname;
	
	// First of all load configuration
	mNumAdcChan = fConfigFile->read ("num_adc_chan", 16);
	mNumTdcChan = fConfigFile->read ("num_tdc_chan", 16);
	mNumTdcHits = fConfigFile->read ("num_tdc_hits", 10);
	mNumAcqChan = fConfigFile->read ("num_acq_chan", 0);
	
	mAdcChanEventId = fConfigFile->read ("acq_adc_chan_eventid", -1);
	mAdcChanMbIndex = fConfigFile->read ("acq_adc_chan_mbindex", -1);
	mAdcChanOffset = fConfigFile->read ("acq_adc_chan_offset", -1);
	mAdcChanBunchId = fConfigFile->read ("acq_adc_chan_bunchid", -1);
	mAdcChanPpDelay = fConfigFile->read ("acq_adc_chan_ppdelay", -1);
	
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
	mMinibunchIndex = 0;
	
	fSoftTDC = new TRemiAcqirisSoftTdc(fConfigFile);
	fSoftADC = new TRemiAcqirisSoftAdc(fConfigFile);
	
	fParaSingleShot = MakeParam<TRemiAcqirisSingleShotParameter>("Par SingleShot", "Acq");
	
	fPeakStart = new TRemiAcqirisPeak ();
	fPeakStart->setSampDistNs(1);
	fPeakEnd = new TRemiAcqirisPeak ();
	fPeakEnd->setSampDistNs(1);
	
	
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
	
	if (fConfigFile->read("use_conpar_online", false))
		gROOT->ProcessLine(".x conpar_online.C()");
}


Bool_t TRemiAcqirisEventSource::CheckEventClass(TClass* cl)
{
   return cl->InheritsFrom(TRemiExtractEvent::Class());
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
		if (fAcqirisEvent->getUsedChannels() & (0x1<<mTdcSourceChannel[chan])) 
		{
			TRemiAcqirisChannel* channel = fAcqirisEvent->getChannel(mTdcSourceChannel[chan]);
			if  (channel->getTdcMethod() != TRemiAcqirisSoftTdc::kNone) 
				hitstdc += FillTdcChannel(chan);
		}
	for (Int_t chan=0; chan<mNumAdcChan; chan++) // ADC channels
		if (fAcqirisEvent->getUsedChannels() & (0x1<<mAdcSourceChannel[chan])) 
		{
			TRemiAcqirisChannel* channel = fAcqirisEvent->getChannel(mAdcSourceChannel[chan]);
			if (channel->getAdcMethod() != TRemiAcqirisSoftAdc::kNone) 
				hitsadc += FillAdcChannel(chan);
		}

	if ( (hitsadc + hitstdc) > 0 )
	{
		// Write Acqiris properties to ADC channels WARNING: will overwrite existing channel contents
		if (mAdcChanEventId != -1)
			fOutput->fiADC[mAdcChanEventId] = fAcqirisEvent->getEventID();
		if (mAdcChanMbIndex != -1)
			fOutput->fiADC[mAdcChanMbIndex] = mMinibunchIndex;
		if (mAdcChanOffset != -1)
			fOutput->fiADC[mAdcChanOffset] = fPeakStart->getPosition();
		if (mAdcChanBunchId != -1)
			fOutput->fiADC[mAdcChanBunchId] = (fAcqirisEvent->getBunchIdPresent()) ? fAcqirisEvent->getBunchID() : 0;
		if (mAdcChanPpDelay != -1)
			fOutput->fiADC[mAdcChanPpDelay] = (fAcqirisEvent->getPpDelayPresent()) ? fAcqirisEvent->getPPdelay() : 0;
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
	TRemiAcqirisChannel* Channel = fAcqirisEvent->getChannel(mTdcSourceChannel[tdctarget]);
	std::vector<TRemiAcqirisPeak*> *peaks = Channel->getPeaks();
	std::vector<TRemiAcqirisPeak*>::iterator peak = lower_bound(peaks->begin(), peaks->end(), fPeakStart, TRemiAcqirisPeakSorter());
	
	Int_t outputcounter = 0, value;
	while ( (peak != peaks->end()) && TRemiAcqirisPeakSorter()(*peak, fPeakEnd) )
	{
		if (outputcounter >= mNumTdcHits)
		{
// 			cout << "**** TRemiAcqirisEventSource: Event " << fAcqirisEvent->getEventID() << ", minibunch " << mMinibunchIndex << ", channel " << Channel->getChannelNbr() << " has at least one hit more than reserved in the Extract Event (" << mNumTdcHits << ")" << endl;
 			cout << "**** TRemiAcqirisEventSource: Increasing number of hits by 10 at Event " << fAcqirisEvent->getEventID() << ", minibunch " << mMinibunchIndex <<  endl;
			mNumTdcHits+=10;
			fOutput->CheckSizes(mNumAdcChan, mNumTdcChan, mNumTdcHits);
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
	fOutput->fiTdcHits[tdctarget]=outputcounter;
	return outputcounter;
}

/**
* \brief Fills a Adc channel of the output event 
* \param adctarget Output ADC channel number
*/
Int_t TRemiAcqirisEventSource::FillAdcChannel(Int_t adctarget)
{
	TRemiAcqirisChannel* Channel = fAcqirisEvent->getChannel(mAdcSourceChannel[adctarget]);
	fOutput->fiADC[adctarget] = Channel->getAdcValue();
	return 1;
}

ClassImp(TRemiAcqirisEventSource);

