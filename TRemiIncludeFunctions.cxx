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
TGo4WinCond* TRemiIncludeFunctions::MakeWinCon(TString name, TString title, Double_t left, Double_t right, TString histo_name, TString folder)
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
TGo4PolyCond* TRemiIncludeFunctions::MakePolyCon(TString name, TString title, Int_t points, Double_t* xvalues, Double_t* yvalues, TString histo_name, TString folder)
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
		AddCondition(polycond, folder);
	}
	polycond->SetHistogram(histo_name); // link with histogram
	return polycond;
}

/**
 * \brief Function to make standard window condition array with separated low and high values for each condition
 */
TGo4CondArray* TRemiIncludeFunctions::MakeWinConArray(TString name, Int_t elements, Double_t* lowvalues, Double_t* highvalues, TString histo_name, TString folder)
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
		if (folder.Length() != 0)
			TGo4Analysis::Instance()->AddAnalysisCondition(condarray, folder);
		else
			TGo4Analysis::Instance()->AddAnalysisCondition(condarray);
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
		if (folder.Length() != 0)
			TGo4Analysis::Instance()->AddAnalysisCondition(condarray, folder);
		else
			TGo4Analysis::Instance()->AddAnalysisCondition(condarray);
	}
	condarray->SetHistogram(histo_name); // link with histogram
	return condarray;
}

/**
 * \brief Function to make polygon condition array where all conditions are initialized with the same cut
 */
TGo4CondArray* TRemiIncludeFunctions::MakePolyConArray(TString name, Int_t elements, TCutG* cut, TString histo_name, TString folder)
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
		if (folder.Length() != 0)
			TGo4Analysis::Instance()->AddAnalysisCondition(condarray, folder);
		else
			TGo4Analysis::Instance()->AddAnalysisCondition(condarray);
	}
	condarray->SetHistogram(histo_name); // link with histogram
	return condarray;
}

/**
 * \brief Function to make a Go4Picture
 * \param name Internal name of the picture
 * \param title Internal description
 * \param folder Folder in the object tree
 * \param numY (optional) number of pads in y direction. Preset value is 1
 * \param numX (optional) number of pads in x direction. Preset value is 1
 */
TGo4Picture* TRemiIncludeFunctions::MakePicture(TString name, TString title, TString folder, Int_t numY, Int_t numX)
{
	TString fullname = MakeName(name, folder);
	TGo4Picture* picture = TGo4Analysis::Instance()->GetPicture(fullname);
	if (!picture)
	{
		picture = new TGo4Picture (name, title, numY, numX);
		if (folder.Length() != 0 )
			TGo4Analysis::Instance()->AddPicture(picture, folder);
		else
			TGo4Analysis::Instance()->AddPicture(picture);
	}
	return picture;
}

/**
 * \brief Adds a new histogram to a TGo4Picture with possibly existing histograms
 */
void TRemiIncludeFunctions::AddAnotherHistToPicture(TH1* hist, TGo4Picture* picture, Int_t posY, Int_t posX)
{
	if ( (picture != 0) && (hist != 0) )
	{
		Int_t numobj = picture->GetNumObjNames();
		if (numobj==1)
			picture->SetSuperimpose(true);
		Bool_t existing = kFALSE;
		for (Int_t i=0; i<numobj; i++)
			if (picture->Pic(posY, posX)->GetObjName(i) == hist->GetName() )
				existing = kTRUE;
		
		if ( existing == kFALSE )
			picture->Pic(posY, posX)->AddObject(hist);
	}
}

/**
 * \brief Adds a single histogram to a TGo4Picture
 *
 * If there already exists any object in the desired slot, no new histogram will be added.
 */
void TRemiIncludeFunctions::AddHistToPicture(TH1* hist, TGo4Picture* picture, Int_t posY, Int_t posX)
{
	if ( (picture != 0) && (picture->Pic(posY, posX)->GetObjName(0)==0) && (hist != 0) )
		picture->Pic(posY, posX)->AddObject(hist);
}

/**
 * \brief Adds a combination of histogram and condition to a Go4Picture
 *
 * If there already exists any object in the desired slot, nothing will be added.
 */
void TRemiIncludeFunctions::AddCondToPicture(TGo4Condition* cond, TGo4Picture* picture, Int_t posY, Int_t posX)
{
	if ( (picture != 0) && (picture->Pic(posY, posX)->GetObjName(0)==0) && (cond != 0) && (cond->GetLinkedHistogram() != 0) )
	{
		TH1* hist = TGo4Analysis::Instance()->GetHistogram(cond->GetLinkedHistogram());
		if (hist != 0)
		{
			picture->Pic(posY, posX)->AddObject(hist);
			picture->Pic(posY, posX)->AddSpecialObject(cond);
		}
	}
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
 * \brief Adds a condition to the object tree
 */
void TRemiIncludeFunctions::AddCondition(TGo4Condition* cond, TString folder)
{
	if (folder.Length() != 0)
		TGo4Analysis::Instance()->AddAnalysisCondition(cond, folder);
	else
		TGo4Analysis::Instance()->AddAnalysisCondition(cond);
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

