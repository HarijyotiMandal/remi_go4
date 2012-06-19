/**
 * \file
 * \brief Script to export normalised Fdcs histograms into Ascii files
 */

/**
 * \brief Export Single Fdcs Histogram into ASCII file
 */
Bool_t SingleFdcsExportAscii(TH1* hist, TString &filename, Int_t binary_end, TString folder="", Double_t normalise=0., TString separator="\t") 
{
	Int_t i;
	Bool_t success=kFALSE;
	filename = folder + filename + hist->GetName() + ".dat";
	Double_t integral = hist->Integral(1, binary_end);
	Double_t binary_recoil = 0;
	if (normalise==0.)
		normalise = hist->Integral(1, binary_end);
	if (normalise!=0.)
	{
		ofstream file_out(filename);
		file_out << "# Output " << hist->ClassName() << ": " << hist->GetName() << " (" << hist->GetTitle() << ")\n";
		file_out << "# Total integral: " << integral << endl;
		file_out << "# Binary-to-recoil ratio: " << binary_recoil << endl;
		file_out << "# Last bin belonging to binary peak: " << binary_end << endl;
		file_out << "# All values divided (normalised) by " << normalise << endl << "#" << endl;
		if (hist->GetDimension()==1)
		{
			file_out << "# BinCenter" << separator << "Content" << separator << "BinHalfWidth" << separator << "Error" << separator << "SymmCont\n";
			for (i=1; i<=hist->GetNbinsX(); i++)
				file_out << hist->GetBinCenter(i) << separator << hist->GetBinContent(i)/normalise << separator << hist->GetBinWidth(i)/2 << separator << hist->GetBinError(i)/normalise << separator << (hist->GetBinContent(i)+hist->GetBinContent(hist->GetNbinsX()-i))/2/normalise << endl;
			if (i>1)
				success=kTRUE;
		}
		file_out.close();
	}
	if (success == kTRUE)
		cout << "*** " << __FILE__ << ": Histogram " << hist->GetName() << " written to " << filename << endl;
	return success;
}

/**
 * \brief Export function for Fdcs histograms
 *
 * This function exports given in ExportFdcsHistnames.txt.
 * \param title histogram title for analysis
 * \param normaliser normalising histogram number
 * \param folder destination folder
 * \param linestyle gnuplot linestyle
 * \param binary_end ...
*/
Bool_t ExportFdcs(TString title, TString normaliser="00", TString folder="", TString linestyle="010", Int_t binary_end = 18)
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
	vector<TString> histtitles (0);
	vector<Int_t> hist_use_accept (0);
	vector<Int_t> hist_mom_trans (0);
	TString in, in2;
	Bool_t in4, in5;
	ifstream file_in ("ExportFdcsHistnames.txt");
	while (file_in>>in>>in2>>in4>>in5)
	{
		histnames.push_back(in);
		histtitles.push_back(in2);
		hist_use_accept.push_back(in4);
		hist_mom_trans.push_back(in5);
	}
	file_in.close();

	// find normaliser
	TString search = histnames[0] + normaliser;
	if ( (obj = TGo4Analysis::Instance()->NextMatchingObject(search, "Histograms", reset)) && (obj->InheritsFrom("TH1") == kTRUE) )
	{
		normalise = (dynamic_cast<TH1*>(obj))->Integral(0, binary_end);
	}
	else
		normalise = 1.; // don't normalise plots if no normaliser is given/found

	// Get Condition arrays for angles and energies
	TGo4CondArray *con_angles = dynamic_cast<TGo4CondArray*>( TGo4Analysis::Instance()->NextMatchingObject("c_th_e1", "Conditions", kTRUE) );
	TGo4CondArray *con_energies = dynamic_cast<TGo4CondArray*>( TGo4Analysis::Instance()->NextMatchingObject("c_en_e2", "Conditions", kTRUE) );
	
	Text_t anglestring[50];
	Text_t energystring[50];
	Int_t MAXLINE = 500;
	TString filename, gpfilename, psfilename, gpcommand, pdffilename, condname;
	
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
		sprintf (anglestring, "(-%3.1f {/Symbol \\261} %3.1f)", (an_up+an_down)/2, (an_up-an_down)/2);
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
				filename = folder + histnames[hi] + an + en;
				gpfilename = folder + histnames[hi] + an + en + ".gp";
				psfilename = folder + histnames[hi] + an + en + ".ps";
				pdffilename = folder + histnames[hi] + an + en + ".pdf";
				condname = "_{" + histnames[hi] + "{" + an + en + "}}"; 
				
				ofstream out_gp (gpfilename);
				out_gp << "# Gnuplot script to plot Fdcs for aligned molecules" << endl;
				out_gp << "# Generated by GENERiC anaylsis code from a Go4 session" << endl;
				out_gp << endl;
				out_gp << "# Produces plots for " << histtitles[hi] << " plane" << endl;
				out_gp << "# Scattering angle: " << anglestring << endl;
				out_gp << "# Second electron energy: " << energystring << endl;
