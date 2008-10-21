#ifndef __Te2eHistExport__
#define __Te2eHistExport__

#include "Bytes.h"
#include "Riostream.h"
#include <stdlib.h>
#include <string>
#include <fstream>
#include "string.h"
#include "TString.h"

#include "TH1.h"
#include "TH2.h"
#include "Te2eHistExportParameter.h"

//using namespace std;

/**
 * \brief Class definition to provide export functions for histograms
 */

class Te2eHistExport 
{
	public:
		Te2eHistExport();
		Te2eHistExport(TString parameter_name);
		~Te2eHistExport();
		Bool_t SingleExportAscii (TH1* hist, TString &filename, TString folder="", TString separator="\t");
		Bool_t SingleExportGnuplot (TH1* hist, TString datafile, TString &filename, TString targetfolder="", TString labelIntensity="Counts", TString addText="");
		void SingleExportCout (TH1* hist);
		void AsciiFiltered (TString search, TString folder);
		void GnuplotFiltered(TString search, TString AsciiFolder, TString EpsFolder);
		void AutoExport();
	private:
		Te2eHistExportParameter *fParAutoExp;
};
#endif
