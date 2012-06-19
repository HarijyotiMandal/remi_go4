//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.0
//
//		This is the main header for the ExtractMBS step
//----------------------------------------------------------------

#ifndef SEXTRACTMBSPROC_H
#define SEXTRACTMBSPROC_H

#define ONECONFIG "cOne.conf"


#include "../Core/TRemiIncludeFunctions.h"

#include "TGo4EventProcessor.h"

#include "TRandom3.h"
#include "TClass.h"

#include <vector>

class TRemiOneEvent;

class TGo4MbsEvent;
class TGo4WinCond;

class TH1I;


/**
 * \brief Step processor for event extraction from MBS TDC and ADC raw data
 */

class TRemiOneProc : public TGo4EventProcessor, public TRemiIncludeFunctions
{
	public :
		TRemiOneProc();
		TRemiOneProc(const char* name);
		~TRemiOneProc();
		virtual Bool_t BuildEvent(TGo4EventElement* dest);
		/** This method checks if event class is suited for the source */
		virtual Bool_t CheckEventClass(TClass* ul);
		
	private :
		TGo4MbsEvent*	fInput;
		TRemiOneEvent*	fOutput;
		
		TRandom3 fRandom;	///< Random number generator

	ClassDef(TRemiOneProc, 1);
};

#endif
