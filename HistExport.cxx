#include <iostream.h>
#include <stdlib.h>
#include <string.h>
#include <fstream>
#include "math.h"
#include "HistExport.h"

#include "TH1.h"
#include "TH2.h"
#include "TString.h"


HistExport::HistExport()
	{
	}

HistExport::~HistExport()
	{
		cout << "deleting HistExport Member" << endl;
	}

void HistExport::ExportAscii(TH1* hist, TString folder)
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

void HistExport::ExportStream(TH1* hist)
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
