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
#ifndef SPARPE_H
#define SPARPE_H

#include "TGo4Parameter.h"

#define __ARRAYSIZE__ 100
#define __MEVX__ 5
#define __MEVY__ 10

#include "Go4StatusBase/TGo4Parameter.h"

class Te2ePelectronParameter : public TGo4Parameter {

public:
           Te2ePelectronParameter();  
           Te2ePelectronParameter(const char* name); 
  virtual ~Te2ePelectronParameter();
  Int_t PrintParameter(Text_t * n, Int_t);
  Bool_t UpdateFrom(TGo4Parameter *);

  Float_t cyclotron; // cyclotron period in ns
  Float_t scalePx; // scaling factor for x momentum
  Float_t scalePy; // scaling factor for y momentum
  Float_t scalePz; // scaling factor for z momentum
  Float_t scaleT; // scaling factor for time
  Float_t cutradius; // below this radius all electrons will be cut
  Float_t det_mm2pixel; // conversion factor mm to detector pixels
  Float_t U; // acceleration voltage in V
  Float_t accel; // acceleration length in m
  Float_t drift; // drift length in m
  Bool_t useNewton; // use Newton algorithm to calculate longitudinal momentum
  Double_t NewtonPo; // Momentum value to initialise Newton method in a.u.
  Double_t NewtonEpsilon; // accuracy factor, Newton will stop when target function < t*epsilon
  Int_t NewtonMaxI; // maximum number of Newton iterations

ClassDef(Te2ePelectronParameter,1)
};

#endif //SPARPE_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


