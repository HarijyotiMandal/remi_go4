//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This is the main analysis class header
//----------------------------------------------------------------
#ifndef TRemiANALYSIS_H
#define TRemiANALYSIS_H

#include "TRemiUnpackEvent.h"
#include "TRemiCalcEvent.h"
#include "TRemiFdcsEvent.h"
#include "TRemiHistExport.h"
#include "TRemiIncludeFunctions.h"

#include "TGo4Analysis.h"
#include "TGo4EventElement.h"


// class TFile;
// class TH1D;
// class TGo4MbsEvent;
// class TRemiUnpackEvent;
// class TRemiCalcEvent;
// class TRemiFdcsEvent;

/**
 * \brief Main analysis class
 */

class TRemiAnalysis : public TGo4Analysis, protected TRemiIncludeFunctions
{
	public:   
		TRemiAnalysis();
		TRemiAnalysis(int argc, char** argv);
		virtual       ~TRemiAnalysis() ;
		virtual Int_t UserPreLoop();
		virtual Int_t UserEventFunc();
		virtual Int_t UserPostLoop();
	private:      
		TFile              *fUserFile;
		TGo4MbsEvent       *fMbsEvent;
		TRemiUnpackEvent   *fUnpackEvent;
		TRemiCalcEvent     *fCalcEvent;
		TRemiFdcsEvent     *fFdcsEvent;
		TH1D               *fSize;
		Int_t              fEvents;
		Int_t              fLastEvent;
		TRemiHistExport    *fExport;
	
	ClassDef(TRemiAnalysis,1);
};
#endif //TRemiANALYSIS_H

//----------------------------END OF GO4 SOURCE FILE ---------------------


//----------------------------END OF GO4 SOURCE FILE ---------------------

