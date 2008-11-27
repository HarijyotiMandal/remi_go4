#ifndef SDELAY_H
#define SDELAY_H

#include <vector.h>

#include "ConfigFile.h"

#include "TString.h"
#include "TH1I.h"

#include "TRemiUnpackProcPos.h"
#include "TRemiHexAnodeParameter.h"
#include "TRemiUnpackProcHexAnodeHole.h"
#include "TRemiUnpackProcDuerr.h"
#include "TRemiUnpackProcRen.h"
#include "TRemiXY.h"

/**
 * \brief Extended class to get event information from single detector
 * 
 * Provides method for position calculation and inherits method for time-of-flight calculation from class TRemiUnpackProcTof
 */

class TRemiUnpackProcHexAnode : public TRemiUnpackProcPos
{
	public :
		TRemiUnpackProcHexAnode(); 
		TRemiUnpackProcHexAnode(ConfigFile* UnpackConf, TString particle);
		virtual ~TRemiUnpackProcHexAnode();
		void CalculatePosition();
		TRemiHexAnodeParameter* fParaPos; /**< User parameter for the position calculation */
		TRemiUnpackProcHexAnodeHole* fHole; /**< Object handling hole effects. Will only be initialised when mIsHole is true. */
		TRemiUnpackProcDuerr* fRecoDuerr; /**< Object handling reconstruction of events with the method of M. Duerr */
		TRemiUnpackProcRen* fRecoRen; /**< Object handling reconstruction of events with the methods of X. Ren */
	
	protected :
		TString mUlabel; /**< label for U layer in internal names */
		TString mVlabel; /**< label for V layer in internal names */
		TString mWlabel; /**< label for W layer in internal names */
};

#endif
