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
#ifndef SPARRECOR_H
#define SPARRECOR_H

#include "TGo4Parameter.h"

#define __ARRAYSIZE__ 100
#define __MEVX__ 5
#define __MEVY__ 10

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Parameter class for Ren reconstruction routine
 */
class TRemiRecoRParameter : public TGo4Parameter {

public:
           TRemiRecoRParameter();  
           TRemiRecoRParameter(const char* name); 
  virtual ~TRemiRecoRParameter();
  Int_t PrintParameter(Text_t * n, Int_t);
  Bool_t UpdateFrom(TGo4Parameter *);

  Bool_t useRenReconst; // use reconstruction routine by X.G. Ren?
  Float_t median_tusum; // predefined center Time-sum U layer
  Float_t median_tvsum; // predefined center Time-sum V layer
  Float_t median_twsum; // predefined center Time-sum W layer
  Float_t width_tusum; // width Time-sum U layer
  Float_t width_tvsum; // width Time-sum V layer
  Float_t width_twsum; // width Time-sum W layer
  Int_t tdc_min; // minimum time (in bins) for a valid delay line signal
  Int_t tdc_max; // maximum time (in bins) for a valid delay line signal
  Int_t tdcMCP_min; // minimum time (in bins) for a valid MCP signal
  Int_t tdcMCP_max; // maximum time (in bins) for a valid MCP signal

ClassDef(TRemiRecoRParameter,1);
};

#endif //SPARRECOD_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


