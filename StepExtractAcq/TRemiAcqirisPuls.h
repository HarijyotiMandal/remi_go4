#ifndef __TRemiAcqirisPuls_H_
#define __TRemiAcqirisPuls_H_

#include "TRemiAcqirisIO.h"

#include "Rtypes.h"

#include <vector>

class TRemiAcqirisPeak;
class TRemiAcqirisChannel;
class TRemiAcqirisArchive;

class TRemiAcqirisPuls 
{
	public:
		TRemiAcqirisPuls(TRemiAcqirisChannel * pc)						{        fParentChannel=pc; mDataSize=0; mData=0; mNumPeaks=0;}
		~TRemiAcqirisPuls();

	protected:
		TRemiAcqirisPuls& operator=(const TRemiAcqirisPuls& in)			{return *this;}
		TRemiAcqirisPuls(const TRemiAcqirisPuls& in)					{}

	public:
		void readPuls(TRemiAcqirisIO* input);
		void clear();

		TRemiAcqirisPeak * addPeak();
		TRemiAcqirisPeak * getPeak(Long_t index)				{return mNumPeaks?fPeaks[index]:0;}

		/** \brief Returns pointer to the vector of peaks */
		std::vector<TRemiAcqirisPeak* > * getPeaks()	{ return &fPeaks; }

		void setTimestamp(Long_t in)					{        mTimestamp = in;}
		Long_t getTimestamp()	const					{return mTimestamp;}

		void appendLength(Long_t in)					{        mLength += in;}
		Long_t getLength() const						{return mLength;}

		const Char_t * getData() const				{return mData;}

		TRemiAcqirisChannel * getParentChannel()				{return fParentChannel;}
		Long_t getNbrPeaks() const					{return mNumPeaks;}

		void writePulsToFile(TRemiAcqirisArchive &ar);


	private:
		Char_t * mData;	///< pointer to the waveform
		size_t mDataSize;	///< the size of the allocated buffer to hold the waveform

		Long_t mTimestamp;	///< timestamp describing where in the channel the puls (waveform) starts
		Long_t mLength;	///< length of the waveform
		TRemiAcqirisChannel * fParentChannel;	///< pointer to the channel that this puls belongs to

		std::vector<TRemiAcqirisPeak*> fPeaks;	///< vector containing Pointer to peaks that are in this puls
		size_t mNumPeaks;	///< nbr of Peaks currently accosiated with this puls
};

#endif 
