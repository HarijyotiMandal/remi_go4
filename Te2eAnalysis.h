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
#ifndef Te2eANALYSIS_H
#define Te2eANALYSIS_H

#include "TGo4Analysis.h"
#include "UserFunction.h"
#include "Te2eHistExport.h"

class TFile;
class TH1D;
class TGo4MbsEvent;
class Te2eUnpackEvent;
class Te2eAnlEvent;
class Te2eFdcsEvent;
class Te2eParameter;

class Te2eAnalysis : public TGo4Analysis
   {
   public:   
                     Te2eAnalysis();
                     Te2eAnalysis(Text_t * input, Int_t type, Int_t port
                                  , Text_t * out1, Text_t * out2, Text_t * out3
				  , Bool_t en1, Bool_t en2, Bool_t en3);
      virtual       ~Te2eAnalysis() ;
      virtual Int_t UserPreLoop();
      virtual Int_t UserEventFunc();
      virtual Int_t UserPostLoop();
	 	virtual Te2eHistExport *ExportHistograms();
		virtual void Test();
   private:      
      TFile              *fUserFile;
      TGo4MbsEvent       *fMbsEvent;
      Te2eUnpackEvent    *fRawEvent;
      Te2eAnlEvent       *fAnlEvent;
      Te2eFdcsEvent      *fFdcsEvent;
      Te2eParameter      *fPar;
      TH1D               *fSize;
      Int_t               fEvents;
      Int_t               fLastEvent;
      UserFunction	 *fFunction;
      Te2eHistExport     *fExport;

ClassDef(Te2eAnalysis,1);
};
#endif //Te2eANALYSIS_H

//----------------------------END OF GO4 SOURCE FILE ---------------------


//----------------------------END OF GO4 SOURCE FILE ---------------------

