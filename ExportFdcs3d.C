/**
 * \file
 * \brief Script to export normalised Fdcs histograms into Ascii files
 *
 * The Histnames.txt file must end with a newline!!!!
 */

/**
 * \brief Export Single Fdcs Histogram into ASCII file
 */
Bool_t SingleFdcs3dExportAscii(TH1* hist, TString &filename, TString folder="", Double_t normalise=0., TString separator="\t") 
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
		file_out << "# Long" << separator << "Lat" << separator << "Radius" << separator << "ErrorLong" << separator << "ErrorLat" << separator << "ErrorRadius" << endl;
		for (i=1; i <= hist->GetNbinsX(); i++)
		{
			LatCenter = 90-(hist->GetXaxis()->GetBinCenter(i)); // conversion from "physical" spherical coordinates into gnuplot's geographic ones
			LatWidth = hist->GetXaxis()->GetBinWidth(i)/2;
			for (j=1; j <= hist->GetNbinsY(); j++)
				file_out << hist->GetYaxis()->GetBinCenter(j) << separator << LatCenter << separator << hist->GetBinContent(i,j)/normaliser << separator << hist->GetYaxis()->GetBinWidth(j)/2 << separator << LatWidth << separator << hist->GetBinError(i,j)/normaliser << endl;
			if (j>1)
			{
				file_out << hist->GetYaxis()->GetBinCenter(1) << separator << LatCenter << separator << hist->GetBinContent(i,1)/normaliser << separator << hist->GetYaxis()->GetBinWidth(1)/2 << separator << LatWidth << separator << hist->GetBinError(i,1)/normaliser << endl; // replot first row of block to close PM3d surfaces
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
	vector<TString> views (0);
	vector<TString> asciinames (0);
	vector<Int_t> hist_use_normalise (0);
	TString in,in2,in3;
	Bool_t in4;
	ifstream file_in ("ExportFdcs3dHistnames.txt");
	while (file_in>>in>>in2>>in3>>in4)
	{
		histnames.push_back(in);
		views.push_back(in2);
		asciinames.push_back(in3);
		hist_use_normalise.push_back(in4);
	}
	file_in.close();

	// Get Condition arrays for angles and energies
	TGo4CondArray *con_angles = dynamic_cast<TGo4CondArray*>( TGo4Analysis::Instance()->NextMatchingObject("c_th_e1", "Conditions", kTRUE) );
	TGo4CondArray *con_energies = dynamic_cast<TGo4CondArray*>( TGo4Analysis::Instance()->NextMatchingObject("c_en_e2", "Conditions", kTRUE) );
	
	Text_t anglestring[50];
	Text_t energystring[50];
	Int_t MAXLINE = 500;
	TString gpfilename, psfilename, pdfilename, gpcommand, search;
	
	// read gnuplot template
	ifstream in_gp ("Fdcs3dPlotTemplate.gp");
	vector<TString> PlotTemplate (0);
	Text_t stin[500];
	while (in_gp.getline(stin,MAXLINE))
	{
		PlotTemplate.push_back(TString(stin));
	}
	in_gp.close();

	Double_t an_up, an_down, an_centre, en_up, en_down, en_centre, accept, qtheta, qx, qz, scatx, scatz;
	TString using_value, using_error;
	for (Long_t an=0; an<con_angles->GetNumberOfConditions(); an++) // loop over angles
	{
		an_down =  (dynamic_cast<TGo4WinCond*>(con_angles->At(an)))->GetXLow();
		an_up =  (dynamic_cast<TGo4WinCond*>(con_angles->At(an)))->GetXUp();
		an_centre = (an_down + an_up) /2;
		sprintf (anglestring, "(%3.1f {/Symbol \\261} %3.1f)", an_centre, (an_up-an_down)/2);
		for (Long_t en=0; en<con_energies->GetNumberOfConditions(); en++) // loop over energies
		{
			en_down = (dynamic_cast<TGo4WinCond*>(con_energies->At(en)))->GetXLow();
			en_up = (dynamic_cast<TGo4WinCond*>(con_energies->At(en)))->GetXUp();
			en_centre = (en_up+en_down)/2;
			sprintf (energystring, "(%3.1f {/Symbol \\261} %3.1f)", en_centre, (en_up-en_down)/2);
			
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
				gpfilename = folder + asciinames[hi] + histnames[hi] + an + en + ".gp";
				psfilename = folder + asciinames[hi] + histnames[hi] + an + en + ".ps";
				pdfilename = folder + asciinames[hi] + histnames[hi] + an + en + ".pdf";
				ofstream out_gp (gpfilename);
				out_gp << "# Gnuplot script to plot 3-dimensional Fdcs" << endl;
				out_gp << "# Generated by GENERiC anaylsis code from a Go4 session" << endl;
				out_gp << endl;
				out_gp << "# Scattering angle: " << anglestring << endl;
				out_gp << "# Second electron energy: " << energystring << endl;
				
				for (Int_t j=0; j<PlotTemplate.size(); j++)
					out_gp << PlotTemplate[j] << endl;
				
				using_value = "u 1:2:3:3";
				
				// Insert arrow to indicate momentum transfer
				if (qtheta)
				{
					out_gp << "# Polar angle of q: " << qtheta << endl;
					Double_t qx = TMath::Sin(qtheta*TMath::DegToRad());
					Double_t qz = TMath::Cos(qtheta*TMath::DegToRad());
					out_gp << "set arrow from 0,0,0 to " << qx << ",0," << qz << " arrowstyle 1" << endl;
					out_gp << "set label \"q\" at " << (qx+.05) << ",0," << qz << " front" << endl;
// 					out_gp << "set arrow from 0,0,0 to 0, " << qtheta << ",1 arrowstyle 1" << endl;
// 					out_gp << "set label \"q\" at " << qtheta+5 << ", graph .1" << endl;
				}
				
				// Insert arrow for scattered projectile
				Double_t scatx = -.5*TMath::Sin(an_centre*TMath::DegToRad());
				Double_t scatz = .5*TMath::Cos(an_centre*TMath::DegToRad());
				out_gp << "set arrow from 0,0,0 to " << scatx << ",0," << scatz << " arrowstyle 1" << endl;
				out_gp << "set label \"p_{e1}\" at " << (scatx-.25) << ",0," << (scatz-.02) << " front" << endl;
				
				// Set plot title and output file
				out_gp << "set label 10 \"{/Symbol q}_{e1} = " << anglestring << "{/Symbol \\260}\\nE_{e2} = " << energystring << " eV\"" << endl;
				out_gp << "set label 20 \"" << title << "\"" << endl;
				out_gp << "set output \"" << psfilename << "\"" << endl;
				
				// Set viewpoint
				out_gp << "set view " << views[hi] << endl;
				
				// Export Ascii
				search = histnames[hi] + an + en;
				AsciiFilename = "";
				if ( (obj = TGo4Analysis::Instance()->NextMatchingObject(search, "Histograms", reset)) && (obj->InheritsFrom("TH1") == kTRUE) && (SingleFdcs3dExportAscii((TH1*)obj, AsciiFilename, folder, 1) == kTRUE) )
				{
					out_gp << "splot \"" << AsciiFilename << "\" " << using_value << " notitle with pm3d" << endl;
					out_gp << "# create pdf" << endl;
					out_gp << "!ps2pdf " << psfilename << " " << pdfilename << endl;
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