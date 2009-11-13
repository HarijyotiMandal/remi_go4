//
// C++ Interface: TRemiUnpackProcTac
//
// Description: 
//
//
// Author: Arne Senftleben <arne.senftleben@mpi-hd.mpg.de>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//
#ifndef TREMIUNPACKPROCTAC_H
#define TREMIUNPACKPROCTAC_H

#include "TRemiTacParameter.h"
#include "TRemiExtracted.h"
#include "TRemiIncludeFunctions.h"

#include "ConfigFile.h"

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
		
		void SetInput (TRemiExtracted *Input);
		
		Double_t	GetTofWithTac(Double_t reference, Double_t compare=0.);
				
	protected:
		TRemiExtracted*	fRawData;	///< Raw Data object
		
		TH2I*	fTof_TAC;	///< Showing Time-of-flight versus TAC
		
		TRemiTacParameter*	fParaTac; ///< Parameter for TAC
		
		Int_t	mAdcChanTac;	///< No. of the ADC channel which contains the TAC output
		Double_t	mTacRange;	///< Range of the TAC values
		
		TString	mShortName;	///< Short internal name of the particle
		TString	mLongName;	///< Long internal name of the particle
	
	ClassDef(TRemiUnpackProcTac, 1);
};

#endif
