#ifndef __UserFunction__
#define __UserFunction__

#include "Bytes.h"
#include "TH1.h"
#include "TH2.h"


#include "TGo4WinCond.h"
#include "TGo4Analysis.h"
#include "TGo4EventProcessor.h"


class UserFunction;
class TRemiAnlProc;
class TRemiAnlProc;

class UserFunction {
	public:
	UserFunction();
	virtual ~UserFunction();
	
	TH1I* MakeH1I(const char* name, const char* title, Int_t nbinsx, Double_t xlow, Double_t xup, const char* folder);
	TH1D* MakeH1D(const char* name, const char* title, Int_t nbinsx, Double_t xlow, Double_t xup, const char* folder);
	TH2I* MakeH2I(const char* name, const char* title, Int_t nbinsx,Double_t xlow,Double_t xup,
				    Int_t nbinsy,Double_t ylow,Double_t yup, const char* folder);
	TH2D* MakeH2D(const char* name, const char* title, Int_t nbinsx,Double_t xlow,Double_t xup,
				    Int_t nbinsy,Double_t ylow,Double_t yup, const char* folder);
	
	TGo4WinCond* MakeWinCond(const char* name, const char* title, Double_t left, Double_t right, const char* folder);


	void RotateXY(Double_t xc, Double_t yc, Double_t angle,Double_t& x, Double_t& y);
	void cart2pol(Double_t x, Double_t y, Double_t& r, Double_t& phi);
	void cart2sphere(Double_t x, Double_t y, Double_t z, Double_t& r, Double_t& theta, Double_t& phi);
	
	Bool_t Combinadic(Int_t n, Int_t k, Int_t i, Int_t* combi);
	Int_t BinCoeff(Int_t n, Int_t k);


	private:

	ClassDef(UserFunction,1);
};

#endif
