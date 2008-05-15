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

// Parameter class for Wedge and Strip detectors

#ifndef SPARWAS_H
#define SPARWAS_H

#include "TGo4Parameter.h"

#define __ARRAYSIZE__ 100
#define __MEVX__ 5
#define __MEVY__ 10

#include "Go4StatusBase/TGo4Parameter.h"

class Te2eWaSParameter : public TGo4Parameter {

public:
           Te2eWaSParameter();  
           Te2eWaSParameter(const char* name); 
  virtual ~Te2eWaSParameter();
  Int_t PrintParameter(Text_t * n, Int_t);
  Bool_t UpdateFrom(TGo4Parameter *);

  Float_t ADCscale[3]; // Scaling factors for the electrodes Wedge, Strip and Meander
  Float_t scalex; // Scales X coordinate
  Float_t scaley; // Scales Y coordinate
  Float_t shiftx; // X coordinate offset
  Float_t shifty; // Y coordinate offset
  Float_t phi; // Angle to rotate image
  Float_t xo; // X position for rotation point
  Float_t yo; // Y position for rotation point
  Float_t to; // Origin for time of flight
  Bool_t useTAC; // Was the TAC used for the Time of Flight instead of the TDC?

ClassDef(Te2eWaSParameter,1)
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


