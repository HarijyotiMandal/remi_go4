//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		Parameter class for the automatic export of Histograms to Ascii or Images via Gnuplot
//----------------------------------------------------------------

#ifndef GUARD_TREMI_HIST_EXPORT_PARAMETER_H
#define GUARD_TREMI_HIST_EXPORT_PARAMETER_H

#include "TGo4Parameter.h"
#include "TString.h"

#define __ARRAYSIZE__ 100
#define __MEVX__ 5
#define __MEVY__ 10

/**
 * \brief Parameter class controlling the automatic export of histograms
 */
class TRemiHistExportParameter : public TGo4Parameter 
{

	public:
		TRemiHistExportParameter();  
		TRemiHistExportParameter(const char* name); 
		virtual ~TRemiHistExportParameter();
		
		Bool_t useAutoExport; ///< Export Histograms at the end of analysis run
		TString SearchString; ///< Search string, * finds all histograms
		TString AsciiFolder; ///< Folder to store ASCII files
		Bool_t useGnuplot; ///< Use Gnuplot to directly create EPS graphs
		TString EpsFolder; ///< Folder to store EPS files
	
	ClassDef(TRemiHistExportParameter, 1);
};


#endif // GUARD_TREMI_HIST_EXPORT_PARAMETER_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


