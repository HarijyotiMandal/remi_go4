#ifndef SDELAY_H
#define SDELAY_H

#include "TString.h"
#include "TH1I.h"

#include "Te2eUnpackTof.h"
#include "Te2eDelaylineParameter.h"
#include "Te2eUnpackDelaylineHole.h"
#include "Te2eUnpackDuerr.h"
#include "Te2eUnpackRen.h"
#include "Te2eXY.h"

/**
 * \brief Extended class to get event information from single detector
 * 
 * Provides method for position calculation and inherits method for time-of-flight calculation from class Te2eUnpackTof
 */

class Te2eUnpackDelayline : public Te2eUnpackTof
{
	public :
		Te2eUnpackDelayline(); 
		Te2eUnpackDelayline(TString sname, TString lname, TString ulabel='U', TString vlabel='V', TString wlabel='W', Bool_t hole=kFALSE); 
		virtual ~Te2eUnpackDelayline();
		void CalculatePosition();
		Te2eXY** GetPosition();
		Bool_t* GetFlag();
		Te2eDelaylineParameter* fParaPos; /**< User parameter for the position calculation */
		Te2eUnpackDelaylineHole* fHole; /**< Object handling hole effects. Will only be initialised when is_hole is true. */
		Te2eUnpackDuerr* fRecoDuerr; /**< Object handling reconstruction of events with the method of M. Duerr */
		Te2eUnpackRen* fRecoRen; /**< Object handling reconstruction of events with the methods of X. Ren */
	
	protected :
		void InitDelayline();
		Te2eXY** fPos; /**< Object to store X and Y positions */
		Bool_t* Flag; /**< Flags if hit is considered 'good' */
		Bool_t is_hole; /**< Delayline has hole or not */
		TString U_label; /**< label for U layer in internal names */
		TString V_label; /**< label for V layer in internal names */
		TString W_label; /**< label for W layer in internal names */
};

#endif
