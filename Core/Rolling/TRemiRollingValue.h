#ifndef GUARD_TREMI_ROLLING_VALUE_H
#define GUARD_TREMI_ROLLING_VALUE_H

#include "../TRemiIncludeFunctions.h"
#include "TRemiRollingParameter.h"

class TH1;
class TGo4WinCond;
class TRemiRollingGraph;


/**
 * \brief RollingGraph of the the information given by type under a condition on a histogramm
 */
class TRemiRollingValue : protected TRemiIncludeFunctions
{
	public:
		TRemiRollingValue(TString name="ValueExample", TString sourceHist="",
			Bool_t plotError=kFALSE, Int_t type=kIntegral, TString folder="Rolling",
			Int_t NumPoints=10000, Int_t UpdateInterval=10);
		virtual ~TRemiRollingValue();

		void Update();


	protected:
		static const TString prefix_condi, prefix_graph;
		static const TString suffix_condi, suffix_graph, suffix_param;

		void UpdateGraph();
		void UpdateSourceHist();
		Bool_t IsLinkedTo(TString sourceHist);
		Double_t GetValue(TGo4WinCond * c);

		TRemiRollingGraph * fRollingGraph;
		TGo4WinCond * fCondition;
		TH1 * fLinkedHist;

		TString mName;
		TString mSourceHist;
		Bool_t mPlotError;
		Int_t mType;

		TRemiRollingParameter * fParRolling;

		Int_t mCounter;


	ClassDef(TRemiRollingValue, 1);
};

#endif // GUARD_TREMI_ROLLING_VALUE_H
