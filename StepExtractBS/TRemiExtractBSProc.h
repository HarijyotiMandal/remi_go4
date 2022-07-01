#ifndef GUARD_TREMI_EXTRACT_BSPROC_H
#define GUARD_TREMI_EXTRACT_BSPROC_H

#define BSCONFIG "cBS.conf"

#include "../Core/TRemiIncludeFunctions.h"
#include "TGo4EventProcessor.h"

class TRemiExtractEvent;
class TClass;

class TRemiExtractBSProc : public TGo4EventProcessor, public TRemiIncludeFunctions
{
	public :
		TRemiExtractBSProc();
		TRemiExtractBSProc(const char* name);

		virtual ~TRemiExtractBSProc();

		virtual Bool_t CheckEventClass(TClass* cl);
		virtual Bool_t BuildEvent(TGo4EventElement* dest);

	private :
		TRemiExtractEvent*	fInput;
		TRemiExtractEvent*	fOutput;

		Bool_t mDebug;

	ClassDef(TRemiExtractBSProc, 1);
};

#endif // GUARD_TREMI_EXTRACT_BSPROC_H
