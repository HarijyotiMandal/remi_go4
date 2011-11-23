//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		Class for handling the delay stage
//----------------------------------------------------------------

#include "TRemiUnpackProcDelay.h"

#include "Parameters/TRemiDelayParameter.h"
#include "../EventElement/TRemiExtractEvent.h"

#include "TH1.h"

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

	mAdcChanDelayPP = fConfigFile->read("unp_adc_chan_delay_pp", 0);

	mUseRandomizer = fConfigFile->read("unp_delay_use_randomizer", false);
	mRandomizingRange = fConfigFile->read("unp_delay_randomizing_range", 1.);
	
	// Create parameter
	fParaDelay = MakeParam<TRemiDelayParameter>("Par Delay", "Unpack");
	fParaDelayPP = MakeParam<TRemiDelayParameter>("Par Delay PP", "Unpack");

	// Create Delay histograms
	fHistDelay = MakeH1<TH1F>("DelayValue", "Delay after calibration", "unp_hist_delay_bins", "unp_hist_delay_min", "unp_hist_delay_max", "Unpack/Delay", "Delay [fs]");
	fHistDelayPP = MakeH1<TH1F>("DelayPPValue", "Delay of Pump-Probe after calibration", "unp_hist_delay_pp_bins", "unp_hist_delay_pp_min", "unp_hist_delay_pp_max", "Unpack/Delay", "Delay [fs]");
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
	mDelayValue = ( fInput->fiADC[mAdcChanDelay] + (mUseRandomizer ? (fRandom.Rndm()-.5)*mRandomizingRange : 0.) ) * fParaDelay->Fullrange_fs / fParaDelay->Fullrange_raw - fParaDelay->Offset;
	fHistDelay->Fill(mDelayValue);

	mDelayValuePP = ( fInput->fiADC[mAdcChanDelayPP] - .5 + fRandom.Rndm() ) * fParaDelayPP->Fullrange_fs / fParaDelayPP->Fullrange_raw - fParaDelayPP->Offset;
	fHistDelayPP->Fill(mDelayValuePP);
	
}

/**
 * \brief Returns AC delay value
 */
Float_t TRemiUnpackProcDelay::GetDelay()
{
	return mDelayValue;
}

/**
 * \brief Returns IR delay value
 */
Float_t TRemiUnpackProcDelay::GetDelayPP()
{
	return mDelayValuePP;
}

ClassImp(TRemiUnpackProcDelay);







