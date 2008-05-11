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
#ifndef SPAR_H
#define SPAR_H

#include "TGo4Parameter.h"

#define __ARRAYSIZE__ 100
#define __MEVX__ 5
#define __MEVY__ 10

#include "Go4StatusBase/TGo4Parameter.h"

class Te2eParameter : public TGo4Parameter {

public:
           Te2eParameter();  
           Te2eParameter(const char* name); 
  virtual ~Te2eParameter();
  Int_t PrintParameter(Text_t * n, Int_t);
  Bool_t UpdateFrom(TGo4Parameter *);

  Float_t scalex;
  Float_t scaley;
  Float_t scalez;
  Float_t shiftx;
  Float_t shifty;
  Int_t xo[3];
  Int_t yo[3];
  Int_t phi;
  Float_t to;
  Float_t q[3];
  Float_t qoff[3];
  Float_t U;  

ClassDef(Te2eParameter,1)
};

class TDelaylineParameter : public TGo4Parameter {

public:
           TDelaylineParameter();  
           TDelaylineParameter(const char* name); 
  virtual ~TDelaylineParameter();
  Int_t PrintParameter(Text_t * n, Int_t);
  Bool_t UpdateFrom(TGo4Parameter *);

  Float_t scaleU;
  Float_t scaleV;
  Float_t scaleW;
  Float_t shiftW;
  Float_t xo;
  Float_t yo;
  Float_t phi;
  Float_t det2mm;
  Float_t to;
  Bool_t useTAC;

ClassDef(TDelaylineParameter,1)
};

#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


