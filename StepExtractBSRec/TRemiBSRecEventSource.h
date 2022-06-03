#ifndef TREMIBSRECEVENTSOURCE_H
#define TREMIBSRECEVENTSOURCE_H

#include "../Core/TRemiIncludeFunctions.h"
#include "TGo4EventSource.h"

#include "bsread_receiver/receiver.hpp"

class TRemiExtractEvent;
class TGo4UserSourceParameter;
class TClass;


class TRemiBSRecEventSource : public TGo4EventSource, public TRemiIncludeFunctions
{
	public:
		TRemiBSRecEventSource();
		TRemiBSRecEventSource(const char* name, const char* args, Int_t port);
		TRemiBSRecEventSource(TGo4UserSourceParameter* par);

		virtual ~TRemiBSRecEventSource();

		virtual Bool_t CheckEventClass(TClass* cl);
		virtual Bool_t BuildEvent(TGo4EventElement* dest);

	protected:
		void InitGeneral();
//		Bool_t SingleShotEvent();

		TRemiExtractEvent* 	fOutput;

		UInt_t 	mNumAdcChan;
		UInt_t 	mNumTdcChan;
		UInt_t 	mNumTdcHits;

		Bool_t mValidOutputEvent;

		bsrec::receiver *rec;

	ClassDef(TRemiBSRecEventSource, 1);
};

#endif //TREMIBSRECEVENTSOURCE_H
