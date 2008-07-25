#ifndef __HistExport__
#define __HistExport__

#include "Bytes.h"
#include "Riostream.h"
#include <stdlib.h>
#include <string>
#include <fstream>
#include "string.h"
#include "TString.h"

#include "TH1.h"
#include "TH2.h"

//using namespace std;

// Class definition to provide export functions for histograms

class HistExport {
	public:
	HistExport();
	~HistExport();
	void ExportAscii(TH1* hist, TString folder);
 	void ExportStream(TH1* hist);
	};
#endif
