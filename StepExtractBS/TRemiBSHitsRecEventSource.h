#ifndef TREMIBSHITSRECEVENTSOURCE_H
#define TREMIBSHITSRECEVENTSOURCE_H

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

#endif //TREMIBSHITSRECEVENTSOURCE_H
