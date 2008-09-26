#ifndef SDELAYH_H
#define SDELAYH_H

#include "TString.h"
#include "TH1I.h"

#include "Te2eDelaylineHoleParameter.h"

/**
 * \brief Special class to reconstruct a hole in a delayline parameter
 */

class Te2eUnpackDelaylineHole
{
	public :
		Te2eUnpackDelaylineHole(); 
		virtual ~Te2eUnpackDelaylineHole();
		Te2eDelaylineHoleParameter *fParaHole; /**< User parameter for the hole */
	
	protected :
		void Init();
};

#endif
