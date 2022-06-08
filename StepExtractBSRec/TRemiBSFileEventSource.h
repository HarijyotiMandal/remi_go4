#ifndef TREMIBSFILEEVENTSOURCE_H
#define TREMIBSFILEEVENTSOURCE_H

#include "../Core/TRemiIncludeFunctions.h"
#include "TGo4EventSource.h"

//#include "h5"

class TRemiExtractEvent;
class TGo4UserSourceParameter;
class TClass;
class TH1I;
class TH2I;


class TRemiBSFileEventSource : public TGo4EventSource, public TRemiIncludeFunctions
{
	public:
		TRemiBSFileEventSource();
		TRemiBSFileEventSource(const char* name, const char* args, Int_t port);
		TRemiBSFileEventSource(TGo4UserSourceParameter* par);

		virtual ~TRemiBSFileEventSource();

		virtual Bool_t CheckEventClass(TClass* cl);
		virtual Bool_t BuildEvent(TGo4EventElement* dest);

	protected:
		void InitGeneral();

		TRemiExtractEvent* 	fOutput;

		UInt_t 	mNumAdcChan;
		UInt_t 	mNumTdcChan;
		UInt_t 	mNumTdcHits;

		Bool_t mValidOutputEvent;

		unsigned int i_pulse;
		unsigned int n_pulses;
		unsigned int data_size;
		std::unique_ptr<float[]> h5data;

		TH1I*	fHistTdcChanHitCount;	///< Histogram showing a hit counter for all TDC channels
		std::vector<TH1I*>	fHistTdcAll;	///< Histograms showing all peaks per TDC output channel
		std::vector<TH2I*>	fHistTdcAllVsHeight;	///< Histograms showing all peaks vs. their height per TDC output channel
		std::vector< std::vector<TH1I*> >	fHistTdcHits;	///< Histograms showing all peaks per TDC output channel per hit

	ClassDef(TRemiBSFileEventSource, 1);
};

#endif //TREMIBSFILEEVENTSOURCE_H
