//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		Class for handling the delay stage
//----------------------------------------------------------------

#include "TRemiUnpackProcDelay.h"

/**
 * \brief Default constructor. Not to be used
 */
TRemiUnpackProcDelay::TRemiUnpackProcDelay()
{
}

/**
 * \brief Principal constructor using input from config file
 * \param ConfName filename of Config file
 */
TRemiUnpackProcDelay::TRemiUnpackProcDelay(ConfigFile* UnpackConf)
	: TRemiIncludeFunctions(UnpackConf),
	fRandom(0)
{
	// Read information from Config file
	mAdcChanDelay = fConfigFile->read("unp_adc_chan_delay", 0);
	mUseRandomizer = fConfigFile->read("unp_use_randomizer", false);
	
	// Create parameter
	fParaDelay = MakeParam<TRemiDelayParameter>("Par Delay", "Unpack");
	
	// Create Delay histogram
	fHistDelay = MakeH1<TH1I>("DelayValue", "Delay after calibration", "unp_hist_delay_bins", "unp_hist_delay_min", "unp_hist_delay_max", "Unpack/Delay", "Delay [fs]");
	
}

/**
 * \brief Sets input event
 */
void TRemiUnpackProcDelay::SetInput(TRemiExtractEvent* Input)
{
	fInput = Input;
}

/** 
 * \brief Calculates delay from raw value
 */
void TRemiUnpackProcDelay::CalculateDelay()
{
	mDelayValue = ( fInput->fiADC[mAdcChanDelay] + (mUseRandomizer ? fRandom.Rndm()-.5 : 0) ) * fParaDelay->Fullrange_fs / fParaDelay->Fullrange_raw - fParaDelay->Offset;
	fHistDelay->Fill(mDelayValue);
}

/**
 * \brief Returns delay value
 */
Float_t TRemiUnpackProcDelay::GetDelay()
{
	return mDelayValue;
}

ClassImp(TRemiUnpackProcDelay);







