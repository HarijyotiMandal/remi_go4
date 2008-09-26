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

#include "Te2eDelaylineParameter.h"
#include "TGo4Parameter.h"

#define __ARRAYSIZE__ 100
#define __MEVX__ 5
#define __MEVY__ 10

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Extended parameter class for Delay line detectors with hole
 */

class Te2eDelaylineHoleParameter : public Te2eDelaylineParameter
{

public:
           Te2eDelaylineHoleParameter();  
           Te2eDelaylineHoleParameter(const char* name); 
  virtual ~Te2eDelaylineHoleParameter();
  Int_t PrintParameter(Text_t * n, Int_t);
  Bool_t UpdateFrom(TGo4Parameter *);
  
  Float_t CorrectUvalue( Float_t value );
  Float_t CorrectVvalue( Float_t value );
  Float_t CorrectWvalue( Float_t value );
  
  Float_t U_width; // [mm] width of U layer
  Float_t U_hole_left; // [mm] left edge of hole in U layer
  Float_t U_hole_right; // [mm] right edge of hole in U layer
  Float_t V_width; // [mm] width of V layer
  Float_t V_hole_left; // [mm] left edge of hole in V layer
  Float_t V_hole_right; // [mm] right edge of hole in V layer
  Float_t W_width; // [mm] width of W layer
  Float_t W_hole_left; // [mm] left edge of hole in W layer
  Float_t W_hole_right; // [mm] right edge of hole in W layer
  Float_t edge_remove; // [mm] artficial dead region along the gaps

	private:
		void InitCenterBorderOffset();
		
		Float_t U_border;
		Float_t U_center;
		Float_t U_offset;
		Float_t V_border;
		Float_t V_center;
		Float_t V_offset;
		Float_t W_border;
		Float_t W_center;
		Float_t W_offset;

ClassDef(Te2eDelaylineHoleParameter,1)
};

#endif //SPARDELAY_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


