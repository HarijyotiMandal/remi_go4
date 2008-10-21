#ifndef __IncludeFunction__
#define __IncludeFunction__

#include "Riostream.h"
#include "TString.h"
#include "TMath.h"
#include "TH1.h"
#include "TH2.h"

#include "TGo4PolyCond.h"
#include "TGo4CondArray.h"
#include "TGo4WinCond.h"
#include "TGo4Parameter.h"

#include "TGo4Analysis.h"



//using namespace std;

/**
 * \brief Provides a set of useful functions for the analysis. 
 * 
 * Should be extended by other classes to use the functions
 * For use as a initialised object use UserFunction
 */
class Te2eIncludeFunctions 
{
	public:
		Te2eIncludeFunctions();
		~Te2eIncludeFunctions();
	
		TH1I* MakeH1I(TString name, TString title, Int_t nbinsx, Double_t xlow, Double_t xup, TString folder = "");
		TH1F* MakeH1F(TString name, TString title, Int_t nbinsx, Double_t xlow, Double_t xup, TString folder = "");
		TH2I* MakeH2I(TString name, TString title, Int_t nbinsx, Double_t xlow, Double_t xup,
											Int_t nbinsy, Double_t ylow, Double_t yup, TString folder = "");
		TH2F* MakeH2F(TString name, TString title, Int_t nbinsx, Double_t xlow, Double_t xup,
											Int_t nbinsy, Double_t ylow, Double_t yup, TString folder = "");
		
		TGo4WinCond* MakeWinCond(TString name, TString title, Double_t left, Double_t right, TString histo_name, TString folder = "");
	
		TGo4PolyCond* MakePolyCond(TString name, TString title, Int_t points, Double_t* xvalues, Double_t* yvalues, TString histo_name, TString folder = "");
	
		TGo4CondArray* MakeWinCondArray(TString name, Int_t elements, Double_t* lowvalues, Double_t* highvalues, TString histo_name, TString folder = "");
	
		TGo4CondArray* MakeIncWinCondArray(TString name, Int_t elements, Double_t* values, TString histo_name, TString folder = "");
	
		TGo4CondArray* MakePolyCondArray(TString name, Int_t elements, TCutG* cut, TString histo_name, TString folder = "");
		
		void RotateXY(Float_t xc, Float_t yc, Float_t angle,Float_t& x, Float_t& y);
	
		float AzimuthalAngle(Float_t x, Float_t y, Float_t xc, Float_t yc);
	
		/**
		 * \brief Function to make general one-dimensional histograms
		 * 
		 * This has to be implemented inline , because it is a template function.
		 */
		template <class HistoType>
				HistoType* MakeH1 (TString name, TString title, Int_t nbinsx, Double_t xlow, Double_t xup, TString folder = "", TString xtitle = "")
		{
			TString fullname = MakeName(name, folder);
			HistoType* histo = dynamic_cast<HistoType*> (TGo4Analysis::Instance()->GetHistogram(fullname));
			if (histo) 
				return histo;
			if (title.Length() != 0) 
				histo = new HistoType(name, title, nbinsx, xlow, xup);
			else 
				histo = new HistoType(name, TString(name) + " histogram", nbinsx, xlow, xup);
			if (xtitle.Length() != 0)
				histo->GetXAxis()->SetTitle(xtitle);
			TGo4Analysis::Instance()->AddHistogram(histo, folder);
			return histo;
		}
		
		/**
		 * \brief Function to make one-dimensional histograms with sinosodial binning
		 * 
		 * The range of the histogram is expected to be in degrees
		 * 
		 * This has to be implemented inline , because it is a template function.
		 */
		template <class HistoType>
				HistoType* MakeSinusodialH1 (TString name, TString title, Int_t nbinsx, Double_t xlow, Double_t xup, TString folder = "", TString xtitle = "")
		{
			TString fullname = MakeName(name, folder);
			HistoType* histo = dynamic_cast<HistoType*> (TGo4Analysis::Instance()->GetHistogram(fullname));
			if (histo) 
				return histo;
			Double_t borders[nbinsx+1];
			for (Int_t i=0; i<nbinsx; i++)
				borders[i] = xlow + TMath::Sin(TMath::DegToRad() * i * (xup - xlow)/nbinsx) * (xup - xlow);
			borders[nbinsx] = xup;
			if (title.Length() != 0) 
				histo = new HistoType(name, title, nbinsx, xlow, xup);
			else 
				histo = new HistoType(name, TString(name) + " histogram", nbinsx, xlow, xup);
			if (xtitle.Length() != 0)
				histo->GetXAxis()->SetTitle(xtitle);
			TGo4Analysis::Instance()->AddHistogram(histo, folder);
			return histo;
		}
		
		/**
		 * \brief Function to make general two-dimensional histograms
		 * 
		 * This has to be implemented inline , because it is a template function.
		 */
		template <class HistoType>
				HistoType* MakeH2 (TString name, TString title, Int_t nbinsx, Double_t xlow, Double_t xup, Int_t nbinsy, Double_t ylow, Double_t yup, TString folder = "", TString xtitle = "", TString ytitle = "")
		{
			TString fullname = MakeName(name, folder);
			HistoType* histo = dynamic_cast<HistoType*> (TGo4Analysis::Instance()->GetHistogram(fullname));
			if (histo) 
				return histo;
			if (title.Length() != 0) 
				histo = new HistoType (name, title, nbinsx, xlow, xup, nbinsy, ylow, yup);
			else 
				histo = new HistoType (name, TString(name) + " histogram", nbinsx, xlow, xup, nbinsy, ylow, yup);
			if (xtitle.Length() != 0)
				histo->GetXAxis()->SetTitle(xtitle);
			if (ytitle.Length() != 0)
				histo->GetYAxis()->SetTitle(xtitle);
			TGo4Analysis::Instance()->AddHistogram(histo, folder);
			return histo;
		}
		
		/**
		* \brief Function to make parameter
		* 
		* This has to be implemented inline , because it is a template function.
		*/
		template <class ParameterType> 
				ParameterType* MakeParameter(TString name, TString folder = "")
		{
			TString fullname= MakeName(name, folder);
			ParameterType* parameter = dynamic_cast<ParameterType*> (TGo4Analysis::Instance()->GetParameter(fullname));
			if (!parameter)
			{
				parameter = new ParameterType(name);
				if (folder.Length()!=0)
					TGo4Analysis::Instance()->AddParameter(parameter, folder);
				else
					TGo4Analysis::Instance()->AddParameter(parameter);
			}
			return parameter;
		}
	
	protected:
		TString MakeName(TString name, TString folder = "");

	};
	
	

#endif
