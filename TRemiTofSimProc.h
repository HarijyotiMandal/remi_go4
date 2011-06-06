//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This is the main header for the ExtractMBS step
//----------------------------------------------------------------

#ifndef SEXTRACTMBSPROC_H
#define SEXTRACTMBSPROC_H

#include "TRemiIonParameter.h"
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
#include "TFFTComplex.h"
#include "TVirtualFFT.h"
#include "TRandom3.h"

#include <vector>

/**
 * \brief Step processor for event extraction from MBS TDC and ADC raw data
 */

class TRemiTofSimProc : public TGo4EventProcessor, public TRemiIncludeFunctions
{
	public :
		TRemiTofSimProc();
		TRemiTofSimProc(const char* name);
		~TRemiTofSimProc();
		virtual Bool_t BuildEvent(TGo4EventElement* dest);
		/** This method checks if event class is suited for the source */
		virtual Bool_t CheckEventClass(TClass* ul);
		
	private :
		TGo4MbsEvent*	fInput;
		TRemiExtractEvent*	fOutput;
		
		TRandom3	fRandom;
		
		Int_t	mNumPoints;
		
		
		
	ClassDef( TRemiTofSimProc, 1);
};

#endif
