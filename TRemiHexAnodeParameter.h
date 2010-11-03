//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		Parameter class for the position calculation for Hexanodes
//----------------------------------------------------------------
#ifndef SPARDELAYHEX_H
#define SPARDELAYHEX_H

#include "TGo4Parameter.h"

#define __ARRAYSIZE__ 100
#define __MEVX__ 5
#define __MEVY__ 10

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Parameter class for hexagonal Delay line detectors (Hex Anodes) with three layers
 */

class TRemiHexAnodeParameter : public TGo4Parameter 
{

	public:
		
		TRemiHexAnodeParameter();  
		TRemiHexAnodeParameter(const char* name); 
		virtual ~TRemiHexAnodeParameter();
		Int_t PrintParameter(Text_t * n, Int_t);
		Bool_t UpdateFrom(TGo4Parameter *);
		
		Float_t scaleU; ///< scaling factor for delayline U layer
		Float_t scaleV; ///< scaling factor for delayline V layer
		Float_t scaleW; ///< scaling factor for delayline W layer
		Float_t shiftW; ///< [mm] offset of W layer (is only necessary for one layer, see delayline manual by A. Czasch)
		Float_t distancemax; ///< [mm] maximum tolerance for distance between good points
		Float_t xo[3]; ///< [mm] Defines center of distribution 
		Float_t yo[3]; ///< [mm] Defines center of distribution
		Float_t phi; ///< [degrees] Angle to rotate 
		Float_t size_raw; ///< detector size in TDC channels
		Float_t size_mm; ///< [mm] real detector size
		
	private:
		void Init();

	ClassDef(TRemiHexAnodeParameter,1);
};

#endif //SPARDELAY_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


