#ifndef GUARD_TREMI_BSTRACES_REC_EVENT_SOURCE_H
#define GUARD_TREMI_BSTRACES_REC_EVENT_SOURCE_H

#include "TRemiBSEventSource.h"

#include "bsread_receiver/receiver.hpp"

class TGo4UserSourceParameter;


class TRemiBSTracesRecEventSource : public TRemiBSEventSource
{
	public:
		TRemiBSTracesRecEventSource(TGo4UserSourceParameter* par);

		virtual ~TRemiBSTracesRecEventSource();

		virtual Bool_t BuildEvent(TGo4EventElement* dest);

	protected:
		bsrec::receiver *rec;

	ClassDef(TRemiBSTracesRecEventSource, 1);
};

#endif // GUARD_TREMI_BSTRACES_REC_EVENT_SOURCE_H
