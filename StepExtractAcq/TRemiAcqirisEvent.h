#ifndef __TRemiAcqirisEvent_H_
#define __TRemiAcqirisEvent_H_

#include "TRemiAcqirisBuffer.h"
#include "../Core/TRemiIncludeFunctions.h"

#include "../Core/Extern/ConfigFile.h"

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

		TRemiAcqirisEvent& operator=(const TRemiAcqirisEvent& in);
		TRemiAcqirisEvent(const TRemiAcqirisEvent& in);

		void init(size_t nbrChns, ConfigFile* AcqConf);	// must be invoked when standard constructor is used
		void clear();
		void readEvent(TRemiAcqirisBuffer* input);
		void readEvent(TRemiAcqirisArchive* input);
		void readFileHeader(TRemiAcqirisArchive & ar);
		void writeEventHeader(TRemiAcqirisArchive &ar);
		void writeEventHeader(TRemiAcqirisArchive &ar, Int_t UsedChans_Bitmask);
		void writeEventData(TRemiAcqirisArchive &ar);
		TRemiAcqirisChannel * getChannel(UInt_t index) const		{return (index<mNumChannels)?fChannels[index]:0;}
		UShort_t getNbrOfChannels() const			{return mNumChannels;}

		Int_t getEventID() const					{return mEventID;}
		Double_t getHorpos() const				{return mHorpos;}
		Short_t getNbrBits() const				{return mNumBits;}
		Double_t getSampleInterval() const		{return mSampleInterval;}
		Int_t getNbrSamples() const				{return mNumSamples;}
		Double_t getDelayTime() const				{return mTriggerDelay;}
		Short_t getTriggerChannel() const			{return mTrigChan;}
		Double_t getTriggerLevel() const			{return mTrigLevel;}
		Short_t getTriggerSlope() const			{return mTrigSlope;}
		Int_t getUsedChannels() const			{return mUsedChans;}
		Int_t getChanCombUsedChannels() const	{return mChanCombUsedChans;}
		Short_t getNbrConvPerChans() const		{return mNumConPerCh;}
		Bool_t	getGmdPresent() const		{ return mGMD_present; }
		Bool_t	getBunchIdPresent() const		{ return mBunchID_present; }
		Bool_t	getPpDelayPresent() const		{ return mPPdelay_present; }
		
		float getGMD_ethernet(Int_t index)		{return mGmd[index];}
		const float *const getGMD_pointer()			{return mGmd;}
		Int_t getGMDarray_length()				{return GMDarray_length;}
		Int_t getBunchID() const        { return mBunchId; }
		float getPPdelay() const        { return mPpDelay;}
		

	private:
		Int_t mEventID;	///< an id for this event. It is just the time for the time the event was recorded
		Double_t mHorpos;	///< the horpos value for this event
		
		// all these values are in the file header
		Short_t mNumBits;	///< nbr of bits of the adc values (either 8 or 16)
		Double_t mSampleInterval;	///< the time between two consecutive points (in ns)
		Int_t mNumSamples;	///< nbr of Points (multiplied by the sampInter it will give the timewindow in ns)
		Double_t mTriggerDelay;	///< the delay of the trigger with respect to the window
		Short_t mTrigChan;	///< trigger Channel
		Double_t mTrigLevel;	///< trigger Level
		Short_t mTrigSlope;	///< trigger Slope
		Int_t mUsedChans;	///< Bitmask discribing which Channels have been recorded 
		Int_t mChanCombUsedChans;	///< Bitmask discribing how many Converters per Channel were used
		Short_t mNumConPerCh;
		
		Bool_t mGMD_present;	///< Is there GMD data to be read?
		Bool_t mBunchID_present;	///< Is there a bunchID to be read?
		Bool_t mPPdelay_present;		///< Is there a Pump-prope delay to be read?
		
		std::vector<TRemiAcqirisChannel*> fChannels;	///< vector of Pointers to TRemiAcqirisChannel
		UShort_t mNumChannels;	///< nbr of Channels in this event

		static const Int_t GMDarray_length = 400;
		Float_t mGmd[GMDarray_length];	///< Contains GMD data provided by FLASH
		Int_t mBunchId;         ///< BunchID from FLASH
		Float_t mPpDelay;          ///< Pump probe laser delay
		
};

#endif
