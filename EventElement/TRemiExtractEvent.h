//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		Describes Object to contain extracted Raw data
//----------------------------------------------------------------
#ifndef TREMIEXTRACTEVENT_H
#define TREMIEXTRACTEVENT_H

#include "../Core/TRemiEventElement.h"
#include "../Core/TRemiIncludeFunctions.h"

#include "TArrayC.h"
#include "TArrayF.h"

/**
 * \brief Object class for TDC/ADC raw data
 */
class TRemiExtractEvent : public TRemiEventElement
{
	public:
		TRemiExtractEvent();
		TRemiExtractEvent(const char* name);
	
		~TRemiExtractEvent();
		
		void Clear();
		void CheckSizes(Int_t numAdcChan, Int_t numTdcChan, Int_t numTdcHits);
		
		Int_t fiNumAdcChan;	///< number of ADC channels
		TArrayI fiADC;	///< contents of the ADC channels. Size of the array given by value num_adc_chan in configuration file
		Int_t fiNumTdcChan;	///< number of TDC channels
		Int_t fiNumTdcHits;	///< number of maximum TDC hits per channel
		/** \brief contents of the TDC channels. Size of the array give by the values num_tdc_chan und num_tdc_hits in the configuration file */
		TArrayI* fiTDC;	//[fiNumTdcChan] Array of fiNumTdcChan TArrayI arrays
		TArrayI	fiTdcHits;	///< actual number of hits in each channel
		Int_t fiPulserTime;	///< Proper time of the pulser
		
	private:
		void InitArrays();
		
	ClassDef(TRemiExtractEvent, 1);
};


#endif
