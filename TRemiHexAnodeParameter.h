//---------------------------------------------------------------
//        Go4 Release Package v2.8-0 (build 20800) 
//                      23-Sep-2004
//---------------------------------------------------------------
//	 The GSI Online Offline Object Oriented (Go4) Project
//	 Experiment Data Processing at DVEE department, GSI
//---------------------------------------------------------------
//
//Copyright (C) 2000- Gesellschaft f. Schwerionenforschung, GSI
//                    Planckstr. 1, 64291 Darmstadt, Germany
//Contact:            http://go4.gsi.de
//----------------------------------------------------------------
//This software can be used under the license agreements as stated
//in Go4License.txt file which is part of the distribution.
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
		
		Float_t scaleU; ///< scaling factor for delayline U wire
		Float_t scaleV; ///< scaling factor for delayline V wire
		Float_t scaleW; ///< scaling factor for delayline W wire
		Float_t shiftW; ///< [mm] offset of W layer (is only necessary for one layer, see delayline manual by A. Czasch)
		Float_t distancemax; ///< [mm] maximum tolerance for distance between good points
		Bool_t useRandomCombination; ///< If distancemax is exceeded for all distinct coordinate sets: select random or discard?
		Float_t xo[3]; ///< [mm] Defines center of distribution 
		Float_t yo[3]; ///< [mm] Defines center of distribution
		Float_t phi; ///< [degrees] Angle to rotate 
		Float_t size_pixel; ///< detector size in TDC channels
		Float_t size_mm; ///< [mm] real detector size
		
		
	private:
		void Init();

	ClassDef(TRemiHexAnodeParameter,1);
};

#endif //SPARDELAY_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


