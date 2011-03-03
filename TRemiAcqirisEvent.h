#ifndef __TRemiAcqirisEvent_H_
#define __TRemiAcqirisEvent_H_

#include "TRemiIncludeFunctions.h"
#include "ConfigFile.h"

#include "Rtypes.h"

#include <vector>

class TRemiAcqirisChannel;
class TRemiAcqirisArchive;


class TRemiAcqirisEvent : public TRemiIncludeFunctions
{
	public:
		TRemiAcqirisEvent()								{        mNumChannels=0;}
		TRemiAcqirisEvent(Short_t nbrChannels, ConfigFile* AcqConf);
		~TRemiAcqirisEvent();

	protected:
		TRemiAcqirisEvent& operator=(const TRemiAcqirisEvent& in)	{return *this;}
		TRemiAcqirisEvent(const TRemiAcqirisEvent& in)				{}

	public:
		void init(size_t nbrChns, ConfigFile* AcqConf);	// must be invoked when standard constructor is used
		void clear();
		void serialize(TRemiAcqirisArchive & ar);
		void readFileHeader(TRemiAcqirisArchive & ar);
		void writeEventHeader(TRemiAcqirisArchive &ar);
		void writeEventHeader(TRemiAcqirisArchive &ar, Long_t UsedChans_Bitmask);
		void writeEventData(TRemiAcqirisArchive &ar);
		TRemiAcqirisChannel * getChannel(Long_t index)		{return (mNumChannels)?fChannels[index]:0;}
		Short_t getNbrOfChannels() const			{return mNumChannels;}

		Long_t getEventID() const					{return mEventID;}
		Double_t getHorpos() const				{return mHorpos;}
		Short_t getNbrBits() const				{return mNumBits;}
		Double_t getSampleInterval() const		{return mSampleInterval;}
		Long_t getNbrSamples() const				{return mNumSamples;}
		Double_t getDelayTime() const				{return mTriggerDelay;}
		Short_t getTriggerChannel() const			{return mTrigChan;}
		Double_t getTriggerLevel() const			{return mTrigLevel;}
		Short_t getTriggerSlope() const			{return mTrigSlope;}
		Long_t getUsedChannels() const			{return mUsedChans;}
		Long_t getChanCombUsedChannels() const	{return mChanCombUsedChans;}
		Short_t getNbrConvPerChans() const		{return mNumConPerCh;}

		float getGMD_ethernet(Int_t index)		{return mGmd[index];}
		const float *const getGMD_pointer()			{return mGmd;}
		Int_t getGMDarray_length()				{return GMDarray_length;}


	private:
		Long_t mEventID;	///< an id for this event. It is just the time for the time the event was recorded
		Double_t mHorpos;	///< the horpos value for this event
		
		// all these values are in the file header
		Short_t mNumBits;	///< nbr of bits of the adc values (either 8 or 16)
		Double_t mSampleInterval;	///< the time between two consecutive points (in ns)
		Long_t mNumSamples;	///< nbr of Points (multiplied by the sampInter it will give the timewindow in ns)
		Double_t mTriggerDelay;	///< the delay of the trigger with respect to the window
		Short_t mTrigChan;	///< trigger Channel
		Double_t mTrigLevel;	///< trigger Level
		Short_t mTrigSlope;	///< trigger Slope
		Long_t mUsedChans;	///< Bitmask discribing which Channels have been recorded 
		Long_t mChanCombUsedChans;	///< Bitmask discribing how many Converters per Channel were used
		Short_t mNumConPerCh;
		
		Bool_t mGMD_present;	///< Is there GMD data to be read?
		
		std::vector<TRemiAcqirisChannel*> fChannels;	///< vector of Pointers to TRemiAcqirisChannel
		size_t mNumChannels;	///< nbr of Channels in this event

		static const Int_t GMDarray_length = 400;
		float mGmd[GMDarray_length];	///< Contains GMD data provided by FLASH
	
};

#endif
