//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This class moves electron momenta from impact ionization into a molecular frame if this is defined by a fragment ion
//----------------------------------------------------------------
#include "TRemiCalcProcDiss.h"

#include "TRandom3.h"

/**
 * \brief Default constructor
 */
TRemiCalcProcDiss::TRemiCalcProcDiss()
{
}

/**
 * \brief This constructor is used
 * \param CalcConf ConfigFile object from TRemiCalcProc
 * \param NameAdd Name addition that is added to histogram and folder names
 */
TRemiCalcProcDiss::TRemiCalcProcDiss(ConfigFile *CalcConf, TString NameAdd) :
	TRemiIncludeFunctions(CalcConf)
{
	mNameAdd = NameAdd;
	TString basefolder= "Calc", folder, hname, htitle, paraname, fieldname, basename;

	//----------------//
	// Read constants //
	//----------------//
	mNumElec = CalcConf->read("num_electrons", 2);

	Double_t hist_pion_max = CalcConf->read ("calc_ions_hist_plong_max", 5.);
	Int_t hist_pion_bins = CalcConf->read ("calc_ions_hist_plong_bins", 100);

	// Constants for energy sum spectra
	Double_t hist_esum_min = CalcConf->read ("calc_hist_esum_min", 0.);
	Double_t hist_esum_max = CalcConf->read ("calc_hist_esum_max", 250.);
	Int_t hist_esum_bins = CalcConf->read ("calc_hist_esum_bins", 500);

	// Constants for momentum sum spectra
	mHistPsumMax = CalcConf->read ("calc_hist_sum_ptrans_max", 1.);
	Int_t hist_sum_ptrans_bins = CalcConf->read ("calc_hist_sum_ptrans_bins", 100);

	TString ion_short = CalcConf->read<TString> ("calc_ions_shortname", "I");

	TString parname_global = CalcConf->read<std::string>("calc_parname_global");

	//-----------------//
	// Make Parameters //
	//-----------------//
	paraname = "Par " + ion_short + " momentum";
	fParaMomIon = MakeParam<TRemiMomentumParameter> (paraname, basefolder); // Ion momentum object should already exist. In this case it is taken from the Analysis thread

	paraname = "Par " + ion_short + " dissociation";
	fParaDiss = MakeParam<TRemiDissociationParameter> (paraname, basefolder);

	fParaCalc = MakeParam<TRemiCalcParameter> (parname_global, basefolder); // Global parameter for Analysis step should already exist. In this case it is taken from the Analysis thread

	//-------------------//
	// Create histograms //
	//-------------------//
	folder = basefolder + "/Diss" + mNameAdd;

	hname = "Pz_I" + mNameAdd;
	htitle = "Longituginal Ion momentum in molecular frame " + mNameAdd;
	fPz_i = MakeH1<TH1I> (hname, htitle, 2 * hist_pion_bins, - hist_pion_max, hist_pion_max, folder);

	hname = "Pxy_I" + mNameAdd;
	htitle = "Transversal ion momentum in molecular frame " + mNameAdd;
	fPxy_i = MakeH2<TH2I> (hname, htitle, 2 * hist_pion_bins, - hist_pion_max, hist_pion_max, 2 * hist_pion_bins, - hist_pion_max, hist_pion_max, folder, "Px", "Py");

	fPion_esum = MakeH2<TH2I> ("Pion_esum", "Ion momentum vs. electron energy sum", hist_esum_bins, hist_esum_min, hist_esum_max, hist_pion_bins, 0, hist_pion_max, folder, "En e1 + En e2 [eV]", "|p| ion [a.u.]");

	folder = basefolder + "/Diss" + mNameAdd + "/cal";

	fPcal_Diss_x = MakeH2<TH2I>("Px_CalDiss", "Calibrate x momentum for dissociative events", 2*hist_sum_ptrans_bins, -mHistPsumMax, mHistPsumMax, 2*hist_sum_ptrans_bins, -mHistPsumMax, mHistPsumMax, folder, "Sum(Px_e) [a.u.]", "Px ion [a.u.]");

	fPcal_Diss_y = MakeH2<TH2I>("Py_CalDiss", "Calibrate y momentum for dissociative events", 2*hist_sum_ptrans_bins, -mHistPsumMax, mHistPsumMax, 2*hist_sum_ptrans_bins, -mHistPsumMax, mHistPsumMax, folder, "Sum(Py_e) [a.u.]", "Py ion [a.u.]");

	fPcal_Diss_z = MakeH2<TH2I>("Pz_CalDiss", "Calibrate z momentum for dissociative events", 2*hist_sum_ptrans_bins, -mHistPsumMax, mHistPsumMax, 2*hist_sum_ptrans_bins, -mHistPsumMax, mHistPsumMax, folder, "Sum(Pz_e) [a.u.]", "Pz ion [a.u.]");

	// Initialise Projectile vector
	Po = TRemiPxyz (0, 0, fParaCalc->P_Proj, kTRUE);
	Pq = TRemiPxyz (kTRUE);

	// Initialise constants
	mMASS_RATIO = static_cast<Double_t>(fParaMomIon->MASS) / static_cast<Double_t>(fParaDiss->MOL_MASS);
}


TRemiCalcProcDiss::~TRemiCalcProcDiss()
{
}

/**
 * \brief Analyse a dissocation event
 *
 * This effectively converts the measured recoil momentum into the molecular frame
 */
void TRemiCalcProcDiss::AnalyseDissociation(TRemiPxyz Pr, std::vector<TRemiPxyz> Pe)
{
	Int_t i;
	Float_t randomhelp;
	Pr_original = Pr;
	Pq = Po;
	for (i=0; i<mNumElec; i++)
		Pq -= Pe[i]; // Pq becomes the projectile momentum minus all electron momenta, i.e. the momentum transfer to the molecular core
// 	Pq /= (1/mMASS_RATIO);
	Pr -= (Pq * mMASS_RATIO);  // only the fraction of Pq corresponding to its mass ratio is transmitted on the ion

	// Fill calibration spectra
	Pesum = (Pq * -1);
	if (Pr.Length() < fParaDiss->SmallDissMom)
	{
		fPcal_Diss_x->Fill(Pesum.X(), Pr_original.X());
		fPcal_Diss_y->Fill(Pesum.Y(), Pr_original.Y());
		fPcal_Diss_z->Fill(Pesum.Z(), Pr_original.Z());

		randomhelp = (static_cast<Float_t>(gRandom->Rndm())-.5)*mHistPsumMax;
		fPcal_Diss_x->Fill(randomhelp, -randomhelp);
		fPcal_Diss_y->Fill(randomhelp, -randomhelp);
		fPcal_Diss_z->Fill(randomhelp, -randomhelp);
	}

	// Fill some histograms
	fPz_i->Fill(Pr.Z());
	fPxy_i->Fill(Pr.X(), Pr.Y());
	fPion_esum->Fill(Pe[0].Energy() + Pe[1].Energy(), Pr.Length());
}

ClassImp(TRemiCalcProcDiss);
