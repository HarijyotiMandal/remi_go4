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

// Class definition to provide export functions for histograms

class Te2eHistExport {
	public:
	Te2eHistExport();
	~Te2eHistExport();
	Bool_t SingleExportAscii (TH1* hist, TString folder);
 	void SingleExportCout (TH1* hist);
 	void AsciiFiltered (TString search, TString folder);
 	void AutoExport();
 	private:
 	Te2eHistExportParameter *fParAutoExp;
	};
#endif
