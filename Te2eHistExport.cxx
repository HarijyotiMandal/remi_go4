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
    file_out << "# Bin\tContent\tError\n";
    if (hist->GetDimension()==1)
    {
        for (i=1; i<=hist->GetNbinsX(); i++)
        {
            file_out << hist->GetBinCenter(i) << "\t" << hist->GetBinContent(i) << "\t" << hist->GetBinError(i) << endl;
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

void Te2eHistExport::AllExport()  // Export all histograms in the current scope
{
	
	cout << "***Te2eHistExport: Starting Histogram export routine\n";
//	TList *fObjectList = (TGo4Analysis::Instance()->CreateNamesList())->GetFolderList();
//	TIter next(fObjectList);
//	while (TObject *obj = next())
	Bool_t reset=kTRUE;
	TObject *obj;
	while ( (obj = TGo4Analysis::Instance()->NextMatchingObject("*", "Histograms", reset) ) != 0 )
	{
		reset=kFALSE;
		cout << obj->GetName()<<endl;
	}
}
