/**
 * \file
 * \brief Script to export normalised Fdcs histograms into Ascii files
 */

/**
 * \brief Export Single Fdcs Histogram into ASCII file
 */
Bool_t SingleFdcs3dExportAscii(TH1* hist, TString &filename, TString folder="", Double_t normalise=0., TString separator="\t") 
{
	Int_t i;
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
		file_out << "# Binary-to-recoil ratio: " << binary_recoil << endl;
		file_out << "# Total counts: " << hist->Integral(); << endl;
		file_out << "# All values divided (normalised) by " << normaliser << " (Maximum bin content)" << endl << "#" << endl;
		file_out << "# Long" << separator << "Lat" << separator << "Radius" << separator << "ErrorLong" << separator << "ErrorLat" << separator << "ErrorRadius" << endl;
		for (i=1; i <= hist->GetNbinsX(); i++)
		{
			LatCenter = 90-(hist->GetXaxis()->GetBinCenter(i)); // conversion from "physical" spherical coordinates into gnuplot's geographic ones
			LatWidth = hist->GetXaxis()->GetBinWidth(i)/2;
			for (j=1; j <= hist->GetNbinsY(); j++)
				file_out << hist->GetYaxis()->GetBinCenter(j) << separator << LatCenter << separator << hist->GetBinContent(i,j) << separator << hist->GetYaxis()->GetBinWidth(j)/2 << separator << LatWidth << separator << hist->GetBinError(i,j) << endl;
			if (j>1)
			{
				file_out << hist->GetYaxis()->GetBinCenter(1) << separator << LatCenter << separator << hist->GetBinContent(i,1) << separator << hist->GetYaxis()->GetBinWidth(1)/2 << separator << LatWidth << separator << hist->GetBinError(i,1) << endl; // replot first row of block to close PM3d surfaces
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


Bool_t ExportFdcs3d(TString title, TString folder="", TString linestyle="010")
{
/*#ifndef __GO4ANAMACRO__
	cout << "Macro can execute only in analysis" << endl;
	return kFALSE;
#endif*/
	Int_t i=0;
	Bool_t reset=kTRUE;
	TObject *obj;
	TString AsciiFilename="";
	Double_t normalise=0;
	
	// read file with histogram names
	vector<TString> histnames (0);
	vector<Int_t> hist_use_normalise (0);
	TString in;
	Bool_t in4;
	ifstream file_in ("ExportFdcs3dHistnames.txt");
	while (file_in>>in>>in4)
	{
		histnames.push_back(in);
		hist_use_normalise.push_back(in4);
	}
	file_in.close();

	// Get Condition arrays for angles and energies
	TGo4CondArray *con_angles = dynamic_cast<TGo4CondArray*>( TGo4Analysis::Instance()->NextMatchingObject("c_th_e1", "Conditions", kTRUE) );
	TGo4CondArray *con_energies = dynamic_cast<TGo4CondArray*>( TGo4Analysis::Instance()->NextMatchingObject("c_en_e2", "Conditions", kTRUE) );
	
	Text_t anglestring[50];
	Text_t energystring[50];
	Int_t MAXLINE = 500;
	TString gpfilename, psfilename, gpcommand;
	
	// read gnuplot template
	ifstream in_gp ("Fdcs3dPlotTemplate.gp");
	vector<TString> PlotTemplate (0);
	Text_t stin[500];
	while (in_gp.getline(stin,MAXLINE))
	{
		PlotTemplate.push_back(TString(stin));
	}
	in_gp.close();

	Double_t an_up, an_down, en_up, en_down, en_centre, accept, qtheta;
	TString using_value, using_error;
	for (Long_t an=0; an<con_angles->GetNumberOfConditions(); an++) // loop over angles
	{
		an_down =  (dynamic_cast<TGo4WinCond*>(con_angles->At(an)))->GetXLow();
		an_up =  (dynamic_cast<TGo4WinCond*>(con_angles->At(an)))->GetXUp();
		sprintf (anglestring, "(%3.1f {/Symbol \\261} %3.1f)", (an_up+an_down)/2, (an_up-an_down)/2);
		for (Long_t en=0; en<con_energies->GetNumberOfConditions(); en++) // loop over energies
		{
			en_down = (dynamic_cast<TGo4WinCond*>(con_energies->At(en)))->GetXLow();
			en_up = (dynamic_cast<TGo4WinCond*>(con_energies->At(en)))->GetXUp();
			en_centre = (en_up+en_down)/2;
			sprintf (energystring, "(%3.1f {/Symbol \\261} %3.1f)", en_centre, (en_up-en_down)/2);
			
			// calculate acceptance
			if (en_centre) 
				accept = TMath::ASin(.25/TMath::Sqrt(en_centre/13.6))*TMath::RadToDeg();
			else
				accept = 0;
			
			// Determine angle of q
			search = "Qtheta_"; search = search + an + en;
			if ( (obj = TGo4Analysis::Instance()->NextMatchingObject(search, "Histograms", kTRUE)) && (obj->InheritsFrom("TH1")) )
			{
				qtheta = (dynamic_cast<TH1*>(obj))->GetMean();
			}
			else
			{
				qtheta = 0;
			}
			
			for (Int_t hi=0; hi<histnames.size(); hi++) // loop over histograms
			{
				// prepare Gnuplot file
				gpfilename = folder + histnames[hi] + an + en + ".gp";
				psfilename = folder + histnames[hi] + an + en + ".ps";
				ofstream out_gp (gpfilename);
				out_gp << "# Gnuplot script to plot Fdcs for aligned molecules" << endl;
				out_gp << "# Generated by GENERiC anaylsis code from a Go4 session" << endl;
				out_gp << endl;
				out_gp << "# Produces plots for " << histtitles[hi] << " plane" << endl;
				out_gp << "# Scattering angle: " << anglestring << endl;
				out_gp << "# Second electron energy: " << energystring << endl;
// 				if (normaliser.Length!=0)
					out_gp << "# Normalising histogram: " << normaliser << endl;
				
				for (Int_t j=0; j<PlotTemplate.size(); j++)
					out_gp << PlotTemplate[j] << endl;
				
				// Mark areas of no acceptance
				if (hist_use_accept[hi])
				{
					out_gp << "set object rect from 0, graph 0 to " << accept << ", graph 1" << endl;
					out_gp << "set object rect from " << 180.-accept << ", graph 0 to " << 180.+accept << ", graph 1" << endl;
					out_gp << "set object rect from " << 360.-accept << ", graph 0 to 360, graph 1" << endl;
					using_value = "u 1:((abs(90 - int($1)%180 )<"; 
					using_value = using_value + static_cast<Long_t>(90.-accept-2.) + ")? $2 : 1/0 )";
					using_error = using_value + ":4";
				}
				else
				{
					using_value = "u 1:2";
					using_error = "u 1:2:4";
				}
				
				// Insert arrow to indicate momentum transfer
				if (qtheta)
				{
					out_gp << "set arrow from " << qtheta << ", graph 0 to " << qtheta << ", graph .2 arrowstyle 1" << endl;
					out_gp << "set label \"q\" at " << qtheta+5 << ", graph .1" << endl;
				}
				
				out_gp << "set title \"" << histtitles[hi] << " plane FDCS. scattering angle " << anglestring << "{/Symbol \\260}, second electron energy " << energystring << " eV\"" << endl;
				out_gp << "set output \"" << psfilename << "\"" << endl;
				
				search = histnames[hi] +  an + en;
				AsciiFilename = "";
				if ( (obj = TGo4Analysis::Instance()->NextMatchingObject(search, "Histograms", reset)) && (obj->InheritsFrom("TH1") == kTRUE) && (SingleFdcsExportAscii((TH1*)obj, AsciiFilename, binary_end, folder, normalise) == kTRUE) )
				{
					out_gp << "plot \"" << AsciiFilename << "\" " << using_value << " title \"" << title << "\" with lines ls " << linestyle << " , \\"<< endl;
					out_gp << "\"" << AsciiFilename << "\" " << using_error << " notitle with yerrorbars ls " << linestyle;
					i++;
				}
				
				// run gnuplot file
				out_gp.close();
				gpcommand = "gnuplot " + gpfilename;
				system (gpcommand.Data());
				cout << "***" << __FILE__ << ": written and processed " << gpfilename << endl;

			}
		}
	}
	
	
// 	while ( (obj = TGo4Analysis::Instance()->NextMatchingObject(search, "Histograms", reset) ) != 0 )
// 	{
// 		reset=kFALSE;
// 		AsciiFilename="";
// 		if ( (obj->InheritsFrom("TH1") == kTRUE) &&  (SingleFdcsExportAscii((TH1*)obj, AsciiFilename, binary_end, folder, normalise) == kTRUE) )
// 			i++;
// 	}
	cout << "*** " << __FILE__ << ": Saved " << i << " histograms to files\n";
	return kTRUE;
}