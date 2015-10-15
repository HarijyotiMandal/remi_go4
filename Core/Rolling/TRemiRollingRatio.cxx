#include "TRemiRollingRatio.h"

#include "TMath.h"
#include "TGo4WinCond.h"
#include "../RootMod/TRemiRollingGraph.h"

#include "TRemiRollingParameter.h"


const TString TRemiRollingRatio::prefix_numer = "Ratio Numerator Condition: ";
const TString TRemiRollingRatio::prefix_denom = "Ratio Denominator Condition: ";
const TString TRemiRollingRatio::prefix_graph = "Rolling Ratio: ";

const TString TRemiRollingRatio::suffix_numer = "_numerator";
const TString TRemiRollingRatio::suffix_denom = "_denominator";
const TString TRemiRollingRatio::suffix_graph = "_rollingGraph";
const TString TRemiRollingRatio::suffix_param = "_parameters";



/**
 * \brief Default Constructor
 * \param name Name, used for the Conditions, the RollingGraph, and the Parameters with respective suffixes
 * \param sourceHist Source histogram for the Conditions, used to generate the titles of the Conditions and the RollingGraph with respective prefixes
 * \param plotError Switch for plotting error bars
 * \param type Select which property of the histogram to use for calculating the ratio according to eRollingType
 * \param folder Internal path in the object browser were to add the Conditions, the RollingGraph, and the Parameters
 * \param NumPoints Passed to the RollingGraph
 * \param UpdateInterval Passed to the RollingGraph
 */
TRemiRollingRatio::TRemiRollingRatio(TString name, TString sourceHist, Bool_t plotError, Int_t type, TString folder, Int_t NumPoints, Int_t UpdateInterval) :
TRemiIncludeFunctions(), mName(name), mSourceHist(sourceHist), mPlotError(plotError), mType(type)
{
	fParRolling = MakeParam<TRemiRollingParameter>(mName + suffix_param, folder);
	fParRolling->SetParameter("mSourceHist", mSourceHist);
	fParRolling->SetParameter("mPlotError", mPlotError);
	fParRolling->SetParameter("mType", mType);

	fConRatioNumerator   = MakeWinCon(mName + suffix_numer, prefix_numer + mSourceHist, mSourceHist, folder);
	fConRatioDenominator = MakeWinCon(mName + suffix_denom, prefix_denom + mSourceHist, mSourceHist, folder);
	fRollingGraph  = MakeRollingGraph(mName + suffix_graph, prefix_graph + mSourceHist, NumPoints, UpdateInterval, folder);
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
	if (! fParRolling->mUpdate)
		return;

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
		fRollingGraph->SetTitle(prefix_graph + newSourceHist);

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
	Int_t numerator   = GetValue(fConRatioNumerator);
	Int_t denominator = GetValue(fConRatioDenominator);

	counter++;
	if (true) {
		if ((numerator < 10000) && (denominator < 10000)) {
			return;
		}

//		if (counter <= 5000) {
//			return;
//		}

		if (counter >= 50000) {
			counter = 0;
			TH1* hist = TGo4Analysis::Instance()->GetHistogram(mSourceHist);
			hist->Reset();
			return;
		}
	}

	Float_t ratio;
	if (denominator != 0)
		ratio = (Float_t) numerator / denominator;
	else
		ratio = 0;

	Float_t error;
	mPlotError = fParRolling->mPlotError;
	if (mPlotError && (denominator != 0) && (numerator != 0))
		error = ratio * TMath::Sqrt(numerator + denominator);
	else
		error = 0;

	fRollingGraph->Fill(ratio, 0, error);
}


/**
 * \brief Read the value (as set by the type argument of the constructor) from the given condition
 */
Double_t TRemiRollingRatio::GetValue(TGo4WinCond * c)
{
	TH1* hist = TGo4Analysis::Instance()->GetHistogram(mSourceHist);

	mType = fParRolling->mType;
	switch (mType)
	{
	case kIntegral:
		return c->GetIntegral(hist);
	case kMean:
		return c->GetMean(hist);
	case kRMS:
		return c->GetRMS(hist);
	case kMax:
		return c->GetCMax(hist);
	default:
		return c->GetIntegral(hist);
	}
}



ClassImp(TRemiRollingRatio);

