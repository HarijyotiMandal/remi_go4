#ifndef GUARD_TREMI_BSHITS_FILE_EVENT_SOURCE_H
#define GUARD_TREMI_BSHITS_FILE_EVENT_SOURCE_H

#include "TRemiBSEventSource.h"

class TGo4UserSourceParameter;


class TRemiBSHitsFileEventSource : public TRemiBSEventSource
{
	public:
		TRemiBSHitsFileEventSource(TGo4UserSourceParameter* par);

		virtual Bool_t BuildEvent(TGo4EventElement* dest);

	protected:
		unsigned int i_pulse;
		unsigned int n_pulses;
		unsigned int data_size;
		std::unique_ptr<double[]> h5data;

	ClassDef(TRemiBSHitsFileEventSource, 1);
};

#endif // GUARD_TREMI_BSHITS_FILE_EVENT_SOURCE_H
