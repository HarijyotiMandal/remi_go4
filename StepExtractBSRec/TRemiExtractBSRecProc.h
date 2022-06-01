#ifndef TREMIEXTRACTBSRECPROC_H
#define TREMIEXTRACTBSRECPROC_H

#define BSRECCONFIG "cBSRec.conf"

#include "../Core/TRemiIncludeFunctions.h"
#include "TGo4EventProcessor.h"

class TRemiExtractEvent;
class TClass;

class TRemiExtractBSRecProc : public TGo4EventProcessor, public TRemiIncludeFunctions
{
	public :
		TRemiExtractBSRecProc();
		TRemiExtractBSRecProc(const char* name);

		virtual ~TRemiExtractBSRecProc();

		virtual Bool_t CheckEventClass(TClass* cl);
		virtual Bool_t BuildEvent(TGo4EventElement* dest);

	private :
		TRemiExtractEvent*	fInput;
		TRemiExtractEvent*	fOutput;

	ClassDef(TRemiExtractBSRecProc, 1);
};

#endif //TREMIEXTRACTBSRECPROC_H
