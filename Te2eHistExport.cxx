#include <iostream.h>
#include <stdlib.h>
#include <string.h>
#include <fstream>
#include "math.h"
#include "Te2eHistExport.h"

#include "TH1.h"
#include "TH2.h"
#include "TString.h"
#include "TCollection.h"
#include "TList.h"
#include "TGo4Analysis.h"
#include "TGo4AnalysisObjectNames.h"

Te2eHistExport::Te2eHistExport()
{
	// Check if HistExport Parameter exists or create new
	
	if (TGo4Analysis::Instance()->GetHistogram("Par Auto HistExport") == 0)
	// create new Parameter
	{
		fParAutoExp = new Te2eHistExportParameter("Par Auto HistExport");
		TGo4Analysis::Instance()->AddParameter(fParAutoExp);
	}
	else
	// get from Autosave
	{
		fParAutoExp = (Te2eHistExportParameter *)TGo4Analysis::Instance()->GetParameter("Par Auto HistExport");
	}
}

Te2eHistExport::~Te2eHistExport()
{
	cout << "deleting Te2eHistExport Member" << endl;
}

// Export Single Histogram into ASCII file
Bool_t Te2eHistExport::SingleExportAscii(TH1* hist, TString folder) 
{
	Int_t i;
	Bool_t success=kFALSE;
	TString filename = folder + hist->GetName() + ".dat";
	ofstream file_out(filename);
	file_out << "# Output " << hist->ClassName() << ": " << hist->GetName() << " (" << hist->GetTitle() << ")\n";
	if (hist->GetDimension()==1)
	{
		file_out << "# BinCenter\tBinWidth\tContent\tError\n";
		for (i=1; i<=hist->GetNbinsX(); i++)
			file_out << hist->GetBinCenter(i) << "\t" << hist->GetBinWidth(i) << "\t" << hist->GetBinContent(i) << "\t" << hist->GetBinError(i) << endl;
		if (i>1)
			success=kTRUE;
	}
	file_out.close();
	if (success == kTRUE)
		cout << "*** Te2eHistExport: Histogram " << hist->GetName() << " written to " << filename << endl;
	return success;
}

// Export Single Histogram to standard output
void Te2eHistExport::SingleExportCout(TH1* hist)  
{
	Int_t i;
	if (hist->GetDimension()==1)
	{
		cout << "# BinCenter\tBinWidth\tContent\tError\n";
		for (i=1; i<=hist->GetNbinsX(); i++)
			cout << hist->GetBinCenter(i) << "\t" << hist->GetBinWidth(i) << "\t" << hist->GetBinContent(i) << "\t" << hist->GetBinError(i) << endl;
	}
}

// Export histograms filtered by string "search" into given folder in ASCII format
void Te2eHistExport::AsciiFiltered(TString search, TString folder)
{
	Int_t i=0;
	Bool_t reset=kTRUE;
	TObject *obj;
	while ( (obj = TGo4Analysis::Instance()->NextMatchingObject(fParAutoExp->SearchString, "Histograms", reset) ) != 0 )
	{
		reset=kFALSE;
		if ( (obj->InheritsFrom("TH1") == kTRUE) &&  (SingleExportAscii((TH1*)obj, fParAutoExp->AsciiFolder) == kTRUE) )
			i++;
	}
	cout << "*** Te2eHistExport: Saved " << i << " histograms to files\n";
}

// Automatic Export of histograms in the current scope as configured by a parameter
void Te2eHistExport::AutoExport()  
{
	if (fParAutoExp->useAutoExport==kTRUE)
	{
		cout << "*** Te2eHistExport: Starting Histogram export routine\n";
		AsciiFiltered (fParAutoExp->SearchString, fParAutoExp->AsciiFolder);
	}
}
