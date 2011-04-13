#include "TRemiAcqirisEvent.h"

#include "TRemiAcqirisChannel.h"
#include "TRemiAcqirisArchive.h"

#include "Riostream.h"


//______________________________________________________________________________________________________________________
TRemiAcqirisEvent::TRemiAcqirisEvent(Short_t nbrCh, ConfigFile* AcqConf)
{
	mNumChannels = nbrCh;
	init(nbrCh, AcqConf);
}

//______________________________________________________________________________________________________________________
TRemiAcqirisEvent::~TRemiAcqirisEvent()
{
	for (UInt_t i=0;i<fChannels.size();++i) 
		delete fChannels[i];
}
//______________________________________________________________________________________________________________________
void TRemiAcqirisEvent::init(size_t nbrChns, ConfigFile* AcqConf)
{
	if(nbrChns!=mNumChannels) // only init if sth has changed
	{
		mNumChannels=nbrChns;	
		//--in the vector of pointers to channels create the number of channels--//
		fChannels.resize(mNumChannels);
		for (UInt_t i=0;i<fChannels.size();++i)
		{
			fChannels[i] = new TRemiAcqirisChannel(this, i, AcqConf);
		}

		mGMD_present = AcqConf->read("GMD_present", true);
	}
}
//______________________________________________________________________________________________________________________
void TRemiAcqirisEvent::readFileHeader(TRemiAcqirisArchive & ar)
{
	//--read all the values in the header for the Event--//
	ar >> mNumBits;
	ar >> mSampleInterval;
	ar >> mNumSamples;
	ar >> mTriggerDelay;
	ar >> mTrigChan;
	ar >> mTrigLevel;
	ar >> mTrigSlope;
	ar >> mUsedChans;
	ar >> mChanCombUsedChans;
	ar >> mNumConPerCh;
	//now go through all channels and read the stuff in the header for them
	//but only if the channel was recorded
	for (UInt_t i=0;i<mNumChannels;++i)
		if (mUsedChans & (0x1<<i))
			fChannels[i]->readFileHeader(ar);
}
//______________________________________________________________________________________________________________________
void TRemiAcqirisEvent::writeEventHeader(TRemiAcqirisArchive &ar)
{
	ar	<< (Short_t)mNumBits
		<< (Double_t)mSampleInterval
		<< (Long_t)mNumSamples
		<< (Double_t)mTriggerDelay
		<< (Short_t)mTrigChan
		<< (Double_t)mTrigLevel
		<< (Short_t)mTrigSlope
		<< (Long_t)mUsedChans
		<< (Long_t)mChanCombUsedChans
		<< (Short_t)mNumConPerCh;

	for (UInt_t i=0;i<mNumChannels;++i)
		if (mUsedChans & (0x1<<i))
			fChannels[i]->writeChannelHeader(ar);
	
	return;
}
//______________________________________________________________________________________________________________________
void TRemiAcqirisEvent::writeEventHeader(TRemiAcqirisArchive &ar, Long_t UsedChans_Bitmask)
{
	ar	<< (Short_t)mNumBits
		<< (Double_t)mSampleInterval
		<< (Long_t)mNumSamples
		<< (Double_t)mTriggerDelay
		<< (Short_t)mTrigChan
		<< (Double_t)mTrigLevel
		<< (Short_t)mTrigSlope
		<< (Long_t)UsedChans_Bitmask	// here the new UsedChans_Bitmask is stored so that Channels can be deleted in total
		<< (Long_t)mChanCombUsedChans
		<< (Short_t)mNumConPerCh;

	for (UInt_t i=0;i<mNumChannels;++i)
		if (UsedChans_Bitmask & (0x1<<i))
			fChannels[i]->writeChannelHeader(ar);
	
	return;
}
//______________________________________________________________________________________________________________________
void TRemiAcqirisEvent::writeEventData(TRemiAcqirisArchive &ar)
{
	ar	<< (Long_t)mEventID;
	ar.writeArray(mGmd,sizeof(float)*getGMDarray_length());
	ar	<< (Double_t) mHorpos;
}
//______________________________________________________________________________________________________________________
void TRemiAcqirisEvent::readEvent(TRemiAcqirisIO* input)
{
 	//--read the event values from the archive--//
	*input >>  mEventID;				//event time stamp

	if (mGMD_present)
	{
		input->readArray(mGmd,sizeof(float)*getGMDarray_length()); // read in Ethernet GMD-signal
	}
	else
	{
		input->readArray(mGmd,0); //seems to work, but why?
	}

	//std::cerr<<"EventID:"<<EventID<<std::endl;
	*input >> mHorpos;				//horpos from acqiris
	//std::cerr<<"horpos:"<<horpos<<std::endl;

	//--if the channel was recorded serialize it
	for (UInt_t i=0; i<mNumChannels;++i)
		if (mUsedChans & (0x1<<i))
			fChannels[i]->readChannel(input);
}

//______________________________________________________________________________________________________________________
void TRemiAcqirisEvent::clear()
{
	//--go through the whole vector an clear the elements--//
	//--but only if the channel was recorded before--//
	for (UInt_t i=0; i<fChannels.size();++i)
		if (mUsedChans & (0x1<<i))
			fChannels[i]->clear();
}
