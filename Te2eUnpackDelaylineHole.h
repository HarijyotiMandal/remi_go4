#ifndef SDELAYH_H
#define SDELAYH_H

#include <vector>

#include "TString.h"
#include "TH1I.h"

#include "TGo4PolyCond.h"

#include "Te2eDelaylineHoleParameter.h"
#include "Te2eDelaylineParameter.h"
#include "Te2eIncludeFunctions.h"
#include "Te2eXY.h"


/**
 * \brief Special class to reconstruct a hole in a delayline parameter
 */

class Te2eUnpackDelaylineHole : protected Te2eIncludeFunctions
{
	public :
		Te2eUnpackDelaylineHole(); 
		Te2eUnpackDelaylineHole(TString sname, TString lname, Int_t numhit,  TString ulabel='U', TString vlabel='V', TString wlabel='W', TString folder=""); 
		virtual ~Te2eUnpackDelaylineHole();
		
		Te2eXY* GetXYwithHole (Te2eXY* uv, Te2eXY* uw, Te2eXY* vw, Int_t hit);
		
		Te2eDelaylineHoleParameter* fParaHole; //!< User parameter for the hole 
	
		Float_t CorrectUvalue( Float_t value );
		Float_t CorrectVvalue( Float_t value );
		Float_t CorrectWvalue( Float_t value );

	protected :
		void Init();
		Te2eXY* GetXYfromTwoLayers(Te2eXY* xy1, Te2eXY* xy2, Bool_t which_prio = 0); 
		
		Float_t U_border; //!< Outer border of the U co-ordinate 
		Float_t U_center; //!< Center of U-layer in signal frame
		Float_t U_offset; //!< Shift of U-layer border with respect to real dimensions
		Float_t V_border; //!< Outer border of the V co-ordinate 
		Float_t V_center; //!< Center of V-layer in signal frame
		Float_t V_offset; //!< Shift of V-layer border with respect to real dimensions
		Float_t W_border; //!< Outer border of the W co-ordinate 
		Float_t W_center; //!< Center of W-layer in signal frame
		Float_t W_offset; //!< Shift of W-layer border with respect to real dimensions
		
		vector<TGo4PolyCond*> fcon_uv; //!< Polygon condition for good Uv positions
		vector<TGo4PolyCond*> fcon_uw; //!< Polygon condition for good Uw positions
		vector<TGo4PolyCond*> fcon_vw; //!< Polygon condition for good Vw positions
		
		vector<TH2I*> fXYuv_con; ///< XY picture from uv layer with condition
		vector<TH2I*> fXYuw_con; ///< XY picture from uw layer with condition
		vector<TH2I*> fXYvw_con; ///< XY picture from vw layer with condition
		vector<TH2I*> fXYuv_mis; ///< XY picture from uv layer missed condition
		vector<TH2I*> fXYuw_mis; ///< XY picture from uw layer missed condition
		vector<TH2I*> fXYvw_mis; ///< XY picture from vw layer missed condition
		
		TString ShortName; //!< Addition to internal names
		TString LongName; //!< Addition to titles
		TString Folder; //!< Folder in object tree
		TString U_label; //!< label for U layer in internal names 
		TString V_label; //!< label for V layer in internal names 
		TString W_label; //!< label for W layer in internal names 
		
		Int_t NumHit; //!< Number of hits to be considered
		
};

#endif
