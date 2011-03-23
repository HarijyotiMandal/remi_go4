//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This class calculates the position of a hit on a hexanode with a central hole
//----------------------------------------------------------------

#ifndef SDELAYH_H
#define SDELAYH_H

#include "Parameters/TRemiHexAnodeHoleParameter.h"
#include "Parameters/TRemiHexAnodeParameter.h"
#include "../Core/TRemiIncludeFunctions.h"
#include "../Core/Point/TRemiXY.h"

#include "TGo4PolyCond.h"

#include "TString.h"
#include "TH1I.h"

#include <vector>


/**
 * \brief Special class to reconstruct a hole in a delayline parameter
 */

class TRemiUnpackProcHexAnodeHole : protected TRemiIncludeFunctions
{
	public :
		TRemiUnpackProcHexAnodeHole(); 
		TRemiUnpackProcHexAnodeHole(TString sname, TString lname, Int_t numhit,  TString ulabel='U', TString vlabel='V', TString wlabel='W', TString folder=""); 
		virtual ~TRemiUnpackProcHexAnodeHole();
		
		TRemiXY GetXYwithHole (TRemiXY uv, TRemiXY uw, TRemiXY vw, Int_t hit);
		
		TRemiHexAnodeHoleParameter* fParaHole; //!< User parameter for the hole 
	
		Float_t CorrectUvalue( Float_t value );
		Float_t CorrectVvalue( Float_t value );
		Float_t CorrectWvalue( Float_t value );

	protected :
		void Init();
		void GetXYfromTwoLayers(TRemiXY xy1, TRemiXY xy2, Bool_t which_prio = 0); 
		
		Float_t U_border; //!< Outer border of the U co-ordinate 
		Float_t U_center; //!< Center of U-layer in signal frame
		Float_t U_offset; //!< Shift of U-layer border with respect to real dimensions
		Float_t V_border; //!< Outer border of the V co-ordinate 
		Float_t V_center; //!< Center of V-layer in signal frame
		Float_t V_offset; //!< Shift of V-layer border with respect to real dimensions
		Float_t W_border; //!< Outer border of the W co-ordinate 
		Float_t W_center; //!< Center of W-layer in signal frame
		Float_t W_offset; //!< Shift of W-layer border with respect to real dimensions
		
		std::vector<TGo4PolyCond*> fcon_uv; //!< Polygon condition for good Uv positions
		std::vector<TGo4PolyCond*> fcon_uw; //!< Polygon condition for good Uw positions
		std::vector<TGo4PolyCond*> fcon_vw; //!< Polygon condition for good Vw positions
		
		TString ShortName; //!< Addition to internal names
		TString LongName; //!< Addition to titles
		TString Folder; //!< Folder in object tree
		TString U_label; //!< label for U layer in internal names 
		TString V_label; //!< label for V layer in internal names 
		TString W_label; //!< label for W layer in internal names 
		
		TRemiXY mXY;	///< current XY coordinates
		
		Int_t NumHit; //!< Number of hits to be considered
		
};

#endif
