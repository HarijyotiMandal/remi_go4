#include "TRemiAnlProcDiss.h"

#include "TRandom3.h"

/**
 * \brief Default constructor
 */
TRemiAnlProcDiss::TRemiAnlProcDiss()
{
}

/**
 * \brief This constructor is used
 * \param AnlConf ConfigFile object from TRemiAnlProc
 * \param NameAdd Name addition that is added to histogram and folder names
 */
TRemiAnlProcDiss::TRemiAnlProcDiss(ConfigFile *AnlConf, TString NameAdd)
{
	mNameAdd = NameAdd;
	TString basefolder= "Anl", folder, hname, htitle, paraname, fieldname, basename;
	
	//----------------//
	// Read constants //
	//----------------//
	mNumElec = AnlConf->read("num_electrons", 2);
	
	Double_t hist_ptrans_max = AnlConf->read ("anl_ions_hist_ptrans_max", 5.);
	Int_t hist_ptrans_bins = AnlConf->read ("anl_ions_hist_ptrans_bins", 100);
	
	Double_t hist_plong_min = AnlConf->read ("anl_ions_hist_plong_min", 5.);
	Double_t hist_plong_max = AnlConf->read ("anl_ions_hist_plong_max", 5.);
	Int_t hist_plong_bins = AnlConf->read ("anl_ions_hist_plong_bins", 100);
	
	Double_t hist_ker_min = AnlConf->read ("anl_hist_ker_min", 0.);
	Double_t hist_ker_max = AnlConf->read ("anl_hist_ker_max", 100.);
	Int_t hist_ker_bins = AnlConf->read ("anl_hist_ker_bins", 100);
	
	Int_t hist_theta_bins = AnlConf->read ("anl_hist_theta_bins", 18);
	
	// Constants for energy sum spectra
	Double_t hist_esum_min = AnlConf->read ("anl_hist_esum_min", 0.);
	Double_t hist_esum_max = AnlConf->read ("anl_hist_esum_max", 250.);
	Int_t hist_esum_bins = AnlConf->read ("anl_hist_esum_bins", 500);
	
	// Constants for momentum sum spectra
	mHistPsumMax = AnlConf->read ("anl_hist_sum_ptrans_max", 1.); 
	Int_t hist_sum_ptrans_bins = AnlConf->read ("anl_hist_sum_ptrans_bins", 100);
	
	TString ion_short = AnlConf->read<TString> ("anl_ions_shortname", "I");
	
	TString parname_global = AnlConf->read<std::string>("anl_parname_global");

	//-----------------//
	// Make Parameters //
	//-----------------//
	paraname = "Par " + ion_short + " momentum";
	fParaMomIon = MakeParam<TRemiMomentumParameter> (paraname, basefolder); // Ion momentum object should already exist. In this case it is taken from the Analysis thread
	
	paraname = "Par " + ion_short + " dissociation";
	fParaDiss = MakeParam<TRemiDissociationParameter> (paraname, basefolder);
	
	fParaAnl = MakeParam<TRemiAnlParameter> (parname_global, basefolder); // Global parameter for Analysis step should already exist. In this case it is taken from the Analysis thread
	
	//-------------------//
	// Create histograms //
	//-------------------//
	folder = basefolder + "/Diss" + mNameAdd;
			
	hname = "Plong_I" + mNameAdd;
	htitle = "Longituginal Ion momentum in molecular frame " + mNameAdd;
	fPz_i = MakeH1<TH1I> (hname, htitle, hist_plong_bins, hist_plong_min, hist_plong_max, folder);
	
	hname = "Ptrans_I" + mNameAdd;
	htitle = "Transverse ion momentum in molecular frame " + mNameAdd;
	fPxy_i = MakeH2<TH2I> (hname, htitle, 2 * hist_ptrans_bins, - hist_ptrans_max, hist_ptrans_max, 2 * hist_ptrans_bins, - hist_ptrans_max, hist_ptrans_max, folder, "Px", "Py");
	
	hname = "PlongPtrans_I" + mNameAdd;
	htitle = "Transverse vs. Longitudinal ion momentum in molecular frame " + mNameAdd;
	fPlongPtrans_i = MakeH2<TH2I> (hname, htitle, hist_plong_bins, hist_plong_min, hist_plong_max, hist_ptrans_bins, 0, hist_ptrans_max, folder, "P_z [a.u.]", "P_r [a.u.]");
	
	TString xtitle, xsub;
	for(Long_t in=1;in<=mNumElec;in++)
	{
	  xsub = "En_e"; 
	  xsub += in;
	  if(in != mNumElec) xsub += " + ";
	  xtitle += xsub;
	}
	xtitle += " [eV]";
	fPion_esum = MakeH2<TH2I> ("Pion_esum", "Ion momentum vs. electron energy sum", hist_esum_bins, hist_esum_min, hist_esum_max, hist_ptrans_bins, 0, hist_ptrans_max, folder, xtitle, "|p| ion [a.u.]"); 
	
	hname = "KER" + mNameAdd;
	htitle = "Kinetic energy release " + mNameAdd;
	fKer = MakeH1<TH1I> (hname, htitle, hist_ker_bins, hist_ker_min, hist_ker_max, folder, "KER [eV]");
	
	hname = "KER_En1" + mNameAdd;
	htitle = "Kinetic energy release vs electron 1 energy" + mNameAdd;
	fKer_En1 = MakeH2<TH2I> (hname, htitle,hist_esum_bins, hist_esum_min, hist_esum_max, hist_ker_bins, hist_ker_min, hist_ker_max, folder,"En e1 [eV]", "KER [eV]");
	
	
	
	hname = "Theta_mol" + mNameAdd;
	htitle = "Theta angle of molecular axis " + mNameAdd;
	fMolTheta = MakeSinusoidalH1<TH1I> (hname, htitle, hist_theta_bins, 0, 360, folder, "Theta [deg.]");
	
	// Initialise Projectile vector
	Po = TRemiPxyz (0, 0, fParaAnl->P_Proj, kTRUE);
	Pq = TRemiPxyz (kTRUE);
	
	// Initialise constants
	mMASS_RATIO = static_cast<Double_t>(fParaMomIon->MASS) / static_cast<Double_t>(fParaDiss->MOL_MASS);
}


TRemiAnlProcDiss::~TRemiAnlProcDiss()
{
}

/**
 * \brief Analyse a dissocation event
 * 
 * This effectively converts the measured recoil momentum into the molecular frame
 */
void TRemiAnlProcDiss::AnalyseDissociation(TRemiPxyz Pr, std::vector<TRemiPxyz> Pe)
{
	Int_t i;

	Pr_original = Pr;
	Pq = Po;
	DissEsum = 0;
	for (i=0; i<mNumElec; i++)
	{
		Pq -= Pe[i]; // Pq becomes the projectile momentum minus all electron momenta, i.e. the momentum transfer to the molecular core
		DissEsum += Pe[i].Energy();
	}

	Pr -= (Pq * mMASS_RATIO);  // only the fraction of Pq corresponding to its mass ratio is transmitted on the ion
	
	Double_t KER = 2*Pr.Energy(fParaMomIon->MASS);
	
	// Fill some histograms
	fPz_i->Fill(Pr.Z());
	fPxy_i->Fill(Pr.X(), Pr.Y());
	fPlongPtrans_i->Fill(Pr.Z(), Pr.Rho());
	fPion_esum->Fill(DissEsum, Pr.Length());
	fKer->Fill(KER);
	fKer_En1->Fill(Pe[0].Energy(),KER);
	fMolTheta->Fill(Pr.Theta2Pi());
}

ClassImp(TRemiAnlProcDiss);
