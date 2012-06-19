//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.0
//
//		This is the main analysis class header
//----------------------------------------------------------------
#ifndef TRemiANALYSIS_H
#define TRemiANALYSIS_H

#include "TRemiIncludeFunctions.h"

#include "TGo4Analysis.h"

class TFile;
class TRemiOneEvent;
class TRemiHistExport;
class TH1D;
class ConfigFile;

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
		TRemiOneEvent      *fInputEvent;
		TRemiOneEvent      *fOutputEvent;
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

