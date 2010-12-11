#ifndef __TRemiAcqirisChannel_H_
#define __TRemiAcqirisChannel_H_

#include "ConfigFile.h"

#include "Rtypes.h"

#include <vector>

class TRemiAcqirisPuls;
class TRemiAcqirisPeak;
class TRemiAcqirisArchive;
class TRemiAcqirisEvent;

class TRemiAcqirisChannel 
{
	public:
		TRemiAcqirisChannel(TRemiAcqirisEvent * pe, Int_t channel, ConfigFile* AcqConf);
		~TRemiAcqirisChannel();

	protected:
		TRemiAcqirisChannel& operator=(const TRemiAcqirisChannel& in)			{return *this;}
		TRemiAcqirisChannel(const TRemiAcqirisChannel& in)						{}

	public:
		void clear();
		void serialize(TRemiAcqirisArchive & ar);
		void readFileHeader(TRemiAcqirisArchive & ar);
		void writeChannelHeader(TRemiAcqirisArchive &ar);
		void writeChannelToFile(TRemiAcqirisArchive *ar,std::vector<Int_t> &pulsindexvec);
		TRemiAcqirisPuls* addPuls();
		TRemiAcqirisPuls* getPuls(Long_t index)	{return mNumPulses?fPulses[index]:0;}
		Short_t getNbrPulses() const	{return mNumPulses;}

		Long_t getNbrPeaks() const							{return fPeaks.size();}		
		TRemiAcqirisPeak * getPeak(Long_t index)						{return fPeaks.empty()?0:fPeaks[index];}
		void addPeak(TRemiAcqirisPeak * p)							{        fPeaks.push_back(p);}
		
		/** \brief Returns pointer to the vector of peaks */
		std::vector<TRemiAcqirisPeak* > * getPeaks()	{ return &fPeaks; }

		void   setBaseline(Short_t in)						{        mBaseline = in;}
		Short_t  getBaseline() const							{return mBaseline;}

		void   setNoise(Short_t in)							{        mNoise = in;}
		Short_t  getNoise() const								{return mNoise;}

		void   setFullScale(Short_t in)						{        mFullscale = in;}
		Short_t  getFullScale()const 							{return mFullscale;}

		void   setOffset(Short_t in)							{        mOffset = in;}
		Short_t  getOffset() const							{return mOffset;}

		void   setVertGain(Double_t in)						{        mGain = in;}
		Double_t getVertGain()const 							{return mGain;}

		void   setStepSize(Long_t in)							{        mStepsize = in;}
		Long_t   getStepSize() const							{return mStepsize;}

		void   setBackSize(Long_t in)							{        mBacksize = in;}
		Long_t   getBackSize() const							{return mBacksize;}

		void   setChannelNbr(Long_t in)						{        mChannelNumber = in;}
		Long_t   getChannelNbr() const						{return mChannelNumber;}
		
		void setTdcMethod(Int_t in)	{ mTdcMethod = in; }
		Int_t getTdcMethod() const	{ return mTdcMethod; }
		
		void setTdcTargetChannel(Int_t in)	{ mTdcTargetChannel = in; }
		Int_t getTdcTargetChannel() const	{ return mTdcTargetChannel; }
		
		void setAdcMethod(Int_t in)	{ mAdcMethod = in; }
		Int_t getAdcMethod() const	{ return mAdcMethod; }
		
		void setAdcTargetChannel(Int_t in)	{ mAdcTargetChannel = in; }
		Int_t getAdcTargetChannel() const	{ return mAdcTargetChannel; }
		
		const TRemiAcqirisEvent * getParentEvent() const				{return fParentEvent;}

	private:
		Short_t mFullscale;	///< the fullscale for this channel (in mV)
		Short_t mOffset;	///< the offset for this channel (in adc bytes)
		Double_t mGain;	///< the conversion factor from adc to mV (adc * gain = mV)
		Short_t mBaseline;	///< the baseline for this channel (in adc bytes)
		Short_t mNoise;	///< the noiselevel for this channel (in adc bytes)
		Long_t mStepsize;	///< the stepsize for this channel
		Long_t mBacksize;	///< the backsize for this channel
		Long_t mChannelNumber;	///< the channel number of this channel
		
		Int_t mTdcMethod;	///< TDC method for this channel
		Int_t mTdcTargetChannel;	///< Target Channel No. of converted TDC data (if requested)
		Int_t mAdcMethod;	///< ADC method for this channel
		Int_t mAdcTargetChannel;	///< Target Channel No. of converted ADC data (if requested)
		
		
		std::vector<TRemiAcqirisPuls*> fPulses;	///< vector containing pointers to pulses
		std::vector<TRemiAcqirisPeak*> fPeaks;	///< vector containing pointers to peaks (will be filled from puls)

		size_t mNumPulses;	///< nbr of Pulses this channel currently has

		const TRemiAcqirisEvent * fParentEvent;	///< pointer to the event that this channel belongs to
};

#endif
