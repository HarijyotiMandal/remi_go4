#ifndef GUARD_TREMI_BSTRACES_FILE_EVENT_SOURCE_H
#define GUARD_TREMI_BSTRACES_FILE_EVENT_SOURCE_H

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

#endif // GUARD_TREMI_BSTRACES_FILE_EVENT_SOURCE_H
