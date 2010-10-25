//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		Describes Object to contain extracted Raw data
//----------------------------------------------------------------
#include "TRemiExtracted.h"

#include <vector>

#include "ConfigFile.h"

/**
 * \brief Default constructor. Don't use!
 */
TRemiExtracted::TRemiExtracted()
{
}

/**
 * \brief Principal constructor using information from a configuration file
 */
TRemiExtracted::TRemiExtracted(ConfigFile *UnpackConf)
{
	Int_t num_adc_chan = UnpackConf->read ("num_adc_chan", 16);
	Int_t num_tdc_chan = UnpackConf->read ("num_tdc_chan", 16);
	Int_t num_tdc_hits = UnpackConf->read ("num_tdc_hits", 10);
	
	ADC = std::vector<Int_t> (num_adc_chan);
	TDC = std::vector< std::vector<Int_t> > (num_tdc_chan);
	for (Int_t i=0; i<num_tdc_chan; i++)
		TDC[i] = std::vector<Int_t> (num_tdc_hits);
}

TRemiExtracted::~TRemiExtracted()
{
}


