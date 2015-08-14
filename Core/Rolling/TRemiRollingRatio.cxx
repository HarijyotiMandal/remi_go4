#include "TRemiRollingRatio.h"

#include "TGo4WinCond.h"
#include "../RootMod/TRemiRollingGraph.h"

#include "TRemiRollingParameter.h"


const TString TRemiRollingRatio::prefix_numer = "Ratio Numerator Condition: ";
const TString TRemiRollingRatio::prefix_denom = "Ratio Denominator Condition: ";
const TString TRemiRollingRatio::prefix_ratio = "Rolling Ratio: ";

const TString TRemiRollingRatio::suffix_numer = "_numerator";
const TString TRemiRollingRatio::suffix_denom = "_denominator";
const TString TRemiRollingRatio::suffix_ratio = "_rollingGraph";



/**
 * \brief Default Constructor
 * \param name Name, used for the Conditions and the RollingGraph with respective suffixes
 * \param sourceHist Source histogram for the Conditions, used to generate the titles of the Conditions and the RollingGraph with respective prefixes
 * \param folder Internal path in the object browser were to add the Conditions and the RollingGraph, used as Parameter name
 * \param NumPoints Passed to the RollingGraph
 * \param UpdateInterval Passed to the RollingGraph
 */
TRemiRollingRatio::TRemiRollingRatio(TString name, TString sourceHist, TString folder, Int_t NumPoints, Int_t UpdateInterval) : TRemiIncludeFunctions(),
mName(name), mSourceHist(sourceHist)
{
	fParRolling = MakeParam<TRemiRollingParameter>(folder);
	fConRatioNumerator   = MakeWinCon(name + suffix_numer, prefix_numer + sourceHist, sourceHist, folder);
	fConRatioDenominator = MakeWinCon(name + suffix_denom, prefix_denom + sourceHist, sourceHist, folder);
	fRollingGraph  = MakeRollingGraph(name + suffix_ratio, prefix_ratio + sourceHist, NumPoints, UpdateInterval, folder);
}


/**
 * \brief Destructor
 */
TRemiRollingRatio::~TRemiRollingRatio()
{
}


/**
 * \brief Call update for the sourceHist and the graph
 */
void TRemiRollingRatio::Update()
{
	UpdateSourceHist();
	UpdateGraph();
}


/**
 * \brief Update the sourceHist
 */
void TRemiRollingRatio::UpdateSourceHist()
{
	TString newSourceHist = fParRolling->mSourceHist;

	if (!IsLinkedTo(newSourceHist))
	{
		fConRatioNumerator->SetHistogram(newSourceHist);
		fConRatioNumerator->ResetCounts();
		fConRatioNumerator->SetTitle(prefix_numer + newSourceHist);

		fConRatioDenominator->SetHistogram(newSourceHist);
		fConRatioDenominator->ResetCounts();
		fConRatioDenominator->SetTitle(prefix_denom + newSourceHist);

		fRollingGraph->Clear();
		fRollingGraph->SetTitle(prefix_ratio + newSourceHist);

		mSourceHist = newSourceHist;
	}
}


/**
 * \brief Test whether numerator and denominator conditions are linked to hist
 */
Bool_t TRemiRollingRatio::IsLinkedTo(TString hist)
{
	if (hist.Length() == 0)
		return kFALSE;

	TString linkedHistNumer = fConRatioNumerator->GetLinkedHistogram();
	TString linkedHistDenom = fConRatioDenominator->GetLinkedHistogram();
	return ((hist == linkedHistNumer) && (hist == linkedHistDenom));
}


/**
 * \brief Update the graph
 */
void TRemiRollingRatio::UpdateGraph()
{
	TH1* hist = TGo4Analysis::Instance()->GetHistogram(mSourceHist);

	Int_t numerator   = fConRatioNumerator->GetIntegral(hist);
	Int_t denominator = fConRatioDenominator->GetIntegral(hist);

	Float_t ratio;
	if (denominator != 0)
		ratio = (Float_t) numerator / denominator;
	else
		ratio = 0;

	fRollingGraph->Fill(ratio, 0, 0);
}



ClassImp(TRemiRollingRatio);

