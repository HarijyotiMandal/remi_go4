#include "TRemiExtractBSRecProc.h"
#include "../EventElement/TRemiExtractEvent.h"
#include "../Core/Extern/ConfigFile.h"
#include "TClass.h"


TRemiExtractBSRecProc::TRemiExtractBSRecProc()
: TGo4EventProcessor()
{
}

TRemiExtractBSRecProc::TRemiExtractBSRecProc(const char* name)
: TGo4EventProcessor(name), TRemiIncludeFunctions(BSRECCONFIG)
{
	std::cout << "**** TRemiExtractBSRecProc constructor: " << name << std::endl;
}

TRemiExtractBSRecProc::~TRemiExtractBSRecProc ()
{
}


Bool_t TRemiExtractBSRecProc::CheckEventClass(TClass* cl)
{
	return cl->InheritsFrom(TRemiExtractEvent::Class());
}


Bool_t TRemiExtractBSRecProc::BuildEvent(TGo4EventElement* dest)
{
	std::cout << "**** TRemiExtractBSRecProc::BuildEvent" << std::endl;

	fInput = dynamic_cast<TRemiExtractEvent*>(GetInputEvent());

	SetKeepOutputEvent(!fInput->IsValid()); // Skips all later analysis steps, if the fInput ExtractEvent is not valid

	fOutput = dynamic_cast<TRemiExtractEvent*>(dest);
	fOutput->CheckSizes(fInput->fiADC.size(), fInput->fiTDC.size());
	fOutput->Clear();

	for (UInt_t i=0; i<fInput->fiADC.size(); i++) {
		fOutput->fiADC[i] = fInput->fiADC[i];
	}

	for (UInt_t i=0; i<fInput->fiTDC.size(); i++) {
		for (UInt_t j=0; j<fInput->fiTDC[i].size(); j++) {
			fOutput->AddTdcHit(i, fInput->fiTDC[i][j]);
		}
	}

	fOutput->fiDelay          = fInput->fiDelay;
	fOutput->fiIntensity      = fInput->fiIntensity;
	fOutput->fiMinibunchIndex = fInput->fiMinibunchIndex;
	fOutput->fiPulseID        = fInput->fiPulseID;
	fOutput->fiPulseIDdirect  = fInput->fiPulseIDdirect;
	fOutput->fiPhotonEnergy   = fInput->fiPhotonEnergy;

	return kTRUE;
}


