#include "TRemiAcqirisSoftAdc.h"
#include "TRemiAcqirisEvent.h"
#include "TRemiAcqirisPuls.h"
#include "TRemiAcqirisPeak.h"
#include "TRemiAcqirisChannel.h"

#include "TMath.h"
#include "TString.h"

#include "Riostream.h"

/** \brief Default constructor. Not to be used */
TRemiAcqirisSoftAdc::TRemiAcqirisSoftAdc()
{

}


/** \brief Principal constructor */
TRemiAcqirisSoftAdc::TRemiAcqirisSoftAdc(ConfigFile* AcqConf) : 
	TRemiIncludeFunctions(AcqConf)
{
	if (!fConfigFile)
	{
		cout << "**** TRemiAcqirisSoftAdc: No pointer to Config File";
		return;
	}
		
	Long_t i;
	
	// Read Information from Config File
	mNumAcqChan = fConfigFile->read("num_acq_chan", 10);
	TString fieldname;
	mMethod = std::vector<Int_t>(mNumAcqChan);
	for (i=0; i<mNumAcqChan; i++)
	{
		fieldname.Form("acq_chan_%li_adc_method", i+1);
		mMethod[i] = fConfigFile->read<Int_t> (fieldname.Data(), kNone);
	}
	
	
	TString  basefolder="Acq", hname, htitle, folder;
	
	// Create histograms to show contents of each channel
	Double_t hist_raw_min = fConfigFile->read("acq_hist_adc_raw_min", 0.);
	Double_t hist_raw_max = fConfigFile->read("acq_hist_adc_raw_max", 10000.);
	Int_t	 hist_raw_bins = fConfigFile->read("acq_hist_adc_raw_bins", 1000);
	fHistRawAdc = std::vector<TH1I*> (mNumAcqChan);
	folder = basefolder + "/raw";
	for (i=0; i<mNumAcqChan; i++)
	{
		if (mMethod[i] != 0)
		{
			hname.Form("Acq_Adc_%2li", (i+1));
			htitle.Form("Adc values in Acqiris channel %li", (i+1));
			fHistRawAdc[i] = MakeH1<TH1I>(hname, htitle, hist_raw_bins, hist_raw_min, hist_raw_max, folder);
		}
	}

	// Intialise Watchmode
	initWatchMode();

}


/**
 * \brief Plots the raw spectrum for each channel
 */
void TRemiAcqirisSoftAdc::fillRawSpectra(TRemiAcqirisEvent &Event)
{
	for (Int_t chan=0; chan<mNumAcqChan; chan++)
		if (fHistRawAdc[chan])
			fHistRawAdc[chan]->Fill(Event.getChannel(chan)->getAdcValue());
}


/** 
* \brief General function to call to calculate ADC value
* 
* Actually passes the call to runAdcTemplate() with the correct template argument
*/
void TRemiAcqirisSoftAdc::runAdc(TRemiAcqirisEvent &Event)
{
	Short_t nbrOfBits = Event.getNbrBits();
	if(nbrOfBits==TRemiAcqirisSoftAdc::k8Bit)
		runAdcTemplate<Char_t>(Event);
	else if(nbrOfBits==TRemiAcqirisSoftAdc::k16Bit)
		runAdcTemplate<Short_t>(Event);
}


/** 
* \brief Internally used function to caclulate ADC value for a given event
* \tparam T Data type
* Goes through all channels of the data and calculates value with the specified function
*/
template<class T> void TRemiAcqirisSoftAdc::runAdcTemplate(TRemiAcqirisEvent &Event)
{
	for (Int_t chan=0; chan<mNumAcqChan; chan++) // Go through all channels
	{
		if(Event.getUsedChannels() & (0x1<<chan)) // Check if channel is used by acqisition
		{
			TRemiAcqirisChannel* Channel = Event.getChannel(chan);
			switch(Channel->getAdcMethod())
			{
				case TRemiAcqirisSoftAdc::kLastInt : 
					LastInt<T>(Event, Channel);
					break;
					
				case TRemiAcqirisSoftAdc::kFirstInt : 
					FirstInt<T>(Event, Channel);
					break;
					
				case TRemiAcqirisSoftAdc::kFirstTime :
					FirstTime<T>(Event, Channel);
					break;
					
				default :
					break;	
			}
		}
	}
	// Fill spectra
	fillRawSpectra(Event);
	
	// Run watchmode, if activated
		watchMode<T>(Event);
}

/**
* \brief Calculates ADC value by integrating the last pulse in the channel
* \param Event Current Event object
* \param Channel Pointer to channel
* \tparam T Data type
*/
template<class T> void TRemiAcqirisSoftAdc::LastInt(TRemiAcqirisEvent &Event, TRemiAcqirisChannel* Channel)
{
	Double_t gain = Channel->getVertGain();
	Double_t offset = Channel->getOffset();
	std::vector<TRemiAcqirisPuls*>::reverse_iterator PulseIt = Channel->getPulses()->rbegin(); 
	while ( (PulseIt != Channel->getPulses()->rend()) && ((*PulseIt)->getData() == 0) )
		++PulseIt; // Set Iterator on last Pulse with contents
		
		if (PulseIt != Channel->getPulses()->rend())
		{
			T * Data = (T*) (*PulseIt)->getData();
			Long_t length = (*PulseIt)->getLength();
			Double_t value=0;
			// Loop through pulse and sum up all values
			for (Long_t j=0; j<length; ++j)
				value += ((Data[j] * gain) - offset) / length;
			
			// Write to internal variable
			Channel->setAdcValue(value);
		}
}


