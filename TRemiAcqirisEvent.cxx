#include "TRemiAcqirisEvent.h"

#include "TRemiAcqirisChannel.h"
#include "TRemiAcqirisArchive.h"

#include "Riostream.h"


//______________________________________________________________________________________________________________________
TRemiAcqirisEvent::TRemiAcqirisEvent(Short_t nbrCh)
{
	//--remember the number of channels--//
	nbrChannels = nbrCh;

	//--in the vector of pointers to channels create the number of channels--//
	channels.resize(nbrChannels);
	for (UInt_t i=0;i<channels.size();++i)
	{
		channels[i] = new TRemiAcqirisChannel(this);
		channels[i]->setChannelNbr(i);
	}
}

//______________________________________________________________________________________________________________________
TRemiAcqirisEvent::~TRemiAcqirisEvent()
{
	for (UInt_t i=0;i<channels.size();++i) 
		delete channels[i];
}
//______________________________________________________________________________________________________________________
void TRemiAcqirisEvent::init(size_t nbrChns)
{
	if(nbrChns!=nbrChannels) // only init if sth has changed
	{
		nbrChannels=nbrChns;	
		//--in the vector of pointers to channels create the number of channels--//
		channels.resize(nbrChannels);
		for (UInt_t i=0;i<channels.size();++i)
		{
			channels[i] = new TRemiAcqirisChannel(this);
			channels[i]->setChannelNbr(i);
		}
	}
}
//______________________________________________________________________________________________________________________
void TRemiAcqirisEvent::readFileHeader(TRemiAcqirisArchive & ar)
{
	//--read all the values in the header for the Event--//
	ar >> nbrBits;
	ar >> sampInter;
	ar >> nbrSamples;
	ar >> delayTime;
	ar >> TrigChan;
	ar >> TrigLevel;
	ar >> TrigSlope;
	ar >> usedChans;
	ar >> ChanCombUsedChans;
	ar >> nbrConPerCh;
	//now go through all channels and read the stuff in the header for them
	//but only if the channel was recorded
	for (UInt_t i=0;i<nbrChannels;++i)
		if (usedChans & (0x1<<i))
			channels[i]->readFileHeader(ar);
}
//______________________________________________________________________________________________________________________
void TRemiAcqirisEvent::writeEventHeader(TRemiAcqirisArchive &ar)
{
	ar	<< (Short_t)nbrBits
		<< (Double_t)sampInter
		<< (Long_t)nbrSamples
		<< (Double_t)delayTime
		<< (Short_t)TrigChan
		<< (Double_t)TrigLevel
		<< (Short_t)TrigSlope
		<< (Long_t)usedChans
		<< (Long_t)ChanCombUsedChans
		<< (Short_t)nbrConPerCh;

	for (UInt_t i=0;i<nbrChannels;++i)
		if (usedChans & (0x1<<i))
			channels[i]->writeChannelHeader(ar);
	
	return;
}
//______________________________________________________________________________________________________________________
void TRemiAcqirisEvent::writeEventHeader(TRemiAcqirisArchive &ar, Long_t UsedChans_Bitmask)
{
	ar	<< (Short_t)nbrBits
		<< (Double_t)sampInter
		<< (Long_t)nbrSamples
		<< (Double_t)delayTime
		<< (Short_t)TrigChan
		<< (Double_t)TrigLevel
		<< (Short_t)TrigSlope
		<< (Long_t)UsedChans_Bitmask	// here the new UsedChans_Bitmask is stored so that Channels can be deleted in total
		<< (Long_t)ChanCombUsedChans
		<< (Short_t)nbrConPerCh;

	for (UInt_t i=0;i<nbrChannels;++i)
		if (UsedChans_Bitmask & (0x1<<i))
			channels[i]->writeChannelHeader(ar);
	
	return;
}
//______________________________________________________________________________________________________________________
void TRemiAcqirisEvent::writeEventData(TRemiAcqirisArchive &ar)
{
	ar	<< (Long_t)EventID;
	ar.writeArray(gmd,sizeof(float)*getGMDarray_length());
	ar	<< (Double_t) horpos;
}
//______________________________________________________________________________________________________________________
void TRemiAcqirisEvent::serialize(TRemiAcqirisArchive & ar)
{
	//--read the event values from the archive--//
	ar >>  EventID;				//event time stamp
	ar.readArray(gmd,400*sizeof(float)); // read in Ethernet GMD-signal
	//std::cerr<<"EventID:"<<EventID<<std::endl;
	ar >> horpos;				//horpos from acqiris
	//std::cerr<<"horpos:"<<horpos<<std::endl;

	//--if the channel was recorded serialize it
	for (UInt_t i=0; i<nbrChannels;++i)
		if (usedChans & (0x1<<i))
			channels[i]->serialize(ar);
}

//______________________________________________________________________________________________________________________
void TRemiAcqirisEvent::clear()
{
	//--go through the whole vector an clear the elements--//
	//--but only if the channel was recorded before--//
	for (UInt_t i=0; i<channels.size();++i)
		if (usedChans & (0x1<<i))
			channels[i]->clear();
}