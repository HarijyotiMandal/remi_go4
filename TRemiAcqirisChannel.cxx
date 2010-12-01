#include "TRemiAcqirisChannel.h"

#include "TRemiAcqirisCFD.h"
#include "TRemiAcqirisPuls.h"
#include "TRemiAcqirisPeak.h"
#include "TRemiAcqirisArchive.h"
#include "TRemiAcqirisEvent.h"

#include "Riostream.h"


//______________________________________________________________________________________________________________________
TRemiAcqirisChannel::TRemiAcqirisChannel(TRemiAcqirisEvent * pe)
{
	parentEvent = pe;
	nbrPulses=0; 
	CFDSet = new TRemiAcqirisCFD();
}
//______________________________________________________________________________________________________________________
TRemiAcqirisChannel::~TRemiAcqirisChannel()
{
	for (UInt_t i=0;i<pulses.size();++i) 
		delete pulses[i];
	delete CFDSet;
}

//______________________________________________________________________________________________________________________
TRemiAcqirisPuls* TRemiAcqirisChannel::addPuls()
{
	//--if we have the same number of pulses than the vector contains we need to increase the vector
	if ( nbrPulses >= pulses.size() )
	{
		//resize the vector//
		pulses.resize( pulses.size() + 10 );
		//allocate the pointers in the vector 
		for (UInt_t i=nbrPulses;i<pulses.size();++i)
			pulses[i] = new TRemiAcqirisPuls(this);
	}

	//increase number of pulses by one
	++nbrPulses;
	//return the last element
	return pulses[nbrPulses -1];
}

//______________________________________________________________________________________________________________________
void TRemiAcqirisChannel::clear()
{
	//go through the vector and clear all used items in it//
	for (UInt_t i=0;i<nbrPulses;++i)
		pulses[i]->clear();
	//set the currently used pulses to 0//
	nbrPulses = 0;

	//clear the peaks vector//
	peaks.clear();
}

//______________________________________________________________________________________________________________________
void TRemiAcqirisChannel::readFileHeader(TRemiAcqirisArchive &ar)
{
	//read all the values in the header from the archive
	ar >> fullscale;
	ar >> offset;
	ar >> gain;
	ar >> baseline;
	ar >> noise;
	ar >> stsi;
	ar >> bs;

	return;
}
//______________________________________________________________________________________________________________________
void TRemiAcqirisChannel::writeChannelHeader(TRemiAcqirisArchive &ar)
{
	ar << (Short_t)fullscale
		<< (Short_t)offset
		<< (Double_t)gain
		<< (Short_t)baseline
		<< (Short_t)noise
		<< (Long_t)stsi
		<< (Long_t)bs;
	
	return;
}
//______________________________________________________________________________________________________________________
void TRemiAcqirisChannel::writeChannelToFile(TRemiAcqirisArchive *ar,std::vector<Int_t> &pulsindexvec)
{
	// schreibe Anzahl der zu speichernden Pulse in die Datei
	*ar << (Short_t)pulsindexvec.size();
// 	Short_t nbrPulses = (Short_t)pulsindexvec.size();
// 	std::cout << "nbrPulses: " << nbrPulses << std::endl; 
	
	// array enthält die Indizes der zu speichernden Pulse	
	for(UInt_t i=0;i<pulsindexvec.size();i++)
	{
		// write puls i to file
		pulses[pulsindexvec[i]]->writePulsToFile(*ar);
	}
	
	return;
}
//______________________________________________________________________________________________________________________
void TRemiAcqirisChannel::serialize(TRemiAcqirisArchive &ar)
{
	//read the number of pulses in this channel from the archive
	Short_t tmpNbrPulses;
	ar >> tmpNbrPulses;
	//std::cerr<<"nbrPulses:"<<tmpNbrPulses<<std::endl;

	//--if the number of pulses that we have to read--//
	//--is bigger than the nbr of pulses the vector contains--//
	//--increase the vector--//
	if ( static_cast<UShort_t> (pulses.size()) )
	{
		//std::cout << "RESIZE Pulses in Channel "<<chNbr+1<<":  "<<tmpNbrPulses<<"  "<<tmpNbrPulses+15<<std::endl;  
		//first remember the current size of the vector//
		Int_t remsize = pulses.size();
		//resize the vector and add 10 more elements, hopefully we then don't have to resize again soon//
		pulses.resize( tmpNbrPulses + 15 );
		//allocate the pointers in the vector 
		for (UInt_t i=remsize;i<pulses.size();++i)
			pulses[i] = new TRemiAcqirisPuls(this);
	}

	for (Int_t i=0; i<tmpNbrPulses; ++i)	
		pulses[i]->serialize(ar);
	
	nbrPulses = tmpNbrPulses;
}
