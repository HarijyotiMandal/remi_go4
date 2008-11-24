#ifndef SDELAY_H
#define SDELAY_H

#include "TString.h"
#include "TH1I.h"

#include "TRemiUnpackProcTof.h"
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

class TRemiUnpackProcHexAnode : public TRemiUnpackProcTof
{
	public :
		TRemiUnpackProcHexAnode(); 
		TRemiUnpackProcHexAnode(TString sname, TString lname, TString ulabel='U', TString vlabel='V', TString wlabel='W', Bool_t hole=kFALSE); 
		virtual ~TRemiUnpackProcHexAnode();
		void CalculatePosition();
		TRemiXY** GetPosition();
		Bool_t* GetFlag();
		TRemiHexAnodeParameter* fParaPos; /**< User parameter for the position calculation */
		TRemiUnpackProcHexAnodeHole* fHole; /**< Object handling hole effects. Will only be initialised when is_hole is true. */
		TRemiUnpackProcDuerr* fRecoDuerr; /**< Object handling reconstruction of events with the method of M. Duerr */
		TRemiUnpackProcRen* fRecoRen; /**< Object handling reconstruction of events with the methods of X. Ren */
	
	protected :
		void InitHexAnode();
		TRemiXY** fPos; /**< Object to store X and Y positions */
		Bool_t* Flag; /**< Flags if hit is considered 'good' */
		Bool_t is_hole; /**< HexAnode has hole or not */
		TString U_label; /**< label for U layer in internal names */
		TString V_label; /**< label for V layer in internal names */
		TString W_label; /**< label for W layer in internal names */
};

#endif
