#ifndef __TRemiHistExport__
#define __TRemiHistExport__

#include "Bytes.h"
#include "Riostream.h"
#include <stdlib.h>
#include <string>
#include <fstream>
#include "string.h"
#include "TString.h"

#include "TH1.h"
#include "TH2.h"
#include "TRemiHistExportParameter.h"

//using namespace std;

/**
 * \brief Class definition to provide export functions for histograms
 */

class TRemiHistExport 
{
	public:
		TRemiHistExport();
		TRemiHistExport(TString parameter_name);
		~TRemiHistExport();
		Bool_t SingleExportAscii (TH1* hist, TString &filename, TString folder="", TString separator="\t");
		Bool_t SingleFdcsExportAscii (TH1* hist, TString &filename, Int_t binary_end, TString folder="", TString separator="\t");
		Bool_t SingleExportGnuplot (TH1* hist, TString datafile, TString &filename, TString targetfolder="", TString labelIntensity="Counts", TString addText="");
		void SingleExportCout (TH1* hist);
		void AsciiFiltered (TString search, TString folder="");
		void AsciiFdcsFiltered (TString search, Int_t binary_end, TString folder="");
		void GnuplotFiltered(TString search, TString AsciiFolder, TString EpsFolder);
		void AutoExport();
	private:
		TRemiHistExportParameter *fParAutoExp;
};
#endif
