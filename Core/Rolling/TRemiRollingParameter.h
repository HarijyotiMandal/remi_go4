#ifndef TREMIROLLINGPARAMETER_H
#define TREMIROLLINGPARAMETER_H

#include "TGo4Parameter.h"

enum eRollingType {kIntegral, kMean, kRMS, kMax};


/**
 * \brief Parameter class controlling the rolling graphs
 */
class TRemiRollingParameter : public TGo4Parameter
{
	public:
		TRemiRollingParameter();
		TRemiRollingParameter(const char* name);
		virtual ~TRemiRollingParameter();

		void SetParameter(TString name, TString value);
		void SetParameter(TString name, Int_t value);

		TString mSourceHist; ///< Source histogram for the rolling graph
		Bool_t mPlotError; ///< Plot error bars mapped as {0: No, 1: Yes}
		Int_t mType; ///< Type of information mapped as {0: Integral, 1: Mean, 2: RMS, 3: Max}

//	private:


	ClassDef(TRemiRollingParameter, 1);
};

#endif

