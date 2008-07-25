#ifndef __UserFunction__
#define __UserFunction__

#include "Bytes.h"
#include "Riostream.h"
#include <stdlib.h>
#include <string>
#include <fstream>
#include "string.h"
#include <vector>

#include "TH1.h"
#include "TH2.h"
#include "TGo4PolyCond.h"
#include "TGo4CondArray.h"
#include "TGo4WinCond.h"

#include "TGo4Analysis.h"
#include "TGo4EventProcessor.h"

//using namespace std;

class UserFunction {
	public:
	UserFunction();
	~UserFunction();
	
	TString InitHistograms(TString name="histograms"); 
	void SaveHistogram(TString filename, TString histname);
	TH1I* MakeH1I(const char* name, const char* title, Int_t nbinsx, Double_t xlow, Double_t xup, const char* folder);
	TH1F* MakeH1F(const char* name, const char* title, Int_t nbinsx, Double_t xlow, Double_t xup, const char* folder);
	TH1F* MakeH1F2(const char* name, const char* title, Int_t nbinsx, Double_t xlow, Double_t xup, TString folder="", TString savefile="histograms.dat");
	TH1F* MakeH1F3(const char* name, const char* title, Int_t nbinsx, Double_t xlow, Double_t xup, vector<TString> SavedHistograms, TString folder="");
	TH2I* MakeH2I(const char* name, const char* title, Int_t nbinsx, Double_t xlow, Double_t xup,
				                           Int_t nbinsy, Double_t ylow, Double_t yup, const char* folder);
	TH2F* MakeH2F(const char* name, const char* title, Int_t nbinsx, Double_t xlow, Double_t xup,
				                           Int_t nbinsy, Double_t ylow, Double_t yup, const char* folder);
	
	TGo4WinCond* MakeWinCond(const char* name, const char* title, Double_t left, Double_t right, const char* folder, const char* histo_name);

	TGo4PolyCond* MakePolyCond(const char* name, const char* title, Int_t points, Double_t* xvalues, Double_t* yvalues, const char* folder, const char* histo_name);

	TGo4CondArray* MakeWinCondArray(const char* name, Int_t elements, Double_t* lowvalues, Double_t* highvalues, const char* folder, const char* histo_name);

	TGo4CondArray* MakeIncWinCondArray(const char* name, Int_t elements, Double_t* values, const char* folder, const char* histo_name);

	TGo4CondArray* MakePolyCondArray(const char* name, Int_t elements, TCutG* cut, const char* folder, const char* histo_name);

	void RotateXY(Float_t xc, Float_t yc, Float_t angle,Float_t& x, Float_t& y);

        float AzimuthalAngle(Float_t x, Float_t y, Float_t xc, Float_t yc);
	
	void Swap(Int_t& x, Int_t& y);

	float Modulo(Float_t x, Float_t y);

	string Stripper(string inname);

	int CheckMakro(string filename);
	
	void ReconstructXYuv(Int_t tdc1, Int_t tdc2, Int_t tdc3, Int_t tdc4, 
			   Int_t tdcMCP, Float_t sum12_const, Float_t sum12width_fwhm, 
			   Float_t sum34_const, Float_t sum34width_fwhm, 
			   Int_t test_tdc_min, Int_t test_tdc_max, Int_t test_tdcMCP_min, 
			   Int_t test_tdcMCP_max, Float_t lscalex, Float_t lscaley, 
			   Float_t lshift, Float_t& lx, Float_t& ly);

	void ReconstructXYuw(Int_t tdc1, Int_t tdc2, Int_t tdc3, Int_t tdc4, 
			   Int_t tdcMCP, Float_t sum12_const, Float_t sum12width_fwhm, 
			   Float_t sum34_const, Float_t sum34width_fwhm, 
			   Int_t test_tdc_min, Int_t test_tdc_max, Int_t test_tdcMCP_min, 
			   Int_t test_tdcMCP_max, Float_t lscalex, Float_t lscaley, 
			   Float_t lshift, Float_t& lx, Float_t& ly);

	void ReconstructXYvw(Int_t tdc1, Int_t tdc2, Int_t tdc3, Int_t tdc4, 
			   Int_t tdcMCP, Float_t sum12_const, Float_t sum12width_fwhm, 
			   Float_t sum34_const, Float_t sum34width_fwhm, 
			   Int_t test_tdc_min, Int_t test_tdc_max, Int_t test_tdcMCP_min, 
			   Int_t test_tdcMCP_max, Float_t lscalex, Float_t lscaley, 
			   Float_t lshift, Float_t& lx, Float_t& ly);
	void GetXYwithUVWlayer(Float_t xuv, Float_t yuv, Float_t xuw, Float_t yuw,
			       Float_t xvw, Float_t yvw, Float_t& x, Float_t& y,
			       Float_t distancemax);


	private:

	TString MakeName(const char* name, const char* folder);

	};
#endif
