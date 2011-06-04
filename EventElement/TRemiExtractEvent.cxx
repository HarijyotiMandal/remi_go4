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

/** \brief Clear event data 
 * 
 * Sets all ADC values to -1 and clears the TDC hit arrays*/
void TRemiExtractEvent::Clear()
{
	fiADC.assign(fiADC.size(), -1);
	for (UInt_t i=0; i<fiTDC.size(); i++)
		fiTDC[i].clear();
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
		fiADC.resize(numAdcChan, -1);
	}
	if (fiNumTdcChan < numTdcChan) 
	{
		fiTDC.resize(numTdcChan, std::vector<Int_t>(0));
		fiNumTdcChan = numTdcChan;
	}
	if (fiNumTdcHits < numTdcHits)
	{
		fiNumTdcHits = numTdcHits;
	}
}

/** \brief Initialise Arrays */
void TRemiExtractEvent::InitArrays()
{
	fiADC = std::vector<Int_t> (DEFAULT_NUM_ADC_CHAN);
	fiTDC = std::vector< std::vector<Int_t> > (DEFAULT_NUM_TDC_CHAN);
	for (UInt_t i=0; i<fiTDC.size(); i++)
		fiTDC[i] = std::vector<Int_t> (0);
}


