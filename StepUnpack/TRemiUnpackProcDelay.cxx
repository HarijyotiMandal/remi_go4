//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		Class for handling the delay stage
//----------------------------------------------------------------

#include "TRemiUnpackProcDelay.h"

#include "Parameters/TRemiDelayParameter.h"
#include "../EventElement/TRemiExtractEvent.h"

#include "TRandom3.h"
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
TRemiUnpackProcDelay::TRemiUnpackProcDelay(ConfigFile* UnpackConf) :
	TRemiIncludeFunctions(UnpackConf)
{
	// Read information from Config file
	mAdcChanDelayPP = fConfigFile->read("unp_adc_chan_delay_pp", 0);
	
	mUseRandomizer = fConfigFile->read("unp_delay_use_randomizer", false);
	mRandomizingRange = fConfigFile->read("unp_delay_randomizing_range", 1.);
	
	Int_t randomizerSeed = fConfigFile->read("unp_delay_randomizer_seed", 0);
	fRandom = TRandom3(randomizerSeed);
	std::cout << "unp_delay_randomizer_seed: " << randomizerSeed << std::endl;
	
	// Create parameter
	fParaDelayPP = MakeParam<TRemiDelayParameter>("Par Delay PP", "Unpack");
	
	// Create Delay histograms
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
	mDelayValuePP = ( fInput->fiADC[mAdcChanDelayPP] - .5 + fRandom.Rndm() ) * fParaDelayPP->Fullrange_fs / fParaDelayPP->Fullrange_raw - fParaDelayPP->Offset -fParaDelayPP->Shift ;
	fHistDelayPP->Fill(mDelayValuePP);
	
}

/**
 * \brief Returns IR delay value
 */
Float_t TRemiUnpackProcDelay::GetDelayPP()
{
	return mDelayValuePP;
}

ClassImp(TRemiUnpackProcDelay);
