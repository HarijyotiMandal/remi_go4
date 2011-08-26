#ifndef __TRemiAcqirisPeak_H__
#define __TRemiAcqirisPeak_H__

#include "TRemiAcqirisEvent.h"
#include "TRemiAcqirisChannel.h"
#include "TRemiAcqirisPuls.h"

#include "Riostream.h"


enum EPolarity
{
	kBad=0,
	kPositive=1,
	kNegative=-1
};


/**
 * \brief Class for peaks obtained by the Soft TDC
 */
class TRemiAcqirisPeak  
{
	public:
		TRemiAcqirisPeak(TRemiAcqirisChannel * Channel)						{        fParentChannel=Channel;clear();        mSampDistNs = fParentChannel->getParentEvent()->getSampleInterval()*1.e9;}
		TRemiAcqirisPeak()								{clear();}
		~TRemiAcqirisPeak()								{}

		TRemiAcqirisPeak(const TRemiAcqirisPeak& in);

	protected:
		TRemiAcqirisPeak& operator=(const TRemiAcqirisPeak&)		{return *this;}

	public:
		void clear();

		void   setPosition(Double_t in)				{mPosition = in*mSampDistNs;}
		Double_t getPosition() const					{return mPosition;}

		void   setFWHM(Double_t in)				{        mFwhm = in*mSampDistNs;}
		Double_t getFWHM() const					{return mFwhm;}

		void   setStartPos(Long_t in)				{        mStartPos = in;}
		Long_t   getStartPos() const				{return mStartPos;}

		void   setStopPos(Long_t in)				{        mStopPos = in;}
		Long_t   getStopPos() const				{return mStopPos;}

		void   setMaxPos(Long_t in)				{        mMaxPos = in;}
		Long_t   getMaxPos() const				{return mMaxPos;}

		void   setMaximum(Long_t in)				{        mMaximum = in;}
		Long_t   getMaximum() const				{return mMaximum;}

		void   setPolarity(Long_t in)				{        mPolarity = in;}
		Short_t   getPolarity() const				{return mPolarity;}

		void   setUsed(Bool_t in)				{        mUsed = in;}
		Bool_t   getUsed() const				{return mUsed;}
		
		void setSampDistNs (Double_t in)	{ mSampDistNs = in;}

		TRemiAcqirisChannel * getParentChannel()				{return fParentChannel;}

	private:
		Double_t mSampDistNs; ///< Distance between 2 samples -- is used to convert timerelated Output directly into ns independent of samplingrate
		
		Double_t mPosition;	///< Position of the peak as determined by the TDC
		Double_t mFwhm;	///< Full width at half maximum of the peak
		Long_t mStartPos;	///< Starting position of the peak
		Long_t mStopPos;	///< Terminating position of the peak
		Long_t mMaxPos;	///< Position of the maximum
		Long_t mMaximum;	///< Maximum value
		Long_t mPolarity;	///< Polarity
		Bool_t mUsed;	///< Flag if this peak has been used already
		
		TRemiAcqirisChannel * fParentChannel;	///< Pointer to the Channel where this peak is derived from
		
	ClassDef(TRemiAcqirisPeak, 1);
};


class TRemiAcqirisPeakSorter
{
	public :
		bool operator () (TRemiAcqirisPeak* leftPeak, TRemiAcqirisPeak* rightPeak)
		{
			return (leftPeak->getPosition() < rightPeak->getPosition());
		}
	ClassDef(TRemiAcqirisPeakSorter, 1);
};

#endif
