#ifndef SDELAYH_H
#define SDELAYH_H

#include "TString.h"
#include "TH1I.h"

#include "TGo4PolyCond.h"

#include "Te2eDelaylineHoleParameter.h"
#include "Te2eIncludeFunctions.h"


/**
 * \brief Special class to reconstruct a hole in a delayline parameter
 */

class Te2eUnpackDelaylineHole : protected Te2eIncludeFunctions
{
	public :
		Te2eUnpackDelaylineHole(); 
		Te2eUnpackDelaylineHole(TString sname); 
		Te2eUnpackDelaylineHole(TString sname, TString folder); 
		virtual ~Te2eUnpackDelaylineHole();
		Te2eDelaylineHoleParameter *fParaHole; /**< User parameter for the hole */
	
		Float_t CorrectUvalue( Float_t value );
		Float_t CorrectVvalue( Float_t value );
		Float_t CorrectWvalue( Float_t value );

	protected :
		void Init();
		
		Float_t U_border; //!< Outer border of the U co-ordinate 
		Float_t U_center; //!< Center of U-layer in signal frame
		Float_t U_offset; //!< Shift of U-layer border with respect to real dimensions
		Float_t V_border; //!< Outer border of the V co-ordinate 
		Float_t V_center; //!< Center of V-layer in signal frame
		Float_t V_offset; //!< Shift of V-layer border with respect to real dimensions
		Float_t W_border; //!< Outer border of the W co-ordinate 
		Float_t W_center; //!< Center of W-layer in signal frame
		Float_t W_offset; //!< Shift of W-layer border with respect to real dimensions
		
		TString ShortName; /**< Addition to internal names */
		TString Folder; //!< Folder in object tree
		
		TGo4PolyCond* fcon_uv; //!< Polygon condition for good Uv positions
};

#endif
