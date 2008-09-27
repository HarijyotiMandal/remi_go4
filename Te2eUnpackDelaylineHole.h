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
		Te2eUnpackDelaylineHole(TString sname); 
		virtual ~Te2eUnpackDelaylineHole();
		Te2eDelaylineHoleParameter *fParaHole; /**< User parameter for the hole */
	
		Float_t CorrectUvalue( Float_t value );
		Float_t CorrectVvalue( Float_t value );
		Float_t CorrectWvalue( Float_t value );

	protected :
		void Init();
		
		Float_t U_border;
		Float_t U_center;
		Float_t U_offset;
		Float_t V_border;
		Float_t V_center;
		Float_t V_offset;
		Float_t W_border;
		Float_t W_center;
		Float_t W_offset;
		
		TString ShortName; /**< Addition to internal names */
};

#endif
