#ifndef __TRemiAcquirisChannel_H_
#define __TRemiAcquirisChannel_H_

#include "TRemiAcqirisCFD.h"
#include "TRemiAcqirisPuls.h"
#include "TRemiAcqirisPeak.h"
#include "TRemiAcqirisArchive.h"
#include "TRemiAcqirisEvent.h"

#include <vector>



class TRemiAcqirisChannel 
{
public:
	TRemiAcqirisChannel(TRemiAcquirisEvent * pe);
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
	TRemiAcqirisPuls* getPuls(Long_t index)	{return nbrPulses?pulses[index]:0;}
	Short_t getNbrPulses() const	{return nbrPulses;}

	Long_t getNbrPeaks() const							{return peaks.size();}		
	TRemiAcqirisPeak * getPeak(Long_t index)						{return peaks.empty()?0:peaks[index];}
	void addPeak(TRemiAcqirisPeak * p)							{peaks.push_back(p);}

	void   setBaseline(Short_t in)						{baseline = in;}
	Short_t  getBaseline() const							{return baseline;}

	void   setNoise(Short_t in)							{noise = in;}
	Short_t  getNoise() const								{return noise;}

	void   setFullScale(Short_t in)						{fullscale = in;}
	Short_t  getFullScale()const 							{return fullscale;}

	void   setOffset(Short_t in)							{offset = in;}
	Short_t  getOffset() const							{return offset;}

	void   setVertGain(Double_t in)						{gain = in;}
	Double_t getVertGain()const 							{return gain;}

	void   setStepSize(Long_t in)							{stsi = in;}
	Long_t   getStepSize() const							{return stsi;}

	void   setBackSize(Long_t in)							{bs = in;}
	Long_t   getBackSize() const							{return bs;}

	void   setChannelNbr(Long_t in)						{chNbr = in;}
	Long_t   getChannelNbr() const						{return chNbr;}

	const TRemiAcquirisEvent * getParentEvent() const				{return parentEvent;}

	TRemiAcqirisCFD * getCFDSettings()	 						{return CFDSet;}



private:
	Short_t fullscale;					///< the fullscale for this channel (in mV)
	Short_t offset;						///< the offset for this channel (in adc bytes)
	Double_t gain;						///< the conversion factor from adc to mV (adc * gain = mV)
	Short_t baseline;						///< the baseline for this channel (in adc bytes)
	Short_t noise;						///< the noiselevel for this channel (in adc bytes)
	Long_t stsi;							///< the stepsize for this channel
	Long_t bs;							///< the backsize for this channel
	Long_t chNbr;							///< the channel number of this channel

	std::vector<TRemiAcqirisPuls*> pulses;		///< vector containing pointers to pulses
	std::vector<TRemiAcqirisPeak*> peaks;			///< vector containing pointers to peaks (will be filled from puls)

	size_t nbrPulses;					///< nbr of Pulses this channel currently has

	TRemiAcqirisCFD * CFDSet;						///< The CFD Settings

	const TRemiAcquirisEvent * parentEvent;		///< pointer to the event that this channel beLong_t to
};

#endif
