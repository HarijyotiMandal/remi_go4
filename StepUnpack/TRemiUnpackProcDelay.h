//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		Class for handling the delay stage
//----------------------------------------------------------------

#ifndef TREMIUNPACKPROCDELAY_H
#define TREMIUNPACKPROCDELAY_H

#include "../Core/TRemiIncludeFunctions.h"
#include "../EventElement/TRemiExtractEvent.h"
#include "Parameters/TRemiDelayParameter.h"

#include "../Core/Extern/ConfigFile.h"

#include "TH1.h"
#include "TString.h"
#include "TRandom3.h"

#include <vector>

class TRemiUnpackProcDelay : public TRemiIncludeFunctions
{
	public :
		TRemiUnpackProcDelay();
		TRemiUnpackProcDelay(ConfigFile* UnpackConf);
		virtual ~TRemiUnpackProcDelay() {}
		
		void	SetInput(TRemiExtractEvent* Input);
		void	CalculateDelay();
		Float_t	GetDelay();
		
	protected :
		TRemiExtractEvent*	fInput;	 ///< Input event
		Float_t	mDelayValue;	///< Value of the delay in femtoseconds
		Int_t	mAdcChanDelay;	///< TDC channel of the delay stage
		
		TRemiDelayParameter*	fParaDelay;	///< Parameter Object
		TH1I*	fHistDelay;	///< Histogram of the delay without any conditions
		
		TRandom3	fRandom;	///< Randomizer
		Bool_t	mUseRandomizer;	///< Flag if randomizer is used
	
	ClassDef (TRemiUnpackProcDelay, 1);
};

#endif
