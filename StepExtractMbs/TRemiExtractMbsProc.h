//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This is the main header for the ExtractMBS step
//----------------------------------------------------------------

#ifndef SEXTRACTMBSPROC_H
#define SEXTRACTMBSPROC_H

#define MBSCONFIG "cExtractMbs.conf"


#include "../Core/TRemiIncludeFunctions.h"
#include "../EventElement/TRemiExtractEvent.h"

#include "../Core/Extern/ConfigFile.h"

#include "TGo4Condition.h"
#include "TGo4MbsEvent.h"
#include "TGo4EventProcessor.h"

#include "TH1.h"

#include <vector>


/**
 * \brief Step processor for event extraction from MBS TDC and ADC raw data
 */

class TRemiExtractMbsProc : public TGo4EventProcessor, public TRemiIncludeFunctions
{
	public :
		TRemiExtractMbsProc();
		TRemiExtractMbsProc(const char* name);
		~TRemiExtractMbsProc();
		virtual Bool_t BuildEvent(TGo4EventElement* dest);
		/** This method checks if event class is suited for the source */
		virtual Bool_t CheckEventClass(TClass* ul);
		
	private :
		TGo4MbsEvent*	fInput;
		TRemiExtractEvent*	fOutput;
		
		TGo4MbsSubEvent* fSubevt;
		std::vector< std::vector<TH1I*> > fTDCraw; ///< TDC raw data histograms
		std::vector<TH1I*> fADCraw; ///< ADC raw data histograms
		TH1I*	fCounter; ///< Counts the occurence of the pulser

		TGo4WinCond*	fcon_tpulser;	///< Condition to set valid pulser time window

		Int_t mNumTdcChan; ///< No. of TDC channels
		Int_t mNumTdcHits; ///< No. of TDC hits
		Int_t mNumAdcChan; ///< No. of ADC channels

		Int_t mTdcGeoAddress;	///< GEO address of the TDC
		Int_t mAdcGeoAddress;	///< GEO address of the ADC

		Int_t	mTdcChanPulser;	///< No. of the TDC channel of the pulser

	ClassDef(TRemiExtractMbsProc, 1);
};

#endif
