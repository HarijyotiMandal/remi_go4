#ifndef __TRemiAcqirisChannel_H_
#define __TRemiAcqirisChannel_H_

#include "TRemiAcqirisSoftAdc.h"
#include "TRemiAcqirisSoftTdc.h"
#include "TRemiAcqirisIO.h"
#include "TRemiAcqirisBuffer.h"
#include "../Core/Extern/ConfigFile.h"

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
		
	public:
		TRemiAcqirisChannel(const TRemiAcqirisChannel& in);

		void clear();
		void readChannel(TRemiAcqirisArchive* input);
		void readChannel(TRemiAcqirisBuffer* input);
		void readFileHeader(TRemiAcqirisArchive & ar);

		Long_t getNbrPeaks() const							{return mNumPeaks;}		
		TRemiAcqirisPeak * getPeak(Long_t index)						{return fPeaks.empty()?0:fPeaks[index];}
		TRemiAcqirisPeak * addPeak();
		Int_t	mNumPeaks;	///< Actual number of peaks in this channel
		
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
		
		void setAdcValue (Long_t in)	{ mAdcValue = in; }
		Long_t getAdcValue() const	{ return mAdcValue; }
		
		void setTdcMethod(Int_t in)	{ mTdcMethod = in; }
		Int_t getTdcMethod() const	{ return mTdcMethod; }
		
		void setAdcMethod(Int_t in)	{ mAdcMethod = in; }
		Int_t getAdcMethod() const	{ return mAdcMethod; }
		
		const TRemiAcqirisEvent * getParentEvent() const				{return fParentEvent;}

	private:
		void processChannel (TRemiAcqirisIO* input);
		
		Short_t mFullscale;	///< the fullscale for this channel (in mV)
		Short_t mOffset;	///< the offset for this channel (in adc bytes)
		Double_t mGain;	///< the conversion factor from adc to mV (adc * gain = mV)
		Short_t mBaseline;	///< the baseline for this channel (in adc bytes)
		Short_t mNoise;	///< the noiselevel for this channel (in adc bytes)
		Int_t mStepsize;	///< the stepsize for this channel
		Int_t mBacksize;	///< the backsize for this channel
		Short_t mChannelNumber;	///< the channel number of this channel
		
		TRemiAcqirisSoftAdc*	fSoftAdc;	///< Soft ADC for this channel
		TRemiAcqirisSoftTdc*	fSoftTdc;	///< Soft TDC for this channel
		
		Int_t mTdcMethod;	///< TDC method for this channel
		Int_t mAdcMethod;	///< ADC method for this channel
		
		Long_t mAdcValue;	///< ADC value for this channel
		
		TRemiAcqirisPuls* fTempPulse;	///< temporary Pulse object during reading of events
		
		std::vector<TRemiAcqirisPeak*> fPeaks;	///< vector containing pointers to peaks (will be filled from puls)

		const TRemiAcqirisEvent * fParentEvent;	///< pointer to the event that this channel belongs to
};

#endif
