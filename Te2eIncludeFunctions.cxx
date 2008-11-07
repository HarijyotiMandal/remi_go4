#include "TMath.h"
#include "Te2eIncludeFunctions.h"

#include "TH1.h"
#include "TH2.h"
#include "TCutG.h"
#include "TGo4PolyCond.h"
#include "TGo4Parameter.h"
#include "TGo4Analysis.h"


Te2eIncludeFunctions::Te2eIncludeFunctions()
	{
	}

Te2eIncludeFunctions::~Te2eIncludeFunctions()
	{
		cout << "deleting Te2eIncludeFunctions Member" << endl;
	}

/**
 * \brief Function to make 1-dimensional integer histograms
 * \deprecated use MakeH1() instead
 */
TH1I* Te2eIncludeFunctions::MakeH1I( TString name, TString title, Int_t nbinsx, Double_t xlow, Double_t xup, TString folder)
{
	TString fullname = MakeName(name, folder);
	TH1I* histo = dynamic_cast<TH1I*> (TGo4Analysis::Instance()->GetHistogram(fullname));
	if (histo) 
		return histo;
	if (title.Length() != 0) 
		histo = new TH1I(name, title, nbinsx, xlow, xup);
	else 
		histo = new TH1I(name, TString(name) + " histogram", nbinsx, xlow, xup);
	TGo4Analysis::Instance()->AddHistogram(histo, folder);
	return histo;
}


/**
 * \brief Function to make 1-dimensional float histograms
 * \deprecated use MakeH1() instead
 */
TH1F* Te2eIncludeFunctions::MakeH1F(TString name, TString title, Int_t nbinsx, Double_t xlow, Double_t xup, TString folder)
{
	TString fullname = MakeName(name, folder);
	TH1F* histo = dynamic_cast<TH1F*> (TGo4Analysis::Instance()->GetHistogram(fullname));
	if (histo) 
		return histo;
	if (title.Length() != 0) 
		histo = new TH1F(name, title, nbinsx, xlow, xup);
	else 
		histo = new TH1F(name, TString(name) + " histogram", nbinsx, xlow, xup);
	TGo4Analysis::Instance()->AddHistogram(histo, folder);
	return histo;
}

/**
 * \brief Function to make 2-dimensional integer histograms
 * \deprecated use MakeH2() instead
 */
TH2I* Te2eIncludeFunctions::MakeH2I(TString name, TString title, Int_t nbinsx,Double_t xlow,Double_t xup,
		Int_t nbinsy,Double_t ylow,Double_t yup, TString folder)
{ 
	TString fullname = MakeName(name, folder);
	TH2I* histo = dynamic_cast<TH2I*> (TGo4Analysis::Instance()->GetHistogram(fullname));
	if (histo) 
		return histo;
	if (title.Length() != 0) 
		histo = new TH2I(name, title, nbinsx, xlow, xup, nbinsy, ylow, yup);
	else 
		histo = new TH2I(name, TString(name) + " histogram", nbinsx, xlow, xup, nbinsy, ylow, yup);
	TGo4Analysis::Instance()->AddHistogram(histo, folder);
	return histo;
}

/**
 * \brief Function to make 2-dimensional float histograms
 * \deprecated use MakeH2() instead
 */
TH2F* Te2eIncludeFunctions::MakeH2F(TString name, TString title, Int_t nbinsx,Double_t xlow,Double_t xup,
			    Int_t nbinsy,Double_t ylow,Double_t yup, TString folder)
{ 
	TString fullname = MakeName(name, folder);
	TH2F* histo = dynamic_cast<TH2F*> (TGo4Analysis::Instance()->GetHistogram(fullname));
	if (histo) 
		return histo;
	if (title.Length() != 0) 
		histo = new TH2F(name, title, nbinsx, xlow, xup, nbinsy, ylow, yup);
	else 
		histo = new TH2F(name, TString(name) + " histogram", nbinsx, xlow, xup, nbinsy, ylow, yup);
	TGo4Analysis::Instance()->AddHistogram(histo, folder);
	return histo;
}

/**
 * \brief Function to make Window conditions
 */
TGo4WinCond* Te2eIncludeFunctions::MakeWinCond(TString name, TString title, Double_t left, Double_t right, TString histo_name, TString folder) 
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
TGo4PolyCond* Te2eIncludeFunctions::MakePolyCond(TString name, TString title, Int_t points, Double_t* xvalues, Double_t* yvalues, TString histo_name, TString folder)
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
TGo4CondArray* Te2eIncludeFunctions::MakeWinCondArray(TString name, Int_t elements, Double_t* lowvalues, Double_t* highvalues, TString histo_name, TString folder)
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
TGo4CondArray* Te2eIncludeFunctions::MakeIncWinCondArray(TString name, Int_t elements, Double_t* values, TString histo_name, TString folder)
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
TGo4CondArray* Te2eIncludeFunctions::MakePolyCondArray(TString name, Int_t elements, TCutG* cut, TString histo_name, TString folder)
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
void Te2eIncludeFunctions::AddHistogram(TH1* histo, TString folder, TString xtitle, TString ytitle, TString ztitle)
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
 * \brief Rotates a 2-dim vector by angle
 * \todo This still has to be implemented in the Te2eXY and Te2eXYZ classes as member functions. 
 * \deprecated On the long rung, can be removed here completely
 */
void Te2eIncludeFunctions::RotateXY(Float_t fXc, Float_t fYc, Float_t angle,Float_t& x, Float_t& y)
{
	Float_t fAngle= (Float_t)angle * 3.1415926/180.0;
	Float_t temp=x;
	x=cos(fAngle)*(temp-fXc) - sin(fAngle)*(y-fYc) + fXc;
	y=sin(fAngle)*(temp-fXc) + cos(fAngle)*(y-fYc) + fYc;
}
	
/**
 * \brief Gives the azimuthal angle of a 2-dim vector
 * 
 * Angle will be in radians and in the range between 0 and 2 Pi
 * \todo On the long run this function should be removed here
 * \deprecated The in-built angles of the Te2eXY and Te2ePxyz classes should be used
 */
float Te2eIncludeFunctions::AzimuthalAngle(Float_t x, Float_t y, Float_t xc, Float_t yc)
{
	Float_t fX=x-xc;
	Float_t fY=y-yc;
	Float_t fAngle;
	if(fX == 0) fX=0.001;
	if(fY == 0) fY=0.001;
	fAngle = atan(fY/fX);
	if (fX < 0) fAngle=fAngle+3.1414927;
	if(fAngle < 0) return fAngle+2*3.1415927;
	else return fAngle;
}
	
/**
 * \brief Creates a full name from a object name and a folder
 */
TString Te2eIncludeFunctions::MakeName(TString name, TString folder)
{
	TString fullname;
	if (folder.Length() != 0) 
	{
		fullname=folder;
		fullname+="/";
	}
	return (fullname+name);
}

