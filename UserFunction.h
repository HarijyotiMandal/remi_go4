#ifndef __UserFunction__
#define __UserFunction__

#include "Bytes.h"
#include "Riostream.h"
#include <stdlib.h>
#include <string>
#include <fstream>
#include "string.h"

//using namespace std;

class UserFunction {
	public:
	UserFunction();
	~UserFunction();
	void RotateXY(Int_t xc, Int_t yc, Float_t angle,Float_t& x, Float_t& y);

        float AzimuthalAngle(Float_t x, Float_t y, Float_t xc, Float_t yc);
	
	void Swap(Int_t& x, Int_t& y);

	float Modulo(Float_t x, Float_t y);

	string Stripper(string inname);

	int CheckMakro(string filename);
	
	void ReconstructXYuv(Int_t tdc1, Int_t tdc2, Int_t tdc3, Int_t tdc4, 
			   Int_t tdcMCP, Int_t sum12_const, Float_t sum12width_fwhm, 
			   Int_t sum34_const, Float_t sum34width_fwhm, 
			   Int_t test_tdc_min, Int_t test_tdc_max, Int_t test_tdcMCP_min, 
			   Int_t test_tdcMCP_max, Float_t lscalex, Float_t lscaley, 
			   Float_t lshift, Float_t& lx, Float_t& ly);

	void ReconstructXYuw(Int_t tdc1, Int_t tdc2, Int_t tdc3, Int_t tdc4, 
			   Int_t tdcMCP, Int_t sum12_const, Float_t sum12width_fwhm, 
			   Int_t sum34_const, Float_t sum34width_fwhm, 
			   Int_t test_tdc_min, Int_t test_tdc_max, Int_t test_tdcMCP_min, 
			   Int_t test_tdcMCP_max, Float_t lscalex, Float_t lscaley, 
			   Float_t lshift, Float_t& lx, Float_t& ly);

	void ReconstructXYvw(Int_t tdc1, Int_t tdc2, Int_t tdc3, Int_t tdc4, 
			   Int_t tdcMCP, Int_t sum12_const, Float_t sum12width_fwhm, 
			   Int_t sum34_const, Float_t sum34width_fwhm, 
			   Int_t test_tdc_min, Int_t test_tdc_max, Int_t test_tdcMCP_min, 
			   Int_t test_tdcMCP_max, Float_t lscalex, Float_t lscaley, 
			   Float_t lshift, Float_t& lx, Float_t& ly);
	void GetXYwithUVWlayer(Float_t xuv, Float_t yuv, Float_t xuw, Float_t yuw,
			       Float_t xvw, Float_t yvw, Float_t& x, Float_t& y,
			       Float_t distancemax);


	private:

	};
#endif
