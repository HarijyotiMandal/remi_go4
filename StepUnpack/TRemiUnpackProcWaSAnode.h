//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		Position-calculating class for Wedge-and-strip detectors
//----------------------------------------------------------------

#ifndef SDELAY_W
#define SDELAY_W

#include "TRemiUnpackProcPos.h"
#include "Parameters/TRemiWaSParameter.h"
#include "../Core/Point/TRemiXY.h"

#include "../Core/Extern/ConfigFile.h"

#include "TGo4WinCond.h"

#include "TString.h"
#include "TH1I.h"

#include <vector>

/**
 * \brief Extended class to get event information from single detector
 * 
 * Provides method for position calculation and inherits method for time-of-flight calculation from class TRemiUnpackProcTof
 */

class TRemiUnpackProcWaSAnode : public TRemiUnpackProcPos
{
	public :
		TRemiUnpackProcWaSAnode(); 
		TRemiUnpackProcWaSAnode(ConfigFile* UnpackConf, TString particle);
		virtual ~TRemiUnpackProcWaSAnode();
		void CalculatePosition();
		
	protected :
		
		void CrossTalkComp (Float_t &wedge, Float_t &strip, Float_t &meander);
		
		Int_t mAdcChanWe; ///< ADC-Channel for wedge electrode
		Int_t mAdcChanSt; ///< ADC-Channel for strip electrode
		Int_t mAdcChanMe; ///< ADC-Channel for meander electrode
		
		TRemiWaSParameter* fParaPos; /**< User parameter for the position calculation */
		
		std::vector<TH1I*>	fXr;	///< X coordinate spectrum
		std::vector<TH1I*>	fYr;	///< Y coordinate spectrum
		
		std::vector<TH1I*>	fPattern;	///< Signal pattern 

};

#endif
