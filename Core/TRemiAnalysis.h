//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This is the main analysis class header
//----------------------------------------------------------------
#ifndef TRemiANALYSIS_H
#define TRemiANALYSIS_H

#include "TRemiIncludeFunctions.h"

#include "TGo4Analysis.h"

class TFile;
class TRemiExtractEvent;
class TRemiUnpackEvent;
class TRemiCalcEvent;
class TRemiFinishEvent;
class TRemiHistExport;
class TH1D;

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
		TRemiExtractEvent  *fAcqEvent;
		TRemiExtractEvent  *fExtractEvent;
		TRemiUnpackEvent   *fUnpackEvent;
		TRemiCalcEvent     *fCalcEvent;
		TRemiFinishEvent   *fFinishEvent;
		TH1D               *fSize;
		Int_t              fEvents;
		Int_t              fLastEvent;
		TRemiHistExport    *fExport;
		
		void	InitAsymPlots ();
		void	RenormalizeAsymPlots ();
	
	ClassDef(TRemiAnalysis,1);
};
#endif //TRemiANALYSIS_H

//----------------------------END OF GO4 SOURCE FILE ---------------------


//----------------------------END OF GO4 SOURCE FILE ---------------------