// 				if (normaliser.Length!=0)
				out_gp << "# Normalising histogram: " << normaliser << "; Value = " << normalise << endl;
				
				// Specify output
				out_gp << "reset" << endl;
				out_gp << "set macros" << endl;
				out_gp << "set terminal postscript landscape enhanced color" << endl;
				out_gp << "filename = \'" << filename << "\'" << endl;
				out_gp << "set output filename.\".ps\"" << endl << endl;;
	
				for (Int_t j=0; j<PlotTemplate.size(); j++)
					out_gp << PlotTemplate[j] << endl;
				
				// Mark areas of no acceptance
				if (hist_use_accept[hi])
				{
					out_gp << "set object 1 rect from 0, graph 0 to " << accept << ", graph 1 behind" << endl;
					out_gp << "set object 2 rect from " << 180.-accept << ", graph 0 to " << 180.+accept << ", graph 1 behind" << endl;
					out_gp << "set object 3 rect from " << 360.-accept << ", graph 0 to 360, graph 1 behind" << endl;
					using_value = "u 1:((abs(90 - int($1)%180 )<"; 
					using_value = using_value + static_cast<Long_t>(90.-accept-2.) + ")? $2*scaledata : 1/0 )";
					using_error = using_value + ":($4*scaledata)";
				}
				else
				{
					using_value = "u 1:($2*scaledata)";
					using_error = "u 1:($2*scaledata):($4*scaledata)";
				}
				
				// Insert arrow to indicate momentum transfer
				if (qtheta && hist_mom_trans[hi])
				{
					out_gp << "set arrow 1 from " << qtheta << ", graph 0 to " << qtheta << ", graph .2 arrowstyle 1" << endl;
					out_gp << "set label 1 \"q\" at " << qtheta+5 << ", graph .1" << endl;
				}
				
				out_gp << "set title \"" << histtitles[hi] << " plane, {/Symbol q}_{e1} = " << anglestring << "{/Symbol \\260}, E_{e2} = " << energystring << " eV  " << condname << "\"" << endl;
				
				search = histnames[hi] +  an + en;
				AsciiFilename = "";
				if ( (obj = TGo4Analysis::Instance()->NextMatchingObject(search, "Histograms", reset)) && (obj->InheritsFrom("TH1") == kTRUE) && (SingleFdcsExportAscii((TH1*)obj, AsciiFilename, binary_end, folder, normalise) == kTRUE) )
				{
					out_gp << "set clip" << endl;
					out_gp << endl;
					out_gp << "scaledata=1.0" << endl;
					out_gp << endl;
					out_gp << "plot \"" << AsciiFilename << "\" " << using_error << " title \"" << title << "\" with yerrorbars ls " << linestyle << endl << endl;
					out_gp << endl;
					out_gp << "# set term wxt enhanced" << endl;
					out_gp << "# replot" << endl << endl;
					out_gp << "# create pdf" << endl;
					// /* Todo  This is only a temporary workaround
					out_gp << "! ps2pdf @filename.ps @filename.pdf" << endl;
					i++;
				}
				
				// run gnuplot file
				out_gp.close();
				gpcommand = "gnuplot " + gpfilename;
				system (gpcommand.Data());
				cout << "*** " << __FILE__ << ": written and processed " << gpfilename << endl;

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