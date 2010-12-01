#ifndef __TRemiAcquirisPuls_H_
#define __TRemiAcquirisPuls_H_

#include "TRemiAcqirisPeak.h"
#include "TRemiAcqirisChannel.h"
#include "TRemiAcqirisArchive.h"

#include <vector>

class TRemiAcquirisPeak;
class TRemiAcquirisChannel;

class TRemiAcqirisPuls 
{
public:
	TRemiAcqirisPuls(TRemiAcqirisChannel * pc)						{parentChannel=pc; dataSize=0; data=0; nbrPeaks=0;}
	~TRemiAcqirisPuls();

protected:
	TRemiAcqirisPuls& operator=(const TRemiAcqirisPuls& in)			{return *this;}
	TRemiAcqirisPuls(const TRemiAcqirisPuls& in)					{}

public:
	void serialize(TRemiAcqirisArchive & ar);
	void clear();

	TRemiAcqirisPeak * addPeak();
	TRemiAcqirisPeak * getPeak(long index)				{return nbrPeaks?peaks[index]:0;}

	void setTimestamp(long in)					{timestamp = in;}
	long getTimestamp()	const					{return timestamp;}

	void appendLength(long in)					{length += in;}
	long getLength() const						{return length;}

	const void * getData() const				{return data;}

	TRemiAcqirisChannel * getParentChannel()				{return parentChannel;}
	long getNbrPeaks() const					{return nbrPeaks;}

	void writePulsToFile(TRemiAcqirisArchive &ar);


private:
	void * data;						///< pointer to the waveform
	size_t dataSize;					///< the size of the allocated buffer to hold the waveform

	long timestamp;						///< timestamp describing where in the channel the puls (waveform) starts
	long length;						///< length of the waveform
	TRemiAcqirisChannel * parentChannel;			///< pointer to the channel that this puls belongs to

	std::vector<TRemiAcqirisPeak*> peaks;			///< vector containing Pointer to peaks that are in this puls
	size_t nbrPeaks;					///< nbr of Peaks currently accosiated with this puls
};

#endif 
