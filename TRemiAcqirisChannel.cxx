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
	mNumPulses = 0; 
	
	// read from ConfigFile
	TString fieldname;
	TString basename("acq_chan_");
	basename += (channel + 1);
	
	fieldname = basename + "_tdc_method";
	mTdcMethod = AcqConf->read(fieldname.Data(), 0);
	fieldname = basename + "_tdc_target";
	mTdcTargetChannel = AcqConf->read(fieldname.Data(), -1);
	
	fieldname = basename + "_adc_method";
	mAdcMethod = AcqConf->read(fieldname.Data(), 0);
	fieldname = basename + "_adc_target";
	mAdcTargetChannel = AcqConf->read(fieldname.Data(), -1);
	
}
//______________________________________________________________________________________________________________________
TRemiAcqirisChannel::~TRemiAcqirisChannel()
{
	for (UInt_t i=0;i<fPulses.size();++i) 
		delete fPulses[i];
}

//______________________________________________________________________________________________________________________
TRemiAcqirisPuls* TRemiAcqirisChannel::addPuls()
{
	//--if we have the same number of pulses than the vector contains we need to increase the vector
	if ( mNumPulses >= fPulses.size() )
	{
		//resize the vector//
		fPulses.resize( fPulses.size() + 10 );
		//allocate the pointers in the vector 
		for (UInt_t i=mNumPulses;i<fPulses.size();++i)
			fPulses[i] = new TRemiAcqirisPuls(this);
	}

	//increase number of pulses by one
	++mNumPulses;
	//return the last element
	return fPulses[mNumPulses -1];
}

//______________________________________________________________________________________________________________________
void TRemiAcqirisChannel::clear()
{
	//go through the vector and clear all used items in it//
	for (UInt_t i=0;i<mNumPulses;++i)
		fPulses[i]->clear();
	//set the currently used pulses to 0//
	mNumPulses = 0;

	//clear the peaks vector//
	fPeaks.clear();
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
//______________________________________________________________________________________________________________________
void TRemiAcqirisChannel::writeChannelHeader(TRemiAcqirisArchive &ar)
{
	ar << (Short_t)mFullscale
		<< (Short_t)mOffset
		<< (Double_t)mGain
		<< (Short_t)mBaseline
		<< (Short_t)mNoise
		<< (Long_t)mStepsize
		<< (Long_t)mBacksize;
	
	return;
}
//______________________________________________________________________________________________________________________
void TRemiAcqirisChannel::writeChannelToFile(TRemiAcqirisArchive *ar,std::vector<Int_t> &pulsindexvec)
{
	// schreibe Anzahl der zu speichernden Pulse in die Datei
	*ar << (Short_t)pulsindexvec.size();
// 	Short_t nbrPulses = (Short_t)pulsindexvec.size();
// 	std::cout << "nbrPulses: " << nbrPulses << std::endl; 
	
	// array enthält die Indizes der zu speichernden Pulse	
	for(UInt_t i=0;i<pulsindexvec.size();i++)
	{
		// write puls i to file
		fPulses[pulsindexvec[i]]->writePulsToFile(*ar);
	}
	
	return;
}
//______________________________________________________________________________________________________________________
void TRemiAcqirisChannel::serialize(TRemiAcqirisArchive &ar)
{
	//read the number of pulses in this channel from the archive
	Short_t tmpNbrPulses;
	ar >> tmpNbrPulses;
	//std::cerr<<"nbrPulses:"<<tmpNbrPulses<<std::endl;

	//--if the number of pulses that we have to read--//
	//--is bigger than the nbr of pulses the vector contains--//
	//--increase the vector--//
	if ( static_cast<UShort_t> (tmpNbrPulses) > fPulses.size() )
	{
		//std::cout << "RESIZE Pulses in Channel "<<chNbr+1<<":  "<<tmpNbrPulses<<"  "<<tmpNbrPulses+15<<std::endl;  
		//first remember the current size of the vector//
		Int_t remsize = fPulses.size();
		//resize the vector and add 10 more elements, hopefully we then don't have to resize again soon//
		fPulses.resize( tmpNbrPulses + 15 );
		//allocate the pointers in the vector 
		for (UInt_t i=remsize;i<fPulses.size();++i)
			fPulses[i] = new TRemiAcqirisPuls(this);
	}

	for (Int_t i=0; i<tmpNbrPulses; ++i)	
		fPulses[i]->serialize(ar);
	
	mNumPulses = tmpNbrPulses;
}

/**
 * \brief Finds first peak after a given time
 * \param time Required time
 * \return Index of found peak
 */
Int_t TRemiAcqirisChannel::getFirstPeakAfter(Double_t time)
{
	Int_t steps = 15;
	Int_t i = steps;
	while (fPeaks[i]->getPosition() < time) // first increase index in large steps until value exceeds input time 
		i+=steps;
	while (fPeaks[i]->getPosition() > time) // than decrease index in steps of one untile value falls below input time
		i--;
	return (i+1);
}

