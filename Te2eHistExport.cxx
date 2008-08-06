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

#include "gnuplot_i.hpp"

// constructor with no Parameter object
Te2eHistExport::Te2eHistExport()
{
}

// constructor with Parameter object
Te2eHistExport::Te2eHistExport(TString parameter_name)
{
	// Check if HistExport Parameter exists or create new
	
	if (TGo4Analysis::Instance()->GetHistogram(parameter_name) == 0)
	// create new Parameter
	{
		fParAutoExp = new Te2eHistExportParameter(parameter_name);
		TGo4Analysis::Instance()->AddParameter(fParAutoExp);
	}
	else
	// get from Autosave
	{
		fParAutoExp = (Te2eHistExportParameter *)TGo4Analysis::Instance()->GetParameter(parameter_name);
	}
}

Te2eHistExport::~Te2eHistExport()
{
	cout << "deleting Te2eHistExport Member" << endl;
}

// Export Single Histogram into ASCII file
Bool_t Te2eHistExport::SingleExportAscii(TH1* hist, TString folder, TString separator) 
{
	Int_t i,j;
	Double_t xcenter, xwidth;
	Bool_t success=kFALSE;
	TString filename = folder + hist->GetName() + ".dat";
	ofstream file_out(filename);
	file_out << "# Output " << hist->ClassName() << ": " << hist->GetName() << " (" << hist->GetTitle() << ")\n";
	if (hist->GetDimension()==1)
	{
		file_out << "# BinCenter" << separator << "BinWidth" << separator << "Content" << separator << "Error\n";
		for (i=1; i<=hist->GetNbinsX(); i++)
			file_out << hist->GetBinCenter(i) << separator << hist->GetBinWidth(i) << separator << hist->GetBinContent(i) << separator << hist->GetBinError(i) << endl;
		if (i>1)
			success=kTRUE;
	}
	else if (hist->GetDimension()==2)
	{
		file_out << "# xBinCenter" << separator << "xBinWidth" << separator << "yBinCenter" << separator << "yBinWidth" << separator << "Content" << separator << "Error" << endl;
		for (i=1; i <= hist->GetNbinsX(); i++)
		{
			xcenter = hist->GetXaxis()->GetBinCenter(i);
			xwidth = hist->GetXaxis()->GetBinWidth(i);
			for (j=1; j <= hist->GetNbinsY(); j++)
				file_out << xcenter << separator << xwidth << separator << hist->GetYaxis()->GetBinCenter(j) << separator << hist->GetYaxis()->GetBinWidth(j) << separator << hist->GetBinContent(i,j) << separator << hist->GetBinError(i,j) << endl;
			if (j>1)
				file_out << endl; // produce a blank line after each set of Ybins for a certain Xbin
		}
		if (i>1)
			success=kTRUE;
	}
	file_out.close();
	if (success == kTRUE)
		cout << "*** Te2eHistExport: Histogram " << hist->GetName() << " written to " << filename << endl;
	return success;
}

// Export Single Histogram to EPS via Gnuplot
Bool_t Te2eHistExport::SingleExportGnuplot(TH1* hist, TString datafile, TString targetfolder, TString labelIntensity, TString addText)
{
	TString filename = targetfolder + hist->GetName() + ".eps";
	Gnuplot gp = Gnuplot();
	gp.savetops((const char *) filename);
	gp.cmd("set terminal postscript landscape");
	gp.cmd("set clip points");
	gp.set_xlabel(hist->GetXaxis()->GetTitle());
	if (hist->GetDimension()==1)
	{
		gp.set_ylabel((const char *) labelIntensity);
		gp.plotfile_xy_err((const char *) datafile, hist->GetName());
	}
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