/**
* \brief Calculates ADC value by integrating the first pulse in the channel
* \param Event Current Event object
* \param Channel Pointer to channel
* \tparam T Data type
*/
template<class T> void TRemiAcqirisSoftAdc::FirstInt(TRemiAcqirisEvent &Event, TRemiAcqirisChannel* Channel)
{
	Double_t gain = Channel->getVertGain();
	Double_t offset = Channel->getOffset();
	std::vector<TRemiAcqirisPuls*>::iterator PulseIt = Channel->getPulses()->begin(); 
	while ( (PulseIt != Channel->getPulses()->end()) && ((*PulseIt)->getData() == 0) )
		++PulseIt; // Set Iterator on first Pulse with contents
		
		if (PulseIt != Channel->getPulses()->end())
		{
			T * Data = (T*) (*PulseIt)->getData();
			Long_t length = (*PulseIt)->getLength();
			Double_t value=0;
			// Loop through pulse and sum up all values
			for (Long_t j=0; j<length; ++j)
				value += ((Data[j] * gain) - offset) / length;
			
			// Write to internal variable
			Channel->setAdcValue(value);
		}
}

/**
* \brief Calculates ADC value by taking the arrival time of the first peak in the channel
* \param Event Current Event object
* \param Channel Pointer to channel
* \tparam T Data type
*/
template<class T> void TRemiAcqirisSoftAdc::FirstTime(TRemiAcqirisEvent& Event, TRemiAcqirisChannel* Channel)
{
	if (Channel->getNbrPeaks())
		Channel->setAdcValue(Channel->getPeak(0)->getPosition());
}



/**
* \brief Initialise watchmode component
*/
void TRemiAcqirisSoftAdc::initWatchMode()
{
	
	// Initialise Watchmode if requested
	mWatchMode = fConfigFile->read("acq_use_adc_watchmode", false);
	
	if (mWatchMode)
	{
		TString picname, pictitle, gname, gtitle, folder, basefolder="Acq";
		mNumPulseGraphColumns = fConfigFile->read("acq_adc_watchmode_num_columns", 3);
		mNumPulseGraphs = fConfigFile->read("acq_adc_watchmode_num_pulses", 5);
		
		fPulseGraph = std::vector< std::vector<TGraph*> > (mNumAcqChan);
		fPicGraphs = std::vector<TGo4Picture*> (mNumAcqChan);
		Int_t row, col;
		for (Int_t i=0; i<mNumAcqChan; i++)
			if (mMethod[i] != 0)
			{
				picname.Form("PicAdcChan%i", (i+1));
				pictitle.Form("Watching ADC contents for channel %i", (i+1));
				folder = basefolder + "/ADCwatch";
				fPicGraphs[i] = MakePicture(picname, pictitle, folder, ((mNumPulseGraphs-1)/mNumPulseGraphColumns)+1, mNumPulseGraphColumns);
				
				fPulseGraph[i] = std::vector<TGraph*> (mNumPulseGraphs);
				for (Int_t j=0; j<mNumPulseGraphs; j++)
				{
					row = j/mNumPulseGraphColumns; // Current row in picture
					col = j%mNumPulseGraphColumns; // Current column in picture
					
					// Add graph with pulse
					gname.Form("AdcGraph_%i_%i", i+1, j);
					gtitle.Form("Pulse No. %i in Channel %i", j, i+1);
					fPulseGraph[i][j] = MakeGraph(gname, gtitle); 
					AddGraphToPicture(fPulseGraph[i][j], fPicGraphs[i], row, col);
					fPicGraphs[i]->Pic(row, col)->SetDrawOption("AL"); // Draw lines
				}
			}
	}
}



/**
* \brief Creates graphs to watch ADC contents
* \param Event Current TRemiAcqirisEvent
*/
template<class T> void TRemiAcqirisSoftAdc::watchMode(TRemiAcqirisEvent& Event)
{
	if (mWatchMode)
	{
		TRemiAcqirisChannel* Channel;
		TRemiAcqirisPuls* Pulse;
		Int_t psize;
		for (Int_t chan=0; chan<mNumAcqChan; chan++)
			if (Event.getUsedChannels() & (0x1<<chan))
			{
				Channel = Event.getChannel(chan);
				if (mMethod[chan] != kNone)
					for (Int_t puls=0; puls<mNumPulseGraphs; puls++)
						if (puls < Channel->getNbrPulses())
						{
							Pulse = Channel->getPuls(puls);
							T * Data = (T*) Pulse->getData();
							
							// Create graph of pulse
							psize = Pulse->getLength();
							fPulseGraph[chan][puls]->Set(psize);
							for (Int_t i=0; i<psize; i++)
							{
								fPulseGraph[chan][puls]->SetPoint(i, Event.getSampleInterval() * 1e9 * (Event.getHorpos() + static_cast<Float_t>( Pulse->getTimestamp() + i)), Data[i]);
							}
						}
						
			}
	}
}

