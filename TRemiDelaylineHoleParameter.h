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
#ifndef SPARDELAYH_H
#define SPARDELAYH_H

#include "TGo4Parameter.h"

#define __ARRAYSIZE__ 100
#define __MEVX__ 5
#define __MEVY__ 10

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Parameter class for Delay line detectors with hole
 */

class TRemiDelaylineHoleParameter : public TGo4Parameter
{

	public:
		TRemiDelaylineHoleParameter();  
		TRemiDelaylineHoleParameter(const char* name); 
		virtual ~TRemiDelaylineHoleParameter();
		Int_t PrintParameter(Text_t * n, Int_t);
		Bool_t UpdateFrom(TGo4Parameter *);
  
		Float_t U_WIDTH; ///< [mm] width of U layer
		Float_t U_HOLE_LEFT; ///< [mm] left edge of hole in U layer
		Float_t U_HOLE_RIGHT; ///< [mm] right edge of hole in U layer
		Float_t V_WIDTH; ///< [mm] width of V layer
		Float_t V_HOLE_LEFT; ///< [mm] left edge of hole in V layer
		Float_t V_HOLE_RIGHT; ///< [mm] right edge of hole in V layer
		Float_t W_WIDTH; ///< [mm] width of W layer
		Float_t W_HOLE_LEFT; ///< [mm] left edge of hole in W layer
		Float_t W_HOLE_RIGHT; ///< [mm] right edge of hole in W layer
		Float_t edge_remove; ///< [mm] artficial dead region along the gaps
		Float_t distancemax; ///< [mm] maximum distance between two points of one layer
		Int_t Prio_uv; ///< Priority of the uv position 
		Int_t Prio_uw; ///< Priority of the uw position
		Int_t Prio_vw; ///< Priority of the vw position
  

	private:
		void InitHoleParam();

ClassDef(TRemiDelaylineHoleParameter,1);
};

#endif //SPARDELAY_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


