//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This class generates some spectra containing momentum and energy sums
//----------------------------------------------------------------
#include "TRemiCalcProcSumSpectra.h"

#include "TRandom3.h"

/**
 * \brief Default constructor. Not used.
 */
TRemiCalcProcSumSpectra::TRemiCalcProcSumSpectra()
{
}

/**
 * \brief Principal constructor with Config File input
 */
TRemiCalcProcSumSpectra::TRemiCalcProcSumSpectra(ConfigFile *CalcConf, TString IonString, TString ElectronString)
{
	TString basefolder = "Calc", folder, hname, htitle, hxtitle, hytitle, basename, fieldname, paraname;
//	Long_t i;	

	//----------------------------------------------------//
	// Load options and constants from configuration file //
	//----------------------------------------------------//

	fieldname = "num_" + IonString;
	mNumIon = CalcConf->read (fieldname.Data(), 1);
	fieldname = "num_" + ElectronString;
	mNumElec = CalcConf->read (fieldname.Data(), 2);

	TString parname_global = CalcConf->read<std::string> ("calc_parname_global", "Par analysis global");

	// Constants for energy sum spectra
	Double_t hist_esum_min = CalcConf->read ("calc_hist_esum_min", 0.);  // Todo: reading the .conf data is not working
	Double_t hist_esum_max = CalcConf->read ("calc_hist_esum_max", 30.);
	Int_t hist_esum_bins = CalcConf->read ("calc_hist_esum_bins", 210);

	// Constants for momentum sum spectra
	Double_t hist_sum_pz_min = CalcConf->read ("calc_hist_sum_pz_min", -1.);
	Double_t hist_sum_pz_max = CalcConf->read ("calc_hist_sum_pz_max", 1.);
	Int_t hist_sum_pz_bins = CalcConf->read ("calc_hist_sum_pz_bins", 100);

	Double_t hist_sum_pr_max = CalcConf->read ("calc_hist_sum_pr_max", 1.);
	Double_t hist_sum_pr_min = -1 * hist_sum_pr_max;
	Int_t hist_sum_pr_bins = CalcConf->read ("calc_hist_sum_pr_bins", 100);
	
	fieldname = basename + "hist_energy_min";
	Double_t electron_hist_energy_min = CalcConf->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_energy_max";
	Double_t electron_hist_energy_max = CalcConf->read(fieldname.Data(), 30.);
	fieldname = basename + "hist_energy_bins";
	Int_t electron_hist_energy_bins = CalcConf->read(fieldname.Data(), 210);
	
	fieldname = basename + "hist_pr" + "_max";
	Double_t electron_hist_pr_max = CalcConf->read(fieldname.Data(), 1.5);
	fieldname = basename + "hist_pr" + "_bins";
	Double_t electron_hist_pr_bins = CalcConf->read(fieldname.Data(), 400);	

	// Constants for ion momentum spectra
	basename = "calc_" + IonString + "_";

	fieldname = basename + "shortname";
	TString ion_short = CalcConf->read<TString> (fieldname.Data(), "i");
	fieldname = basename + "longname";
	TString ion_long = CalcConf->read<std::string> (fieldname.Data(), "ion");

	fieldname = basename + "hist_pz_min";
	Double_t ion_hist_pz_min = CalcConf->read(fieldname.Data(), -1.);
	fieldname = basename + "hist_pz_max";
	Double_t ion_hist_pz_max = CalcConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_pz_bins";
	Int_t ion_hist_pz_bins = CalcConf->read(fieldname.Data(), 100);

	fieldname = basename + "hist_pr_max";
	Double_t ion_hist_pr_max = CalcConf->read(fieldname.Data(), 1.);
	Double_t ion_hist_pr_min = -1 * ion_hist_pr_max;
	fieldname = basename + "hist_pr_bins";
	Int_t ion_hist_pr_bins = CalcConf->read(fieldname.Data(), 100);

	// Constants for electrons
	basename = "calc_" + ElectronString + "_";

	fieldname = basename + "shortname";
	TString electron_short = CalcConf->read<TString> (fieldname.Data(), "e");
	fieldname = basename + "longname";
	TString electron_long = CalcConf->read<std::string> (fieldname.Data(), "electron");

	fieldname = basename + "hist_pz_min";
	Double_t electron_hist_pz_min = CalcConf->read(fieldname.Data(), -1.);
	fieldname = basename + "hist_pz_max";
	Double_t electron_hist_pz_max = CalcConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_pz_bins";
	Int_t electron_hist_pz_bins = CalcConf->read(fieldname.Data(), 100);


	//-------------------//
	// Create histograms //
	//-------------------//

	// Momentum sum histograms
	folder = basefolder + "/Coincidence/Momentum_Energy";


	  hname = "Pzsum";
	  htitle = "Longitudinal momentum sum of all charged particles";
	  fPz_sum = MakeH1<TH1I> (hname, htitle, hist_sum_pz_bins, hist_sum_pz_min, hist_sum_pz_max, folder, "Pz_sum [a.u.]");

	  hname = "Pxsum";
	  htitle = "X momentum sum of all charged particles";
	  fPx_sum = MakeH1<TH1I> ("Pxsum", htitle, 2*hist_sum_pr_bins, hist_sum_pr_min, hist_sum_pr_max, folder, "Px_sum [a.u.]");

	  hname = "Pysum";
	  htitle = "Y momentum sum of all charged particles";
	  fPy_sum = MakeH1<TH1I> ("Pysum", htitle, 2*hist_sum_pr_bins, hist_sum_pr_min, hist_sum_pr_max, folder, "Py_sum [a.u.]");

	  hname = "Pz_" + ion_short + "1_Pzsum";
	  htitle = "Longitudinal momentum of " + ion_long + " 1? vs. momentum sum of all charged particles";
	  fPz_Pzsum = MakeH2<TH2I> (hname, htitle, hist_sum_pz_bins, hist_sum_pz_min, hist_sum_pz_max, ion_hist_pz_bins, ion_hist_pz_min, ion_hist_pz_max, folder, "Pz_sum [a.u.]", "Pz_i [a.u.]");

	  hname = "Px_" + ion_short + "1_Pxsum";
	  htitle = "X-direction: momentum " + ion_long + " 1? vs. momentum sum of all charged particles";
	  fPx_Pxsum = MakeH2<TH2I> (hname, htitle, 2*hist_sum_pr_bins, hist_sum_pr_min, hist_sum_pr_max, 2*ion_hist_pr_bins, ion_hist_pr_min, ion_hist_pr_max, folder, "Px_sum [a.u.]", "Px_i");
	  
	  hname = "Py_" + ion_short + "1_Pysum";
	  htitle = "Y-direction: momentum " + ion_long + " 1? vs. momentum sum of all charged particles";
	  fPy_Pysum = MakeH2<TH2I> (hname, htitle, 2*hist_sum_pr_bins, hist_sum_pr_min, hist_sum_pr_max, 2*ion_hist_pr_bins, ion_hist_pr_min, ion_hist_pr_max, folder, "Py_sum [a.u.]", "Py_i");

	  
	  

	if(mNumElec > 0)
	{
	  hname = "Pz_" + ion_short + "1_Pz_" + electron_short + "sum";
	  htitle = "Z-direction: " + ion_long + " 1 momentum vs. " + electron_long + " sum momentum";
	  fPzr_Pzesum = MakeH2<TH2I> (hname, htitle, hist_sum_pz_bins, hist_sum_pz_min, hist_sum_pz_max, ion_hist_pz_bins, ion_hist_pz_min, ion_hist_pz_max, folder, "Pz_e_sum [a.u.]", "Pz_i1 [a.u.]");

	  hname = "Px_" + ion_short + "1_Px_" + electron_short + "sum";
	  htitle = "X-direction: " + ion_long + " 1 momentum vs. " + electron_long + " sum momentum";
	  fPxr_Pxesum = MakeH2<TH2I> (hname, htitle, 2*hist_sum_pr_bins, hist_sum_pr_min, hist_sum_pr_max, 2*ion_hist_pr_bins, ion_hist_pr_min, ion_hist_pr_max, folder, "Px_e_sum [a.u.]", "Px_i1 [a.u.]");
	
	  hname = "Py_" + ion_short + "1_Py_" + electron_short + "sum";
	  htitle = "Y-direction: " + ion_long + " 1 momentum vs. " + electron_long + " sum momentum";
	  fPyr_Pyesum = MakeH2<TH2I> (hname, htitle, 2*hist_sum_pr_bins, hist_sum_pr_min, hist_sum_pr_max, 2*ion_hist_pr_bins, ion_hist_pr_min, ion_hist_pr_max, folder, "Py_e_sum [a.u.]", "Py_i1 [a.u.]");
	}




	// Energy sum spectra
	
	folder = basefolder + "/Ion_Electron/Energy";

	if(mNumElec > 0)
	{
	  fEn_Pz = std::vector <TH2I*> (mNumElec);	  
	  fEn_Px = std::vector <TH2I*> (mNumElec);	  
	  fEn_Py = std::vector <TH2I*> (mNumElec);	  
	
	  for (Long_t i=0; i<mNumElec; i++)
	  {	  
	    hname = "En_" + electron_short + (i+1) + "_Pz_" + electron_short + (i+1);
	    htitle = "Longitudinal momentum of " + electron_long + (i+1) + "Energy of " + electron_long + (i+1);
	    fEn_Pz[i] = MakeH2<TH2I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, folder, "En_e [eV]", "Pz_e [au]");

	    hname = "En_" + electron_short + (i+1) + "_Px_" + electron_short + (i+1);
	    htitle = "X momentum of " + electron_long + (i+1) + "Energy of " + electron_long + (i+1);
	    fEn_Px[i] = MakeH2<TH2I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, folder, "En_e [eV]", "Px_e [au]");
	    
	    hname = "En_" + electron_short + (i+1) + "_Py_" + electron_short + (i+1);
	    htitle = "Y momentum of " + electron_long + (i+1) + "Energy of " + electron_long + (i+1);
	    fEn_Py[i] = MakeH2<TH2I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, folder, "En_e [eV]", "Py_e [au]");
	  }
	}

	
	folder = basefolder + "/Coincidence/Momentum_Energy";	
	
	if(mNumElec > 1)
	{
	    hname = "En_esum";
	    htitle = "Energy sum of " + electron_long + "s";
	    fE_esum = MakeH1<TH1I> (hname, htitle, hist_esum_bins, hist_esum_min, hist_esum_max, folder, "En_e_sum [eV]");
	    
	    hname = "En_" + electron_short + "sum_Pz_" + electron_short + "1";
	    htitle = "Z momentum of " + electron_long + " 1 vs. Energy sum";
	    fEn_esum_Pz = MakeH2<TH2I> (hname, htitle, hist_esum_bins, hist_esum_min, hist_esum_max, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, folder, "En_e_sum [eV]", "Pz_e1 [au]");

	    hname = "En_" + electron_short + "sum_Px_" + electron_short + "1";
	    htitle = "X momentum of " + electron_long + " 1 vs. Energy sum";
	    fEn_esum_Px = MakeH2<TH2I> (hname, htitle, hist_esum_bins, hist_esum_min, hist_esum_max, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, folder, "En_esum [eV]", "Px_e1 [au]");

	    hname = "En_" + electron_short + "sum_Py_" + electron_short + "1";	  
	    htitle = "Y momentum of " + electron_long + " 1 vs. Energy sum";
	    fEn_esum_Py = MakeH2<TH2I> (hname, htitle, hist_esum_bins, hist_esum_min, hist_esum_max, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, folder, "En_esum [eV]", "Py_e1 [au]");
	}

	

	//------------------------//
	// Creation of conditions //
	//------------------------//
	if(mNumElec > 0)		// Added to treat case: mNumElec = 0. A.F. 01.06.11
	{
	  fcon_PzSum= MakeWinCon("c_PzSum", "Condition Z momentum sum", hist_sum_pz_min, hist_sum_pz_max, "Pzsum", "Calc");
	  fcon_PxSum= MakeWinCon("c_PxSum", "Condition X momentum sum", hist_sum_pr_min, hist_sum_pr_max, "Pxsum", "Calc");
	  fcon_PySum= MakeWinCon("c_PySum", "Condition Y momentum sum", hist_sum_pr_min, hist_sum_pr_max, "Pysum", "Calc");
	}

	//----------------------//
	// Creation of pictures //
	//----------------------//
	if(mNumElec > 0)		// Added to treat case: mNumElec = 0. A.F. 01.06.11
	
	{
	  fPicPzSums = MakePicture("PicPzSums", "Z momentum sums", basefolder+"/mom"+"/sum", 2, 2);
	  AddHistToPicture(fPz_Pzsum, fPicPzSums, 0, 0);
	  AddTF1LineToPicture(0, ion_hist_pz_min, 0, ion_hist_pz_max, fPicPzSums, 0, 0);
	  AddHistToPicture(fPzr_Pzesum, fPicPzSums, 0, 1);
	  AddTF1LineToPicture(hist_sum_pz_min, -hist_sum_pz_min, hist_sum_pz_max, -hist_sum_pz_max, fPicPzSums, 0, 1);
	  AddCondToPicture(fcon_PzSum, fPicPzSums, 1, 0);
	  
	  fPicPxSums = MakePicture("PicPxSums", "X momentum sums", basefolder+"/mom"+"/sum", 2, 2);
	  AddHistToPicture(fPx_Pxsum, fPicPxSums, 0, 0);
	  AddTF1LineToPicture(0, ion_hist_pr_min, 0, ion_hist_pr_max, fPicPxSums, 0, 0);
	  AddHistToPicture(fPxr_Pxesum, fPicPxSums, 0, 1);
	  AddTF1LineToPicture(hist_sum_pr_min, -hist_sum_pr_min, hist_sum_pr_max, hist_sum_pr_min, fPicPxSums, 0, 1);
	  AddCondToPicture(fcon_PxSum, fPicPxSums, 1, 0);
	  
	  fPicPySums = MakePicture("PicPySums", "Y momentum sums", basefolder+"/mom"+"/sum", 2, 2);
	  AddHistToPicture(fPy_Pysum, fPicPySums, 0, 0);
	  AddTF1LineToPicture(0, ion_hist_pr_min, 0, ion_hist_pr_max, fPicPySums, 0, 0);
	  AddHistToPicture(fPyr_Pyesum, fPicPySums, 0, 1);
	  AddTF1LineToPicture(hist_sum_pr_min, -hist_sum_pr_min, hist_sum_pr_max, hist_sum_pr_min, fPicPySums, 0, 1);
	  AddCondToPicture(fcon_PySum, fPicPySums, 1, 0);
	}
}

