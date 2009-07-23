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
#ifndef TRemiANALYSIS_H
#define TRemiANALYSIS_H

#include "TGo4Analysis.h"
#include "UserFunction.h"
#include "TRemiHistExport.h"


class TFile;
class TH1D;
class TGo4MbsEvent;
class TRemiUnpackEvent;
class TRemiAnlEvent;
class TRemiFdcsEvent;

/**
 * \brief Main analysis class
 * 
 * \todo Remove dependence from UserFunction as done in the hexion branch
 */

class TRemiAnalysis : public TGo4Analysis
{
	public:   
		TRemiAnalysis();
		TRemiAnalysis(Text_t * input, Int_t type, Int_t port , Text_t * out1, Text_t * out2, Text_t * out3, Bool_t en1, Bool_t en2, Bool_t en3);
		virtual       ~TRemiAnalysis() ;
		virtual Int_t UserPreLoop();
		virtual Int_t UserEventFunc();
		virtual Int_t UserPostLoop();
	private:      
		TFile              *fUserFile;
		TGo4MbsEvent       *fMbsEvent;
		TRemiUnpackEvent    *fRawEvent;
		TRemiAnlEvent       *fAnlEvent;
		TRemiFdcsEvent      *fFdcsEvent;
		TH1D               *fSize;
		Int_t               fEvents;
		Int_t               fLastEvent;
		UserFunction	 *fFunction;
		TRemiHistExport     *fExport;
	
	ClassDef(TRemiAnalysis,1);
};
#endif //TRemiANALYSIS_H

//----------------------------END OF GO4 SOURCE FILE ---------------------


//----------------------------END OF GO4 SOURCE FILE ---------------------

