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
#ifndef SPARDELAY_H
#define SPARDELAY_H

#include "TGo4Parameter.h"

#define __ARRAYSIZE__ 100
#define __MEVX__ 5
#define __MEVY__ 10

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Parameter class for Delay line detectors with two layers
 */

class TRemiDelaylineParameter : public TGo4Parameter 
{

	public:
		
		TRemiDelaylineParameter();  
		TRemiDelaylineParameter(const char* name); 
		virtual ~TRemiDelaylineParameter();
		Int_t PrintParameter(Text_t * n, Int_t);
		Bool_t UpdateFrom(TGo4Parameter *);
		
		Float_t scaleX; ///< scaling factor for delayline X layer
		Float_t scaleY; ///< scaling factor for delayline Y layer
		Float_t xo[3]; ///< [mm] Defines center of distribution 
		Float_t yo[3]; ///< [mm] Defines center of distribution
		Float_t phi; ///< [degrees] Angle to rotate 
		Float_t size_pixel; ///< detector size in elementary pixels
		Float_t size_mm; ///< [mm] real detector size
		Float_t tolerance; ///< [mm] hits "outside" the detector to be included
		
	private:
		void Init();

	ClassDef(TRemiDelaylineParameter,1);
};

#endif //SPARDELAY_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


