#ifndef GUARD_TREMI_BSHITS_FILE_EVENT_SOURCE_H
#define GUARD_TREMI_BSHITS_FILE_EVENT_SOURCE_H

#include "TRemiBSEventSource.h"

class TGo4UserSourceParameter;
class SFFile;


class TRemiBSHitsFileEventSource : public TRemiBSEventSource
{
	public:
		TRemiBSHitsFileEventSource(TGo4UserSourceParameter* par);

		virtual Bool_t BuildEvent(TGo4EventElement* dest);

	protected:
		SFFile* sff;

	ClassDef(TRemiBSHitsFileEventSource, 1);
};

#endif // GUARD_TREMI_BSHITS_FILE_EVENT_SOURCE_H
