//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		Describes Object to contain extracted Raw data
//----------------------------------------------------------------
#ifndef TREMIEXTRACTED_H
#define TREMIEXTRACTED_H

#include <vector>

#include "ConfigFile.h"

#include "TSystem.h"

/**
 * \brief Object class for raw data extracted by TRemiUnpackProcExtract
 */
class TRemiExtracted
{
	public:
		TRemiExtracted();
		TRemiExtracted(ConfigFile *UnpackConf);
	
		~TRemiExtracted();
		
		std::vector<Int_t> ADC;	///< contents of the ADC channels. Size of the array given by value num_adc_chan in configuration file
		std::vector< std::vector<Int_t> > TDC;	///< contents of the TDC channels. Size of the array give by the values num_tdc_chan und num_tdc_hits in the configuration file
		Int_t PulserTime;	///< Proper time of the pulser
		
};

#endif
