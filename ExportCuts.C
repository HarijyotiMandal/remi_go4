/**
 * \file
 * \brief Script to export Pzr cuts into into Ascii files for scaling purposes
 */

/**
 * \brief Export Single Histogram into ASCII file
 */
Bool_t SingleExportCutAscii ( TH1* hist, TString &filename, Int_t binary_end, TString dir="", TString separator="\t" )
{
    Int_t i;
    Bool_t success=kFALSE;
	TString histname = hist->GetName();
    filename = dir + filename + TString(histname(histname.Length()-1,1)) + ".dat";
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
	{
        cout << "*** " << __FILE__ << ": Histogram " << hist->GetName() << " written to " << filename << endl;
	}
    return success;
}

/**
 * \brief Export function for Pzr_cut histograms
 *
 * This function exports the existing histograms in Fdcs/scale/radial and Fdcs/scale/horizontal and
 * saves them to a pre-existing directory. The substructure of this directory is given in an additional
 * file ExportCutsDirectory.txt.
 * \file ExportCutsDirectory.txt single column file with base folder and sub-directory names
 * \file ExportCutsCombs.txt double column file with labels of all used combination and the corresponding sub-directory names
 */
Bool_t ExportCuts ( )
{
    Int_t i=0, binary_end=18;
    Bool_t reset=kTRUE;
    TObject *obj;
    TString AsciiFilename="";
		TString basename = "Pzr_cut";
    TString search = basename + "*";

    // read file with directory names
    vector<TString> dirnames ( 0 );
    TString in;
    ifstream file_in ( "ExportCutsDirectory.txt" );
    while ( file_in>>in )
    {
        dirnames.push_back ( in );
    }
    file_in.close();
	
	vector<TString> comblabels (0);
	vector<TString> combdirs (0);
	Int_t numcomb = 0;
	TString in1, in2;
	ifstream file_in2 ("ExportCutsCombs.txt");
	while ( file_in2 >> in1 >> in2 )
	{
		comblabels.push_back (in1);
		combdirs.push_back (in2);
		numcomb++;
	}
	file_in2.close();
	
	TString folder, dir;
	for (Int_t j=0; j<numcomb; j++)
	{
		// radial
		folder = "Histograms/Fdcs/scale/radial/" + comblabels[j];
		cout << folder << endl;
		dir = dirnames[0] + dirnames[1] + combdirs[j];
		reset=kTRUE;
		while ( obj = TGo4Analysis::Instance()->NextMatchingObject ( search, folder, reset ) )
		{
			AsciiFilename = basename;
			reset = kFALSE;
			if ( ( obj->InheritsFrom ( "TH1" ) == kTRUE ) && ( SingleExportCutAscii ( ( TH1* ) obj, AsciiFilename, binary_end, dir ) == kTRUE ) )
			{
				i++;
			}
		}
		
		// horizontal
		folder = "Histograms/Fdcs/scale/horizontal/" + comblabels[j];
		dir = dirnames[0] + dirnames[2] + combdirs[j];
		reset=kTRUE;
		while ( obj = TGo4Analysis::Instance()->NextMatchingObject ( search, folder, reset ) )
		{
			AsciiFilename = basename;
			reset = kFALSE;
			if ( ( obj->InheritsFrom ( "TH1" ) == kTRUE ) && ( SingleExportCutAscii ( ( TH1* ) obj, AsciiFilename, binary_end, dir ) == kTRUE ) )
			{
				i++;
			}
		}
		// radial2pi
		folder = "Histograms/Fdcs/scale/radial2pi/" + comblabels[j];
		cout << folder << endl;
		dir = dirnames[0] + dirnames[3] + combdirs[j];
		reset=kTRUE;
		while ( obj = TGo4Analysis::Instance()->NextMatchingObject ( search, folder, reset ) )
		{
			AsciiFilename = basename;
			reset = kFALSE;
			if ( ( obj->InheritsFrom ( "TH1" ) == kTRUE ) && ( SingleExportCutAscii ( ( TH1* ) obj, AsciiFilename, binary_end, dir ) == kTRUE ) )
			{
				i++;
			}
		}
		
	}
	cout << "*** " << __FILE__ << ": Saved " << i << " histograms to files\n";
	
    return kTRUE;
}
