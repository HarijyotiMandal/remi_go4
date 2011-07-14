//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		Describes Object to contain extracted Raw data
//----------------------------------------------------------------
#include "TRemiExtractEvent.h"


/**
 * \brief Default constructor. 
 */
TRemiExtractEvent::TRemiExtractEvent()
: TRemiEventElement()
{
	fiNumAdcChan = DEFAULT_NUM_ADC_CHAN;
	fiNumTdcChan = DEFAULT_NUM_TDC_CHAN;
	fiNumTdcHits = DEFAULT_NUM_TDC_HITS;
	fiPulserTime = 0;
	InitArrays();
}

/**
 * \brief Principal constructor with object name
 */
TRemiExtractEvent::TRemiExtractEvent(const char* name)
:TRemiEventElement(name)
{
	fiNumAdcChan = DEFAULT_NUM_ADC_CHAN;
	fiNumTdcChan = DEFAULT_NUM_TDC_CHAN;
	fiNumTdcHits = DEFAULT_NUM_TDC_HITS;
	fiPulserTime = 0;
	InitArrays();
}

TRemiExtractEvent::~TRemiExtractEvent()
{
}

/** \brief Clear event data */
void TRemiExtractEvent::Clear()
{
	fiADC.Reset(-1);
	for (Int_t i=0; i<fiNumTdcChan; i++)
		fiTDC[i].Reset(-1);
	fiPulserTime = 0;
}

/** 
* \brief Check arrays to sizes required by step processors
* \param numAdcChan Number of ADC channels required
* \param numTdcChan Number of TDC channels required
* \param numTdcHits Number of hits per TDC channel required
*/
void TRemiExtractEvent::CheckSizes ( Int_t numAdcChan, Int_t numTdcChan, Int_t numTdcHits )
{
	if (fiNumAdcChan < numAdcChan)
	{
		fiNumAdcChan = numAdcChan;
		fiADC.Set(fiNumAdcChan);
	}
	if (fiNumTdcChan < numTdcChan) 
	{
		TArrayI* newarray = new TArrayI[numTdcChan];
		for (Int_t i=0; i<fiNumTdcChan; i++)
			newarray[i] = fiTDC[i];
/*		for (Int_t i=fiNumTdcChan; i<numTdcChan; i++)
			newarray[i] = TArrayI(fiNumTdcHits);*/
		delete [] fiTDC;
		fiTDC = newarray;
 		fiNumTdcHits = 0; // Makes sure that second-order arrays will be set correctly in the next step
		fiNumTdcChan = numTdcChan;
		fiTdcHits.Set(fiNumTdcChan);
	}
	if (fiNumTdcHits < numTdcHits)
	{
		fiNumTdcHits = numTdcHits;
		for (Int_t i=0; i<fiNumTdcChan; i++)
			fiTDC[i].Set(fiNumTdcHits);
	}
}

/** \brief Initialise Arrays */
void TRemiExtractEvent::InitArrays()
{
	fiADC = TArrayI (fiNumAdcChan);
	fiTDC = new TArrayI[fiNumTdcChan];
	for (Int_t i=0; i<fiNumTdcChan; i++)
		fiTDC[i] = TArrayI(fiNumTdcHits);
	fiTdcHits = TArrayI (fiNumTdcChan);
}


