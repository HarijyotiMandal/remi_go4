#ifndef SDELAY_W
#define SDELAY_W

#include <vector>

#include "ConfigFile.h"

#include "TString.h"
#include "TH1I.h"

#include "TGo4WinCond.h"

#include "TRemiUnpackProcPos.h"
#include "TRemiWaSParameter.h"
#include "TRemiXY.h"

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
		
		std::vector<TH2I*>	fXY_ctr;	///< Position with rad. cond
		std::vector<TH1I*>	fRad;	///< Radial accumulation
		std::vector<TH1I*>	fPattern;	///< Signal pattern
		
		std::vector<TGo4WinCond*> 	fcond_rad; ///< Radius condition for ion pos
		
};

#endif
