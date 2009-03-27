#include "TMath.h"
#include "TRemiIncludeFunctions.h"

#include "TH1.h"
#include "TH2.h"
#include "TCutG.h"
#include "TGo4PolyCond.h"
#include "TGo4Parameter.h"
#include "TGo4Analysis.h"


TRemiIncludeFunctions::TRemiIncludeFunctions()
	{
	}

TRemiIncludeFunctions::~TRemiIncludeFunctions()
	{
		cout << "deleting TRemiIncludeFunctions Member" << endl;
	}

/**
 * \brief Function to make Window conditions
 */
TGo4WinCond* TRemiIncludeFunctions::MakeWinCond(TString name, TString title, Double_t left, Double_t right, TString histo_name, TString folder) 
{
	TString fullname = MakeName(name, folder);
	TGo4WinCond* wincond = dynamic_cast<TGo4WinCond*> (TGo4Analysis::Instance()->GetAnalysisCondition(fullname));
	if (wincond) 
		wincond->ResetCounts();
	else
	{
		if (title.Length() != 0) 
			wincond = new TGo4WinCond(name, title); 
		else 
		{ 
			TString stitle = name;
			stitle += " window condition";
			wincond = new TGo4WinCond(name, stitle);
		}
		wincond->SetValues(left, right);
		wincond->Enable();
		TGo4Analysis::Instance()->AddAnalysisCondition(wincond, folder);
	}
	wincond->SetHistogram(histo_name); // link with histogram
	return wincond;
}

/**
 * \brief Function to make Polygon condition				
 */
TGo4PolyCond* TRemiIncludeFunctions::MakePolyCond(TString name, TString title, Int_t points, Double_t* xvalues, Double_t* yvalues, TString histo_name, TString folder)
{
	TString fullname = MakeName(name, folder);
	TGo4PolyCond* polycond = dynamic_cast<TGo4PolyCond*> (TGo4Analysis::Instance()->GetAnalysisCondition(fullname));
	if (polycond) 
		polycond->ResetCounts();
	else
	{
		if (title.Length() != 0) 
			polycond = new TGo4PolyCond(name, title); 
		else 
		{ 
			TString stitle = name;
			stitle += " Polygon condition";
			polycond = new TGo4PolyCond(name, stitle);
		}
		polycond->SetValues(xvalues, yvalues, points);
		polycond->Enable();
		TGo4Analysis::Instance()->AddAnalysisCondition(polycond, folder);
	}
	polycond->SetHistogram(histo_name); // link with histogram
	return polycond;
}

/**
 * \brief Function to make standard window condition array with separated low and high values for each condition
 */
TGo4CondArray* TRemiIncludeFunctions::MakeWinCondArray(TString name, Int_t elements, Double_t* lowvalues, Double_t* highvalues, TString histo_name, TString folder)
{
	TString fullname = MakeName(name, folder);
	TGo4CondArray* condarray = dynamic_cast<TGo4CondArray*> (TGo4Analysis::Instance()->GetAnalysisCondition(fullname));
	if (condarray) 
		condarray->ResetCounts();
	else
	{
		condarray = new TGo4CondArray(name, elements, kWINDOW);
		condarray->SetValues(lowvalues[0], highvalues[elements-1]);
		for (Int_t i=0; i<elements; i++) 
			(condarray->At(i))->SetValues(lowvalues[i],highvalues[i]);
		condarray->Enable();
		TGo4Analysis::Instance()->AddAnalysisCondition(condarray, folder);
	}
	condarray->SetHistogram(histo_name); // link with histogram
  	return condarray;
}

/**
 * \brief Function to make incremental window condition array where the high value of cond. i is the low value of cond. i+1
 */
TGo4CondArray* TRemiIncludeFunctions::MakeIncWinCondArray(TString name, Int_t elements, Double_t* values, TString histo_name, TString folder)
{
	TString fullname = MakeName(name, folder);
	TGo4CondArray* condarray = dynamic_cast<TGo4CondArray*> (TGo4Analysis::Instance()->GetAnalysisCondition(fullname));
	if (condarray) 
		condarray->ResetCounts();
	else
	{
		condarray = new TGo4CondArray(name, elements, kWINDOW);
		condarray->SetValues(values[0], values[elements]);
		for (Int_t i=0; i<elements; i++) 
			(condarray->At(i))->SetValues(values[i],values[i+1]);
		condarray->Enable();
		TGo4Analysis::Instance()->AddAnalysisCondition(condarray, folder);
	}
	condarray->SetHistogram(histo_name); // link with histogram
	return condarray;
}

/**
 * \brief Function to make polygon condition array where all conditions are initialized with the same cut
 */
TGo4CondArray* TRemiIncludeFunctions::MakePolyCondArray(TString name, Int_t elements, TCutG* cut, TString histo_name, TString folder)
{
	TString fullname = MakeName(name, folder);
	TGo4CondArray* condarray = dynamic_cast<TGo4CondArray*> (TGo4Analysis::Instance()->GetAnalysisCondition(fullname));
	if (condarray) 
		condarray->ResetCounts();
	else
	{
		condarray = new TGo4CondArray(name, elements, kPOLYGON);
		condarray->SetValues(cut);
		condarray->Enable();
		TGo4Analysis::Instance()->AddAnalysisCondition(condarray, folder);
	}
	condarray->SetHistogram(histo_name); // link with histogram
	return condarray;
}

/**
 * \brief Adds a histogram to the object tree and sets axis titles if requested
 */
void TRemiIncludeFunctions::AddHistogram(TH1* histo, TString folder, TString xtitle, TString ytitle, TString ztitle)
{
	if (xtitle.Length() != 0)
		histo->SetXTitle(xtitle);
	if (ytitle.Length() != 0)
		histo->SetYTitle(ytitle);
	if (ztitle.Length() != 0)
		histo->SetZTitle(ztitle);
	if (folder.Length() != 0)
		TGo4Analysis::Instance()->AddHistogram(histo, folder);
	else
		TGo4Analysis::Instance()->AddHistogram(histo);
}

/**
 * \brief Creates a full name from a object name and a folder
 */
TString TRemiIncludeFunctions::MakeName(TString name, TString folder)
{
	TString fullname;
	if (folder.Length() != 0) 
	{
		fullname=folder;
		fullname+="/";
	}
	return (fullname+name);
}

