//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This is the main header for the ExtractMBS step
//----------------------------------------------------------------

#ifndef SEXTRACTMBSPROC_H
#define SEXTRACTMBSPROC_H

#include "TRemiGaussParameter.h"
#include "TRemiDelayParameter.h"
#include "TRemiIncludeFunctions.h"
#include "TRemiExtractEvent.h"

#include "ConfigFile.h"

#include "TGo4Condition.h"
#include "TGo4MbsEvent.h"
#include "TGo4EventProcessor.h"
#include "TGo4Picture.h"

#include "TGraph.h"
#include "TH1.h"
#include "TComplex.h"
#include "TVirtualFFT.h"
#include "TRandom3.h"

#include <vector>

/**
 * \brief Step processor for event extraction from MBS TDC and ADC raw data
 */

class TRemiFelPulseProc : public TGo4EventProcessor, public TRemiIncludeFunctions
{
	public :
		TRemiFelPulseProc();
		TRemiFelPulseProc(const char* name);
		~TRemiFelPulseProc();
		virtual Bool_t BuildEvent(TGo4EventElement* dest);
		/** This method checks if event class is suited for the source */
		virtual Bool_t CheckEventClass(TClass* ul);
		
	private :
		TGo4MbsEvent*	fInput;
		TRemiExtractEvent*	fOutput;
		
		TRemiGaussParameter*	fParaInput;
		TRemiGaussParameter*	fParaTimeFilter;
		TRemiDelayParameter*	fDelayParameter;
		TRandom3	fRandom;
		TVirtualFFT*	fFourier;
		TVirtualFFT*	fFourierBack;
		
		Int_t	mNumPoints;
		
		Int_t	mAcOrder; ///< Autocorrelation order
		
		std::vector<Double_t>	mFrequencyAxis;	///< Points in frequency domain
		std::vector<Double_t>	mTimeAxis;	///< Points in time domain
		std::vector<Double_t>	mSpectralIntensity;	///< Intensity as a function of frequency
		std::vector<TComplex>	mSpectralEfield;	///< (Complex) El. field as a function of frequency
		std::vector<TComplex>	mTemporalEfield;	///< (complex) El. field as a function of time
		std::vector<TComplex>	mDelayedTemporalEfield;	///< (complex) El. field as a function of time
		std::vector<Double_t>	mTimeFilter;	///< Gaussian time filter
		std::vector<Double_t>	mDelayedTimeFilter;	///< Gaussian time filter
		
		TGo4Picture*	fPicGraphs;	//< Picture for various graphs renewed for each event
		TGraph*	fGraphInput;
		TGraph*	fGraphInputCheck;
		TGraph* fGraphSpectralFieldReal;
		TGraph* fGraphSpectralFieldImaginary;
		TGraph* fGraphTemporalFieldReal;
		TGraph* fGraphTemporalFieldImaginary;
		TGraph*	fGraphTimeFilter;
		TGraph*	fGraphFinalTemporalIntensity;
		TGraph* fGraphFinalTemporalFieldReal;
		TGraph* fGraphFinalTemporalFieldImaginary;
		TGraph* fGraphFinalTemporalPhase;
		TGraph* fGraphFinalTemporalPhaseDiff;
		TGraph*	fGraphFinalSpectralIntensity;
		TGraph* fGraphFinalSpectralFieldReal;
		TGraph* fGraphFinalSpectralFieldImaginary;
		TGraph* fGraphFinalSpectralPhase;
		TH1F*	fHistSpectralIntensity;
		TH1F*	fHistTemporalIntensity;
		
		Int_t mTauMin;
		Int_t mTauMax;
		Double_t mTauHistMin;
		Double_t mTauHistMax;
		Double_t mTauSteps;
		
		TGraph*	fGraphAutocorr;
		TH1F*	fHistAutocorr;
		TH1F*	fHistAutocorrCalc;
		
		Double_t input_points_frequency_diff;
		Double_t input_points_frequency_center;
		
		Double_t input_points_time_diff;
		Double_t input_points_time_center;
		
		
	ClassDef( TRemiFelPulseProc, 1);
};

#endif
