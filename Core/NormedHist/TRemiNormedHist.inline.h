#ifndef TREMINORMEDHIST_INLINE_H
#define TREMINORMEDHIST_INLINE_H

#include "TRemiNormedHist.h"


template <class HistoType> const TString TRemiNormedHist<HistoType>::suffix_name_data = "_data";
template <class HistoType> const TString TRemiNormedHist<HistoType>::suffix_name_norm = "_norm";

template <class HistoType> const TString TRemiNormedHist<HistoType>::prefix_title_data = "Data for ";
template <class HistoType> const TString TRemiNormedHist<HistoType>::prefix_title_norm = "Norm for ";



template <class HistoType>
TRemiNormedHist<HistoType>::TRemiNormedHist (TString name, TString title, Int_t nbinsx, Double_t xlow, Double_t xup, Int_t nbinsy, Double_t ylow, Double_t yup, TString folder, TString xtitle, TString ytitle, TString ztitle)
{
	Init(name, title, nbinsx, xlow, xup, nbinsy, ylow, yup, folder, xtitle, ytitle, ztitle);
}


template <class HistoType>
TRemiNormedHist<HistoType>::TRemiNormedHist (TString name, TString title, TString configfilename, TString field_nbinsx, TString field_xlow, TString field_xup, TString field_nbinsy, TString field_ylow, TString field_yup, TString folder, TString xtitle, TString ytitle, TString ztitle)
: TRemiIncludeFunctions(configfilename)
{
	Int_t nbinsx  = ReadFromConfigFile<Int_t>(field_nbinsx, DEFAULT_NBINS);
	Double_t xlow = ReadFromConfigFile<Double_t>(field_xlow, DEFAULT_LOWER);
	Double_t xup  = ReadFromConfigFile<Double_t>(field_xup, DEFAULT_UPPER);
	Int_t nbinsy  = ReadFromConfigFile<Int_t>(field_nbinsy, DEFAULT_NBINS);
	Double_t ylow = ReadFromConfigFile<Double_t>(field_ylow, DEFAULT_LOWER);
	Double_t yup  = ReadFromConfigFile<Double_t>(field_yup, DEFAULT_UPPER);

	Init(name, title, nbinsx, xlow, xup, nbinsy, ylow, yup, folder, xtitle, ytitle, ztitle);
}


template <class HistoType>
void TRemiNormedHist<HistoType>::Init (TString name, TString title, Int_t nbinsx, Double_t xlow, Double_t xup, Int_t nbinsy, Double_t ylow, Double_t yup, TString folder, TString xtitle, TString ytitle, TString ztitle)
{
	mHisto      = TRemiIncludeFunctions::MakeH2<TH2D>      (name,                                        title, nbinsx, xlow, xup, nbinsy, ylow, yup, folder, xtitle, ytitle, ztitle);
	mHisto_data = TRemiIncludeFunctions::MakeH2<HistoType> (name + suffix_name_data, prefix_title_data + title, nbinsx, xlow, xup, nbinsy, ylow, yup, folder, xtitle, ytitle, ztitle);
	mHisto_norm = TRemiIncludeFunctions::MakeH2<HistoType> (name + suffix_name_norm, prefix_title_norm + title, nbinsx, xlow, xup, nbinsy, ylow, yup, folder, xtitle, ytitle, ztitle);

	mHisto->Sumw2();
	mHisto_data->Sumw2();
	mHisto_norm->Sumw2();
}


template <class HistoType>
TRemiNormedHist<HistoType>::~TRemiNormedHist()
{
}



template <class HistoType>
Int_t TRemiNormedHist<HistoType>::FillData (Double_t x, Double_t y, Bool_t update)
{
	Int_t res = mHisto_data->Fill(x, y);

	if (update) {
		Update(x, y);
	}

	return res;
}


template <class HistoType>
Int_t TRemiNormedHist<HistoType>::FillNorm (Double_t x, Double_t y, Bool_t update)
{
	Int_t res = mHisto_norm->Fill(x, y);

	if (update) {
		Update(x, y);
	}

	return res;
}


template <class HistoType>
Int_t TRemiNormedHist<HistoType>::FillData (Double_t x, Double_t y, Double_t w, Bool_t update)
{
	Int_t res = mHisto_data->Fill(x, y, w);

	if (update) {
		Update(x, y);
	}

	return res;
}


template <class HistoType>
Int_t TRemiNormedHist<HistoType>::FillNorm (Double_t x, Double_t y, Double_t w, Bool_t update)
{
	Int_t res = mHisto_norm->Fill(x, y, w);

	if (update) {
		Update(x, y);
	}

	return res;
}



template <class HistoType>
void TRemiNormedHist<HistoType>::Update (Double_t x, Double_t y)
{
	mBin = mHisto->FindBin(x, y);
	mContent_data = mHisto_data->GetBinContent(mBin);
	mContent_norm = mHisto_norm->GetBinContent(mBin);

	if ((mContent_data != 0) && (mContent_norm != 0)) {
		mContent = mContent_data / mContent_norm;
		mHisto->SetBinContent(mBin, mContent);

		mError2_data = mHisto_data->GetSumw2()->GetAt(mBin); // GetBinErrorSqUnchecked(bin);
		mError2_norm = mHisto_norm->GetSumw2()->GetAt(mBin); // GetBinErrorSqUnchecked(bin);

		mContent2_data = mContent_data  * mContent_data;
		mContent2_norm = mContent_norm  * mContent_norm;
		mContent4_norm = mContent2_norm * mContent2_norm;

		mError = (mError2_data * mContent2_norm + mError2_norm * mContent2_data) / mContent4_norm; //TODO: formula taken from ROOT hist divide(), needs to be checked!
		mHisto->GetSumw2()->SetAt(mError, mBin); // SetBinError(x, y, error);

		mEntries_data = mHisto_data->GetEntries();
		mEntries_norm = mHisto_norm->GetEntries();
		mEntries = mEntries_data / mEntries_norm;
		mHisto->SetEntries(mEntries); //TODO: does not update the stat box
	}
}


#endif

