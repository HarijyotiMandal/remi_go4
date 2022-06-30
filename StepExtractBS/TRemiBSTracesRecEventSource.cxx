#include "TRemiBSTracesRecEventSource.h"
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
#include "bsrecutils.h"


TRemiBSTracesRecEventSource::TRemiBSTracesRecEventSource(TGo4UserSourceParameter* ParUserSource)
: TRemiBSEventSource(ParUserSource)
{
	std::cout << "**** TRemiBSTracesRecEventSource constructor: " << ParUserSource->GetName() << std::endl;
	rec = new bsrec::receiver(ParUserSource->GetName());
}

TRemiBSTracesRecEventSource::~TRemiBSTracesRecEventSource()
{
	delete rec;
}


Bool_t TRemiBSTracesRecEventSource::BuildEvent(TGo4EventElement* dest)
{
	if (mDebug) {
		std::cout << "**** TRemiBSTracesRecEventSource::BuildEvent" << std::endl;
	}

	mValidOutputEvent = kTRUE;

	fOutput = dynamic_cast<TRemiExtractEvent*> (dest);
	if (fOutput==0) {
		std::cout << "**** TRemiBSTracesRecEventSource: output is 0" << std::endl;
		return kFALSE;
	}

	fOutput->CheckSizes(mNumAdcChan, mNumTdcChan);
	fOutput->Clear();


	auto msg = receive_with_catch(*rec);
	if (msg == bsrec::empty_message()) {
		std::cout << "**** TRemiBSTracesRecEventSource: message is empty" << std::endl;
		return kFALSE;
	}

	if (mDebug) {
		std::cout << msg.pulse_id << "\t" << msg.channels->size() << std::endl;
	}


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


	std::vector<std::vector<short>> data;
	data.reserve(ch_names.size());

	for (const auto& cn : ch_names) {

		bool saw_channel = false;
		for (const auto& ch : *msg.channels) {
			if (mDebug) {
				std::cout << cn << " " << ch.name << " " << ch.type << " " << ch.buffer_size << " " << ch.shape[0] << std::endl;
			}

			if (ch.name == cn) {
				saw_channel = true;
				auto* ch_buffer = to_array<short>(ch.buffer.get());

				unsigned int array_size = ch.shape[0];
				std::vector<short> ch_data(ch_buffer, ch_buffer + array_size);

				data.push_back(ch_data);
			}
		}

		if (! saw_channel) {
			std::cout << "**** TRemiBSTracesRecEventSource: did not see the channel: " << cn << std::endl;
			return kFALSE;
		}

	}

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


ClassImp(TRemiBSTracesRecEventSource);

