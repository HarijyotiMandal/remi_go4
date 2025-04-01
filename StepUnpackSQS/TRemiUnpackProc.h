
//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		This is the main header file for the Unpack step
//----------------------------------------------------------------

#ifndef TRemiUNPACKPROCESSOR_H
#define TRemiUNPACKPROCESSOR_H

#define UNPACKCONFIG "cUnpack.conf"
#include "../Core/TRemiIncludeFunctions.h"

#include "TGo4EventProcessor.h"

#include "TString.h"
#include "Rtypes.h"

#include <vector>

class TRemiUnpackEvent;
class TSQSRemiRawEvent;

class ConfigFile;


/**
 * \brief Main object for the Unpack step
 */
class TRemiUnpackProc : public TGo4EventProcessor, public TRemiIncludeFunctions
{
	public:
		TRemiUnpackProc() ;
		TRemiUnpackProc(const char* name);
		virtual ~TRemiUnpackProc() ;
		virtual Bool_t BuildEvent(TGo4EventElement* dest);
		/** This method checks if event class is suited for the source */
		virtual Bool_t CheckEventClass(TClass* ul);
		
		
	private:
		TSQSRemiRawEvent* fInput; ///< Input event
		TRemiUnpackEvent* fOutput; ///< Output event


	ClassDef(TRemiUnpackProc, 1);
};

#endif //TONLUNPACKPROCESSOR_H

//----------------------------END OF GO4 SOURCE FILE ---------------------
