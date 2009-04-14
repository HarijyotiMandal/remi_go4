/**
 * \file
 * \brief Script to export normalised Fdcs histograms into Ascii files
 */

#include "ConfigFile.h"
#include "ConfigFile.cxx"
/**
 * \brief Export Single Fdcs Histogram into ASCII file
 */
Bool_t SingleFdcsExportAscii(TH1* hist, TString &filename, Int_t binary_end, TString folder="", Double_t normalise=0., TString separator="\t") 
{
	Int_t i;
	Bool_t success=kFALSE;
	filename = folder + filename + hist->GetName() + ".dat";
	if (normalise==0.)
		 normalise = hist->Integral(1, binary_end);
	if (normalise!=0.)
	{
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
	Double_t normalise;
	ConfigFile *FdcsConf = new ConfigFile ("Fdcs.conf");
	
	// read file with histogram names
	vector<TString> histnames (0);
	TString in;
	ifstream file_in ("ExportFdcsAlignedHistnames.txt");
	while (file_in>>in)
	{
		histnames.push_back(in);
	}
	file_in.close();
	
	Int_t num_alignment = use_alignments.Length();
	TString str_alignment[num_alignment];
	TString phi_mol[num_alignment];
	TString theta_mol[num_alignment];
	for (Int_t al=0; al<num_alignment; al++)
	{
		str_alignment[al] = TString(use_alignments(al,1));
		reset = kTRUE;
		
		// get Angles from ConfigFile
		fieldname = "align_mol_phi_" + str_alignment[al];
		phi_mol[al] = FdcsConf->read<TString>(fieldname.Data(), "0");
		fieldname = "align_mol_theta_" + str_alignment[al];
		theta_mol[al] = FdcsConf->read<TString>(fieldname.Data(), "0");
		
		// find normaliser
		TString search = histnames[0] + str_alignment[al] + normaliser;
		if ( (obj = TGo4Analysis::Instance()->NextMatchingObject(search, "Histograms", reset)) && (obj->InheritsFrom("TH1") == kTRUE) )
		{
			normalise = dynamic_cast<TH1*>(obj)->Integral(0, binary_end);
		}
	}
	
	
/*	while ( (obj = TGo4Analysis::Instance()->NextMatchingObject(search, "Histograms", reset) ) != 0 )
	{
		reset=kFALSE;
		if ( (obj->InheritsFrom("TH1") == kTRUE) &&  (SingleFdcsExportAscii((TH1*)obj, AsciiFilename, binary_end, folder) == kTRUE) )
			i++;
	}*/
	cout << "*** " << __FILE__ << ": Saved " << i << " histograms to files\n";
	return kTRUE;
}