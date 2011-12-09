//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		Class for handling the delay stage
//----------------------------------------------------------------

#ifndef TREMIUNPACKPROCDELAY_H
#define TREMIUNPACKPROCDELAY_H

#include "../Core/TRemiIncludeFunctions.h"

#include "TString.h"
#include "TRandom3.h"

#include <vector>

class TRemiDelayParameter;
class TRemiExtractEvent;

class ConfigFile;

class TH1F;

class TRemiUnpackProcDelay : public TRemiIncludeFunctions
{
	public :
		TRemiUnpackProcDelay();
		TRemiUnpackProcDelay(ConfigFile* UnpackConf);
		virtual ~TRemiUnpackProcDelay() {}
		
		void	SetInput(TRemiExtractEvent* Input);
		void	CalculateDelay();
		Float_t	GetDelayPP();
		
		
	protected :
		TRemiExtractEvent*	fInput;	 ///< Input event
		Float_t	mDelayValuePP;	///< Value of the pump-probe delay in femtoseconds
		
		
		Int_t	mAdcChanDelayPP;	///< ADC channel of the pump-probe delay stage
		
		
		
		TRemiDelayParameter*	fParaDelayPP;	///< Parameter Object
		
		TH1F*	fHistDelayPP;	///< Histogram of the pump-probe delay without any conditions
	
			
		
		TRandom3	fRandom;	///< Randomizer
		Bool_t	mUseRandomizer;	///< Flag if randomizer is used
		Float_t	mRandomizingRange;	///< Range of the random number added to input
	
	ClassDef (TRemiUnpackProcDelay, 1);
};

#endif
