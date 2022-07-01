#ifndef GUARD_TREMI_BSHITS_REC_EVENT_SOURCE_H
#define GUARD_TREMI_BSHITS_REC_EVENT_SOURCE_H

#include "TRemiBSEventSource.h"

#include "bsread_receiver/receiver.hpp"

class TGo4UserSourceParameter;


class TRemiBSHitsRecEventSource : public TRemiBSEventSource
{
	public:
		TRemiBSHitsRecEventSource(TGo4UserSourceParameter* par);

		virtual ~TRemiBSHitsRecEventSource();

		virtual Bool_t BuildEvent(TGo4EventElement* dest);

	protected:
		bsrec::receiver* rec;

	ClassDef(TRemiBSHitsRecEventSource, 1);
};

#endif // GUARD_TREMI_BSHITS_REC_EVENT_SOURCE_H
