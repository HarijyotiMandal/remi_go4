//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This is the main header for the ExtractMBS step
//----------------------------------------------------------------

#ifndef SEXTRACTMBSPROC_H
#define SEXTRACTMBSPROC_H

#include "TRemiGaussParameter.h"
#include "TRemiIncludeFunctions.h"
#include "TRemiExtractEvent.h"

#include "ConfigFile.h"

#include "TGo4Condition.h"
#include "TGo4MbsEvent.h"
#include "TGo4EventProcessor.h"

#include "TH1.h"
#include "TComplex.h"
#include "TFFTComplex.h"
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
		TRandom3	fRandom;
		TFFTComplex	fFourier;
		
		Int_t	mNumPoints;
		
		std::vector<Double_t>	mFrequencyAxis;	///< Points in frequency domain
		std::vector<Double_t>	mTimeAxis;	///< Points in time domain
		std::vector<Double_t>	mSpectralIntensity;	///< Intensity as a function of frequency
		std::vector<TComplex>	mSpectralEfield;	///< (Complex) El. field as a function of frequency
		std::vector<TComplex>	mTemporalEfield;	///< (complex) El. field as a function of time
		std::vector<Double_t>	mTimeFilter;	///< Gaussian time filter
		

	ClassDef( TRemiFelPulseProc, 1);
};

#endif
