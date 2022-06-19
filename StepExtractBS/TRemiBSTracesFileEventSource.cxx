#include "TRemiBSTracesFileEventSource.h"
#include "TRemiBSEventSource.h"

#include "TRemiExtractBSProc.h"
#include "../EventElement/TRemiExtractEvent.h"

#include "TGo4UserSourceParameter.h"

#include "TH1.h"
#include "TH2.h"
#include "Riostream.h"
#include "Rtypes.h"

#include <algorithm>

#include "sfdata/sffile.h"


TRemiBSTracesFileEventSource::TRemiBSTracesFileEventSource(TGo4UserSourceParameter* ParUserSource)
: TRemiBSEventSource(ParUserSource)
{
	std::cout << "**** TRemiBSTracesFileEventSource constructor: " << ParUserSource->GetName() << std::endl;

	auto fn = ParUserSource->GetName();
	std::vector<std::string> ch_names = {
		"SATES21-GES1:A1_VALUES",
		"SATES21-GES1:A2_VALUES",
		"SATES21-GES1:A3_VALUES",
		"SATES21-GES1:A4_VALUES",
		"SATES21-GES1:B1_VALUES",
		"SATES21-GES1:B2_VALUES",
		"SATES21-GES1:B3_VALUES",
		"SATES21-GES1:B4_VALUES"
	};
	sff = new SFFile(fn, ch_names);
}


Bool_t TRemiBSTracesFileEventSource::BuildEvent(TGo4EventElement* dest)
{
	if (mDebug) {
		std::cout << "**** TRemiBSTracesFileEventSource::BuildEvent" << std::endl;
	}

	mValidOutputEvent = kTRUE;

	fOutput = dynamic_cast<TRemiExtractEvent*> (dest);
	if (fOutput==0) {
		std::cout << "**** TRemiBSTracesFileEventSource: output is 0" << std::endl;
		return kFALSE;
	}

	fOutput->CheckSizes(mNumAdcChan, mNumTdcChan);
	fOutput->Clear();


	auto good = sff->advance_pulse();
	if (! good) {
		ThrowEOF(1, 1, Form("read all data"));
	}

	auto data = sff->get_current_data();

	ExtractTraces(data);


	for (UInt_t i=0; i<mNumAdcChan; i++) {
		fOutput->fiADC[i] = 0;
	}


	fOutput->fiDelay          = 0;
	fOutput->fiIntensity      = 0;
	fOutput->fiMinibunchIndex = 0;
	fOutput->fiPulseID        = 0;
	fOutput->fiPulseIDdirect  = 0;
	fOutput->fiPhotonEnergy   = 0;


	// following both must be kTRUE to save output event
	fOutput->SetValid(kTRUE);
	return kTRUE;
}


ClassImp(TRemiBSTracesFileEventSource);

