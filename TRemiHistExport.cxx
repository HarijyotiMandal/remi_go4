#include "TRemiHistExport.h"

#include "Gnuplot.h"

#include "TGo4Analysis.h"

#include "TH1.h"
#include "TH2.h"
#include "TString.h"
#include "TMath.h"
#include "Riostream.h"


/**
 * \brief constructor with no Parameter object
 */
TRemiHistExport::TRemiHistExport()
{
}

/**
 * \brief constructor with Parameter object
 */
TRemiHistExport::TRemiHistExport(TString parameter_name)
{
	// Check if HistExport Parameter exists or create new
	
	fParAutoExp = MakeParam<TRemiHistExportParameter>(parameter_name);
}

TRemiHistExport::~TRemiHistExport()
{
	cout << "deleting TRemiHistExport Member" << endl;
}

/**
 * \brief Export Single Histogram into ASCII file
 */
Bool_t TRemiHistExport::SingleExportAscii(TH1* hist, TString &filename, TString folder, TString separator) 
{
	Int_t i,j;
	Double_t xcenter, xwidth;
	Bool_t success=kFALSE;
	filename = folder + "/" + hist->GetName() + ".dat";
	ofstream file_out(filename);
	file_out << "# Output " << hist->ClassName() << ": " << hist->GetName() << " (" << hist->GetTitle() << ")\n";
	file_out << "# Total count: " << hist->Integral() << endl;
	if (hist->GetDimension()==1)
	{
		file_out << "# BinCenter" << separator << "Content" << separator << "BinHalfWidth" << separator << "Error\n";
		for (i=1; i<=hist->GetNbinsX(); i++)
			file_out << hist->GetBinCenter(i) << separator << hist->GetBinContent(i) << separator << hist->GetBinWidth(i)/2 << separator << hist->GetBinError(i) << endl;
		if (i>1)
			success=kTRUE;
	}
	else if (hist->GetDimension()==2)
	{
		file_out << "# xBinCenter" << separator << "yBinCenter" << separator << "Content" << separator << "xBinHalfWidth" << separator << "yBinHalfWidth" << separator << "Error" << endl;
		for (i=1; i <= hist->GetNbinsX(); i++)
		{
			xcenter = hist->GetXaxis()->GetBinCenter(i);
			xwidth = hist->GetXaxis()->GetBinWidth(i)/2;
			for (j=1; j <= hist->GetNbinsY(); j++)
				file_out << xcenter << separator << hist->GetYaxis()->GetBinCenter(j) << separator << hist->GetBinContent(i,j) << separator << xwidth << separator << hist->GetYaxis()->GetBinWidth(j)/2 << separator << hist->GetBinError(i,j) << endl;
// 			if (j>1)
// 			{
// 				file_out << xcenter << separator << hist->GetYaxis()->GetBinCenter(1) << separator << hist->GetBinContent(i,1) << separator << xwidth << separator << hist->GetYaxis()->GetBinWidth(1)/2 << separator << hist->GetBinError(i,1) << endl;
// 				file_out << endl; // produce a blank line after each set of Ybins for a certain Xbin
// 			}
		}
		if (i>1)
			success=kTRUE;
	}
	file_out.close();
	if (success == kTRUE)
		cout << "*** TRemiHistExport: Histogram " << hist->GetName() << " written to " << filename << endl;
	return success;
}


/**
 * \brief Export Single Fdcs Histogram into ASCII mfile
 */
Bool_t TRemiHistExport::SingleFdcsExportAscii(TH1* hist, TString &filename, Int_t binary_end, TString folder, TString separator) 
{
	Int_t i;
	Double_t normalise;
	Bool_t success=kFALSE;
	filename = folder + hist->GetName() + ".dat";
	normalise = hist->Integral(1, binary_end);
	ofstream file_out(filename);
	file_out << "# Output " << hist->ClassName() << ": " << hist->GetName() << " (" << hist->GetTitle() << ")\n";
	file_out << "# All values divided (normalised) by " << normalise << endl << "#" << endl;
	if (hist->GetDimension()==1)
	{
		file_out << "# BinCenter" << separator << "Content" << separator << "BinHalfWidth" << separator << "Error\n";
		for (i=1; i<=hist->GetNbinsX(); i++)
			file_out << hist->GetBinCenter(i) << separator << hist->GetBinContent(i)/normalise << separator << hist->GetBinWidth(i)/2 << separator << hist->GetBinError(i)/normalise << endl;
		if (i>1)
			success=kTRUE;
	}
	file_out.close();
	if (success == kTRUE)
		cout << "*** TRemiHistExport: Histogram " << hist->GetName() << " written to " << filename << endl;
	return success;
}


/**
 * \brief Export Single Histogram to EPS via Gnuplot
 */
