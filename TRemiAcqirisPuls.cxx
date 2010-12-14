
#include "TRemiAcqirisPuls.h"

#include "TRemiAcqirisPeak.h"
#include "TRemiAcqirisChannel.h"
#include "TRemiAcqirisArchive.h"

#include "Riostream.h"


//______________________________________________________________________________________________________________________
TRemiAcqirisPuls::~TRemiAcqirisPuls()
{
	delete [] data; 
	for (size_t i=0;i<peaks.size();++i) 
		delete peaks[i];
}

//______________________________________________________________________________________________________________________
void TRemiAcqirisPuls::clear()
{
	//--first clear the peaks in the vector, that we have used before--//
	for (size_t i=0; i<nbrPeaks; ++i)
		peaks[i]->clear();

	//--now reset the counter of peaks that we used--//
	nbrPeaks = 0;
}

//______________________________________________________________________________________________________________________
void TRemiAcqirisPuls::serialize(TRemiAcqirisArchive &ar)
{
	//--read the puls properties from archive--//
	ar >> timestamp;
	ar >> length;
	//std::cerr<<"length:"<<length<<std::endl;

	//--calculate the size we need for the given length of the puls--//
	size_t newSize = length*(parentChannel->getParentEvent()->getNbrBits()/8);
	//std::cerr<<"newsize:"<<newSize<<std::endl;
	//--if the length of the waveform requires a bigger size we have to increase the size of the buffer
	if(newSize > dataSize)
	{
		//std::cerr << "RESIZE DataBuffer: " << newSize+5024 <<"> " <<dataSize<<std::endl;
		delete [] data;
		data = new Char_t[newSize+5024];
		dataSize = newSize+5024;
	}
	//--read the waveform into the buffer given by data--//
	ar.readArray(data, newSize); 
}

//______________________________________________________________________________________________________________________
TRemiAcqirisPeak* TRemiAcqirisPuls::addPeak()
{
	//--if we have as many peaks as the vector can hold, we need to increase the size of the vector--//
	if (nbrPeaks == peaks.size())
	{
//		cerr << "RESIZE Peaks: " << peaks.size() + 10 << endl;
		peaks.resize(peaks.size() + 10);
		//--initialize the new pointers--//
		for (size_t i=nbrPeaks;i<peaks.size();++i)
			peaks[i] = new TRemiAcqirisPeak(this);
	}
	//--increase the number of peaks by one--//
	++nbrPeaks;

	//--add this peak also to the vector of the parent Channel for easier access--//
	parentChannel->addPeak(peaks[nbrPeaks-1]);

	//--return the added Peak--//
	return peaks[nbrPeaks-1];
}
//______________________________________________________________________________________________________________________
void TRemiAcqirisPuls::writePulsToFile(TRemiAcqirisArchive &ar)
{
	ar << (Long_t)timestamp
		<< (Long_t)length;
	size_t newSize = length*(parentChannel->getParentEvent()->getNbrBits()/8);
	
	ar.writeArray(data,newSize);
}