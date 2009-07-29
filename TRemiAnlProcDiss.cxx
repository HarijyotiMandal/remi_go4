#include "TRemiAnlProcDiss.h"

/**
 * \brief Default constructor
 */
TRemiAnlProcDiss::TRemiAnlProcDiss()
{
}

/**
 * \brief This constructor is used
 * \param AnlConf ConfigFile object from TRemiAnlProc
 * \param ParaMomIon Ion momentum parameter object
 */
TRemiAnlProcDiss::TRemiAnlProcDiss(ConfigFile *AnlConf, TRemiPionParameter *ParaMomIon, TRemiPelectronParameter *ParaMomElec, TString NameAdd)
{
	mNameAdd = NameAdd;
	TString folder = "Anl/Diss" + mNameAdd, hname, htitle;
	
	fParaMomIon = ParaMomIon;
	
	//----------------//
	// Read constants //
	//----------------//
	mNumElec = AnlConf->read("num_electrons", 2);
	
	Double_t hist_pion_max = AnlConf->read ("anl_hist_pion_max", 5.);
	Int_t hist_pion_bins = AnlConf->read ("anl_hist_pion_bins", 100);
	
	Double_t hist_esum_min = AnlConf->read ("anl_hist_esum_min", 0.);
	Double_t hist_esum_max = AnlConf->read ("anl_hist_esum_max", 250.);
	Int_t hist_esum_bins = AnlConf->read ("anl_hist_esum_bins", 500);

	
	//-------------------//
	// Create histograms //
	//-------------------//
	hname = "Pz_I" + mNameAdd;
	htitle = "Longituginal Ion momentum in molecular frame " + mNameAdd;
	fPz_i = MakeH1<TH1I> (hname, htitle, 2 * hist_pion_bins, - hist_pion_max, hist_pion_max, folder);
	
	hname = "Pxy_I" + mNameAdd;
	htitle = "Transversal ion momentum in molecular frame " + mNameAdd;
	fPxy_i = MakeH2<TH2I> (hname, htitle, 2 * hist_pion_bins, - hist_pion_max, hist_pion_max, 2 * hist_pion_bins, - hist_pion_max, hist_pion_max, folder, "Px", "Py");
	
	fPion_esum = MakeH2<TH2I> ("Pion_esum", "Ion momentum vs. electron energy sum", hist_esum_bins, hist_esum_min, hist_esum_max, hist_pion_bins, 0, hist_pion_max, folder, "En e1 + En e2 [eV]", "|p| ion [a.u.]"); 
	
	// Initialise Projectile std::vector
	Po = TRemiPxyz (0, 0, ParaMomElec->P_Proj, kTRUE);
	
	// Initialise constants
	mMASS_RATIO = static_cast<Double_t>(fParaMomIon->MASS) / static_cast<Double_t>(fParaMomIon->MOL_MASS);
}


TRemiAnlProcDiss::~TRemiAnlProcDiss()
{
}

/**
 * \brief Analyse a dissocation event
 * 
 * This effectively converts the measured recoil momentum into the molecular frame
 */
void TRemiAnlProcDiss::AnalyseDissociation(TRemiPxyz *Pr, std::vector<TRemiPxyz*> Pe) /** \todo ATTENTION if you use Analysis for a dissociative process. The parameter value for the ion is now also a vector of TRemiPxyz-objects! => "std::vector<TRemiPxyz*> Pr" and further corrections in this function....  */
{
	Int_t i;
	Pq = Po;
	for (i=0; i<mNumElec; i++)
		Pq -= *Pe[i]; // Pq becomes the projectile momentum minus all electron momenta, i.e. the momentum transfer to the molecular core
	*Pr = *Pr - (Pq * mMASS_RATIO); // only the fraction of Pq corresponding to its mass ratio is transmitted on the ion
	
	// Fill some histograms
	fPz_i->Fill(Pr->Z());
	fPxy_i->Fill(Pr->X(), Pr->Y());
	fPion_esum->Fill(Pe[0]->Energy() + Pe[1]->Energy(), Pr->Length());
}

ClassImp(TRemiAnlProcDiss);
