#include "TRemiRollingRatio.h"

#include "TGo4WinCond.h"
#include "../RootMod/TRemiRollingGraph.h"

#include "TRemiRollingParameter.h"



/**
 * \brief Default constructor, not to be used
 */
TRemiRollingRatio::TRemiRollingRatio() : TRemiIncludeFunctions()
{
}


/**
 * \brief Constructor with name, sourceHist, and folder
 */
TRemiRollingRatio::TRemiRollingRatio(TString name, TString sourceHist, TString folder) : TRemiIncludeFunctions()
{
	fParRolling = MakeParam<TRemiRollingParameter>(folder);

	mName = name;
	mSourceHist = sourceHist;

	prefix_numer = "Ratio Numerator Condition: ";
	prefix_denom = "Ratio Denominator Condition: ";
	prefix_ratio = "Rolling Ratio: ";

	fConRatioNumerator   = MakeWinCon(name + "_numerator",    prefix_numer + sourceHist, sourceHist, folder);
	fConRatioDenominator = MakeWinCon(name + "_denominator",  prefix_denom + sourceHist, sourceHist, folder);
	fRollingGraph =  MakeRollingGraph(name + "_rollingGraph", prefix_ratio + sourceHist, 10000, 10,  folder);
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

