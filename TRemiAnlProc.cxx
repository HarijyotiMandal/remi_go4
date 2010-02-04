//---------------------------------------------------------------
//        Go4 Release Package v2.8-0 (build 20800) 
//                      23-Sep-2004
//---------------------------------------------------------------
//	 The GSI Online Offline Object Oriented (Go4) Project
//	 Experiment Data Processing at DVEE department, GSI
//---------------------------------------------------------------
//
//Copyright (C) 2000- Gesellschaft f. Schwerionenforschung, GSI
//                    Planckstr. 1, 64291 Darmstadt, Germany
//Contact:            http://go4.gsi.de
//----------------------------------------------------------------
//This software can be used under the license agreements as stated
//in Go4License.txt file which is part of the distribution.
//----------------------------------------------------------------
#include "TRemiAnlProc.h"

#include "Riostream.h"
#include "ConfigFile.h"

#include "TH1.h"
#include "TH2.h"
#include "TMath.h"
#include "TRandom3.h"

#include "TGo4WinCond.h"
#include "TGo4Picture.h"

#include "TRemiAnlEvent.h"
#include "TRemiUnpackEvent.h"
#include "TRemiNewtonParameter.h"
#include "TRemiAnlProcMomentum.h"


//***********************************************************
// this one is used in TRemiAnlFact
TRemiAnlProc::TRemiAnlProc(const char* name)
  :TGo4EventProcessor(name)
{
	Long_t i;
	TString basefolder = "Anl", folder, hname, htitle, hxtitle, hytitle, basename, fieldname, paraname, pname, ptitle;
	 
	cout << "**** TRemiAnlProc: Create" << endl;

	
	//----------------------------------------------------//
	// Load options and constants from configuration file //
	//----------------------------------------------------//
	
	ConfigFile *AnlConf = new ConfigFile("Anl.conf");
	
	mNumIon = AnlConf->read ("num_ions", 1);
	mNumElec = AnlConf->read ("num_electrons", 1);
	mNumPos = AnlConf->read ("num_positrons", 1);
	
	TString parname_global = AnlConf->read<std::string> ("anl_parname_global", "Par analysis global");
	mUseDissociation = AnlConf->read ("use_dissociation", false);
	
	// Constants for energy sum spectra
	Double_t hist_esum_min = AnlConf->read ("anl_hist_esum_min", 0.);
	Double_t hist_esum_max = AnlConf->read ("anl_hist_esum_max", 250.);
	Int_t hist_esum_bins = AnlConf->read ("anl_hist_esum_bins", 500);
	
	// Constants for momentum sum spectra
	Double_t hist_sum_plong_min = AnlConf->read ("anl_hist_sum_plong_min", -1.); 
	Double_t hist_sum_plong_max = AnlConf->read ("anl_hist_sum_plong_max", 1.); 
	Int_t hist_sum_plong_bins = AnlConf->read ("anl_hist_sum_plong_bins", 500);
	
	mHistPsumMax = AnlConf->read ("anl_hist_sum_ptrans_max", 1.); 
	Int_t hist_sum_ptrans_bins = AnlConf->read ("anl_hist_sum_ptrans_bins", 100);
	
	// Constants for ion 
	basename = "anl_ions_";
	        
	fieldname = basename + "shortname";
	TString ion_short = AnlConf->read<TString> (fieldname.Data(), "r");
	fieldname = basename + "longname";
	TString ion_long = AnlConf->read<std::string> (fieldname.Data(), "recoil ion");
	        
	fieldname = basename + "hist_plong_min";
	Double_t ion_hist_plong_min = AnlConf->read(fieldname.Data(), -1.);
	fieldname = basename + "hist_plong_max";
	Double_t ion_hist_plong_max = AnlConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_plong_bins";
	Int_t ion_hist_plong_bins = AnlConf->read(fieldname.Data(), 100);
	
	fieldname = basename + "hist_energy_min";
	Double_t ion_hist_energy_min = AnlConf->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_energy_max";
	Double_t ion_hist_energy_max = AnlConf->read(fieldname.Data(), 200.);
	fieldname = basename + "hist_energy_bins";
	Int_t ion_hist_energy_bins = AnlConf->read(fieldname.Data(), 100);
	
	fieldname = basename + "hist_ptrans_max";
	Double_t ion_hist_ptrans_max = AnlConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_ptrans_bins";
	Int_t ion_hist_ptrans_bins = AnlConf->read(fieldname.Data(), 100);
	
	fieldname = basename + "hist_tof_min";
	Double_t ion_hist_tof_min = AnlConf->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_tof_max";
	Double_t ion_hist_tof_max = AnlConf->read(fieldname.Data(), 15000.);
	fieldname = basename + "hist_tof_bins";
	Int_t ion_hist_tof_bins = AnlConf->read(fieldname.Data(), 15000.);
	
	fieldname= basename + "hist_xy_min";
	Double_t ion_hist_xy_min = AnlConf->read(fieldname.Data(), -50.);
	fieldname= basename + "hist_xy_max";
	Double_t ion_hist_xy_max = AnlConf->read(fieldname.Data(), 50.);
	fieldname= basename + "hist_xy_bins";
	Int_t ion_hist_xy_bins = AnlConf->read(fieldname.Data(), 200);
	
	// Constants for electrons
	basename = "anl_electrons_";
	
	fieldname = basename + "shortname";
	TString electron_short = AnlConf->read<TString> (fieldname.Data(), "e");
	fieldname = basename + "longname";
	TString electron_long = AnlConf->read<std::string> (fieldname.Data(), "electron");
	
	fieldname = basename + "hist_plong_min";
	Double_t electron_hist_plong_min = AnlConf->read(fieldname.Data(), -1.);
	fieldname = basename + "hist_plong_max";
	Double_t electron_hist_plong_max = AnlConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_plong_bins";
	Int_t electron_hist_plong_bins = AnlConf->read(fieldname.Data(), 100);
	
	fieldname = basename + "hist_energy_min";
	Double_t electron_hist_energy_min = AnlConf->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_energy_max";
	Double_t electron_hist_energy_max = AnlConf->read(fieldname.Data(), 200.);
	fieldname = basename + "hist_energy_bins";
	Int_t electron_hist_energy_bins = AnlConf->read(fieldname.Data(), 100);
	
	fieldname = basename + "hist_tof_min";
	Double_t electron_hist_tof_min = AnlConf->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_tof_max";
	Double_t electron_hist_tof_max = AnlConf->read(fieldname.Data(), 300.);
	fieldname = basename + "hist_tof_bins";
	Int_t electron_hist_tof_bins = AnlConf->read(fieldname.Data(), 300);
	
	fieldname= basename + "hist_xy_min";
	Double_t electron_hist_xy_min = AnlConf->read(fieldname.Data(), -50.);
	fieldname= basename + "hist_xy_max";
	Double_t electron_hist_xy_max = AnlConf->read(fieldname.Data(), 50.);
	fieldname= basename + "hist_xy_bins";
	Int_t electron_hist_xy_bins = AnlConf->read(fieldname.Data(), 200);
	
	fieldname = basename + "hist_ptrans_max";
	Double_t electron_hist_ptrans_max = AnlConf->read(fieldname.Data(), 1.4);
	fieldname = basename + "hist_ptrans_bins";
	Int_t electron_hist_ptrans_bins = AnlConf->read(fieldname.Data(), 200);
	
	// Constants for positrons
	basename = "anl_positrons_";
	
	fieldname = basename + "shortname";
	TString positron_short = AnlConf->read<TString> (fieldname.Data(), "p");
	fieldname = basename + "longname";
	TString positron_long = AnlConf->read<std::string> (fieldname.Data(), "positron");
		
	fieldname = basename + "hist_plong_min";
	Double_t positron_hist_plong_min = AnlConf->read(fieldname.Data(), -1.);
	fieldname = basename + "hist_plong_max";
	Double_t positron_hist_plong_max = AnlConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_plong_bins";
	Int_t positron_hist_plong_bins = AnlConf->read(fieldname.Data(), 100);
	
	fieldname = basename + "hist_energy_min";
	Double_t positron_hist_energy_min = AnlConf->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_energy_max";
	Double_t positron_hist_energy_max = AnlConf->read(fieldname.Data(), 200.);
	fieldname = basename + "hist_energy_bins";
	Int_t positron_hist_energy_bins = AnlConf->read(fieldname.Data(), 100);
	
	fieldname = basename + "hist_tof_min";
	Double_t positron_hist_tof_min = AnlConf->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_tof_max";
	Double_t positron_hist_tof_max = AnlConf->read(fieldname.Data(), 300.);
	fieldname = basename + "hist_tof_bins";
	Int_t positron_hist_tof_bins = AnlConf->read(fieldname.Data(), 300);
	
	fieldname= basename + "hist_xy_min";
	Double_t positron_hist_xy_min = AnlConf->read(fieldname.Data(), -50.);
	fieldname= basename + "hist_xy_max";
	Double_t positron_hist_xy_max = AnlConf->read(fieldname.Data(), 50.);
	fieldname= basename + "hist_xy_bins";
	Int_t positron_hist_xy_bins = AnlConf->read(fieldname.Data(), 200);
 	
 	fieldname = basename + "hist_ptrans_max";
	Double_t positron_hist_ptrans_max = AnlConf->read(fieldname.Data(), 1.5);
	fieldname = basename + "hist_ptrans_bins";
	Int_t positron_hist_ptrans_bins = AnlConf->read(fieldname.Data(), 200);
 
	
	//-----------------------------------------------------------------//
	// Creation of parameters (check if restored from auto save file): //
	//-----------------------------------------------------------------//
	
	folder = basefolder;
	fParaAnl = MakeParameter<TRemiAnlParameter> (parname_global, folder);
	
	paraname = "Par " + electron_short + " momentum";
	fParaMomElec = MakeParameter<TRemiMomentumParameter> (paraname, folder);
	
	paraname = "Par " + ion_short + " momentum";
	fParaMomIon = MakeParameter<TRemiMomentumParameter> (paraname, folder);
	
	paraname = "Par " + positron_short + " momentum";
	fParaMomPos = MakeParameter<TRemiMomentumParameter> (paraname, folder);     
	
	paraname = "Par newton";
	fParaNewtIter = MakeParameter<TRemiNewtonParameter> (paraname, folder);
	
	
	//----------------------------//
	// Initialize other constants //
	//----------------------------//
	
	// Physical constants
	EMASS = 9.10938215e-31;
	ECHARGE = 1.602176487e-19;
	NANO = 1e-9;
	MILLI = 1e-3;
	PI = 3.1415926536;
	AUP = 1.99285179e-24; 
	AMU = 1.660538782e-27;
	// Constants for "old" longitudinal momentum calculation used in Newton's method
	pelong_thelp = fParaMomElec->accel * static_cast<Double_t>(sqrt(2* EMASS / (fParaMomElec->u * ECHARGE * fParaMomElec->CHARGE)) / NANO );
	pplong_thelp = fParaMomPos->accel * static_cast<Double_t>( sqrt(2* EMASS / (fParaMomPos->u * fParaMomPos->CHARGE * ECHARGE)) / NANO );
	n_twomqu_e = 2 * fParaMomElec->CHARGE * fParaMomElec->u * fParaMomElec->MASS * static_cast<Double_t>(( EMASS * ECHARGE / (AUP*AUP) ));
	n_twomqu_p = 2 * fParaMomPos->CHARGE * fParaMomPos->u * fParaMomPos->MASS * static_cast<Double_t>(( EMASS * ECHARGE / (AUP*AUP) ));
	n_twomqu_r = 2 * fParaMomIon->CHARGE * fParaMomIon->u * static_cast<Double_t>(( fParaMomIon->MASS * EMASS * fParaMomIon->CHARGE * ECHARGE / (AUP*AUP) ));
	prlong_const =(-1)*static_cast<Double_t> (fParaMomIon->u * fParaMomIon->CHARGE / fParaMomIon->accel * ECHARGE * NANO / AUP);//equates to derivation of dpr/dtof [the *(-1) comes from the derivation!]
	//dpz_dt_i(x,dt_i)=-(q_i*u_i/la_i)*mNANO/(mAUP)
// 	
	
	//-------------------//
	// Create histograms //
	//-------------------//
	
	// Momentum sum histograms
	folder = basefolder + "/mom/sum";
	
	hname = "Pz" + ion_short + "_Pzsum";
	htitle = "Longitudinal momentum " + ion_long + " vs. momentum sum";
	hytitle = "Pz_" + ion_short + " [a.u.]";
	fPz_Pzsum    = MakeH2<TH2I> (hname, htitle, hist_sum_plong_bins, hist_sum_plong_min, hist_sum_plong_max,ion_hist_plong_bins, ion_hist_plong_min, ion_hist_plong_max, folder, "Sum(Pz) [a.u.]", hytitle);
	
	fPz_sum	= MakeH1<TH1I> ("Pz_sum", "Longitudinal momentum sum", hist_sum_plong_bins, hist_sum_plong_min, hist_sum_plong_max, folder, "Sum(Pz) [a.u.]");
	fPz_sum_minusProj	= MakeH1<TH1I> ("Pz_sum_minusProj", "Longitudinal momentum sum minus projectile", hist_sum_plong_bins, -10, 10, folder, "Sum(Pz)-Projectile(Pz) [a.u.]");
		
	hname = "Px" + ion_short + "_Pxsum";
	htitle = "X-direction: momentum " + ion_long + " vs. momentum sum";
	hytitle = "Px_" + ion_short + " [a.u.]";
	fPx_Pxsum = MakeH2<TH2I> (hname, htitle, 2*hist_sum_ptrans_bins, -mHistPsumMax, mHistPsumMax, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, folder, "Sum(Px) [a.u.]", hytitle);
	
	fPx_sum = MakeH1<TH1I> ("Px_sum", "X-direction momentum sum", 2*hist_sum_ptrans_bins, -mHistPsumMax, mHistPsumMax, folder, "Sum(Px) [a.u.]");
	
	hname = "Py" + ion_short + "_Pysum";
	htitle = "Y-direction: momentum " + ion_long + " vs. momentum sum";
	hytitle = "Py_" + ion_short + " [a.u.]";
	fPy_Pysum    = MakeH2<TH2I> (hname, htitle, 2*hist_sum_ptrans_bins, -mHistPsumMax, mHistPsumMax, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, folder, "Sum(Py) [a.u.]", hytitle);

	fPy_sum = MakeH1<TH1I> ("Py_sum", "Y-direction momentum sum", 2*hist_sum_ptrans_bins, -mHistPsumMax, mHistPsumMax, folder, "Sum(Py) [a.u.]");
	
	hname = "Px_" + ion_short + "_" + electron_short + "+" + positron_short + "_sum";
	htitle = "X-direction: " + ion_long + " momentum vs. " + electron_long + " & " + positron_long + " sum momentum";
	hxtitle = "Sum(Px_" + electron_short + "+" + positron_short + ") [a.u.]";
	hytitle = "Px_" + ion_short + " [a.u.]";
	fPxr_Pxepsum = MakeH2<TH2I> (hname, htitle, 2*hist_sum_plong_bins, -mHistPsumMax, mHistPsumMax, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, folder, hxtitle, hytitle);
	
	hname = "Py_" + ion_short + "_" + electron_short + "+" + positron_short + "_sum";
	htitle = "Y-direction: " + ion_long + " momentum vs. " + electron_long + " & " + positron_long + " sum momentum";
	hxtitle = "Sum(Py_" + electron_short +  "+" + positron_short +  ") [a.u.]";
	hytitle = "Py_" + ion_short + " [a.u.]";
	fPyr_Pyepsum = MakeH2<TH2I> (hname, htitle, 2*hist_sum_plong_bins, -mHistPsumMax, mHistPsumMax, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, folder, hxtitle, hytitle);
	
	hname = "Pz_" + ion_short + "_" + electron_short + "+" + positron_short + "_sum";
	htitle = "Z-direction: " + ion_long + " momentum vs. " + electron_long + " & " + positron_long + " sum momentum";
	hxtitle = "Sum(Pz_" + electron_short + "+" + positron_short +  ") [a.u.]";
	hytitle = "Pz_" + ion_short + " [a.u.]";
	fPzr_Pzepsum = MakeH2<TH2I> (hname, htitle, 2*hist_sum_plong_bins, -mHistPsumMax, mHistPsumMax, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, folder, hxtitle, hytitle);
	
	hname = "Px" + positron_short + "_Px" + ion_short;
	htitle = "X-direction of " + positron_long + " momentum vs. " + "X-direction of " + ion_long + " momentum";
	hxtitle = "Px_" + ion_short + " [a.u.]";
	hytitle = "Px_" + positron_short + " [a.u.]";
	fPxp_Pxr= MakeH2<TH2I> (hname, htitle, 25, -ion_hist_ptrans_max, ion_hist_ptrans_max, 25, -positron_hist_ptrans_max, positron_hist_ptrans_max, folder, hxtitle, hytitle);
	
	hname = "Px" + positron_short + "_Px" + electron_short;
	htitle = "X-direction of " + positron_long + " momentum vs. " + "X-direction of " + electron_long + " momentum";
	hxtitle = "Px_" + electron_long + " [a.u.]";
	hytitle = "Px_" + positron_short + " [a.u.]";
	fPxp_Pxe= MakeH2<TH2I> (hname, htitle, 25, -electron_hist_ptrans_max, electron_hist_ptrans_max, 25, -positron_hist_ptrans_max, positron_hist_ptrans_max, folder, hxtitle, hytitle);
	
	hname = "Px" + electron_short + "_Px" + ion_short;
	htitle = "X-direction of " + electron_long + " momentum vs. " + "X-direction of " + ion_long + " momentum";
	hxtitle = "Px_" + ion_short + " [a.u.]";
	hytitle = "Px_" + electron_short + " [a.u.]";
	fPxe_Pxr= MakeH2<TH2I> (hname, htitle, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, 2*electron_hist_ptrans_bins, -electron_hist_ptrans_max, electron_hist_ptrans_max, folder, hxtitle, hytitle);
	
	hname = "Py" + positron_short + "_Py" + ion_short;
	htitle = "Y-direction of " + positron_long + " momentum vs. " + "Y-direction of " + ion_long + " momentum";
	hxtitle = "Py_" + ion_short + " [a.u.]";
	hytitle = "Py_" + positron_short + " [a.u.]";
	fPyp_Pyr= MakeH2<TH2I> (hname, htitle, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, 2*positron_hist_ptrans_bins, -positron_hist_ptrans_max, positron_hist_ptrans_max, folder, hxtitle, hytitle);
	
	hname = "Pz" + positron_short + "_Pz" + ion_short;
	htitle = "Z-direction of " + positron_long + " momentum vs. " + "Z-direction of " + ion_long + " momentum";
	hxtitle = "Pz_" + ion_short + " [a.u.]";
	hytitle = "Pz_" + positron_short + " [a.u.]";
	fPzp_Pzr= MakeH2<TH2I> (hname, htitle, ion_hist_plong_bins, ion_hist_plong_min, ion_hist_plong_max, positron_hist_plong_bins,positron_hist_plong_min, positron_hist_plong_max, folder, hxtitle, hytitle);
	
	hname = "Pz" + positron_short + "_Pz" + electron_short;
	htitle = "Z-direction of " + positron_long + " momentum vs. " + "Z-direction of " + electron_long + " momentum";
	hxtitle = "Pz_" + electron_short + " [a.u.]";
	hytitle = "Pz_" + positron_short + " [a.u.]";
	fPzp_Pze= MakeH2<TH2I> (hname, htitle, electron_hist_plong_bins, electron_hist_plong_min, electron_hist_plong_max, positron_hist_plong_bins,positron_hist_plong_min, positron_hist_plong_max, folder, hxtitle, hytitle);
	
	hname = "Pz" + electron_short + "_Pz" + ion_short;
	htitle = "Z-direction of " + electron_long + " momentum vs. " + "Z-direction of " + ion_long + " momentum";
	hxtitle = "Pz_" + ion_short + " [a.u.]";
	hytitle = "Pz_" + electron_short + " [a.u.]";
	fPze_Pzr= MakeH2<TH2I> (hname, htitle, ion_hist_plong_bins, ion_hist_plong_min, ion_hist_plong_max, electron_hist_plong_bins,electron_hist_plong_min, electron_hist_plong_max, folder, hxtitle, hytitle);

	// Energy spectra
        folder = basefolder + "/energy";
        
	fE_sum = MakeH1<TH1I> ("E_sum", "Energy - sum", hist_esum_bins, hist_esum_min, hist_esum_max, folder, "E_sum [eV]");
	fE_sum_check = MakeH1<TH1I> ("E_sum_check", "Energy - sum (but only events nt_i>0)", hist_esum_bins, hist_esum_min, hist_esum_max, folder, "E_sum [eV]");
	fE_sum_cpsum = MakeH1<TH1I> ("E_sum_cpsum", "Energy - sum, condition for Pz sum applies", hist_esum_bins, hist_esum_min, hist_esum_max, folder, "E_sum [eV]");
	fE_sum_pe= MakeH1<TH1I> ("E_sum_pe", "Energy - sum of positrons and electrons", hist_esum_bins, hist_esum_min, hist_esum_max, folder, "E_sum [eV]");
	
	htitle = "Longitudinal momentum of " + electron_long + " & " + positron_long + " vs. Energy sum";
	hytitle = "Pz_" + electron_short + "+" + positron_short + " [a.u.]";
	fEn_pz = MakeH2<TH2I> ("En_pz", htitle, hist_esum_bins, hist_esum_min, hist_esum_max, electron_hist_plong_bins, electron_hist_plong_min, electron_hist_plong_max, folder, "E_sum [eV]", hytitle);
	
	htitle = "X momentum of " + electron_long + " & " + positron_long + " vs. Energy sum";
	hytitle = "Px_" + electron_short + "+" + positron_short + " [a.u.]";
	fEn_px = MakeH2<TH2I> ("En_px", htitle, hist_esum_bins, hist_esum_min, hist_esum_max, electron_hist_plong_bins, electron_hist_plong_min, electron_hist_plong_max, folder, "E_sum [eV]", hytitle);
	
	htitle = "Y momentum of " + electron_long + " & " + positron_long + " vs. Energy sum";
	hytitle = "Py_" + electron_short + "+" + positron_short + " [a.u.]";
	fEn_py = MakeH2<TH2I> ("En_py", htitle, hist_esum_bins, hist_esum_min, hist_esum_max, electron_hist_plong_bins, electron_hist_plong_min, electron_hist_plong_max, folder, "E_sum [eV]", hytitle);
	
	hname = "En_" + electron_short + "_" + positron_short;
	htitle = "Energy " + electron_long + " vs. " + positron_long;
	hxtitle = "En_" + positron_short + " [eV]";
	hytitle = "En_" + electron_short + " [eV]";
	fE_PosElec = MakeH2<TH2I>  (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, hxtitle, hytitle);

	fEne = std::vector<TH1I*> (mNumElec);
        for (i=0; i<mNumElec; i++)
        {
		hname = "En_" + electron_short + (i+1);
		htitle = "Energy " + electron_long + " " + (i+1);
		fEne[i] = MakeH1<TH1I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder);
        }
	
	fEnp = std::vector<TH1I*> (mNumPos);
        for (i=0; i<mNumPos; i++)
        {
		hname = "En_" + positron_short + (i+1);
		htitle = "Energy " + positron_long + " " + (i+1);
		fEnp[i] = MakeH1<TH1I> (hname, htitle, positron_hist_energy_bins, positron_hist_energy_min, positron_hist_energy_max, folder);
        }
	
	fEnr = std::vector<TH1I*> (mNumIon);
        for (i=0; i<mNumIon; i++)
        {
		hname = "En_" + ion_short + (i+1);
		htitle = "Energy " + ion_long + " " + (i+1);
		fEnr[i] = MakeH1<TH1I> (hname, htitle, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, folder);
        }
        
        
        hname = "EnSumElec_MomSumIon";
        htitle = "Total momentum of recoil ion vs energy sum of electrons";
        hxtitle = "Energy sum of electrons [eV]";
        hytitle = "Momentum sum of recoil ion [a.u.]";
        fEnSumPosElec_MomSumIon= MakeH2<TH2I> (hname,htitle,hist_esum_bins, hist_esum_min, hist_esum_max, ion_hist_plong_bins, ion_hist_plong_min, ion_hist_plong_max, folder, hxtitle, hytitle);
	
	// Check histograms
	folder = basefolder + "/check";
	
	hname = "Tof" + ion_short + "_input";
	htitle = ion_long + " time-of-flight as come from Unpack step";
	fTr_input = MakeH1<TH1I> (hname, htitle, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof [ns]");
	
	hname = "XY" + ion_short + "_input";
	htitle = ion_long + " position as come from Unpack step";
	fXYr_input = MakeH2<TH2I> (hname, htitle, ion_hist_xy_bins, ion_hist_xy_min, ion_hist_xy_max, ion_hist_xy_bins, ion_hist_xy_min, ion_hist_xy_max, folder, "X [mm]", "Y [mm]");
	
	hname = "XY" + ion_short + "_scaled";
	htitle = ion_long + " position after scaling and shifing";
	fXYr_scaled = MakeH2<TH2I> (hname, htitle, ion_hist_xy_bins, ion_hist_xy_min, ion_hist_xy_max, ion_hist_xy_bins, ion_hist_xy_min, ion_hist_xy_max, folder, "X [mm]", "Y [mm]");
	
	fRad_e2 = std::vector<TH1I*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
		hname = "Rada_" + electron_short + (i+1);
		htitle = electron_long + " " + (i+1) + " radius";
		fRad_e2[i] = MakeH1<TH1I> (hname, htitle, 500, 0, 50, folder, "radius [mm]");
	}
	
	fRad_p2 = std::vector<TH1I*> (mNumPos);
	for (i=0; i<mNumPos; i++)
	{
		hname = "Rada_" + positron_short + (i+1);
		htitle = positron_long + " " + (i+1) + " radius";
		fRad_p2[i] = MakeH1<TH1I> (hname, htitle, 500, 0, 50, folder, "radius [mm]");
	}	
	
	hname = "Rad_vs_Tof_" + positron_short;
	htitle = positron_long + ": Radius vs Time-of-Flight";
	hxtitle = "Tof_" + positron_short + " [ns]";
	hytitle = "Rad_" + positron_short + " [mm]";
	fRad_vs_Tof_p = MakeH2<TH2I> (hname, htitle, positron_hist_tof_bins, positron_hist_tof_min, positron_hist_tof_max, 250, 0, 50, folder, hxtitle, hytitle);
	
	hname = "Rad_vs_Tof_" + electron_short;
	htitle = electron_long + ": Radius vs Time-of-Flight";
	hxtitle = "Tof_" + electron_short + " [ns]";
	hytitle = "Rad_" + electron_short + " [mm]";
	fRad_vs_Tof_e = MakeH2<TH2I> (hname, htitle, electron_hist_tof_bins, electron_hist_tof_min, electron_hist_tof_max, 250, 0, 50, folder, hxtitle, hytitle);
	
	// Histograms with energy sum condition
	folder = basefolder + "/con_es";
	
	hname = "Pxy_" + ion_short + "_con_es";
	htitle = ion_long + " - transversal momentum with energy sum condition";
	fPxy_con_es = MakeH2<TH2I> (hname, htitle, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, folder, "P_x [a.u.]", "P_y [a.u.]");

	hname = "Pz_" + ion_short + "_con_es";
	htitle = ion_long + " - longitudinal momentum with energy sum condition";
	fPz_con_es = MakeH1<TH1I> (hname, htitle, ion_hist_plong_bins, ion_hist_plong_min, ion_hist_plong_max, folder, "P_z [a.u.]");
	
	// Histograms of T0 received from Newton's method
	folder = basefolder + "/Newton";
	
	fNewtonTofI =	MakeH1<TH1I> ("Newton_tof_i", "Newton iterations for Tof", 22,0,22, folder);
	fNewtonTo   =	MakeH1<TH1F> ("Newton_to", "To spectrum from NI", positron_hist_tof_bins, 0, positron_hist_tof_max, folder);
	
	// Time spectra for positron, electron and recoil ion
	folder = basefolder + "/TOF";
	
	fTofSpecPos	= MakeH1<TH1F> ("Tof_Spec_Pos", "Time-of-Flight spectra for positrons", positron_hist_tof_bins, positron_hist_tof_min, positron_hist_tof_max, folder);
	
	fTofSpecElec	= MakeH1<TH1F> ("Tof_Spec_Elec", "Time-of-Flight spectra for electrons", electron_hist_tof_bins, electron_hist_tof_min, electron_hist_tof_max, folder);
	
	fTofSpecIon	= MakeH1<TH1F> ("Tof_Spec_Ion", "Time-of-Flight spectra for recoil ion", ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, folder);
	
	// Time Difference spectra
	folder = basefolder + "/Tdiff";	
	
	hname = "Tdiff_" + positron_short + electron_short;
	htitle = "time diff between " + positron_long + " and " + electron_long;
	fTdiff_pe = MakeH1<TH1F> (hname, htitle, 4000,-2000,2000, folder);
	
	hname = "Tdiff_" + positron_short + ion_short;
	htitle = "time diff between " + positron_long + " and " + ion_long;
	fTdiff_pr = MakeH1<TH1F> (hname, htitle, 5000,0,25000, folder);
	
	hname = "Tdiff_" + electron_short + ion_short;
	htitle = "time diff between " + electron_long + " and " + ion_long;
	fTdiff_er = MakeH1<TH1F> (hname, htitle, 5000,0,18000, folder);
	
	hname = "Tdiff_" + positron_short + electron_short + "_final";
	htitle = "time diff between " + positron_long + " and " + electron_long + "[final]";
	fTdiff_pe_final = MakeH1<TH1F> (hname, htitle, 600,-200,400, folder);
	
	hname = "Tdiff_" + positron_short + ion_short + "_final";
	htitle = "time diff between " + positron_long + " and " + ion_long + "[final]";
	fTdiff_pr_final = MakeH1<TH1F> (hname, htitle, 400,14200,14500, folder);
	
	hname = "Tdiff_" + electron_short + ion_short + "_final";
	htitle = "time diff between " + electron_long + " and " + ion_long + "[final]";
	fTdiff_er_final = MakeH1<TH1F> (hname, htitle, 300,14100,14350, folder);
	
	hname =  "Tdiff_" + electron_short + ion_short +"_vs_" + positron_short + ion_short + "_final";
	htitle = "Time diff " + electron_long + " and " + ion_long + " vs. time diff " + positron_long + " and " + ion_long + "[final]";
	hxtitle = "Time diff " + positron_long + " and " + ion_long + " [ns]";
	hytitle = "Time diff " + electron_long + " and " + ion_long + " [ns]";
	fTdiff_er_vs_pr_final = MakeH2<TH2I> (hname, htitle, 400,14200,14500, 300,14100,14350, folder, hxtitle, hytitle);
	
	hname =  "Tdiff_" + positron_short + electron_short +"_vs_" + positron_short + ion_short + "_final";
	htitle = "Time diff " + positron_long + " and " + electron_long + " vs. time diff " + positron_long + " and " + ion_long + "[final]";
	hxtitle = "Time diff " + positron_long + " and " + ion_long + " [ns]";
	hytitle = "Time diff " + positron_long + " and " + electron_long + " [ns]";
	fTdiff_pe_vs_pr_final = MakeH2<TH2I> (hname, htitle, 400,14200,14500, 600,-200,400, folder, hxtitle, hytitle);
	
	hname =  "Tdiff_" + electron_short + ion_short +"_vs_" + positron_short + ion_short;
	htitle = "Time diff " + electron_long + " and " + ion_long + " vs. time diff " + positron_long + " and " + ion_long ;
	hxtitle = "Time diff " + positron_long + " and " + ion_long + " [ns]";
	hytitle = "Time diff " + electron_long + " and " + ion_long + " [ns]";
	fTdiff_er_vs_pr = MakeH2<TH2I> (hname, htitle, 400,14200,14500, 300,14100,14350, folder, hxtitle, hytitle);
	
	hname =  "Tdiff_" + positron_short + electron_short +"_vs_" + positron_short + ion_short;
	htitle = "Time diff " + positron_long + " and " + electron_long + " vs. time diff " + positron_long + " and " + ion_long;
	hxtitle = "Time diff " + positron_long + " and " + ion_long + " [ns]";
	hytitle = "Time diff " + positron_long + " and " + electron_long + " [ns]";
	fTdiff_pe_vs_pr = MakeH2<TH2I> (hname, htitle, 350,12500,16000, 150,-50,250, folder, hxtitle, hytitle);
	
	hname =  "Tdiff_" + positron_short + electron_short +"_vs_" + positron_short + ion_short + "_conXyr";
	htitle = "Time diff " + positron_long + " and " + electron_long + " vs. time diff " + positron_long + " and " + ion_long;
	hxtitle = "Time diff " + positron_long + " and " + ion_long + " [ns]";
	hytitle = "Time diff " + positron_long + " and " + electron_long + " [ns]";
	fTdiff_pe_vs_pr_conXyr = MakeH2<TH2I> (hname, htitle, 350,12500,16000, 150,-50,250, folder, hxtitle, hytitle);
	
	// Time Difference spectra with Conditions
	folder = basefolder + "/Tdiff/con";
		
	hname = "Tdiff_" + positron_short + electron_short + "_conXyr";
	htitle = "time diff between " + positron_long + " and " + electron_long + " with Conditions ionXY";
	fTdiff_pe_conXyr = MakeH1<TH1F> (hname, htitle, 4000,-2000,2000, folder);
	
	hname = "Tdiff_" + positron_short + ion_short + "_conXyr";
	htitle = "time diff between " + positron_long + " and " + ion_long + " with Conditions ionXY";
	fTdiff_pr_conXyr = MakeH1<TH1F> (hname, htitle, 5000,0,25000, folder);
	
	hname = "Tdiff_" + electron_short + ion_short + "_conXyr";
	htitle = "time diff between " + electron_long + " and " + ion_long + " with Conditions ionXY";
	fTdiff_er_conXyr = MakeH1<TH1F> (hname, htitle, 5000,0,18000, folder);
	
	// Histograms related to positions
	folder = basefolder + "/position";
		
	hname = "Xy_conTdiff_" + ion_short;
	htitle = "xr vs. yr with time difference condition ";
	fXy_conTdiff_r= MakeH2<TH2I> (hname, htitle, ion_hist_xy_bins, ion_hist_xy_min, ion_hist_xy_max, ion_hist_xy_bins, ion_hist_xy_min, ion_hist_xy_max, folder);
	
	hname = "Xy_conTdiff_pos_" + ion_short;
	htitle = "xr vs. yr with time difference and position condition ";
	fXy_con_r= MakeH2<TH2I> (hname, htitle, ion_hist_xy_bins, -20, 20, ion_hist_xy_bins, -20, 20, folder);
	
	hname= "Xy_con" + positron_short;
	htitle = positron_long + ": x vs y with Conditions ionXY and tdiff_er";
	fXy_con_p = MakeH2<TH2I> (hname, htitle, positron_hist_xy_bins, positron_hist_xy_min, positron_hist_xy_max, positron_hist_xy_bins, positron_hist_xy_min, positron_hist_xy_max, folder);
	
	hname= "Xy_con" + electron_short;
	htitle = electron_long + ": x vs y with Conditions ionXY and tdiff_er";
	fXy_con_e = MakeH2<TH2I> (hname, htitle, electron_hist_xy_bins, electron_hist_xy_min, electron_hist_xy_max, electron_hist_xy_bins, electron_hist_xy_min, electron_hist_xy_max, folder);
	
	cout << "**** TRemiAnlProc: Created histograms" << endl;
	

	//------------------------//
	// Creation of conditions //
	//------------------------//

	// Conditions for momentum and energy sum
	fcon_psum	= MakeWinCond("c_psum", "Condition momentum sum", 0, 10, "Pz_sum", "Anl");
	fcon_esum	= MakeWinCond("c_esum", "Condition Energy sum", 0, 200, "E_sum", "Anl");	
	
	// Conditions for time differnce spectra
	fcon_tdiffpr	= MakeWinCond("c_tdiffpr", "Condition Time Difference: positron hit - recoil ion hit", 0, 15000, "Tdiff_pr", "Anl");
	fcon_tdiffer	= MakeWinCond("c_tdiffer", "Condition Time Difference: electron hit - recoil ion hit", 0, 15000, "Tdiff_er", "Anl");
	
	// PolyCondition for recoil ion to be set in Analysis Step (time difference condition is already applied)
	Double_t xvalues[5]	= {-50, -50, 50, 50, -50};
	Double_t yvalues[5]	= {-50, 50, 50, -50, 50};
	fcon_ionXY	= MakePolyCond("c_ionXY", "Condition for recoil ion in analysis step (time difference condition already applied)", 5, xvalues, yvalues, "Xy_conTdiff_r", "Anl");
	fcon_ionXYpos	= MakePolyCond("c_ionXYpos", "Condition for recoil ion to see ion position picture (time difference condition already applied)", 5, xvalues, yvalues, "Xy_conTdiff_r", "Anl");
	
	// Conditions for electron and positron energy
	TString cname, ctitle;
	fcon_ene = std::vector<TGo4WinCond*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
		cname = "c_en" + electron_short + (i+1);
		ctitle = "Condition " + electron_long + " " + (i+1);
		hname = "En_" + electron_short + (i+1);
		fcon_ene[i] = MakeWinCond(cname, ctitle, electron_hist_energy_min, electron_hist_energy_max, hname, basefolder);
	}
	fcon_enp = std::vector<TGo4WinCond*> (mNumPos);
	for (i=0; i<mNumPos; i++)
	{
		cname = "c_en" + positron_short + (i+1);
		ctitle = "Condition " + positron_long + " " + (i+1);
		hname = "En_" + positron_short + (i+1);
		fcon_enp[i] = MakeWinCond(cname, ctitle, positron_hist_energy_min, positron_hist_energy_max, hname, basefolder);
	}
		
	cout << "**** TRemiAnlProc: Created conditions" << endl;
	
	
	//-----------------------------------------//
	// Build picture for iteration calibration //
	//-----------------------------------------//
	
	// Built histograms used for Calibration picture
	fPlong_p1 = MakeH1<TH1I>("Plong_p1", "",0,0,0);	
	fPlong_e1 = MakeH1<TH1I>("Plong_e1", "",0,0,0);	
	fPlong_r1 = MakeH1<TH1I>("Plong_r1", "",0,0,0);	
	fDummy_rad_alpha_e1 =MakeH2<TH2I>("Rad_alpha_e1","", 0,0,0,0,0,0);

	pname = "Calibration";
	ptitle = "Calibration";
	fPicCalibration = MakePicture(pname, ptitle, folder, 2, 3);
	AddHistToPicture(fE_sum, fPicCalibration, 0, 0);
 	AddHistToPicture(fPlong_p1, fPicCalibration, 0,1);
 	AddHistToPicture(fPlong_e1, fPicCalibration, 0,2);
 	AddHistToPicture(fPlong_r1, fPicCalibration, 1,0);
 	AddHistToPicture(fRad_vs_Tof_e, fPicCalibration, 1,1);
 	AddHistToPicture(fDummy_rad_alpha_e1, fPicCalibration,1,2);
	
	//-------------------------//
	// Create member objects   //
	//-------------------------//
	
	// Electron momentum, position and TOF objects
	mMomElec = std::vector<TRemiPxyz*> (mNumElec);
	mPosElec = std::vector<TRemiXY*> (mNumElec);
	mTofElec = std::vector<Double_t> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
		mMomElec[i] = new TRemiPxyz (kTRUE);
		mPosElec[i] = new TRemiXY (kFALSE);
	}
	
	// Positron momentum, position and TOF objects
	mMomPos = std::vector<TRemiPxyz*> (mNumPos);
	mPosPos = std::vector<TRemiXY*> (mNumPos);
	mTofPos = std::vector<Double_t> (mNumPos);
	for (i=0; i<mNumPos; i++)
	{
		mMomPos[i] = new TRemiPxyz (kTRUE);
		mPosPos[i] = new TRemiXY (kFALSE);
	}
	
	// Positron momentum, position and TOF objects
	mMomIon = std::vector<TRemiPxyz*> (mNumIon);
	mPosIon = std::vector<TRemiXY*> (mNumIon);
	mTofIon = std::vector<Double_t> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
		mMomIon[i] = new TRemiPxyz (kTRUE);
		mPosIon[i] = new TRemiXY (kFALSE);
	}
	
	// Sum objects
	mMomSum = new TRemiPxyz (kTRUE);
	mMomSum_minusProj = new TRemiPxyz (kTRUE);
	mMomSumElecPos = new TRemiPxyz (kTRUE);
	mMomProj = new TRemiPxyz(0, 0, fParaAnl->P_Proj, kTRUE);
	
	fMomElec = new TRemiAnlProcMomentum (AnlConf, "electrons");
	fMomPos = new TRemiAnlProcMomentum (AnlConf, "positrons");
	fMomIon = new TRemiAnlProcMomentum (AnlConf, "ions");
	// Create Dissociation handler if required
		
	//gROOT->ProcessLine(".x conpar_example.C()");

}
//***********************************************************
TRemiAnlProc::TRemiAnlProc() 
  : TGo4EventProcessor("e2eAnlProc"),fInput(0)
{ 
}
//***********************************************************
TRemiAnlProc::~TRemiAnlProc() 
{ 
}


