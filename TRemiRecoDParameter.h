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
#ifndef SPARRECOD_H
#define SPARRECOD_H

#include "TGo4Parameter.h"

#define __ARRAYSIZE__ 100
#define __MEVX__ 5
#define __MEVY__ 10

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Parameter class for Duerr reconstruction routine
 */
class TRemiRecoDParameter : public TGo4Parameter 
{

public:
           TRemiRecoDParameter();  
           TRemiRecoDParameter(const char* name); 
  virtual ~TRemiRecoDParameter();
  Int_t PrintParameter(Text_t * n, Int_t);
  Bool_t UpdateFrom(TGo4Parameter *);

  Bool_t useDuerrReconst; // should the reconstruction routine by M. Duerr be used?
  Int_t median_tusum; // predefined center Time-sum U layer
  Int_t median_tvsum; // predefined center Time-sum V layer
  Int_t median_twsum; // predefined center Time-sum W layer

ClassDef(TRemiRecoDParameter,1);
};

#endif //SPARRECOD_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


