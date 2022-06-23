#ifndef TREMIHITFINDEREXTREMAPARAMETER_H
#define TREMIHITFINDEREXTREMAPARAMETER_H

#include "TGo4Parameter.h"


class TRemiHitFinderExtremaParameter : public TGo4Parameter 
{	
	public:
		TRemiHitFinderExtremaParameter() : TGo4Parameter("TRemiHitFinderExtremaParameter") { Init(); }
		TRemiHitFinderExtremaParameter(const char* name) : TGo4Parameter(name) { Init(); }

		virtual ~TRemiHitFinderExtremaParameter() {}

		Double_t Threshold;
		Double_t Baseline;

	private:
		void Init()
		{
			Threshold = 2000.;
			Baseline = 0.;
		}

	ClassDef(TRemiHitFinderExtremaParameter, 1);
};

#endif //TREMIHITFINDEREXTREMAPARAMETER_H