//******************************//
// Start of the Event processor //
//------------------------------//

void TRemiAnlProc::AnlProcessor(TRemiAnlEvent* poutevt) 
{
	fInput  = (TRemiUnpackEvent*) GetInputEvent();
	
	if (fInput->IsValid())
	{
		
		Int_t i;
		Bool_t flag_nt_i = kFALSE;
		Float_t randomhelp;
		Float_t energy_sum, energy_sum_pe ;
		// Parameter values for approximation of inverse TOF-function
		// Positronside
		const Float_t B_p=fParaMomPos->paramB;     
		const Float_t C_p=fParaMomPos->paramC;  ;  
		const Float_t D_p=fParaMomPos->paramD;     
		// Electronside
		const Float_t B_e= fParaMomElec->paramB;   
		const Float_t C_e= fParaMomElec->paramC;   
		const Float_t D_e= fParaMomElec->paramD;                    
				            	 
		// Variables used in Newton algorithm
		Double_t d_tpe, d_tpr, d_ter, n_to, n_po, n_delta, n_pzsum, n_dpzdsum, n_dpz_e, n_dpz_p, n_dpz_i;
		Int_t nt_i; ///< current number of iteration steps for Newtons method to get time origin of reaction
		
				
		//------------------//
		// Read input data  //
		//------------------//
		
		for(i=0; i<mNumElec; i++)
		{
			if (fInput->fiFlage[i])
			{
				mPosElec[i]->Enable();
				mPosElec[i]->SetXY(fInput->fiXe[i], fInput->fiYe[i]);
				mTofElec[i] = fInput->fiTe[i];
			}
			else
				mPosElec[i]->Disable();
		}
		for(i=0; i<mNumPos; i++)
		{
			if (fInput->fiFlagp[i])
			{
				mPosPos[i]->Enable();
				mPosPos[i]->SetXY(fInput->fiXp[i], fInput->fiYp[i]);
				mTofPos[i] = fInput->fiTp[i];
			}
			else
				mPosPos[i]->Disable();
		}
		for (i=0; i<mNumIon; i++)
		{
			if (fInput->fiFlagr)
			{
				mPosIon[i]->Enable();
				mPosIon[i]->SetXY(fInput->fiXr[i], fInput->fiYr[i]);
				mTofIon[i] = fInput->fiTr[i];
			}
			else
				mPosIon[i]->Disable();
		}
		// Input histograms
		fTr_input->Fill(mTofIon[0]);
		fXYr_input->Fill(mPosIon[0]->X(), mPosIon[0]->Y());
		fXYr_scaled->Fill( mPosIon[0]->X() - fParaMomIon->shiftX, mPosIon[0]->Y() - fParaMomIon->shiftY );
		mPosIon[0]->SetXY (mPosIon[0]->X() - fParaMomIon->shiftX, mPosIon[0]->Y() - fParaMomIon->shiftY); 
		
		//------------------------//
		// calculation of momenta //
		//------------------------//
		
		// Time differences from raw TOFs
		d_tpe = mTofElec[0] - mTofPos[0];	// Time difference between positron and electron
		d_ter = mTofIon[0] - mTofElec[0];	// Time difference between electron and recoil ion 
		d_tpr = mTofIon[0] - mTofPos[0];	// Time difference between positron and recoil ion 
		
		// Fill raw time difference spectra
		fTdiff_pe->Fill(d_tpe);
		fTdiff_er->Fill(d_ter);
		fTdiff_pr->Fill(d_tpr);
		fTdiff_er_vs_pr->Fill(d_tpr,d_ter);
		fTdiff_pe_vs_pr->Fill(d_tpr,d_tpe);
		if (fcon_ionXY->Test(mPosIon[0]->X(), mPosIon[0]->Y()))
		{
			fTdiff_pe_vs_pr_conXyr->Fill(d_tpr,d_tpe);
		}		
		// histograms with conditions applied
		if (fcon_ionXY->Test(mPosIon[0]->X(), mPosIon[0]->Y())) 
		{	
		fTdiff_pr_conXyr->Fill(d_tpr);
		fTdiff_er_conXyr->Fill(d_ter);
		fTdiff_pe_conXyr->Fill(d_tpe);	
			if (fcon_tdiffer->Test(d_ter))
			{
				fXy_con_p->Fill(mPosPos[0]->X(), mPosPos[0]->Y());
				
			}
			if (fcon_tdiffpr->Test(d_tpr))
			{
				fXy_con_e->Fill(mPosElec[0]->X(), mPosElec[0]->Y());
			}
		}
		
		if (fcon_tdiffpr->Test(d_tpr) && fcon_tdiffer->Test(d_ter))
				fXy_conTdiff_r->Fill(mPosIon[0]->X(), mPosIon[0]->Y());
		if (fcon_tdiffpr->Test(d_tpr) && fcon_tdiffer->Test(d_ter) && fcon_ionXYpos->Test(mPosIon[0]->X(), mPosIon[0]->Y()))
				fXy_con_r->Fill(mPosIon[0]->X(), mPosIon[0]->Y());
		
		// Start value for first hit 
		n_to = fParaNewtIter->NewtonTo;
		n_po = fParaNewtIter->NewtonPoSum;
		
		// Iteration precicion
		n_delta = fParaNewtIter->NewtonDelta;
		nt_i = 0;
		
		//---------------------------------------------------------//
		// Newton's method to find time origin for continuous beam //
		//---------------------------------------------------------//
		
		// Check for good (positron-ion)-hit time difference
		if ( fcon_tdiffpr->Test(d_tpr) && fcon_tdiffer->Test(d_ter) && fcon_ionXY->Test(mPosIon[0]->X(), mPosIon[0]->Y()) ) 
		{
			do
			{	
				// Reference all times to first hit
				mTofPos[0] = n_to;
				mTofElec[0] = n_to + d_tpe;
				mTofIon[0] = n_to + d_tpr; 
				// positron momentum
				fMomPos->SetInput(mTofPos, mPosPos);
				fMomPos->CalculateMomentum();
				mMomPos = fMomPos->GetMomentum();
				// electron momentum
				fMomElec->SetInput(mTofElec, mPosElec);
				fMomElec->CalculateMomentum();	
				mMomElec = fMomElec->GetMomentum();
				// ion momentum
				fMomIon->SetInput(mTofIon, mPosIon);
				fMomIon->CalculateMomentum();
				mMomIon = fMomIon->GetMomentum();
				
				nt_i++;
				// p_sum at current T0
				n_pzsum = n_po - (mMomElec[0]->Z() + mMomPos[0]->Z() + mMomIon[0]->Z());
				
				// dpzsum/dto
				n_dpz_p = ( sqrt(n_twomqu_p) * (-pplong_thelp*B_p/(mTofPos[0]*mTofPos[0]) + C_p/pplong_thelp + D_p/pplong_thelp*cos(mTofPos[0]/pplong_thelp)) );
				n_dpz_e = ( sqrt(n_twomqu_e) * (-pelong_thelp*B_e/(mTofElec[0]*mTofElec[0]) + C_e/pelong_thelp + D_e/pelong_thelp*cos(mTofElec[0]/pelong_thelp)) );
				n_dpz_i = prlong_const;
				
				n_dpzdsum = - (( sqrt(n_twomqu_e) * (-pelong_thelp*B_e/(mTofElec[0]*mTofElec[0]) + C_e/pelong_thelp + D_e/pelong_thelp*cos(mTofElec[0]/pelong_thelp)) ) + ( sqrt(n_twomqu_p) * (-pplong_thelp*B_p/(mTofPos[0]*mTofPos[0]) + C_p/pplong_thelp + D_p/pplong_thelp*cos(mTofPos[0]/pplong_thelp)) ) + ( prlong_const ) );
				// Newton step to get new T0
				n_to = n_to - n_pzsum/n_dpzdsum;
				
			}while((nt_i < fParaNewtIter->NewtonItNum) && (n_delta < fabs(n_pzsum))); // while (T0 iteration))
			mTofPos[0] = n_to;
			mTofElec[0] = n_to + d_tpe;
			mTofIon[0] = n_to + d_tpr; 
			// positron momentum
			fMomPos->SetInput(mTofPos, mPosPos);
			fMomPos->CalculateMomentum();
			mMomPos = fMomPos->GetMomentum();
			// electron momentum
			fMomElec->SetInput(mTofElec, mPosElec);
			fMomElec->CalculateMomentum();	
			mMomElec = fMomElec->GetMomentum();
			// ion momentum
			fMomIon->SetInput(mTofIon, mPosIon);
			fMomIon->CalculateMomentum();
			mMomIon = fMomIon->GetMomentum();
		} // End of NI to find time origin of reaction
		
		if (nt_i>1 && nt_i< 20)
		{
			flag_nt_i = kTRUE;
			mMomIon[0]->Enable();
		}
		else
		{
			mMomIon[0]->Disable();
		}
		
		fNewtonTofI->Fill(nt_i);
		fNewtonTo->Fill(n_to);
		for (i=0; i<mNumElec; i++)
		{
			*mPosElec[i] = fMomElec->GetValueOfPosition(i);
		}
		for (i=0; i<mNumPos; i++)
		{
			*mPosPos[i] = fMomPos->GetValueOfPosition(i);
		}		
		for (i=0; i<mNumIon; i++)
		{
			*mPosIon[i] = fMomIon->GetValueOfPosition(i);
		}
				
		//----------------------------------------//
		// spectra with valid triple coincidences //
		//----------------------------------------//
		
				
		// Building momentum sum  
		*mMomSumElecPos = *mMomElec[0] + *mMomPos[0];	// Sum of electron and positron momenta
		*mMomSum = *mMomSumElecPos + *mMomIon[0]; 	// Sum of all momenta
		*mMomSum_minusProj = *mMomSum - *mMomProj; 	// Sum of all momenta minus projectile momentum
		// Fill energy sum related histograms 
		energy_sum = mMomElec[0]->Energy() + mMomPos[0]->Energy() + mMomIon[0]->Energy(fParaMomIon->MASS);
		energy_sum_pe = mMomElec[0]->Energy() + mMomPos[0]->Energy();	
		
		
		if (nt_i>1 && nt_i< 20 && mMomIon[0]->Enabled() && mMomElec[0]->Enabled() && mMomPos[0]->Enabled() /*&& energy_sum > 40 && energy_sum < 70 && (mMomElec[0]->Z() < fParaAnl->P_Proj) && (mMomPos[0]->Z() < fParaAnl->P_Proj)*/ )
		{	
			fMomElec->FillMomentumHistograms();
			fMomPos->FillMomentumHistograms();
			fMomIon->FillMomentumHistograms();
			fTofSpecPos->Fill(mTofPos[0]);
			fRad_vs_Tof_p->Fill(mTofPos[0], mPosPos[0]->R());
			fTofSpecElec->Fill(mTofElec[0]);
			fRad_vs_Tof_e->Fill(mTofElec[0], mPosElec[0]->R());	
			fTofSpecIon->Fill(mTofIon[0]);
			
			//final time difference spectra
			fTdiff_er_final->Fill(d_ter);
			fTdiff_pr_final->Fill(d_tpr);
			fTdiff_pe_final->Fill(d_tpe);
			fTdiff_pe_vs_pr_final->Fill(d_tpr,d_tpe);
			fTdiff_er_vs_pr_final->Fill(d_tpr,d_ter);		
			
			// Radius vs. Time-of-Flight Spectra
			fE_sum_check->Fill(energy_sum);
					
			// Fill Momentum sum spectra
			fPx_Pxsum->Fill(mMomSum->X(), mMomIon[0]->X());
			fPy_Pysum->Fill(mMomSum->Y(), mMomIon[0]->Y());
			fPx_sum->Fill(mMomSum->X());
			fPy_sum->Fill(mMomSum->Y());
			fPz_Pzsum->Fill(mMomSum->Z(), mMomIon[0]->Z());
			fPz_sum->Fill(mMomSum->Z());
			fPz_sum_minusProj->Fill(mMomSum_minusProj->Z());
			fPxr_Pxepsum->Fill(mMomSumElecPos->X(), mMomIon[0]->X());	
			fPyr_Pyepsum->Fill(mMomSumElecPos->Y(), mMomIon[0]->Y());	
			fPzr_Pzepsum->Fill(mMomSumElecPos->Z(), mMomIon[0]->Z());	
			fPxp_Pxr->Fill(mMomIon[0]->X(), mMomPos[0]->X());
 			fPxe_Pxr->Fill(mMomIon[0]->X(), mMomElec[0]->X());
			fPxp_Pxe->Fill(mMomElec[0]->X(), mMomPos[0]->X());
			fPyp_Pyr->Fill(mMomIon[0]->Y(), mMomPos[0]->Y());
			fPzp_Pzr->Fill(mMomIon[0]->Z(), mMomPos[0]->Z());
			fPze_Pzr->Fill(mMomIon[0]->Z(), mMomElec[0]->Z());
			fPzp_Pze->Fill(mMomElec[0]->Z(), mMomPos[0]->Z());
			randomhelp=((Float_t)gRandom->Rndm()-0.5)*2*mHistPsumMax; // creates a random number between -mHistPsumMax and mHistPsumMax
			fPxr_Pxepsum->Fill(randomhelp,-1*randomhelp); // creates a diagonal line in Pxr_Pxesum
			fPyr_Pyepsum->Fill(randomhelp,-1*randomhelp); // creates a diagonal line in Pyr_Pxesum
			fPzr_Pzepsum->Fill(randomhelp,-1*randomhelp); // creates a diagonal line in Pyr_Pxesum
			
			// Energy spectra
			for (i=0; i<mNumElec; i++)
				fEne[i]->Fill(mMomElec[i]->Energy());

			for (i=0; i<mNumPos; i++)
				fEnp[i]->Fill(mMomPos[i]->Energy());
				
			for (i=0; i<mNumIon; i++)
				fEnr[i]->Fill(mMomIon[i]->Energy(fParaMomIon->MASS));
			
			if(fcon_psum->Test(mMomSum->Z()))
			{
				fE_sum_cpsum->Fill(energy_sum);
				Double_t momentum_sum_ion = mMomIon[0]->X() + mMomIon[0]->Y() + mMomIon[0]->Z();
				fEnSumPosElec_MomSumIon->Fill(energy_sum_pe,momentum_sum_ion);
				for (i=0; i<mNumElec; i++)
				{
					fEn_pz->Fill(energy_sum, mMomElec[i]->Z());
					fEn_px->Fill(energy_sum, mMomElec[i]->X());
					fEn_py->Fill(energy_sum, mMomElec[i]->Y());
				}
				for (i=0; i<mNumPos; i++)
				{
					fEn_pz->Fill(energy_sum, mMomPos[i]->Z());
					fEn_px->Fill(energy_sum, mMomPos[i]->X());
					fEn_py->Fill(energy_sum, mMomPos[i]->Y());
				}
				fE_PosElec->Fill(mMomPos[0]->Energy(), mMomElec[0]->Energy());
			}
			fE_sum->Fill(energy_sum);
			fE_sum_pe->Fill(energy_sum_pe);
						
			if (fcon_esum->Test(energy_sum))
			{
				fPxy_con_es->Fill(mMomIon[0]->X(), mMomIon[0]->Y());
				fPz_con_es->Fill(mMomIon[0]->Z());
			}
			
			// other histograms
			fRad_e2[0]->Fill(mPosElec[0]->R());
			fRad_p2[0]->Fill(mPosPos[0]->R());
				
			// Analyse dissociation  **** NOT USED IN POSITRON EXPERIMENT ****
// 			if (mUseDissociation)
// 			{
// 				fDissociation->AnalyseDissociation(mMomIon[0], mMomElec);
// 			}
		
		//----------------------------//
		// Write data to output event //
		//----------------------------//
		
			for(i=0;i<mNumElec;i++)
			{
				poutevt->fiFlage[i] = mMomElec[i]->Enabled();
				poutevt->fiPxe[i] = mMomElec[i]->X();
				poutevt->fiPye[i] = mMomElec[i]->Y();
				poutevt->fiPze[i] = mMomElec[i]->Z();
				poutevt->fiRe[i] = mPosElec[i]->R();
			}
			for(i=0;i<mNumPos;i++)
			{
				poutevt->fiFlagp[i] = mMomPos[i]->Enabled();
				poutevt->fiPxp[i] = mMomPos[i]->X();
				poutevt->fiPyp[i] = mMomPos[i]->Y();
				poutevt->fiPzp[i] = mMomPos[i]->Z();
				poutevt->fiRp[i] = mPosPos[i]->R();
			}
			for(i=0; i<mNumIon; i++)
			{
				poutevt->fiFlagr[i] = mMomIon[i]->Enabled();
				poutevt->fiPxr[i] = mMomIon[i]->X();
				poutevt->fiPyr[i] = mMomIon[i]->Y();
				poutevt->fiPzr[i] = mMomIon[i]->Z();
			}

			if (fcon_esum->Test(energy_sum) && fcon_psum->Test(mMomSum->Z()))  
				poutevt->SetValid(kTRUE);       // events are not stored until kTRUE is set
			else  
				poutevt->SetValid(kFALSE);
		
		} // triple coincidences
	} //  if (inputevt->IsValid())
} // Anl Event Processor

//----------------------------END OF GO4 SOURCE FILE ---------------------



