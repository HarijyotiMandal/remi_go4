#include "TRemiBSRecEventSource.h"
#include "TRemiBSEventSource.h"

#include "TRemiExtractBSProc.h"
#include "../EventElement/TRemiExtractEvent.h"

#include "TGo4UserSourceParameter.h"

#include "TH1.h"
#include "TH2.h"
#include "Riostream.h"
#include "Rtypes.h"

#include <algorithm>

#include "bsread_receiver/receiver.hpp"

bsrec::message receive_with_catch(bsrec::receiver& rec)
{
	try {
		return rec.receive();
	}
	catch(std::runtime_error& e) {
		std::cout << ">>>>> " << e.what() << std::endl;
		return bsrec::empty_message();
	}
}

template<typename T>
T to_value(const uint8_t* array)
{
	return *(T*) array;
}

template<typename T>
T* to_array(uint8_t* array)
{
	return (T*) array;
}


TRemiBSRecEventSource::TRemiBSRecEventSource(TGo4UserSourceParameter* ParUserSource)
: TRemiBSEventSource(ParUserSource)
{
	std::cout << "**** TRemiBSRecEventSource constructor: " << ParUserSource->GetName() << std::endl;
	rec = new bsrec::receiver(ParUserSource->GetName());
}

TRemiBSRecEventSource::~TRemiBSRecEventSource()
{
	delete rec;
}


Bool_t TRemiBSRecEventSource::BuildEvent(TGo4EventElement* dest)
{
	if (mDebug) {
		std::cout << "**** TRemiBSRecEventSource::BuildEvent" << std::endl;
	}

	mValidOutputEvent = kTRUE;

	fOutput = dynamic_cast<TRemiExtractEvent*> (dest);
	if (fOutput==0) {
		std::cout << "**** TRemiBSRecEventSource: output is 0" << std::endl;
		return kFALSE;
	}

	fOutput->CheckSizes(mNumAdcChan, mNumTdcChan);
	fOutput->Clear();


	auto msg = receive_with_catch(*rec);

	if (msg == bsrec::empty_message()) {
		std::cout << "**** TRemiBSRecEventSource: message is empty" << std::endl;
		return kFALSE;
	}

	if (mDebug) {
		std::cout << msg.pulse_id << "\t" << msg.channels->size() << std::endl;
	}


	bool saw_channel = false;
	for (const auto& ch : *msg.channels) {
		if (mDebug) {
			std::cout << ch.name << " " << ch.type << " " << ch.buffer_size << std::endl;
		}

		if (ch.name == "SATES21-GES1:PR1_SPIKES") {
			saw_channel = true;
			auto* data = to_array<double>(ch.buffer.get());

			ExtractHits(data);
		}
	}

	if (! saw_channel) {
		std::cout << "**** TRemiBSRecEventSource: did not see the spikes channel" << std::endl;
		return kFALSE;
	}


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


ClassImp(TRemiBSRecEventSource);

