/**
 * \file
 * \brief Script to export Pzr cuts into into Ascii files for scaling purposes
 */

/**
 * \brief Export Single Histogram into ASCII file
 */
Bool_t SingleExportAscii ( TH1* hist, TString &filename, Int_t binary_end, TString dir="", TString separator="\t" )
{
    Int_t i;
    Bool_t success=kFALSE;
	TString histname = hist->GetName();
    filename = dir + filename + histname.Remove(7,4) + ".dat";
    Double_t integral = hist->Integral ( 1, binary_end );

    ofstream file_out ( filename );
    file_out << "# Output " << hist->ClassName() << ": " << hist->GetName() << " (" << hist->GetTitle() << ")\n";
    file_out << "# Total integral: " << integral << endl;
    if ( hist->GetDimension() ==1 )
    {
        file_out << "# BinCenter" << separator << "Content" << separator << "BinHalfWidth" << separator << "Error\n";
        for ( i=1; i<=hist->GetNbinsX(); i++ )
            file_out << hist->GetBinCenter ( i ) << separator << hist->GetBinContent ( i ) << separator << hist->GetBinWidth ( i ) /2 << separator << hist->GetBinError ( i ) << endl;
        if ( i>1 )
            success=kTRUE;
    }
    file_out.close();

    if ( success == kTRUE )
        cout << "*** " << __FILE__ << ": Histogram " << hist->GetName() << " written to " << filename << endl;
    return success;
}

/**
 * \brief Export function for Pzr_cut histograms
 *
 * This function exports the existing histograms in ~/Pzr_cuts/radial and ~/Pzr_cuts/horizontal and
 * saves them to a pre-existing directory. The substructure of this directory is given in an additional
 * file ExportCutsDirectory.txt.
 * \param folder destination to put histograms (e.g. "cut1/", must end with '/')
 * \file ExportCutsDirectory.txt single column file with base folder and sub-directory names
*/
Bool_t ExportCuts ( TString folder )
{
    Int_t i=0, binary_end=18;
    Bool_t reset=kTRUE;
    TObject *obj;
    TString AsciiFilename="";
    TString search = "Pzr_cut*";

    // read file with directory names
    vector<TString> dirnames ( 0 );
    TString in;
    ifstream file_in ( "ExportCutsDirectory.txt" );
    while ( file_in>>in )
    {
        dirnames.push_back ( in );
    }
    file_in.close();

    // radial
    while ( obj = TGo4Analysis::Instance()->NextMatchingObject ( search, "Histograms/Fdcs/other/Pzr_cut/radial", reset ) )
    {
		AsciiFilename="";
		reset=kFALSE;
        if ( ( obj->InheritsFrom ( "TH1" ) == kTRUE ) && ( SingleExportAscii ( ( TH1* ) obj, AsciiFilename, binary_end, dirnames[0]  + dirnames[1] + folder ) == kTRUE ) )
        {
            i++;
        }
    }
	cout << "*** " << __FILE__ << ": Saved " << i << " histograms to files\n";
    i=0;
    // horizontal
	reset=kTRUE;
    while ( obj = TGo4Analysis::Instance()->NextMatchingObject ( search, "Histograms/Fdcs/other/Pzr_cut/horizontal", reset ) )
    {
		AsciiFilename="";
		reset=kFALSE;
        if ( ( obj->InheritsFrom ( "TH1" ) == kTRUE ) && ( SingleExportAscii ( ( TH1* ) obj, AsciiFilename, binary_end, dirnames[0]  + dirnames[2] + folder ) == kTRUE ) )
        {
            i++;
        }
    }
	cout << "*** " << __FILE__ << ": Saved " << i << " histograms to files\n";

    return kTRUE;
}
