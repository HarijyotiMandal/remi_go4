#ifndef TREMIBSTRACESRECEVENTSOURCE_H
#define TREMIBSTRACESRECEVENTSOURCE_H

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

#endif //TREMIBSTRACESRECEVENTSOURCE_H
