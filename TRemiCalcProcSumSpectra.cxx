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

	//----------------------------------------------------//
	// Load options and constants from configuration file //
	//----------------------------------------------------//

	fieldname = "num_" + IonString;
	mNumIon = CalcConf->read (fieldname.Data(), 1);
	fieldname = "num_" + ElectronString;
	mNumElec = CalcConf->read (fieldname.Data(), 2);

	TString parname_global = CalcConf->read<std::string> ("calc_parname_global", "Par analysis global");

	// Constants for energy sum spectra
	Double_t hist_esum_min = CalcConf->read ("calc_hist_esum_min", 0.);
	Double_t hist_esum_max = CalcConf->read ("calc_hist_esum_max", 250.);
	Int_t hist_esum_bins = CalcConf->read ("calc_hist_esum_bins", 500);

	// Constants for momentum sum spectra
	Double_t hist_sum_plong_min = CalcConf->read ("calc_hist_sum_plong_min", -1.);
	Double_t hist_sum_plong_max = CalcConf->read ("calc_hist_sum_plong_max", 1.);
	Int_t hist_sum_plong_bins = CalcConf->read ("calc_hist_sum_plong_bins", 100);

	mHistPsumMax = CalcConf->read ("calc_hist_sum_ptrans_max", 1.);
	Int_t hist_sum_ptrans_bins = CalcConf->read ("calc_hist_sum_ptrans_bins", 100);

	// Constants for ion momentum spectra
	basename = "calc_" + IonString + "_";

	fieldname = basename + "shortname";
	TString ion_short = CalcConf->read<TString> (fieldname.Data(), "i");
	fieldname = basename + "longname";
	TString ion_long = CalcConf->read<std::string> (fieldname.Data(), "ion");

	fieldname = basename + "hist_plong_min";
	Double_t ion_hist_plong_min = CalcConf->read(fieldname.Data(), -1.);
	fieldname = basename + "hist_plong_max";
	Double_t ion_hist_plong_max = CalcConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_plong_bins";
	Int_t ion_hist_plong_bins = CalcConf->read(fieldname.Data(), 100);

	fieldname = basename + "hist_ptrans_max";
	Double_t ion_hist_ptrans_max = CalcConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_ptrans_bins";
	Int_t ion_hist_ptrans_bins = CalcConf->read(fieldname.Data(), 100);

	// Constants for electrons
	basename = "calc_" + ElectronString + "_";

	fieldname = basename + "shortname";
	TString electron_short = CalcConf->read<TString> (fieldname.Data(), "e");
	fieldname = basename + "longname";
	TString electron_long = CalcConf->read<std::string> (fieldname.Data(), "electron");

	fieldname = basename + "hist_plong_min";
	Double_t electron_hist_plong_min = CalcConf->read(fieldname.Data(), -1.);
	fieldname = basename + "hist_plong_max";
	Double_t electron_hist_plong_max = CalcConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_plong_bins";
	Int_t electron_hist_plong_bins = CalcConf->read(fieldname.Data(), 100);

	fieldname = basename + "zoomed_hist_plong_min";
	Double_t electron_hist_zoom_plong_min = CalcConf->read(fieldname.Data(), -1.);
	fieldname = basename + "zoomed_hist_plong_max";
	Double_t electron_hist_zoom_plong_max = CalcConf->read(fieldname.Data(), 1.);
	fieldname = basename + "zoomed_hist_plong_bins";
	Int_t electron_hist_zoom_plong_bins = CalcConf->read(fieldname.Data(), 100);



	//-------------------//
	// Create histograms //
	//-------------------//

	// Momentum sum histograms
	folder = basefolder + "/mom/sum";


	hname = "Pz" + ion_short + "_Pzsum";
	htitle = "Longitudinal momentum " + ion_long + " vs. momentum sum";
	hytitle = "Pz_" + ion_short + " [a.u.]";
	fPz_Pzsum    = MakeH2<TH2I> (hname, htitle, hist_sum_plong_bins, hist_sum_plong_min, hist_sum_plong_max, ion_hist_plong_bins, ion_hist_plong_min, ion_hist_plong_max, folder, "Sum(Pz) [a.u.]", hytitle);

	fPz_sum    = MakeH1<TH1I> ("Pzsum", "Longitudinal momentum sum", hist_sum_plong_bins, hist_sum_plong_min, hist_sum_plong_max, folder, "Sum(Pz) [a.u.]");

	hname = "Px" + ion_short + "_Pxsum";
	htitle = "X-direction: momentum " + ion_long + " vs. momentum sum";
	hytitle = "Px_" + ion_short + " [a.u.]";
	fPx_Pxsum    = MakeH2<TH2I> (hname, htitle, 2*hist_sum_ptrans_bins, -mHistPsumMax, mHistPsumMax, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, folder, "Sum(Px) [a.u.]", hytitle);

	fPx_sum = MakeH1<TH1I> ("Px_sum", "X-direction momentum sum", 2*hist_sum_ptrans_bins, -mHistPsumMax, mHistPsumMax, folder, "Sum(Px) [a.u.]");

	hname = "Py" + ion_short + "_Pysum";
	htitle = "Y-direction: momentum " + ion_long + " vs. momentum sum";
	hytitle = "Py_" + ion_short + " [a.u.]";
	fPy_Pysum    = MakeH2<TH2I> (hname, htitle, 2*hist_sum_ptrans_bins, -mHistPsumMax, mHistPsumMax, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, folder, "Sum(Py) [a.u.]", hytitle);

	fPy_sum = MakeH1<TH1I> ("Py_sum", "Y-direction momentum sum", 2*hist_sum_ptrans_bins, -mHistPsumMax, mHistPsumMax, folder, "Sum(Py) [a.u.]");

	hname = "Px_" + ion_short + "_" + electron_short + "sum";
	htitle = "X-direction: " + ion_long + " momentum vs. " + electron_long + " sum momentum";
	hxtitle = "Sum(Px_" + electron_short + ") [a.u.]";
	hytitle = "Px_" + ion_short + " [a.u.]";
	fPxr_Pxesum = MakeH2<TH2I> (hname, htitle, 2*hist_sum_plong_bins, -mHistPsumMax, mHistPsumMax, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, folder, hxtitle, hytitle);

	hname = "Py_" + ion_short + "_" + electron_short + "sum";
	htitle = "Y-direction: " + ion_long + " momentum vs. " + electron_long + " sum momentum";
	hxtitle = "Sum(Py_" + electron_short + ") [a.u.]";
	hytitle = "Py_" + ion_short + " [a.u.]";
	fPyr_Pyesum = MakeH2<TH2I> (hname, htitle, 2*hist_sum_plong_bins, -mHistPsumMax, mHistPsumMax, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, folder, hxtitle, hytitle);

	hname = "Pz_" + ion_short + "_" + electron_short + "sum";
	htitle = "Z-direction: " + ion_long + " momentum vs. " + electron_long + " sum momentum";
	hxtitle = "Sum(Pz_" + electron_short + ") [a.u.]";
	hytitle = "Pz_" + ion_short + " [a.u.]";
	fPzr_Pzesum = MakeH2<TH2I> (hname, htitle, 2*hist_sum_plong_bins, -mHistPsumMax, mHistPsumMax, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, folder, hxtitle, hytitle);

	// Energy sum spectra
	folder = basefolder + "/energy";

	fE_sum = MakeH1<TH1I> ("E_sum", "Energy - sum", hist_esum_bins, hist_esum_min, hist_esum_max, folder, "E_sum [eV]");
	fE_sum_cpsum = MakeH1<TH1I> ("E_sum_cpsum", "Energy - sum, condition for Pz sum applies", hist_esum_bins, hist_esum_min, hist_esum_max, folder, "E_sum [eV]");

	htitle = "Longitudinal momentum of " + electron_long + "s vs. Energy sum";
	hytitle = "Pz_" + electron_short + " [a.u.]";
	fEn_pz = MakeH2<TH2I> ("En_pz", htitle, hist_esum_bins, hist_esum_min, hist_esum_max, electron_hist_zoom_plong_bins, electron_hist_zoom_plong_min, electron_hist_zoom_plong_max, folder, "E_sum [eV]", hytitle);

	htitle = "X momentum of " + electron_long + "s vs. Energy sum";
	hytitle = "Px_" + electron_short + " [a.u.]";
	fEn_px = MakeH2<TH2I> ("En_px", htitle, hist_esum_bins, hist_esum_min, hist_esum_max, electron_hist_zoom_plong_bins, electron_hist_zoom_plong_min, electron_hist_zoom_plong_max, folder, "E_sum [eV]", hytitle);

	htitle = "Y momentum of " + electron_long + "s vs. Energy sum";
	hytitle = "Py_" + electron_short + " [a.u.]";
	fEn_py = MakeH2<TH2I> ("En_py", htitle, hist_esum_bins, hist_esum_min, hist_esum_max, electron_hist_zoom_plong_bins, electron_hist_zoom_plong_min, electron_hist_zoom_plong_max, folder, "E_sum [eV]", hytitle);


	//------------------------//
	// Creation of conditions //
	//------------------------//

	fcon_psum= MakeWinCon("c_psum", "Condition momentum sum", hist_sum_plong_min, hist_sum_plong_max, "Pzsum", "Calc");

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
void TRemiCalcProcSumSpectra::FillMomentumSumSpectra (TRemiPxyz* MomSumElec, TRemiPxyz* MomSum, TRemiPxyz* MomIon)
{

	fPx_Pxsum->Fill(MomSum->X(), MomIon->X());
	fPy_Pysum->Fill(MomSum->Y(), MomIon->Y());
	fPx_sum->Fill(MomSum->X());
	fPy_sum->Fill(MomSum->Y());
	fPz_Pzsum->Fill(MomSum->Z(), MomIon->Z());
	fPz_sum->Fill(MomSum->Z());
	fPxr_Pxesum->Fill(MomSumElec->X(), MomIon->X());
	fPyr_Pyesum->Fill(MomSumElec->Y(), MomIon->Y());
	fPzr_Pzesum->Fill(MomSumElec->Z(), MomIon->Z());
	Double_t randomhelp=((Float_t)gRandom->Rndm()-0.5)*2*mHistPsumMax; // creates a random number between -mHistPsumMax and mHistPsumMax
	fPxr_Pxesum->Fill(randomhelp,-1*randomhelp); // creates a diagonal line in Pxr_Pxesum
	fPyr_Pyesum->Fill(randomhelp,-1*randomhelp); // creates a diagonal line in Pyr_Pyesum
	fPzr_Pzesum->Fill(randomhelp,-1*randomhelp); // creates a diagonal line in Pzr_Pzesum

}

/**
 * \brief Fill all spectra containing electron sums
 */
void TRemiCalcProcSumSpectra::FillEnergySumSpectra (Double_t EnergySum, TRemiPxyz *MomSum, vector<TRemiPxyz*> MomElec)
{
        Double_t i;
	for (i=0; i<mNumElec; i++)
       	{
		fEn_pz->Fill(EnergySum, MomElec[i]->Z());
		fEn_px->Fill(EnergySum, MomElec[i]->X());
		fEn_py->Fill(EnergySum, MomElec[i]->Y());
	}

	
        fE_sum->Fill(EnergySum);
	if(fcon_psum->Test(MomSum->Z()))
	{
		fE_sum_cpsum->Fill(EnergySum);
		//		for (i=0; i<mNumElec; i++)
		//		{
		//			fEn_pz->Fill(EnergySum, MomElec[i]->Z());
		//			fEn_px->Fill(EnergySum, MomElec[i]->X());
		//			fEn_py->Fill(EnergySum, MomElec[i]->Y());
		//		}
	}
}

ClassImp(TRemiCalcProcSumSpectra);
