#ifndef TREMIBSFILEEVENTSOURCE_H
#define TREMIBSFILEEVENTSOURCE_H

#include "TRemiBSEventSource.h"

class TGo4UserSourceParameter;


class TRemiBSFileEventSource : public TRemiBSEventSource
{
	public:
		TRemiBSFileEventSource(TGo4UserSourceParameter* par);

		virtual Bool_t BuildEvent(TGo4EventElement* dest);

	protected:
		unsigned int i_pulse;
		unsigned int n_pulses;
		unsigned int data_size;
		std::unique_ptr<double[]> h5data;

	ClassDef(TRemiBSFileEventSource, 1);
};

#endif //TREMIBSFILEEVENTSOURCE_H
