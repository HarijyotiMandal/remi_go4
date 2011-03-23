//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This enables time-of-flight measurement with an additional time-to-amplitude converter
//----------------------------------------------------------------

#ifndef TREMIUNPACKPROCTAC_H
#define TREMIUNPACKPROCTAC_H

#include "../EventElement/TRemiExtractEvent.h"
#include "Parameters/TRemiTacParameter.h"
#include "../Core/TRemiIncludeFunctions.h"

#include "../Core/Extern/ConfigFile.h"

#include "TH2.h"
#include "TString.h"

/**
 * \brief Brief class handling the calculation of a Time-of-flight with the help of a TAC and ADC
 */
class TRemiUnpackProcTac : public TRemiIncludeFunctions
{
	public:
		TRemiUnpackProcTac();
		TRemiUnpackProcTac(ConfigFile* UnpackConf, TString particle, Long_t hit=1);
	
		~TRemiUnpackProcTac();
		
		void SetInput (TRemiExtractEvent *Input);
		
		Double_t	GetTofWithTac(Double_t reference, Double_t compare=0.);
				
	protected:
		TRemiExtractEvent*	fRawData;	///< Raw Data object
		
		TH2I*	fTof_TAC;	///< Showing Time-of-flight versus TAC
		
		TRemiTacParameter*	fParaTac; ///< Parameter for TAC
		
		Int_t	mAdcChanTac;	///< No. of the ADC channel which contains the TAC output
		Double_t	mTacRange;	///< Range of the TAC values
		
		TString	mShortName;	///< Short internal name of the particle
		TString	mLongName;	///< Long internal name of the particle
	
	ClassDef(TRemiUnpackProcTac, 1);
};

#endif
