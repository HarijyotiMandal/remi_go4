#include "Te2eAnlDiss.h"

/**
 * \brief Default constructor
 */
Te2eAnlDiss::Te2eAnlDiss()
{
}

/**
 * \brief This constructor is used
 * \param AnlConf ConfigFile object from Te2eAnlProc
 * \param ParaMomIon Ion momentum parameter object
 */
Te2eAnlDiss::Te2eAnlDiss(ConfigFile *AnlConf, Te2ePionParameter *ParaMomIon, Te2ePelectronParameter *ParaMomElec, TString NameAdd)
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
	
	//-------------------//
	// Create histograms //
	//-------------------//
	hname = "Pz_I" + mNameAdd;
	htitle = "Longituginal Ion momentum in molecular frame " + mNameAdd;
	fPz_i = MakeH1<TH1I> (hname, htitle, 2 * hist_pion_bins, - hist_pion_max, hist_pion_max, folder);
	
	hname = "Pxy_I" + mNameAdd;
	htitle = "Transversal ion momentum in molecular frame " + mNameAdd;
	fPxy_i = MakeH2<TH2I> (hname, htitle, 2 * hist_pion_bins, - hist_pion_max, hist_pion_max, 2 * hist_pion_bins, - hist_pion_max, hist_pion_max, folder, "Px", "Py");
	
	// Initialise Projectile vector
	Po = Te2ePxyz (0, 0, ParaMomElec->P_Proj, kTRUE);
	
	// Initialise constants
	mMASS_RATIO = static_cast<Double_t>(fParaMomIon->MASS) / static_cast<Double_t>(fParaMomIon->MOL_MASS);
}


Te2eAnlDiss::~Te2eAnlDiss()
{
}

/**
 * \brief Analyse a dissocation event
 * 
 * This effectively converts the measured recoil momentum into the molecular frame
 */
void Te2eAnlDiss::AnalyseDissociation(Te2ePxyz *Pr, vector<Te2ePxyz*> Pe)
{
	Int_t i;
	Pq = Po;
	for (i=0; i<mNumElec; i++)
		Pq -= *Pe[i]; // Pq becomes the projectile momentum minus all electron momenta, i.e. the momentum transfer to the molecular core
	*Pr = *Pr - (Pq * mMASS_RATIO); // only the fraction of Pq corresponding to its mass ratio is transmitted on the ion
	
	// Fill some histograms
	fPz_i->Fill(Pr->Z());
	fPxy_i->Fill(Pr->X(), Pr->Y());
}

ClassImp(Te2eAnlDiss);
