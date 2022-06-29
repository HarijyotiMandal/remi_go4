#ifndef TREMIBSRECEVENTSOURCE_H
#define TREMIBSRECEVENTSOURCE_H

#include "TRemiBSEventSource.h"

#include "bsread_receiver/receiver.hpp"

class TGo4UserSourceParameter;


class TRemiBSRecEventSource : public TRemiBSEventSource
{
	public:
		TRemiBSRecEventSource(TGo4UserSourceParameter* par);

		virtual ~TRemiBSRecEventSource();

		virtual Bool_t BuildEvent(TGo4EventElement* dest);

	protected:
		bsrec::receiver* rec;

	ClassDef(TRemiBSRecEventSource, 1);
};

#endif //TREMIBSRECEVENTSOURCE_H
