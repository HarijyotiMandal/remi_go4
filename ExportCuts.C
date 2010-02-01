/**
 * \file
 * \brief Script to export Pzr cuts into into Ascii files for scaling purposes
 */

/**
 * \brief Export Single Histogram into ASCII file
 */
Bool_t SingleExportAscii ( TH1* hist, TString &filename, Int_t binary_end, TString folder="", TString separator="\t" )
{
    Int_t i;
    Bool_t success=kFALSE;
    filename = folder + filename + hist->GetName() + ".dat";
    Double_t integral = hist->Integral ( 1, binary_end );
    Double_t binary_recoil = hist->Integral ( 1, binary_end ) /binary_end/ ( hist->Integral ( binary_end+1, hist->GetNbinsX() ) / ( hist->GetNbinsX()-binary_end ) );

    ofstream file_out ( filename );
    file_out << "# Output " << hist->ClassName() << ": " << hist->GetName() << " (" << hist->GetTitle() << ")\n";
    file_out << "# Total integral: " << integral << endl;
    file_out << "# Binary-to-recoil ratio: " << binary_recoil << endl;
    file_out << "# Last bin belonging to binary peak: " << binary_end << endl;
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
 * \param folder base directory to put histograms (must end with '/')
 * \file ExportCutsDirectory.txt single column file with sub-directory names
*/
Bool_t ExportFdcs ( TString folder )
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
    AsciiFilename = "";
	while( obj = TGo4Analysis::Instance()->NextMatchingObject ( search, "Histograms/Fdcs/other/Pzr_cuts/radial", reset ) )
	{
	  if ( ( obj->InheritsFrom ( "TH1" ) == kTRUE ) && ( SingleExportAscii ( ( TH1* ) obj, AsciiFilename, binary_end, folder + dirnames[0] ) == kTRUE ) )
	  {
		  i++;
	  }
	  cout << "*** " << __FILE__ << ": Saved " << i << " histograms to files\n";
	}
	i=0;
	// horizontal
	while( obj = TGo4Analysis::Instance()->NextMatchingObject ( search, "Histograms/Fdcs/other/Pzr_cuts/horizontal", reset ) )
	{
	  if ( ( obj->InheritsFrom ( "TH1" ) == kTRUE ) && ( SingleExportAscii ( ( TH1* ) obj, AsciiFilename, binary_end, folder + dirnames[1] ) == kTRUE ) )
	  {
		  i++;
	  }
	  cout << "*** " << __FILE__ << ": Saved " << i << " histograms to files\n";
	}
	
    return kTRUE;
}