/**
 * \brief Destructor
 */
TRemiCalcProcSumSpectra::~TRemiCalcProcSumSpectra()
{
}

/**
 * \brief Fill all spectra containing momentum sums
 */
void TRemiCalcProcSumSpectra::FillMomentumSumSpectra (TRemiPxyz MomSumElec, TRemiPxyz MomSum, TRemiPxyz MomIon)
{
	fPz_sum->Fill(MomSum.Z());
	fPx_sum->Fill(MomSum.X());
	fPy_sum->Fill(MomSum.Y());
	fPz_Pzsum->Fill(MomSum.Z(), MomIon.Z());
	fPx_Pxsum->Fill(MomSum.X(), MomIon.X());
	fPy_Pysum->Fill(MomSum.Y(), MomIon.Y());
	fPzr_Pzesum->Fill(MomSumElec.Z(), MomIon.Z());
	fPxr_Pxesum->Fill(MomSumElec.X(), MomIon.X());
	fPyr_Pyesum->Fill(MomSumElec.Y(), MomIon.Y());
}

void TRemiCalcProcSumSpectra::FillMomentumSumSpectraNoElec (TRemiPxyz MomSum, TRemiPxyz MomIon)
{
	fPz_sum->Fill(MomSum.Z());
	fPx_sum->Fill(MomSum.X());
	fPy_sum->Fill(MomSum.Y());
	fPz_Pzsum->Fill(MomSum.Z(), MomIon.Z());
	fPx_Pxsum->Fill(MomSum.X(), MomIon.X());
	fPy_Pysum->Fill(MomSum.Y(), MomIon.Y());
}

/**
 * \brief Fill all spectra containing electron energy sums
 */
void TRemiCalcProcSumSpectra::FillEnergySumSpectra (Double_t EnergySum, TRemiPxyz MomSum, vector<TRemiPxyz> MomElec)
{
	Double_t i;

	if(mNumElec > 0)
	{
	  for (i=0; i<mNumElec; i++)
	  {
	    fEn_Pz[i]->Fill(MomElec[i].Energy(), MomElec[i].Z());
	    fEn_Px[i]->Fill(MomElec[i].Energy(), MomElec[i].X());
	    fEn_Py[i]->Fill(MomElec[i].Energy(), MomElec[i].Y());
	  } 
	}
	
	if(mNumElec > 1)
	{
	  fE_esum->Fill(EnergySum);	  
	  fEn_esum_Pz->Fill(EnergySum, MomElec[0].Z());
	  fEn_esum_Px->Fill(EnergySum, MomElec[0].X());
	  fEn_esum_Py->Fill(EnergySum, MomElec[0].Y());
	}


}

ClassImp(TRemiCalcProcSumSpectra);
