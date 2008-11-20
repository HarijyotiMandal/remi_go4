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

// Parameter class for TOF measured with TAC

#ifndef SPAREXPHP_H
#define SPAREXPHP_H

#include "TGo4Parameter.h"
#include "TString.h"

#define __ARRAYSIZE__ 100
#define __MEVX__ 5
#define __MEVY__ 10

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Parameter class controlling the automatic export of histograms
 */
class TRemiHistExportParameter : public TGo4Parameter {

public:
           TRemiHistExportParameter();  
           TRemiHistExportParameter(const char* name); 
  virtual ~TRemiHistExportParameter();
  Int_t PrintParameter(Text_t * n, Int_t);
  Bool_t UpdateFrom(TGo4Parameter *);

  Bool_t useAutoExport; ///< Export Histograms at the end of analysis run
  TString SearchString; ///< Search string, * finds all histograms
  TString AsciiFolder; ///< Folder to store ASCII files
  Bool_t useGnuplot; ///< Use Gnuplot to directly create EPS graphs
  TString EpsFolder; ///< Folder to store EPS files

ClassDef(TRemiHistExportParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


