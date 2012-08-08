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
 * \brief Export Single Fdcs Histogram into ASCII file
 */
Bool_t Single3dExportAscii(TH1* hist, TString &filename, TString folder="", Double_t normalise=0., TString separator="\t") 
{
	Int_t i,j;
	Double_t LatCenter, LatWidth;
	Bool_t success=kFALSE;
	Double_t normaliser;
	filename = folder + filename + hist->GetName() + ".dat";
	if (normalise==0.)
		normaliser = 1;
	else
		normaliser = hist->GetMaximum();
	if ( (normaliser!=0.) && (hist->GetDimension()==2) )
	{
		ofstream file_out(filename);
		file_out << "# Output " << hist->ClassName() << ": " << hist->GetName() << " (" << hist->GetTitle() << ")\n";
		file_out << "# Total counts: " << hist->Integral() << endl;
		file_out << "# All values divided (normalised) by " << normaliser << " (Maximum bin content)" << endl << "#" << endl;
		file_out << "# X" << separator << "Y" << separator << "Counts" << separator << "ErrorX" << separator << "ErrorY" << separator << "ErrorRadius" << endl;
		for (i=1; i <= hist->GetNbinsY(); i++)
		{
// 			LatCenter = 90-(hist->GetXaxis()->GetBinCenter(i)); // conversion from "physical" spherical coordinates into gnuplot's geographic ones
			LatWidth = hist->GetXaxis()->GetBinWidth(i)/2;
			for (j=1; j <= hist->GetNbinsX(); j++)
				file_out << hist->GetXaxis()->GetBinCenter(j) << separator << hist->GetYaxis()->GetBinCenter(i) << separator << hist->GetBinContent(j,i)/normaliser << separator << hist->GetXaxis()->GetBinWidth(j)/2 << separator << LatWidth << separator << hist->GetBinError(j,i)/normaliser << endl;
			if (j>1)
			{
				file_out << hist->GetXaxis()->GetBinCenter(1) << separator << hist->GetYaxis()->GetBinCenter(i) << separator << hist->GetBinContent(j,1)/normaliser << separator << hist->GetXaxis()->GetBinWidth(1)/2 << separator << LatWidth << separator << hist->GetBinError(j,1)/normaliser << endl; // replot first row of block to close PM3d surfaces
				file_out << endl; // produce a blank line after each set of Ybins for a certain Xbin
			}
		}
		if (i>1)
			success=kTRUE;
		file_out.close();
	}
	if (success == kTRUE)
		cout << "*** " << __FILE__ << ": Histogram " << hist->GetName() << " written to " << filename << endl;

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
    TString search;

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
		search = basename + "*";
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
		
		// 2D coplanar
		folder = "Histograms/Fdcs/scale/2D";
		dir = dirnames[0];
		search = "Pzr_overl*";
		reset=kTRUE;
		while( obj = TGo4Analysis::Instance()->NextMatchingObject ( search , folder, reset ) )
		{
			reset = kFALSE;
			Single3dExportAscii ( ( TH1* ) obj, "", dir ) ;
		}
	}

	
	cout << "*** " << __FILE__ << ": Saved " << i << " histograms to files\n";
	
	return kTRUE;
}
