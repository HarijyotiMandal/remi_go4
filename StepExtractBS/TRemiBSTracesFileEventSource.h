#ifndef TREMIBSTRACESFILEEVENTSOURCE_H
#define TREMIBSTRACESFILEEVENTSOURCE_H

#include "TRemiBSEventSource.h"

class TGo4UserSourceParameter;

#include "sfdata/sffile.h"

class TRemiBSTracesFileEventSource : public TRemiBSEventSource
{
	public:
		TRemiBSTracesFileEventSource(TGo4UserSourceParameter* par);

		virtual Bool_t BuildEvent(TGo4EventElement* dest);

	protected:
		SFFile* sff;

	ClassDef(TRemiBSTracesFileEventSource, 1);
};

#endif //TREMIBSTRACESFILEEVENTSOURCE_H
