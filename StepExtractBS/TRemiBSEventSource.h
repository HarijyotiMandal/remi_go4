#ifndef GUARD_TREMI_BSEVENT_SOURCE_H
#define GUARD_TREMI_BSEVENT_SOURCE_H

#include "../Core/TRemiIncludeFunctions.h"
#include "TGo4EventSource.h"

class TRemiExtractEvent;
class TGo4UserSourceParameter;
class TGo4Picture;
class TClass;
class TH1I;
class TH2I;
class TGraph;
class TRemiHitFinderExtremaParameter;


class TRemiBSEventSource : public TGo4EventSource, public TRemiIncludeFunctions
{
	public:
		TRemiBSEventSource();
		TRemiBSEventSource(const char* name, const char* args, Int_t port);
		TRemiBSEventSource(TGo4UserSourceParameter* par);

		virtual ~TRemiBSEventSource();

		virtual Bool_t CheckEventClass(TClass* cl);
		virtual Bool_t BuildEvent(TGo4EventElement* dest);

	protected:
		void InitGeneral();

		void ExtractHits(double* data);
		void ExtractTraces(std::vector<std::vector<short>> data);

		TRemiExtractEvent* 	fOutput;

		Bool_t mValidOutputEvent;

		Bool_t mDebug;
		Bool_t mHitFinderWatch;

		UInt_t 	mNumAdcChan;
		UInt_t 	mNumTdcChan;
		UInt_t 	mNumTdcHits;

		TString mChNameHits;
		std::vector<std::string> mChNamesTraces;

		TH1I*	fHistTdcChanHitCount;	///< Histogram showing a hit counter for all TDC channels
		std::vector<TH1I*>	fHistTdcAll;	///< Histograms showing all peaks per TDC output channel
		std::vector<TH2I*>	fHistTdcAllVsHeight;	///< Histograms showing all peaks vs. their height per TDC output channel
		std::vector< std::vector<TH1I*> >	fHistTdcHits;	///< Histograms showing all peaks per TDC output channel per hit

		std::vector<TGo4Picture*> fPicsHitFinder;
		std::vector<TGraph*> fGraphsTrace;
		std::vector<TGraph*> fGraphsHits;
		std::vector<TGraph*> fGraphsBaseline;
		std::vector<TGraph*> fGraphsThreshold;

		std::vector<TRemiHitFinderExtremaParameter*> fParaHitFinder_Extrema;

	ClassDef(TRemiBSEventSource, 1);
};

#endif // GUARD_TREMI_BSEVENT_SOURCE_H
