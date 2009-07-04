/**
 * \file
 * \brief Script to export normalised Fdcs histograms into Ascii files
 */

/**
 * \brief Export Single Fdcs Histogram into ASCII file
 */
Bool_t SingleFdcsExportAsciiAl(TH1* hist, TString &filename, Int_t binary_end, TString folder="", Double_t normalise=0., TString separator="\t") 
{
	Int_t i;
	Bool_t success=kFALSE;
	filename = folder + filename + hist->GetName() + ".dat";
	Double_t binary_recoil = hist->Integral(1, binary_end)/binary_end/(hist->Integral(binary_end+1, hist->GetNbinsX())/(hist->GetNbinsX()-binary_end));
	if (normalise==0.)
		 normalise = hist->Integral(1, binary_end);
	if (normalise!=0.)
	{
		ofstream file_out(filename);
		file_out << "# Output " << hist->ClassName() << ": " << hist->GetName() << " (" << hist->GetTitle() << ")\n";
		file_out << "# Binary-to-recoil ratio: " << binary_recoil << endl;
		file_out << "# Last bin belonging to binary peak: " << binary_end << endl;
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
	}
	if (success == kTRUE)
		cout << "*** " << __FILE__ << ": Histogram " << hist->GetName() << " written to " << filename << endl;
	return success;
}


