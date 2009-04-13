/**
 * \file
 * \brief Script to export normalised Fdcs histograms into Ascii files
 */

/**
 * \brief Export Single Fdcs Histogram into ASCII file
 */
Bool_t SingleFdcsExportAscii(TH1* hist, TString &filename, Int_t binary_end, TString folder="", TString separator="\t") 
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
		cout << "*** " << __FILE__ << ": Histogram " << hist->GetName() << " written to " << filename << endl;
	return success;
}


Bool_t ExportFdcs(TString search="*Copl*", TString folder="", Int_t binary_end = 18)
{
#ifndef __GO4ANAMACRO__
	cout << "Macro can execute only in analysis" << endl;
	return kFALSE;
#endif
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
	cout << "*** " << __FILE__ << ": Saved " << i << " histograms to files\n";
	return kTRUE;
}