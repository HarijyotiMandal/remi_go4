#include "TRemiAcqirisChannel.h"

#include "TRemiAcqirisPuls.h"
#include "TRemiAcqirisPeak.h"
#include "TRemiAcqirisArchive.h"
#include "TRemiAcqirisEvent.h"

#include "Riostream.h"


/**
 * \brief Principal constructor
 * \param pe Pointer to event that creates this Channel
 * \param channel Number of new channel
 * \param AcqConf ConfigFile object for this context
 */
TRemiAcqirisChannel::TRemiAcqirisChannel(TRemiAcqirisEvent * pe, Int_t channel, ConfigFile* AcqConf)
{
	mChannelNumber = channel;
	fParentEvent = pe;
	
	// read from ConfigFile
	TString fieldname;
	TString basename("acq_chan_");
	basename += (channel + 1);
	
	fieldname = basename + "_tdc_method";
	mTdcMethod = AcqConf->read(fieldname.Data(), 0);
	
	fieldname = basename + "_adc_method";
	mAdcMethod = AcqConf->read(fieldname.Data(), 0);
	
	fTempPulse = new TRemiAcqirisPuls(this);
	fSoftAdc = new TRemiAcqirisSoftAdc(AcqConf, this);
	fSoftTdc = new TRemiAcqirisSoftTdc(AcqConf, this);
	
	mNumPeaks=0;
}

/** \brief Copy constructor
* \todo Not up-to-date!
*/
TRemiAcqirisChannel::TRemiAcqirisChannel(const TRemiAcqirisChannel& in)
{
	mChannelNumber = in.getChannelNbr();
	fParentEvent = in.getParentEvent();
	
	mTdcMethod = in.getTdcMethod();
	mAdcMethod = in.getAdcMethod();
	
	fTempPulse = new TRemiAcqirisPuls(this);
// 	fSoftAdc = new TRemiAcqirisSoftAdc(AcqConf, this);
// 	fSoftTdc = new TRemiAcqirisSoftTdc(AcqConf, this);
}

//______________________________________________________________________________________________________________________
TRemiAcqirisChannel::~TRemiAcqirisChannel()
{
	delete fTempPulse;
	for (size_t i=0;i<fPeaks.size();++i) 
		delete fPeaks[i];
}

//______________________________________________________________________________________________________________________
void TRemiAcqirisChannel::clear()
{
	fTempPulse->clear();
	fSoftTdc->clear();

	//--first clear the peaks in the vector, that we have used before--//
	for (size_t i=0; i<fPeaks.size(); ++i)
		fPeaks[i]->clear();
	
	//--now reset the counter of peaks that we used--//
	mNumPeaks = 0;
}

//______________________________________________________________________________________________________________________
void TRemiAcqirisChannel::readFileHeader(TRemiAcqirisArchive &ar)
{
	//read all the values in the header from the archive
	ar >> mFullscale;
	ar >> mOffset;
	ar >> mGain;
	ar >> mBaseline;
	ar >> mNoise;
	ar >> mStepsize;
	ar >> mBacksize;

	return;
}

/** \brief Add a peak to this channel
*
* This function is usually called by the corresponding function in the TRemiAcqirisPuls class
*/
TRemiAcqirisPeak* TRemiAcqirisChannel::addPeak()
{
	//--if we have as many peaks as the vector can hold, we need to increase the size of the vector--//
	if (mNumPeaks == fPeaks.size())
	{
		//		cerr << "RESIZE Peaks: " << peaks.size() + 10 << endl;
		fPeaks.resize(fPeaks.size() + 10);
		//--initialize the new pointers--//
		for (size_t i=mNumPeaks;i<fPeaks.size();++i)
			fPeaks[i] = new TRemiAcqirisPeak(this);
	}
	//--increase the number of peaks by one--//
	++mNumPeaks;
	
	//--return the added Peak--//
	return fPeaks[mNumPeaks-1];
}


/**
* \brief Read Channel data from file input
* \param input File archive opened for reading
*/
void TRemiAcqirisChannel::readChannel(TRemiAcqirisArchive* input)
{
	processChannel(input);
}

/**
* \brief Read Channel data from file input
* \param input Buffer opened for reading
*/
void TRemiAcqirisChannel::readChannel(TRemiAcqirisBuffer* input)
{
	
	
	*input >> mFullscale;		//the fullscale of the channel in mV
	*input >> mOffset;			//the offset in mV
	*input >> mGain;			//the vertical gain to convert ADC bytes to mV
	*input >> mBaseline;		//the baseline in bits
	*input >> mNoise;			//the noise in bits
	*input >> mStepsize;			//the stepsize in values of Sample Interval
	*input >> mBacksize;				//backsize in values of Sample Interval
	
	processChannel(input);
}

/**
* \brief Internal function to process a channel that is being readChannel
* \param input File archive or buffer opened for reading
*/
void TRemiAcqirisChannel::processChannel(TRemiAcqirisIO* input)
{

	Short_t tmpNbrPulses;
	*input >> tmpNbrPulses;		//nbr of Pulses found by suppress zero
	for (int i=0; i<tmpNbrPulses; ++i)	
	{
		fTempPulse->clear();
		fTempPulse->setIndex(i);
		fTempPulse->readPuls(input);
		if (mTdcMethod != TRemiAcqirisSoftTdc::kNone)
			fSoftTdc->search_for_Peaks(fTempPulse);
		if (mAdcMethod != TRemiAcqirisSoftAdc::kNone)
			fSoftAdc->runAdc(fTempPulse, tmpNbrPulses);
	}
	
	// Fill ADC and TDC raw data spectra
	if (mTdcMethod != TRemiAcqirisSoftTdc::kNone)
		fSoftTdc->fillRawSpectra();
	if (mAdcMethod != TRemiAcqirisSoftAdc::kNone)
		fSoftAdc->fillRawSpectra();
}

