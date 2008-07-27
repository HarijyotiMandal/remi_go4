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

void Te2eHistExport::ExportAscii(TH1* hist, TString folder) // Exports Histogram into ASCII file
{
    Int_t i;
    TString filename = folder + hist->GetName() + ".dat";
    ofstream file_out(filename);
    file_out << "# Output " << hist->ClassName() << ": " << hist->GetName() << " (" << hist->GetTitle() << ")\n";
    file_out << "# BinCenter\tBinWidth\tContent\tError\n";
    if (hist->GetDimension()==1)
    {
        for (i=1; i<=hist->GetNbinsX(); i++)
        {
            file_out << hist->GetBinCenter(i) << "\t" << hist->GetBinWidth(i) << "\t" << hist->GetBinContent(i) << "\t" << hist->GetBinError(i) << endl;
        }
    }
    file_out.close();
    cout << "*** Histogram " << hist->GetName() << " written to " << filename << endl;
}

void Te2eHistExport::ExportCout(TH1* hist)  // Exports Histogram to standard output
{
    Int_t i;
    if (hist->GetDimension()==1)
    {
        for (i=1; i<=hist->GetNbinsX(); i++)
        {
            cout << hist->GetBinCenter(i) << "\t" << hist->GetBinContent(i) << "\t" << hist->GetBinError(i) << endl;
        }
    }
}

void Te2eHistExport::AutoExport()  // Automatic Export of histograms in the current scope as configured by a parameter
{
	if (fParAutoExp->useAutoExport==kTRUE)
	{
		cout << "*** Te2eHistExport: Starting Histogram export routine\n";
		Bool_t reset=kTRUE;
		TObject *obj;
		TH1* hist;
		while ( (obj = TGo4Analysis::Instance()->NextMatchingObject(fParAutoExp->SearchString, "Histograms", reset) ) != 0 )
		{
			reset=kFALSE;
			if (obj->InheritsFrom("TH1")==kTRUE)
			{
				hist = TGo4Analysis::Instance()->GetHistogram(obj->GetName());
				ExportAscii(hist, fParAutoExp->AsciiFolder);
				cout << "*** Te2eHistExport: Exported " << obj->GetName()<<endl;
			}
		}
	}
}
