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
 * \brief Parameter class for Delay line detectors
 */

class TRemiDelaylineParameter : public TGo4Parameter 
{

	public:
		
		TRemiDelaylineParameter();  
		TRemiDelaylineParameter(const char* name); 
		virtual ~TRemiDelaylineParameter();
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
		Float_t to; ///< [ns] Origin of time axis (or delay time if TAC is used)
		Float_t TDC_CHAN2NS; ///< Factor to convert channels into nanosecons
		Float_t SIZE_PIXEL; ///< detector size in elementary pixel
		Float_t SIZE_MM; ///< [mm] real detector size
		
	private:
		void Init();

	ClassDef(TRemiDelaylineParameter,1);
};

#endif //SPARDELAY_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


