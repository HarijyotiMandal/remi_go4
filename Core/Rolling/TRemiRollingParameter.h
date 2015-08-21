#ifndef TREMIROLLINGPARAMETER_H
#define TREMIROLLINGPARAMETER_H

#include "TGo4Parameter.h"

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

		TString mSourceHist; ///< Source histogram for the rolling ratio graph

//	private:


	ClassDef(TRemiRollingParameter, 1);
};

#endif

