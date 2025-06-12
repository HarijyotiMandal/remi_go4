#ifndef GUARD_TREMI_HIT_FINDER_EXTREMA_PARAMETER_H
#define GUARD_TREMI_HIT_FINDER_EXTREMA_PARAMETER_H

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

#endif // GUARD_TREMI_HIT_FINDER_EXTREMA_PARAMETER_H
