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
		TRemiAcqirisEvent()								{nbrChannels=0;}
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
		TRemiAcqirisChannel * getChannel(Long_t index)		{return (nbrChannels)?channels[index]:0;}
		Short_t getNbrOfChannels() const			{return nbrChannels;}

		Long_t getEventID() const					{return EventID;}
		Double_t getHorpos() const				{return horpos;}
		Short_t getNbrBits() const				{return nbrBits;}
		Double_t getSampleInterval() const		{return sampInter;}
		Long_t getNbrSamples() const				{return nbrSamples;}
		Double_t getDelayTime() const				{return delayTime;}
		Short_t getTriggerChannel() const			{return TrigChan;}
		Double_t getTriggerLevel() const			{return TrigLevel;}
		Short_t getTriggerSlope() const			{return TrigSlope;}
		Long_t getUsedChannels() const			{return usedChans;}
		Long_t getChanCombUsedChannels() const	{return ChanCombUsedChans;}
		Short_t getNbrConvPerChans() const		{return nbrConPerCh;}

		float getGMD_ethernet(Int_t index)		{return gmd[index];}
		const float *const getGMD_pointer()			{return gmd;}
		Int_t getGMDarray_length()				{return 400;}


	private:
		Long_t EventID;	///< an id for this event. It is just the time for the time the event was recorded
		Double_t horpos;	///< the horpos value for this event
		
		// all these values are in the file header
		Short_t nbrBits;	///< nbr of bits of the adc values (either 8 or 16)
		Double_t sampInter;	///< the time between two consecutive points (in ns)
		Long_t nbrSamples;	///< nbr of Points (multiplied by the sampInter it will give the timewindow in ns)
		Double_t delayTime;	///< the delay of the trigger with respect to the window
		Short_t TrigChan;	///< trigger Channel
		Double_t TrigLevel;	///< trigger Level
		Short_t TrigSlope;	///< trigger Slope
		Long_t usedChans;	///< Bitmask discribing which Channels have been recorded 
		Long_t ChanCombUsedChans;	///< Bitmask discribing how many Converters per Channel were used
		Short_t nbrConPerCh;
		
		std::vector<TRemiAcqirisChannel*> channels;	///< vector of Pointers to TRemiAcqirisChannel
		size_t nbrChannels;	///< nbr of Channels in this event

		float gmd[400];
	
};

#endif