Bool_t ExportFdcsAligned(TString use_alignments="0", TString normaliser="00", TString folder="", Int_t binary_end = 18)
{
/*#ifndef __GO4ANAMACRO__
	cout << "Macro can execute only in analysis" << endl;
	return kFALSE;
#endif*/
	Int_t i=0; // Export counter
	Bool_t reset=kTRUE;
	TObject *obj;
	TString AsciiFilename="", fieldname;
// 	ConfigFile *FdcsConf = new ConfigFile ("Fdcs.conf");
	
	// read file with histogram names
	vector<TString> histnames (0);
	vector<TString> histnames_av (0);
	vector<TString> histtitles (0);
	vector<Int_t> hist_use_accept (0);
	TString in, in2, in3;
	Bool_t in4;
	ifstream file_in ("ExportFdcsAlignedHistnames.txt");
	while (file_in>>in>>in2>>in3>>in4)
	{
		histnames.push_back(in);
		histnames_av.push_back(in2);
		histtitles.push_back(in3);
		hist_use_accept.push_back(in4);
	}
	file_in.close();
	
	TString delim = "_";
	TObjArray* str_align = use_alignments.Tokenize(delim);
	Int_t num_alignment = str_align->GetEntriesFast();
	TArrayD normalise (num_alignment);
	Double_t normalise_av=0;
	TString str_alignment[num_alignment];
	TString phi_mol[num_alignment];
	TString theta_mol[num_alignment];
	TString linestyle[num_alignment];
	TString tester, search;
	for (Int_t al=0; al<num_alignment; al++)
	{
		str_alignment[al] = (dynamic_cast<TObjString*>(str_align->At(al)))->String();
		reset = kTRUE;
		
		// get Angles from TextFile
		tester = 0;
		ifstream alignment_file ("ExportFdcsAlignments.txt");
		while ( (tester != str_alignment[al]) && (alignment_file >> tester))
		{ alignment_file >> phi_mol[al] >> theta_mol[al] >> linestyle[al]; 
		}
		if (alignment_file.eof()) 
		{
			theta_mol[al]="?";
			phi_mol[al]="?";
		}
		alignment_file.close();
		
		// find normaliser
		search = histnames[0] + str_alignment[al] + normaliser;
		if ( (obj = TGo4Analysis::Instance()->NextMatchingObject(search, "Histograms", reset)) && (obj->InheritsFrom("TH1") == kTRUE) )
		{
			normalise[al] = (dynamic_cast<TH1*>(obj))->Integral(0, binary_end);
		}
		else 
			normalise[al] = 1.; // don't normalise plots if no normaliser is given/found
	}
	
	// find normaliser for averaged plot
	search = histnames_av[0] + normaliser;
	if ( (obj = TGo4Analysis::Instance()->NextMatchingObject(search, "Histograms", reset)) && (obj->InheritsFrom("TH1") == kTRUE) )
	{
		normalise_av = (dynamic_cast<TH1*>(obj))->Integral(0, binary_end);
	}
	else 
		normalise_av = 1.; // don't normalise plots if no normaliser is given/found
	
	// Get Condition arrays for angles and energies
	TGo4CondArray *con_angles = dynamic_cast<TGo4CondArray*>( TGo4Analysis::Instance()->NextMatchingObject("O_c_scat", "Conditions", kTRUE) );
	TGo4CondArray *con_energies = dynamic_cast<TGo4CondArray*>( TGo4Analysis::Instance()->NextMatchingObject("O_c_enE2", "Conditions", kTRUE) );
	
	Text_t anglestring[50];
	Text_t energystring[50];
	Int_t MAXLINE = 500;
	TString gpfilename, psfilename, gpcommand;
	
	// get uncertainty of molecular orientation
	TRemiFdcsParameter *para_fdcs = dynamic_cast<TRemiFdcsParameter*>( TGo4Analysis::Instance()->NextMatchingObject("Par fdcs", "Parameters", kTRUE) );
	Long_t AngleTolerance = static_cast<Long_t>(para_fdcs->AlignedAxisTol);
	Long_t OuOfPlane = static_cast<Long_t>(para_fdcs->OutOfPlane);
	
	// get ion momentum condition
	TGo4WinCond *con_ion = dynamic_cast<TGo4WinCond*>( TGo4Analysis::Instance()->NextMatchingObject("O_c_IonMom", "Conditions", kTRUE) );
	
	// read gnuplot template
	ifstream in_gp ("FdcsPlotTemplate.gp");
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
			accept = TMath::ASin(.25/TMath::Sqrt(en_centre/13.6))*TMath::RadToDeg();
			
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
				gpfilename = folder + histnames_av[hi] + an + en + ".gp";
				psfilename = folder + histnames_av[hi] + an + en + ".ps";
				ofstream out_gp (gpfilename);
				out_gp << "# Gnuplot script to plot Fdcs for aligned molecules" << endl;
				out_gp << "# Generated by GENERiC anaylsis code from a Go4 session" << endl;
				out_gp << endl;
				out_gp << "# Produces plots for " << histtitles[hi] << " plane" << endl;
				out_gp << "# Scattering angle: " << anglestring << endl;
				out_gp << "# Second electron energy: " << energystring << endl;
				out_gp << "# Normalising histogram: " << normaliser << endl;
				out_gp << "# Maximum second electron out-of-plane angle: " << OuOfPlane << endl;
				out_gp << "#" << endl;
				out_gp << "# Angular tolerance for molecular alignment: p/m " << AngleTolerance << endl;
				out_gp << "# Using ions with " << con_ion->GetXLow() << " to " << con_ion->GetXUp() << " a.u." << endl;
				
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
				
					// Insert arrow to indicate momentum transfer
					if (qtheta)
					{
						out_gp << "set arrow from " << qtheta << ", graph 0 to " << qtheta << ", graph .2 arrowstyle 1" << endl;
						out_gp << "set label \"q\" at " << qtheta+5 << ", graph .1" << endl;
					}
				
				}
				else
				{
					using_value = "u 1:2";
					using_error = "u 1:2:4";
				}
				
				out_gp << "set title \"" << histtitles[hi] << " plane FDCS. scattering angle " << anglestring << "{/Symbol \\260}, second electron energy " << energystring << " eV\"" << endl;
				out_gp << "set label 10 \"p_{H^+} = " << con_ion->GetXLow() << "..." << con_ion->GetXUp() << " a.u.\\n {/Symbol v}  = " << 2*AngleTolerance << "{/Symbol \\260}\"" << endl;
				out_gp << "set output \"" << psfilename << "\"" << endl;
				out_gp << "plot ";

				// save all ascii files and write corresponding line to gnuplot file
				// start with average
				search = histnames_av[hi] +  an + en;
				AsciiFilename = "";
				if ( (obj = TGo4Analysis::Instance()->NextMatchingObject(search, "Histograms", reset)) && (obj->InheritsFrom("TH1") == kTRUE) && (SingleFdcsExportAsciiAl((TH1*)obj, AsciiFilename, binary_end, folder, normalise_av) == kTRUE) )
				{
					out_gp << "\"" << AsciiFilename << "\" " << using_value << " title \"Average alignment\" with lines ls 10000 , \\"<< endl;
					out_gp << "\"" << AsciiFilename << "\" " << using_error << " notitle with yerrorbars ls 10000 ";
					i++;
				}
				else
				{
					out_gp << "1/0 notitle";
				}
				
				// now the aligned ones
				for (Int_t al=0; al<num_alignment; al++)
				{
					search = histnames[hi] + str_alignment[al] + an + en;
					AsciiFilename = "";
					if ( (obj = TGo4Analysis::Instance()->NextMatchingObject(search, "Histograms", reset)) && (obj->InheritsFrom("TH1") == kTRUE) && (SingleFdcsExportAsciiAl((TH1*)obj, AsciiFilename, binary_end, folder, normalise[al]) == kTRUE) )
					{
						out_gp << ", \\" << endl;
						out_gp << "\"" << AsciiFilename << "\" " << using_error << " title \"{/Symbol f}_M = " << phi_mol[al] << "{/Symbol \\260} {/Symbol q}_M = " << theta_mol[al] << "{/Symbol \\260}\" with errorlines ls " << linestyle[al];
// 						out_gp << "\"" << AsciiFilename << "\" " << using_error << " notitle with yerrorbars ls " << linestyle[al];
						i++;
					}
				}
				
				// run gnuplot file
				out_gp.close();
				gpcommand = "gnuplot " + gpfilename;
				system (gpcommand.Data());
				cout << "***" << __FILE__ << ": written and processed " << gpfilename << endl;
			}
		}
	}
	
	
/*	while ( (obj = TGo4Analysis::Instance()->NextMatchingObject(search, "Histograms", reset) ) != 0 )
	{
		reset=kFALSE;
		if ( (obj->InheritsFrom("TH1") == kTRUE) &&  (SingleFdcsExportAsciiAl((TH1*)obj, AsciiFilename, binary_end, folder) == kTRUE) )
			i++;
	}*/
	cout << "*** " << __FILE__ << ": Saved " << i << " histograms to files\n";
	return kTRUE;
}