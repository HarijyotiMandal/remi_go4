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
	TString basefolder = "Anl", folder, hname, htitle, hxtitle, hytitle, basename, fieldname, paraname;
	 
	cout << "**** TRemiAnlProc: Create" << endl;

	
	//----------------------------------------------------//
	// Load options and constants from configuration file //
	//----------------------------------------------------//
	
	ConfigFile *AnlConf = new ConfigFile("Anl.conf");
	
	mNumIon = AnlConf->read ("num_ions", 1);
	mNumElec1 = AnlConf->read ("num_electrons1", 1);
	mNumElec2 = AnlConf->read ("num_electrons2", 1);
	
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
	
	// Constants for 2nd electrons
	basename = "anl_electrons2_";
	
	fieldname = basename + "shortname";
	TString electron2_short = AnlConf->read<TString> (fieldname.Data(), "e2");
	fieldname = basename + "longname";
	TString electron2_long = AnlConf->read<std::string> (fieldname.Data(), "2ndElectron");
	
	fieldname = basename + "hist_plong_min";
	Double_t electron2_hist_plong_min = AnlConf->read(fieldname.Data(), -1.);
	fieldname = basename + "hist_plong_max";
	Double_t electron2_hist_plong_max = AnlConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_plong_bins";
	Int_t electron2_hist_plong_bins = AnlConf->read(fieldname.Data(), 100);
	
	fieldname = basename + "hist_energy_min";
	Double_t electron2_hist_energy_min = AnlConf->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_energy_max";
	Double_t electron2_hist_energy_max = AnlConf->read(fieldname.Data(), 200.);
	fieldname = basename + "hist_energy_bins";
	Int_t electron2_hist_energy_bins = AnlConf->read(fieldname.Data(), 100);
	
	fieldname = basename + "hist_tof_min";
	Double_t electron2_hist_tof_min = AnlConf->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_tof_max";
	Double_t electron2_hist_tof_max = AnlConf->read(fieldname.Data(), 300.);
	fieldname = basename + "hist_tof_bins";
	Int_t electron2_hist_tof_bins = AnlConf->read(fieldname.Data(), 300);
	
	fieldname= basename + "hist_xy_min";
	Double_t electron2_hist_xy_min = AnlConf->read(fieldname.Data(), -50.);
	fieldname= basename + "hist_xy_max";
	Double_t electron2_hist_xy_max = AnlConf->read(fieldname.Data(), 50.);
	fieldname= basename + "hist_xy_bins";
	Int_t electron2_hist_xy_bins = AnlConf->read(fieldname.Data(), 200);
	
	fieldname = basename + "hist_ptrans_max";
	Double_t electron2_hist_ptrans_max = AnlConf->read(fieldname.Data(), 1.4);
	fieldname = basename + "hist_ptrans_bins";
	Int_t electron2_hist_ptrans_bins = AnlConf->read(fieldname.Data(), 200);
	
	// Constants for 1st electrons
	basename = "anl_electrons1_";
	
	fieldname = basename + "shortname";
	TString electron1_short = AnlConf->read<TString> (fieldname.Data(), "e1");
	fieldname = basename + "longname";
	TString electron1_long = AnlConf->read<std::string> (fieldname.Data(), "1stElectron");
		
	fieldname = basename + "hist_plong_min";
	Double_t electron1_hist_plong_min = AnlConf->read(fieldname.Data(), -1.);
	fieldname = basename + "hist_plong_max";
	Double_t electron1_hist_plong_max = AnlConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_plong_bins";
	Int_t electron1_hist_plong_bins = AnlConf->read(fieldname.Data(), 100);
	
	fieldname = basename + "hist_energy_min";
	Double_t electron1_hist_energy_min = AnlConf->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_energy_max";
	Double_t electron1_hist_energy_max = AnlConf->read(fieldname.Data(), 200.);
	fieldname = basename + "hist_energy_bins";
	Int_t electron1_hist_energy_bins = AnlConf->read(fieldname.Data(), 100);
	
	fieldname = basename + "hist_tof_min";
	Double_t electron1_hist_tof_min = AnlConf->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_tof_max";
	Double_t electron1_hist_tof_max = AnlConf->read(fieldname.Data(), 300.);
	fieldname = basename + "hist_tof_bins";
	Int_t electron1_hist_tof_bins = AnlConf->read(fieldname.Data(), 300);
	
	fieldname= basename + "hist_xy_min";
	Double_t electron1_hist_xy_min = AnlConf->read(fieldname.Data(), -50.);
	fieldname= basename + "hist_xy_max";
	Double_t electron1_hist_xy_max = AnlConf->read(fieldname.Data(), 50.);
	fieldname= basename + "hist_xy_bins";
	Int_t electron1_hist_xy_bins = AnlConf->read(fieldname.Data(), 200);
 	
 	fieldname = basename + "hist_ptrans_max";
	Double_t electron1_hist_ptrans_max = AnlConf->read(fieldname.Data(), 1.5);
	fieldname = basename + "hist_ptrans_bins";
	Int_t electron1_hist_ptrans_bins = AnlConf->read(fieldname.Data(), 200);
 
	
	//-----------------------------------------------------------------//
	// Creation of parameters (check if restored from auto save file): //
	//-----------------------------------------------------------------//
	
	folder = basefolder;
	fParaAnl = MakeParameter<TRemiAnlParameter> (parname_global, folder);
	
	paraname = "Par " + electron2_short + " momentum";
	fParaMomElec2 = MakeParameter<TRemiMomentumParameter> (paraname, folder);
	
	paraname = "Par " + ion_short + " momentum";
	fParaMomIon = MakeParameter<TRemiMomentumParameter> (paraname, folder);
	
	paraname = "Par " + electron1_short + " momentum";
	fParaMomElec2 = MakeParameter<TRemiMomentumParameter> (paraname, folder);     
	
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
	
	pe2long_thelp = fParaMomElec2->ACCEL * static_cast<Double_t>(sqrt(2* EMASS / (fParaMomElec2->U * ECHARGE * fParaMomElec2->CHARGE)) / NANO );
	pe2long_thelp = fParaMomElec1->ACCEL * static_cast<Double_t>( sqrt(2* EMASS / (fParaMomElec1->U * fParaMomElec1->CHARGE * ECHARGE)) / NANO );
	n_twomqu_e2 = 2 * fParaMomElec2->CHARGE * fParaMomElec2->U * fParaMomElec2->MASS * static_cast<Double_t>(( EMASS * ECHARGE / (AUP*AUP) ));
	n_twomqu_e1 = 2 * fParaMomElec1->CHARGE * fParaMomElec1->U * fParaMomElec1->MASS * static_cast<Double_t>(( EMASS * ECHARGE / (AUP*AUP) ));
	n_twomqu_r = 2 * fParaMomIon->CHARGE * fParaMomIon->U * static_cast<Double_t>(( fParaMomIon->MASS * EMASS * fParaMomIon->CHARGE * ECHARGE / (AUP*AUP) ));
	prlong_const =(-1)*static_cast<Double_t> (fParaMomIon->U * fParaMomIon->CHARGE / fParaMomIon->ACCEL * ECHARGE * NANO / AUP);//equates to derivation of dpr/dtof [the *(-1) comes from the derivation!]
	//dpz_dt_i(x,dt_i)=-(q_i*u_i/la_i)*mNANO/(mAUP)
	
	
	//-------------------//
	// Create histograms //
	//-------------------//
	
	// Momentum sum histograms
	folder = basefolder + "/momentum/sum";
	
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
	
	hname = "Px_" + ion_short + "_" + electron2_short + "+" + electron1_short + "_sum";
	htitle = "X-direction: " + ion_long + " momentum vs. " + electron2_long + " & " + electron1_long + " sum momentum";
	hxtitle = "Sum(Px_" + electron2_short + "+" + electron1_short + ") [a.u.]";
	hytitle = "Px_" + ion_short + " [a.u.]";
	fPxr_Pxe1e2sum = MakeH2<TH2I> (hname, htitle, 2*hist_sum_plong_bins, -mHistPsumMax, mHistPsumMax, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, folder, hxtitle, hytitle);
	
	hname = "Py_" + ion_short + "_" + electron2_short + "+" + electron1_short + "_sum";
	htitle = "Y-direction: " + ion_long + " momentum vs. " + electron2_long + " & " + electron1_long + " sum momentum";
	hxtitle = "Sum(Py_" + electron2_short +  "+" + electron1_short +  ") [a.u.]";
	hytitle = "Py_" + ion_short + " [a.u.]";
	fPyr_Pye1e2sum = MakeH2<TH2I> (hname, htitle, 2*hist_sum_plong_bins, -mHistPsumMax, mHistPsumMax, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, folder, hxtitle, hytitle);
	
	hname = "Pz_" + ion_short + "_" + electron2_short + "+" + electron1_short + "_sum";
	htitle = "Z-direction: " + ion_long + " momentum vs. " + electron2_long + " & " + electron1_long + " sum momentum";
	hxtitle = "Sum(Pz_" + electron2_short + "+" + electron1_short +  ") [a.u.]";
	hytitle = "Pz_" + ion_short + " [a.u.]";
	fPzr_Pze1e2sum = MakeH2<TH2I> (hname, htitle, 2*hist_sum_plong_bins, -mHistPsumMax, mHistPsumMax, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, folder, hxtitle, hytitle);
	
	hname = "Px" + electron1_short + "_Px" + ion_short;
	htitle = "X-direction of " + electron1_long + " momentum vs. " + "X-direction of " + ion_long + " momentum";
	hxtitle = "Px_" + ion_short + " [a.u.]";
	hytitle = "Px_" + electron1_short + " [a.u.]";
	fPxe1_Pxr= MakeH2<TH2I> (hname, htitle, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, 2*electron1_hist_ptrans_bins, -electron1_hist_ptrans_max, electron1_hist_ptrans_max, folder, hxtitle, hytitle);
	
	hname = "Py" + electron1_short + "_Py" + ion_short;
	htitle = "Y-direction of " + electron1_long + " momentum vs. " + "Y-direction of " + ion_long + " momentum";
	hxtitle = "Py_" + ion_short + " [a.u.]";
	hytitle = "Py_" + electron1_short + " [a.u.]";
	fPye1_Pyr= MakeH2<TH2I> (hname, htitle, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, 2*electron1_hist_ptrans_bins, -electron1_hist_ptrans_max, electron1_hist_ptrans_max, folder, hxtitle, hytitle);

	// Energy spectra
        folder = basefolder + "/energy";
        
	fE_sum = MakeH1<TH1I> ("E_sum", "Energy - sum", hist_esum_bins, hist_esum_min, hist_esum_max, folder, "E_sum [eV]");
	fE_sum_check = MakeH1<TH1I> ("E_sum_check", "Energy - sum (but only events nt_i>0)", hist_esum_bins, hist_esum_min, hist_esum_max, folder, "E_sum [eV]");
	fE_sum_cpsum = MakeH1<TH1I> ("E_sum_cpsum", "Energy - sum, condition for Pz sum applies", hist_esum_bins, hist_esum_min, hist_esum_max, folder, "E_sum [eV]");
	
	htitle = "Longitudinal momentum of " + electron2_long + " & " + electron1_long + " vs. Energy sum";
	hytitle = "Pz_" + electron2_short + "+" + electron1_short + " [a.u.]";
	fEn_pz = MakeH2<TH2I> ("En_pz", htitle, hist_esum_bins, hist_esum_min, hist_esum_max, electron2_hist_plong_bins, electron2_hist_plong_min, electron2_hist_plong_max, folder, "E_sum [eV]", hytitle);
	
	htitle = "X momentum of " + electron2_long + " & " + electron1_long + " vs. Energy sum";
	hytitle = "Px_" + electron2_short + "+" + electron1_short + " [a.u.]";
	fEn_px = MakeH2<TH2I> ("En_px", htitle, hist_esum_bins, hist_esum_min, hist_esum_max, electron2_hist_plong_bins, electron2_hist_plong_min, electron2_hist_plong_max, folder, "E_sum [eV]", hytitle);
	
	htitle = "Y momentum of " + electron2_long + " & " + electron1_long + " vs. Energy sum";
	hytitle = "Py_" + electron2_short + "+" + electron1_short + " [a.u.]";
	fEn_py = MakeH2<TH2I> ("En_py", htitle, hist_esum_bins, hist_esum_min, hist_esum_max, electron2_hist_plong_bins, electron2_hist_plong_min, electron2_hist_plong_max, folder, "E_sum [eV]", hytitle);
	
	hname = "En_" + electron2_short + "_" + electron1_short;
	htitle = "Energy " + electron2_long + " vs. " + electron1_long;
	hxtitle = "En_" + electron1_short + " [eV]";
	hytitle = "En_" + electron2_short + " [eV]";
	fE_Elec1Elec2 = MakeH2<TH2I>  (hname, htitle, electron2_hist_energy_bins, electron2_hist_energy_min, electron2_hist_energy_max, electron2_hist_energy_bins, electron2_hist_energy_min, electron2_hist_energy_max, folder, hxtitle, hytitle);

	fEne2 = std::vector<TH1I*> (mNumElec2);
        for (i=0; i<mNumElec2; i++)
        {
		hname = "En_" + electron2_short + (i+1);
		htitle = "Energy " + electron2_long + " " + (i+1);
		fEne2[i] = MakeH1<TH1I> (hname, htitle, electron2_hist_energy_bins, electron2_hist_energy_min, electron2_hist_energy_max, folder);
        }
	
	fEne1 = std::vector<TH1I*> (mNumElec1);
        for (i=0; i<mNumElec1; i++)
        {
		hname = "En_" + electron1_short + (i+1);
		htitle = "Energy " + electron1_long + " " + (i+1);
		fEne1[i] = MakeH1<TH1I> (hname, htitle, electron1_hist_energy_bins, electron1_hist_energy_min, electron1_hist_energy_max, folder);
        }
	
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
	
	fRad_e22 = std::vector<TH1I*> (mNumElec2);
	for (i=0; i<mNumElec2; i++)
	{
		hname = "Rada_" + electron2_short + (i+1);
		htitle = electron2_long + " " + (i+1) + " radius";
		fRad_e22[i] = MakeH1<TH1I> (hname, htitle, 500, 0, 50, folder, "radius [mm]");
	}
	
	fRad_e12 = std::vector<TH1I*> (mNumElec1);
	for (i=0; i<mNumElec1; i++)
	{
		hname = "Rada_" + electron1_short + (i+1);
		htitle = electron1_long + " " + (i+1) + " radius";
		fRad_e12[i] = MakeH1<TH1I> (hname, htitle, 500, 0, 50, folder, "radius [mm]");
	}	
	
	hname = "Rad_vs_Tof_" + electron1_short;
	htitle = electron1_long + ": Radius vs Time-of-Flight";
	hxtitle = "Tof_" + electron1_short + " [ns]";
	hytitle = "Rad_" + electron1_short + " [mm]";
	fRad_vs_Tof_e1 = MakeH2<TH2I> (hname, htitle, electron1_hist_tof_bins, electron1_hist_tof_min, electron1_hist_tof_max, 250, 0, 50, folder, hxtitle, hytitle);
	
	hname = "Rad_vs_Tof_" + electron2_short;
	htitle = electron2_long + ": Radius vs Time-of-Flight";
	hxtitle = "Tof_" + electron2_short + " [ns]";
	hytitle = "Rad_" + electron2_short + " [mm]";
	fRad_vs_Tof_e2 = MakeH2<TH2I> (hname, htitle, electron2_hist_tof_bins, electron2_hist_tof_min, electron2_hist_tof_max, 250, 0, 50, folder, hxtitle, hytitle);
	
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
	fNewtonTo   =	MakeH1<TH1F> ("Newton_to", "To spectrum from NI", electron1_hist_tof_bins, 0, electron1_hist_tof_max, folder);
	
	// Time spectra for positron, electron and recoil ion
	folder = basefolder + "/TOF";
	
	fTofSpecElec1	= MakeH1<TH1F> ("Tof_Spec_Elec1", "Time-of-Flight spectra for 1st electrons", electron1_hist_tof_bins, electron1_hist_tof_min, electron1_hist_tof_max, folder);
	
	fTofSpecElec2	= MakeH1<TH1F> ("Tof_Spec_Elec2", "Time-of-Flight spectra for 2nd electrons", electron2_hist_tof_bins, electron2_hist_tof_min, electron2_hist_tof_max, folder);
	
	fTofSpecIon	= MakeH1<TH1F> ("Tof_Spec_Ion", "Time-of-Flight spectra for recoil ion", ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, folder);
	
	// Time Difference spectra
	folder = basefolder + "/Tdiff";	
	
	hname = "Tdiff_" + electron1_short + electron2_short;
	htitle = "time diff between " + electron1_long + " and " + electron2_long;
	fTdiff_e1e2 = MakeH1<TH1F> (hname, htitle, 4000,-2000,2000, folder);
	
	hname = "Tdiff_" + electron1_short + ion_short;
	htitle = "time diff between " + electron1_long + " and " + ion_long;
	fTdiff_e1r = MakeH1<TH1F> (hname, htitle, 5000,0,25000, folder);
	
	hname = "Tdiff_" + electron2_short + ion_short;
	htitle = "time diff between " + electron2_long + " and " + ion_long;
	fTdiff_e2r = MakeH1<TH1F> (hname, htitle, 5000,0,18000, folder);
	
	hname = "Tdiff_" + electron1_short + electron2_short + "_final";
	htitle = "time diff between " + electron1_long + " and " + electron2_long + "[final]";
	fTdiff_e1e2_final = MakeH1<TH1F> (hname, htitle, 600,-200,400, folder);
	
	hname = "Tdiff_" + electron1_short + ion_short + "_final";
	htitle = "time diff between " + electron1_long + " and " + ion_long + "[final]";
	fTdiff_e1r_final = MakeH1<TH1F> (hname, htitle, 400,14200,14500, folder);
	
	hname = "Tdiff_" + electron2_short + ion_short + "_final";
	htitle = "time diff between " + electron2_long + " and " + ion_long + "[final]";
	fTdiff_e2r_final = MakeH1<TH1F> (hname, htitle, 300,14100,14350, folder);
	
	// Time Difference spectra with Conditions
	folder = basefolder + "/Tdiff/con";
		
	hname = "Tdiff_" + electron1_short + electron2_short + "_conXyr";
	htitle = "time diff between " + electron1_long + " and " + electron2_long + " with Conditions ionXY, tdiff_pr and tdiff_er";
	fTdiff_e1e2_conXyr = MakeH1<TH1F> (hname, htitle, 4000,-2000,2000, folder);
	
	hname = "Tdiff_" + electron1_short + ion_short + "_conXyr";
	htitle = "time diff between " + electron1_long + " and " + ion_long + " with Conditions ionXY and tdiff_er";
	fTdiff_e1r_conXyr = MakeH1<TH1F> (hname, htitle, 5000,0,25000, folder);
	
	hname = "Tdiff_" + electron2_short + ion_short + "_conXyr";
	htitle = "time diff between " + electron2_long + " and " + ion_long + " with Conditions ionXY and tdiff_pr";
	fTdiff_e2r_conXyr = MakeH1<TH1F> (hname, htitle, 5000,0,18000, folder);
	
	// Histograms related to position
	folder = basefolder + "/position";
		
	hname = "Xy_conTdiff_" + ion_short;
	htitle = "xr vs. yr with time difference condition ";
	fXy_conTdiff_r= MakeH2<TH2I> (hname, htitle, ion_hist_xy_bins, ion_hist_xy_min, ion_hist_xy_max, ion_hist_xy_bins, ion_hist_xy_min, ion_hist_xy_max, folder);
	
	hname = "Xy_conTdiff_pos_" + ion_short;
	htitle = "xr vs. yr with time difference and position condition ";
	fXy_con_r= MakeH2<TH2I> (hname, htitle, ion_hist_xy_bins, -20, 20, ion_hist_xy_bins, -20, 20, folder);
	
	hname= "Xy_con" + electron1_short;
	htitle = electron1_long + ": x vs y with Conditions ionXY and tdiff_er";
	fXy_con_e1 = MakeH2<TH2I> (hname, htitle, electron1_hist_xy_bins, electron1_hist_xy_min, electron1_hist_xy_max, electron1_hist_xy_bins, electron1_hist_xy_min, electron1_hist_xy_max, folder);
	
	hname= "Xy_con" + electron2_short;
	htitle = electron2_long + ": x vs y with Conditions ionXY and tdiff_er";
	fXy_con_e2 = MakeH2<TH2I> (hname, htitle, electron2_hist_xy_bins, electron2_hist_xy_min, electron2_hist_xy_max, electron2_hist_xy_bins, electron2_hist_xy_min, electron2_hist_xy_max, folder);
	
	/// \todo check if these histos are used any longer? 
	// Histograms used in previous version
	folder = basefolder;
	fPhi_ToF = MakeH2<TH2I> ("Phi_ToF", "Azimuthal angle vs  ToF",300,1,300,180,1,360, folder); 
	fPhie_phir = MakeH2<TH2I> ("Phie_phir", "Mutual angle recoil - el",180,1,360,180,1,360, folder);
	
	cout << "**** TRemiAnlProc: Created histograms" << endl;


	//------------------------//
	// Creation of conditions //
	//------------------------//

	// Conditions for momentum and energy sum
	fcon_psum	= MakeWinCond("c_psum", "Condition momentum sum", 0, 10, "Pz_sum", "Anl");
	fcon_esum	= MakeWinCond("c_esum", "Condition Energy sum", 0, 200, "E_sum", "Anl");	
	
	// Conditions for time differnce spectra
	fcon_tdiffe1r	= MakeWinCond("c_tdiffe1r", "Condition Time Difference: first electron hit - recoil ion hit", 0, 15000, "Tdiff_e1r", "Anl");
	fcon_tdiffe2r	= MakeWinCond("c_tdiffe2r", "Condition Time Difference: 2nd electron hit - recoil ion hit", 0, 15000, "Tdiff_e2r", "Anl");
	
	// PolyCondition for recoil ion to be set in Analysis Step (time difference condition is already applied)
	Double_t xvalues[5]	= {-50, -50, 50, 50, -50};
	Double_t yvalues[5]	= {-50, 50, 50, -50, 50};
	fcon_ionXY	= MakePolyCond("c_ionXY", "Condition for recoil ion in analysis step (time difference condition already applied)", 5, xvalues, yvalues, "Xy_conTdiff_r", "Anl");
	fcon_ionXYpos	= MakePolyCond("c_ionXYpos", "Condition for recoil ion to see ion position picture (time difference condition already applied)", 5, xvalues, yvalues, "Xy_conTdiff_r", "Anl");
	
	// Conditions for electron and positron energy
	TString cname, ctitle;
	fcon_ene2 = std::vector<TGo4WinCond*> (mNumElec2);
	for (i=0; i<mNumElec2; i++)
	{
		cname = "c_en" + electron2_short + (i+1);
		ctitle = "Condition " + electron2_long + " " + (i+1);
		hname = "En_" + electron2_short + (i+1);
		fcon_ene2[i] = MakeWinCond(cname, ctitle, electron2_hist_energy_min, electron2_hist_energy_max, hname, basefolder);
	}
	fcon_ene1 = std::vector<TGo4WinCond*> (mNumElec1);
	for (i=0; i<mNumElec1; i++)
	{
		cname = "c_en" + electron1_short + (i+1);
		ctitle = "Condition " + electron1_long + " " + (i+1);
		hname = "En_" + electron1_short + (i+1);
		fcon_ene1[i] = MakeWinCond(cname, ctitle, electron1_hist_energy_min, electron1_hist_energy_max, hname, basefolder);
	}
		
	cout << "**** TRemiAnlProc: Created conditions" << endl;
	
	
	//-----------------------------------------//
	// Build picture for iteration calibration //
	//-----------------------------------------//
	
	if (GetPicture("newton")==0)
	{
		fnewton = new TGo4Picture("newton","Momentum Calibration",3,3);
		/** \todo select histograms which could be added to this picutre */
		fnewton->SetDrawOption("COL");
		AddPicture(fnewton);
		cout << "**** TRemiAnlProc: Created pictures" << endl;
	}
	else  // got them from autosave file, restore pointers
	{
		fnewton = GetPicture("newton");
		cout << "**** TRemiAnlProc: Restored pictures from autosave" << endl;
	}
	
	
	//-------------------------//
	// Create member objects   //
	//-------------------------//
	
	// 2nd Electron momentum, position and TOF objects
	mMomElec2 = std::vector<TRemiPxyz*> (mNumElec2);
	mPosElec2 = std::vector<TRemiXY*> (mNumElec2);
	mTofElec2 = std::vector<Double_t> (mNumElec2);
	for (i=0; i<mNumElec2; i++)
	{
		mMomElec2[i] = new TRemiPxyz (kTRUE);
		mPosElec2[i] = new TRemiXY (kFALSE);
	}
	
	// 1st Electron momentum, position and TOF objects
	mMomElec1 = std::vector<TRemiPxyz*> (mNumElec1);
	mPosElec1 = std::vector<TRemiXY*> (mNumElec1);
	mTofElec1 = std::vector<Double_t> (mNumElec1);
	for (i=0; i<mNumElec1; i++)
	{
		mMomElec1[i] = new TRemiPxyz (kTRUE);
		mPosElec1[i] = new TRemiXY (kFALSE);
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
	mMomSumElec1Elec2 = new TRemiPxyz (kTRUE);
	mMomProj = new TRemiPxyz(0, 0, fParaAnl->P_Proj, kTRUE);
	
	fMomElec2 = new TRemiAnlProcMomentum (AnlConf, "electrons2");
	fMomElec1 = new TRemiAnlProcMomentum (AnlConf, "electtrons1");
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
		Float_t energy_sum;
		// Parameter values for approximation of inverse TOF-function
		// Positronside
		const Float_t B_p=fParaMomElec1->paramB;     
		const Float_t C_p=fParaMomElec1->paramC;  ;  
		const Float_t D_p=fParaMomElec1->paramD;     
		// Electronside
		const Float_t B_e= fParaMomElec2->paramB;   
		const Float_t C_e= fParaMomElec2->paramC;   
		const Float_t D_e= fParaMomElec2->paramD;                    
				            	 
		// Variables used in Newton algorithm
		Double_t d_te1e2, d_te1r, d_te2r, n_to, n_po, n_delta, n_pzsum, n_dpzdsum, n_dpz_e, n_dpz_p, n_dpz_i;
		Int_t nt_i; ///< current number of iteration steps for Newtons method to get time origin of reaction
		
				
		//------------------//
		// Read input data  //
		//------------------//
		
		for(i=0; i<mNumElec1; i++)
		{
			if (fInput->fiFlage1[i])
			{
				mPosElec1[i]->Enable();
				mPosElec1[i]->SetXY(fInput->fiXe1[i], fInput->fiYe1[i]);
				mTofElec1[i] = fInput->fiTe1[i];
			}
			else
				mPosElec1[i]->Disable();
		}
		for(i=0; i<mNumElec2; i++)
		{
			if (fInput->fiFlage2[i])
			{
				mPosElec2[i]->Enable();
				mPosElec2[i]->SetXY(fInput->fiXe2[i], fInput->fiYe2[i]);
				mTofElec2[i] = fInput->fiTe2[i];
			}
			else
				mPosElec2[i]->Disable();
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
		d_te1e2 = mTofElec2[0] - mTofElec1[0];	// Time difference between 1st and 2nd electron
		d_te2r = mTofIon[0] - mTofElec2[0];	// Time difference between 2nd electron and recoil ion 
		d_te1r = mTofIon[0] - mTofElec1[0];	// Time difference between 1st electron and recoil ion 
		
		// Fill raw time difference spectra
		fTdiff_e1e2->Fill(d_te1e2);
		fTdiff_e2r->Fill(d_te2r);
		fTdiff_e1r->Fill(d_te1r);
		
		// histograms with conditions applied
		if (fcon_tdiffe1r->Test(d_te1r) && fcon_tdiffe2r->Test(d_te2r))
		{             
			fTdiff_e1e2_conXyr->Fill(d_te1e2);
		}
		
		if (fcon_ionXY->Test(mPosIon[0]->X(), mPosIon[0]->Y())) 
		{
			if (fcon_tdiffe2r->Test(d_te2r))
			{
				fTdiff_e1r_conXyr->Fill(d_te1r);
				fXy_con_e1->Fill(mPosElec1[0]->X(), mPosElec1[0]->Y());
				
			}
			if (fcon_tdiffe1r->Test(d_te1r))
			{
				fTdiff_e2r_conXyr->Fill(d_te2r);
				fXy_con_e2->Fill(mPosElec2[0]->X(), mPosElec2[0]->Y());
			}
		}
		
		if (fcon_tdiffe1r->Test(d_te1r) && fcon_tdiffe2r->Test(d_te2r))
				fXy_conTdiff_r->Fill(mPosIon[0]->X(), mPosIon[0]->Y());
		if (fcon_tdiffe1r->Test(d_te1r) && fcon_tdiffe2r->Test(d_te2r) && fcon_ionXYpos->Test(mPosIon[0]->X(), mPosIon[0]->Y()))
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
		if ( fcon_tdiffe1r->Test(d_te1r) && fcon_tdiffe2r->Test(d_te2r) && fcon_ionXY->Test(mPosIon[0]->X(), mPosIon[0]->Y()) ) 
		{
			do
			{	
				// Reference all times to first hit
				mTofElec1[0] = n_to;
				mTofElec2[0] = n_to + d_te1e2;
				mTofIon[0] = n_to + d_te1r; 
				// positron momentum
				fMomElec1->SetInput(mTofElec1, mPosElec1);
				fMomElec1->CalculateMomentum();
				mMomElec1 = fMomElec1->GetMomentum();
				// electron momentum
				fMomElec2->SetInput(mTofElec2, mPosElec2);
				fMomElec2->CalculateMomentum();	
				mMomElec2 = fMomElec2->GetMomentum();
				// ion momentum
				fMomIon->SetInput(mTofIon, mPosIon);
				fMomIon->CalculateMomentum();
				mMomIon = fMomIon->GetMomentum();
				
				nt_i++;
				// p_sum at current T0
				n_pzsum = n_po - (mMomElec2[0]->Z() + mMomElec1[0]->Z() + mMomIon[0]->Z());
				
				// dpzsum/dto
				n_dpz_p = ( sqrt(n_twomqu_e1) * (-pe1long_thelp*B_p/(mTofElec1[0]*mTofElec1[0]) + C_p/pe1long_thelp + D_p/pe1long_thelp*cos(mTofElec1[0]/pe1long_thelp)) );
				n_dpz_e = ( sqrt(n_twomqu_e2) * (-pe2long_thelp*B_e/(mTofElec2[0]*mTofElec2[0]) + C_e/pe2long_thelp + D_e/pe2long_thelp*cos(mTofElec2[0]/pe2long_thelp)) );
				n_dpz_i = prlong_const;
				
				n_dpzdsum = - (( sqrt(n_twomqu_e2) * (-pe2long_thelp*B_e/(mTofElec2[0]*mTofElec2[0]) + C_e/pe2long_thelp + D_e/pe2long_thelp*cos(mTofElec2[0]/pe2long_thelp)) ) + ( sqrt(n_twomqu_e1) * (-pe1long_thelp*B_p/(mTofElec1[0]*mTofElec1[0]) + C_p/pe1long_thelp + D_p/pe1long_thelp*cos(mTofElec1[0]/pe1long_thelp)) ) + ( prlong_const ) );
				// Newton step to get new T0
				n_to = n_to - n_pzsum/n_dpzdsum;
				
			}while((nt_i < fParaNewtIter->NewtonItNum) && (n_delta < fabs(n_pzsum))); // while (T0 iteration))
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
		//if (nt_i>0)
		//{					
// 			fTofSpecPos->Fill(n_to);
// 			fTofSpecElec->Fill(n_to+d_te1e2);	
// 			fTofSpecIon->Fill(n_to+d_te1r);
		//}
		for (i=0; i<mNumElec2; i++)
		{
			*mPosElec2[i] = fMomElec2->GetValueOfPosition(i);
		}
		for (i=0; i<mNumElec1; i++)
		{
			*mPosElec1[i] = fMomElec1->GetValueOfPosition(i);
		}		
		for (i=0; i<mNumIon; i++)
		{
			*mPosIon[i] = fMomIon->GetValueOfPosition(i);
		}
		
		//fXy_r->Fill(mPosIon[0]->X(), mPosIon[0]->Y());
		
		/*// histograms with conditions applied
		if (mMomElec1[0]->Enabled() && mMomElec[0]->Enabled() && mMomIon[0]->Enabled())
		{	
			if (fcon_tdiffe1r->Test(d_te1r) && fcon_tdiffe2r->Test(d_te2r))
				fXy_conTdiff_r->Fill(mPosIon[0]->X(), mPosIon[0]->Y());
				
			if (fcon_tdiffe1r->Test(d_te1r) && fcon_tdiffe2r->Test(d_te2r) && fcon_ionXYpos->Test(mPosIon[0]->X(), mPosIon[0]->Y()))
				fXy_conTdiff_pos_r->Fill(mPosIon[0]->X(), mPosIon[0]->Y());
							
			if (fcon_ionXY->Test(mPosIon[0]->X(), mPosIon[0]->Y()))
			{                    
				fTdiff_e1e2_conXyr->Fill(d_te1e2);
				fTdiff_e1r_conXyr->Fill(d_te1r);
				fTdiff_e2r_conXyr->Fill(d_te2r);
			}
		}*/ 
		
		//----------------------------------------//
		// spectra with valid triple coincidences //
		//----------------------------------------//
		
// 		if ( mMomIon[0]->Enabled() && mMomElec[0]->Enabled() && mMomElec1[0]->Enabled() && (mMomElec[0]->Z() < fParaAnl->P_Proj) && (mMomElec1[0]->Z() < fParaAnl->P_Proj) && fcon_enp[0]->Test(mMomElec1[0]->Energy()) && fcon_ene[0]->Test(mMomElec[0]->Energy()) && fcon_tdiffe1r->Test(d_te1r) && fcon_tdiffe2r->Test(d_te2r) && fcon_ionXY->Test(mPosIon[0]->X(), mPosIon[0]->Y()) )
// 		{
// // 			fRad_vs_Tof_p->Fill(mTofElec1[0], mPosElec1[0]->R());
// // 			fRad_vs_Tof_e->Fill(mTofElec2[0], mPosElec[0]->R());
// 		}
				
		// Building momentum sum  
		*mMomSumElec1Elec2 = *mMomElec2[0] + *mMomElec1[0];	// Sum of 1st and 2nd electron momenta
		*mMomSum = *mMomSumElec1Elec2 + *mMomIon[0]; 	// Sum of all momenta
		*mMomSum_minusProj = *mMomSum - *mMomProj; 	// Sum of all momenta minus projectile momentum
		// Fill energy sum related histograms 
		energy_sum = mMomElec2[0]->Energy() + mMomElec1[0]->Energy() + mMomIon[0]->Energy();
				
		if (mMomIon[0]->Enabled())
		{
			fTofSpecIon->Fill(mTofIon[0]);
		}
		
		if (nt_i>1 && nt_i< 20 && fcon_esum->Test(energy_sum))
		{	
			fRad_vs_Tof_e1->Fill(mTofElec1[0], mPosElec1[0]->R());
			fRad_vs_Tof_e2->Fill(mTofElec2[0], mPosElec2[0]->R());
			fTofSpecElec1->Fill(mTofElec1[0]);
			fMomElec2->FillMomentumHistograms();
			fMomElec1->FillMomentumHistograms();
			fMomIon->FillMomentumHistograms();
			//fTofSpecPos->Fill(mTofElec1[0]);
			fTofSpecElec2->Fill(mTofElec2[0]);	
			fTofSpecIon->Fill(mTofIon[0]);
			//final time difference spectra
			fTdiff_e2r_final->Fill(d_te2r);
			fTdiff_e1r_final->Fill(d_te1r);
			fTdiff_e1e2_final->Fill(d_te1e2);			
			// Radius vs. Time-of-Flight Spectra
			fE_sum_check->Fill(energy_sum);
				
// 			// Building momentum sum  
// 			*mMomSumElec1Elec2 = *mMomElec[0] + *mMomElec1[0];	// Sum of electron and positron momenta
// 			*mMomSum = *mMomSumElec1Elec2 + *mMomIon[0]; 	// Sum of all momenta
// 			*mMomSum_minusProj = *mMomSum - *mMomProj; 	// Sum of all momenta minus projectile momentum
					
			// Fill Momentum sum spectra
			fPx_Pxsum->Fill(mMomSum->X(), mMomIon[0]->X());
			fPy_Pysum->Fill(mMomSum->Y(), mMomIon[0]->Y());
			fPx_sum->Fill(mMomSum->X());
			fPy_sum->Fill(mMomSum->Y());
			fPz_Pzsum->Fill(mMomSum->Z(), mMomIon[0]->Z());
			fPz_sum->Fill(mMomSum->Z());
			fPz_sum_minusProj->Fill(mMomSum_minusProj->Z());
			fPxr_Pxe1e2sum->Fill(mMomSumElec1Elec2->X(), mMomIon[0]->X());	
			fPyr_Pye1e2sum->Fill(mMomSumElec1Elec2->Y(), mMomIon[0]->Y());	
			fPzr_Pze1e2sum->Fill(mMomSumElec1Elec2->Z(), mMomIon[0]->Z());	
			fPxe1_Pxr->Fill(mMomIon[0]->X(), mMomElec1[0]->X());
			fPye1_Pyr->Fill(mMomIon[0]->Y(), mMomElec1[0]->Y());
			randomhelp=((Float_t)gRandom->Rndm()-0.5)*2*mHistPsumMax; // creates a random number between -mHistPsumMax and mHistPsumMax
			fPxr_Pxe1e2sum->Fill(randomhelp,-1*randomhelp); // creates a diagonal line in Pxr_Pxesum
			fPyr_Pye1e2sum->Fill(randomhelp,-1*randomhelp); // creates a diagonal line in Pyr_Pxesum
			fPzr_Pze1e2sum->Fill(randomhelp,-1*randomhelp); // creates a diagonal line in Pyr_Pxesum
			
			// Energy spectra
			for (i=0; i<mNumElec2; i++)
				fEne2[i]->Fill(mMomElec2[i]->Energy());
			
			// Energy spectra
			for (i=0; i<mNumElec1; i++)
				fEne1[i]->Fill(mMomElec1[i]->Energy());
			
			// Fill energy sum related histograms 
			// energy_sum = mMomElec[0]->Energy() + mMomElec1[0]->Energy() + mMomIon[0]->Energy();
			if(fcon_psum->Test(mMomSum->Z()))
			{
				fE_sum_cpsum->Fill(energy_sum);
				for (i=0; i<mNumElec2; i++)
				{
					fEn_pz->Fill(energy_sum, mMomElec2[i]->Z());
					fEn_px->Fill(energy_sum, mMomElec2[i]->X());
					fEn_py->Fill(energy_sum, mMomElec2[i]->Y());
				}
				for (i=0; i<mNumElec1; i++)
				{
					fEn_pz->Fill(energy_sum, mMomElec1[i]->Z());
					fEn_px->Fill(energy_sum, mMomElec1[i]->X());
					fEn_py->Fill(energy_sum, mMomElec1[i]->Y());
				}
				fE_Elec1Elec2->Fill(mMomElec1[0]->Energy(), mMomElec2[0]->Energy());
			}
			fE_sum->Fill(energy_sum);
						
			if (fcon_esum->Test(energy_sum))
			{
				fPxy_con_es->Fill(mMomIon[0]->X(), mMomIon[0]->Y());
				fPz_con_es->Fill(mMomIon[0]->Z());
			}
			
			// other histograms
			fRad_e22[0]->Fill(mPosElec2[0]->R());
			fRad_e12[0]->Fill(mPosElec1[0]->R());
				
			// Analyse dissociation  **** NOT USED IN POSITRON EXPERIMENT ****
// 			if (mUseDissociation)
// 			{
// 				fDissociation->AnalyseDissociation(mMomIon[0], mMomElec);
// 			}
		
		//----------------------------//
		// Write data to output event //
		//----------------------------//
		
			for(i=0;i<mNumElec2;i++)
			{
				poutevt->fiFlage2[i] = mMomElec2[i]->Enabled();
				poutevt->fiPxe2[i] = mMomElec2[i]->X();
				poutevt->fiPye2[i] = mMomElec2[i]->Y();
				poutevt->fiPze2[i] = mMomElec2[i]->Z();
				poutevt->fiRe2[i] = mPosElec2[i]->R();
			}
			for(i=0;i<mNumElec1;i++)
			{
				poutevt->fiFlage1[i] = mMomElec1[i]->Enabled();
				poutevt->fiPxe1[i] = mMomElec1[i]->X();
				poutevt->fiPye1[i] = mMomElec1[i]->Y();
				poutevt->fiPze1[i] = mMomElec1[i]->Z();
				poutevt->fiRe1[i] = mPosElec1[i]->R();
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