Bool_t TRemiHistExport::SingleExportGnuplot(TH1* hist, TString datafile, TString &filename, TString targetfolder, TString labelIntensity, TString addText)
{
	TString command;
	Bool_t success=kFALSE;
	filename = targetfolder + hist->GetName();
//	datafile = "/home/xuser/go4code/branches/export_histograms/" + datafile;
	cout << "*** TRemiHistExport: Gnuplot uses file " << datafile << endl;
	Gnuplot gp = Gnuplot();
	if (hist->GetDimension()==1)
	{
		command="set terminal postscript enhanced";
		gp << command.Data();
		command="set output \"" + filename + "\"";
		gp << command.Data();
		command="plot \"" + datafile + "\" title \"" + hist->GetTitle() + "\" w xyerrorbars";
		gp << command.Data();
//		command="";
//		gp.cmd(command);
		success=kTRUE;
	}
	else if (hist->GetDimension()==2)
	{
		command="set terminal postscript enhanced";
		gp << command.Data();
		command="set output \"" + filename + "\"";
		gp << command.Data();
		command="set pm3d map";
		gp << command.Data();
		command="set palette defined (1E-1 \"white\", 1 \"purple\", 2 \"blue\" , 3 \"green\", 4 \"yellow\", 5 \"red\")";
		gp << command.Data();
		command="splot \"" + datafile + "\" title \"" + hist->GetTitle() + "\" w image";
		gp << command.Data();
//		command="";
//		gp.cmd(command);
		success=kTRUE;
	}
	if (success == kTRUE)
		cout << "*** TRemiHistExport: Histogram " << hist->GetName() << " exported to " << filename << ".eps\n";
	return success;
}

/**
 * \brief Export Single Histogram to standard output
 */
void TRemiHistExport::SingleExportCout(TH1* hist)  
{
	Int_t i;
	if (hist->GetDimension()==1)
	{
		cout << "# BinCenter\tBinWidth\tContent\tError\n";
		for (i=1; i<=hist->GetNbinsX(); i++)
			cout << hist->GetBinCenter(i) << "\t" << hist->GetBinWidth(i) << "\t" << hist->GetBinContent(i) << "\t" << hist->GetBinError(i) << endl;
	}
}

/**
 * \brief Export histograms filtered by string "search" into given folder in ASCII format
 */
void TRemiHistExport::AsciiFiltered(TString search, TString folder)
{
	Int_t i=0;
	Bool_t reset=kTRUE;
	TObject *obj;
	TString AsciiFilename="";
	if (search.Length()==0)
		search = fParAutoExp->SearchString;
	if (folder.Length()==0)
		folder = fParAutoExp->AsciiFolder;
	while ( (obj = TGo4Analysis::Instance()->NextMatchingObject(search, "Histograms", reset) ) != 0 )
	{
		reset=kFALSE;
		if ( (obj->InheritsFrom("TH1") == kTRUE) &&  (SingleExportAscii((TH1*)obj, AsciiFilename, folder) == kTRUE) )
			i++;
	}
	cout << "*** TRemiHistExport: Saved " << i << " histograms to files\n";
}

/**
 * \brief Export FDCS histograms filtered by string "search" into given folder in ASCII format
 */
void TRemiHistExport::AsciiFdcsFiltered(TString search, Int_t binary_end, TString folder)
{
	Int_t i=0;
	Bool_t reset=kTRUE;
	TObject *obj;
	TString AsciiFilename="";
	while ( (obj = TGo4Analysis::Instance()->NextMatchingObject(search, "Histograms", reset) ) != 0 )
	{
		reset=kFALSE;
		if ( (obj->InheritsFrom("TH1") == kTRUE) &&  (SingleFdcsExportAscii((TH1*)obj, AsciiFilename, binary_end, folder) == kTRUE) )
			i++;
	}
	cout << "*** TRemiHistExport: Saved " << i << " histograms to files\n";
}

/**
 * \brief Export histograms filtered by string "search" into given folder to Gnuplot
 */
void TRemiHistExport::GnuplotFiltered(TString search, TString AsciiFolder, TString EpsFolder)
{
	Int_t i=0;
	Bool_t reset=kTRUE;
	TString AsciiFilename="", EpsFilename="";
	TObject *obj;
	while ( (obj = TGo4Analysis::Instance()->NextMatchingObject(search, "Histograms", reset) ) != 0 )
	{
		reset=kFALSE;
		if ( (obj->InheritsFrom("TH1") == kTRUE) &&  (SingleExportAscii((TH1*)obj, AsciiFilename, AsciiFolder) == kTRUE) && (SingleExportGnuplot((TH1*)obj, AsciiFilename, EpsFilename , EpsFolder) == kTRUE) )
			i++;
	}
	cout << "*** TRemiHistExport: Saved " << i << " histograms to files and produced graphs\n";
}

/**
 * Automatic Export of histograms in the current scope as configured by a parameter
 */
void TRemiHistExport::AutoExport()  
{
	if (fParAutoExp->useAutoExport==kTRUE)
	{
		cout << "*** TRemiHistExport: Starting Histogram export routine\n";
		if (fParAutoExp->useGnuplot==kTRUE)
			GnuplotFiltered (fParAutoExp->SearchString, fParAutoExp->AsciiFolder, fParAutoExp->EpsFolder);
		else
			AsciiFiltered (fParAutoExp->SearchString, fParAutoExp->AsciiFolder);
	}
}

ClassImp(TRemiHistExport);
