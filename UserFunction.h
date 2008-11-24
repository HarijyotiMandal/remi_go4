#ifndef __UserFunction__
#define __UserFunction__

#include <string>
#include "TString.h"

#include "TRemiIncludeFunctions.h"

//using namespace std;

/**
 * \brief Old class to provide some functions for the analysis
 * \deprecated Many tasks can be done with simplly using TRemiIncludeFunctions as a base class. The reconstruct functions should move into a newly founded class for the Ren reconstruction
 */
class UserFunction : public TRemiIncludeFunctions
{
	public:
		UserFunction();
		~UserFunction();
	
		
		void Swap(Int_t& x, Int_t& y);
	
		float Modulo(Float_t x, Float_t y);
	
		string Stripper(string inname);
	
		int CheckMakro(TString filename);
		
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

	};
#endif
