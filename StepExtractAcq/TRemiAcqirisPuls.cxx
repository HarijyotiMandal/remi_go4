
#include "TRemiAcqirisPuls.h"

#include "TRemiAcqirisPeak.h"
#include "TRemiAcqirisChannel.h"
#include "TRemiAcqirisArchive.h"

#include "Riostream.h"

TRemiAcqirisPuls::TRemiAcqirisPuls(const TRemiAcqirisPuls& in)
{
	fParentChannel = in.getParentChannel();
	mDataSize = in.getLength();
	mData = new Char_t[mDataSize];
	for (UInt_t i=0; i<mDataSize; i++)
		mData[i] = in.getData()[i];
	mNumPeaks = in.getNbrPeaks();
	TRemiAcqirisPeak* peak;
	for (UInt_t i=0; i<mNumPeaks; i++)
	{
		peak = new TRemiAcqirisPeak(*(in.getPeak(i)));
		fPeaks.push_back(peak);
	}
}


//______________________________________________________________________________________________________________________
TRemiAcqirisPuls::~TRemiAcqirisPuls()
{
	delete [] mData; 
	for (size_t i=0;i<fPeaks.size();++i) 
		delete fPeaks[i];
}

//______________________________________________________________________________________________________________________
void TRemiAcqirisPuls::clear()
{
	//--first clear the peaks in the vector, that we have used before--//
	for (size_t i=0; i<fPeaks.size(); ++i)
		fPeaks[i]->clear();

	//--now reset the counter of peaks that we used--//
	mNumPeaks = 0;
}

//______________________________________________________________________________________________________________________
Bool_t TRemiAcqirisPuls::readPuls(TRemiAcqirisIO* input)
{
	//--read the puls properties from archive--//
	*input >> mTimestamp;
	*input >> mLength;
	//std::cerr<<"length:"<<length<<std::endl;

	//--calculate the size we need for the given length of the puls--//
	size_t newSize = mLength*(fParentChannel->getParentEvent()->getNbrBits()/8);
	//std::cerr<<"newsize:"<<newSize<<std::endl;
	//--if the length of the waveform requires a bigger size we have to increase the size of the buffer

	if(newSize > mDataSize)
	{
		//std::cerr << "RESIZE DataBuffer: " << newSize+5024 <<"> " <<dataSize<<std::endl;
		delete [] mData;
		mData = new (nothrow) Char_t[newSize+1000];
		while (mData==0)
		{
			mData = new (nothrow) Char_t[newSize+1000];
		}
		mDataSize = newSize+1000;
	}
	//--read the waveform into the buffer given by data--//
	input->readArray(mData, newSize); 
	
	return 1;
}

//______________________________________________________________________________________________________________________
TRemiAcqirisPeak* TRemiAcqirisPuls::addPeak()
{
	//--if we have as many peaks as the vector can hold, we need to increase the size of the vector--//
	if (mNumPeaks == fPeaks.size())
	{
//		cerr << "RESIZE Peaks: " << peaks.size() + 10 << endl;
		fPeaks.resize(fPeaks.size() + 10);
		//--initialize the new pointers--//
		for (size_t i=mNumPeaks;i<fPeaks.size();++i)
			fPeaks[i] = new TRemiAcqirisPeak(this);
	}
	//--increase the number of peaks by one--//
	++mNumPeaks;

	//--add this peak also to the vector of the parent Channel for easier access--//
	fParentChannel->addPeak(fPeaks[mNumPeaks-1]);

	//--return the added Peak--//
	return fPeaks[mNumPeaks-1];
}
//______________________________________________________________________________________________________________________
void TRemiAcqirisPuls::writePulsToFile(TRemiAcqirisArchive &ar)
{
	ar << (Long_t)mTimestamp
		<< (Long_t)mLength;
	size_t newSize = mLength*(fParentChannel->getParentEvent()->getNbrBits()/8);
	
	ar.writeArray(mData,newSize);
}