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
#include "TRemiPelectronParameter.h"
#include "TRemiPionParameter.h"
#include "TRemiNewtonParameter.h"

#include "UserFunction.h"

//***********************************************************
// this one is used in TRemiAnlFact
TRemiAnlProc::TRemiAnlProc(const char* name)
  :TGo4EventProcessor(name)
{
	Int_t k,j;
	Long_t i;
	Text_t chis[64];  /// fixme maybe this texts are not needed any longer
	Text_t chead[64];
	TString basefolder = "Anl", folder, hname, htitle, hxtitle, hytitle, basename, fieldname, paraname;
	 
	cout << "**** TRemiAnlProc: Create" << endl;
	
	// Creation of pointer to UserFunctions
	fFunction = new UserFunction();

	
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
	
	// Constants for ion momentum spectra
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
	Double_t ion_hist_tof_max = AnlConf->read(fieldname.Data(), 5000.);
	fieldname = basename + "hist_tof_bins";
	Int_t ion_hist_tof_bins = AnlConf->read(fieldname.Data(), 1000);
	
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
	fParaMomPosi = MakeParameter<TRemiMomentumParameter> (paraname, folder);     
	
	paraname = "Par newton";
	fParanewt = MakeParameter<TRemiNewtonParameter> (paraname, folder);

	//----------------------------//
	// Initialize other constants //
	//----------------------------//
  
  // physical constants
	EMASS = 9.10938215e-31;
	ECHARGE = 1.602176487e-19;
	NANO = 1e-9;
	MILLI = 1e-3;
	PI = 3.1415926536;
	TWOPI = 2. * 3.1415926536;
	RAD2DEG = 180. / 3.1415926536;
	AUP = 1.99285179e-24; // momentum conversion a.u. to SI
	AMU = 1.660538782e-27;
	
	IMASS = fParamomr->MASS * AMU;
	ICHARGE = fParamomr->CHARGE * ECHARGE;

	EP2EV = (Float_t) (AUP / EMASS * AUP / 2 / ECHARGE); // conversion from electron momentum squared in a.u.^2 to electron energy in eV

  // constants for Newton algorithm
	// positron
	np_dm = fParamomp->DRIFT * (Float_t) (EMASS / NANO / AUP);
	np_twoam = 2 * fParamomp->ACCEL * (Float_t) (EMASS / NANO / AUP);
	np_twomqu  = 2 * fParamomp->U * (Float_t) ( EMASS * ECHARGE / (AUP*AUP) );
	// electron
	ne_dm = fParamome->DRIFT * (Float_t) (EMASS / NANO / AUP);
	ne_twoam = 2 * fParamome->ACCEL * (Float_t) (EMASS / NANO / AUP);
	ne_twomqu  = 2 * fParamome->U * (Float_t) ( EMASS * ECHARGE / (AUP*AUP) );
	// recoil ion	
	ni_dm = fParamomr->DRIFT * (Float_t) (IMASS / NANO / AUP);
	ni_twoam = 2 * fParamomr->ACCEL * (Float_t) (IMASS / NANO / AUP);
	ni_twomqu = 2 * fParamomr->U * (Float_t) (IMASS * ICHARGE / (AUP*AUP) );
	
  // constants for old longitudinal momentum calculation
	pelong_thelp = fParamomp->ACCEL * (Float_t) (sqrt(2 * EMASS / (fParamome->U * ECHARGE)) / NANO );
	pelong_p = (Float_t) ( (ICHARGE * fParamomr->U / fParamomr->ACCEL) * ( 2*EMASS*NANO / (AUP*AUP) ) );
	
  // constant for transversial electron momentum
	petrans_const = PI * MILLI * (Float_t) (EMASS / (NANO * AUP));
  
  // constant for transversial positron momentum
	pptrans_const = PI * MILLI * (Float_t) (EMASS / (NANO * AUP));
	
  // constants for ion momentum calculation
	prtrans_const = fParamomr->MASS * (Float_t) ( AMU * MILLI / (AUP * NANO) );
	prlong_const = fParamomr->U * fParamomr->CHARGE / fParamomr->ACCEL * (Float_t) ( ECHARGE * NANO / AUP );//equates to derivation of dpr/dtof







	//-------------------//
	// Create histograms //
	//-------------------//
	
	// Momentum sum histograms
	folder = basefolder + "/momentum/sum";
	
	hname = "Pz" + ion_short + "_Pzsum";
	htitle = "Longitudinal momentum " + ion_long + " vs. momentum sum";
	hytitle = "Pz_" + ion_short + " [a.u.]";
	fPz_Pzsum    = MakeH2<TH2I> (hname, htitle, hist_sum_plong_bins, hist_sum_plong_min, hist_sum_plong_max,ion_hist_plong_bins, ion_hist_plong_min, ion_hist_plong_max, folder, "Sum(Pz) [a.u.]", hytitle);
	
	fPz_sum    = MakeH1<TH1I> ("Pzsum", "Longitudinal momentum sum", hist_sum_plong_bins, hist_sum_plong_min, hist_sum_plong_max, folder, "Sum(Pz) [a.u.]");
	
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
	hxtitle = "Sum(Px_" + electron_short "+" + positron_short + ") [a.u.]";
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
	
	// Energy spectra
        folder = basefolder + "/energy";
	fE_sum = MakeH1<TH1I> ("E_sum", "Energy - sum", hist_esum_bins, hist_esum_min, hist_esum_max, folder, "E_sum [eV]");
	fE_sum_cpsum = MakeH1<TH1I> ("E_sum_cpsum", "Energy - sum, condition for Pz sum applies", hist_esum_bins, hist_esum_min, hist_esum_max, folder, "E_sum [eV]");
	
	htitle = "Longitudinal momentum of " + electron_long + " & " + positron_long + " vs. Energy sum";
	hytitle = "Pz_" + electron_short + "+" + positron_short + " [a.u.]";
	fEn_pz = MakeH2<TH2I> ("En_pz", htitle, hist_esum_bins, hist_esum_min, hist_esum_max, electron_hist_plong_bins, electron_hist_plong_min, electron_hist_plong_max, folder, "E_sum [eV]", hytitle);
	
	htitle = "X momentum of " + electron_long + " & " + positron_long + " vs. Energy sum";
	hytitle = "Px_" + electron_short + "+" + positron_short + " [a.u.]";
	fEn_px = MakeH2<TH2I> ("En_px", htitle, hist_esum_bins, hist_esum_min, hist_esum_max, electron_hist_plong_bins, electron_hist_plong_min, electron_hist_plong_max, folder, "E_sum [eV]", hytitle)
	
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
	
	fEne = std::vector<TH1I*> (mNumPos);
        for (i=0; i<mNumPos; i++)
        {
		hname = "En_" + positron_short + (i+1);
		htitle = "Energy " + positron_long + " " + (i+1);
		fEnp[i] = MakeH1<TH1I> (hname, htitle, positron_hist_energy_bins, positron_hist_energy_min, positron_hist_energy_max, folder);
        }
	
	// Check histograms
	folder = basefolder + "/check";
	
	hname = "Tof" + ion_short + "_input";
	htitle = ion_long + " time-of-flight as come from Unpack step";
	fTr_input = MakeH1<TH1I> (hname, htitle, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof [ns]");
	
	hname = "XY" + ion_short + "_input";
	htitle = ion_long + " position as come from Unpack step";
	fXYr_input = MakeH2<TH2I> (hname, htitle, 200, -50, 50, 200, -50, 50, folder, "X [mm]", "Y [mm]");
	
	hname = "XY" + ion_short + "_scaled";
	htitle = ion_long + " position after scaling and shifing";
	fXYr_scaled = MakeH2<TH2I> (hname, htitle, 200, -50, 50, 200, -50, 50, folder, "X [mm]", "Y [mm]");
	
	fRad_e2 = std::vector<TH1I*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
		hname = "Rada_" + electron_short + (i+1);
		htitle = electron_long + " " + (i+1) + " radius";
		fRad_e2[i] = MakeH1<TH1I> (hname, htitle, 500, 0, 50, folder, "radius [mm]");
	}
	
	fRad_p2 = std::vector<TH1I*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
		hname = "Rada_" + positron_short + (i+1);
		htitle = positron_long + " " + (i+1) + " radius";
		fRad_p2[i] = MakeH1<TH1I> (hname, htitle, 500, 0, 50, folder, "radius [mm]");
	}	
	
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
	
	fNewtonTofI =	MakeH1<TH1I> ("Newton_tof_i", "Newton iterations for Tof", 20,.5,20.5, folder);
	fNewtonTo   =	MakeH1<TH1F> ("Newton_to", "To spectrum from NI", 500,0,500, folder);
	
	// Time Difference spectra
	folder = basefolder + "/Tdiff";	
	
	hname = "Tdiff" + positron_short + "+" + electron_short;
	htitle = "time diff between " + positron_long " and " + electron_long;
	fTdiffpe = MakeH1<TH1F> (hname, htitle, 4000,-2000,2000, folder);
	
	hname = "Tdiff" + positron_short + "+" + ion_short;
	htitle = "time diff between " + positron_long " and " + ion_long;
	fTdiffpr = MakeH1<TH1F> (hname, htitle, 5000,0,25000, folder);
	
	hname = "Tdiff" + ion_short + "+" + electron_short;
	htitle = "time diff between " + ion_long " and " + electron_long;
	fTdiffre = MakeH1<TH1F> (hname, htitle, 5000,0,18000, folder);
	
	//Time Difference spectra with Conditions
	folder = basefolder + "/Tdiff/con";
		
	hname = "Tdiff" + positron_short + "+" + electron_short + "_conXyr";
	htitle = "time diff between " + positron_long " and " + electron_long + " with PolyCon ionXY";
	fTdiffpe_conXyr = MakeH1<TH1F> (hname, htitle, 4000,-2000,2000, folder);
	
	hname = "Tdiff" + positron_short + "+" + ion_short + "_conXyr";
	htitle = "time diff between " + positron_long " and " + ion_long + " with PolyCon ionXY";
	fTdiffpr_conXyr = MakeH1<TH1F> (hname, htitle, 5000,0,25000, folder);
	
	hname = "Tdiff" + electron_short + "+" + ion_short + "_conXyr";
	htitle = "time diff between " + electron_long " and " + ion_long + " with PolyCon ionXY";
	fTdiffre_conXyr = MakeH1<TH1F> (hname, htitle, 5000,0,18000, folder);
	
	hname = "Xy_conTdiff_" + ion_short;
	htitle = "xr vs. yr with time difference condition "
	fXy_conTdiff_r= MakeH2<TH2I> (hname, htitle, 200, -50, 50, 200, -50, 50, folder);
	
	///fixme check if these histos are used any longer?!?!?!
	// Histograms used in previous version
	folder = basefolder;
	fPhi_ToF = MakeH2<TH2I> ("Phi_ToF", "Azimuthal angle vs  ToF",300,1,300,180,1,360, folder); 
	fQ_value = MakeH2<TH2I> ("Q_value", "Q_value",201,-1.00,1.00,200,-1.99,2.00, folder);
	fPhie_phir = MakeH2<TH2I> ("Phie_phir", "Mutual angle recoil - el",180,1,360,180,1,360, folder);
	fXy_r= MakeH2<TH2I> ("Xy_r", "xr vs. yr", 200, -50, 50, 200, -50, 50, folder);
	
	
	cout << "**** TRemiAnlProc: Created histograms" << endl;


	//------------------------//
	// Creation of conditions //
	//------------------------//

	fcon_psum	= MakeWinCond("c_psum", "Condition momentum sum", 0, 10, "Pzsum", "Anl");
	fcon_esum	= MakeWinCond("c_esum", "Condition Energy sum", 0, 200, "E_sum", "Anl");	
	//conditions for time differnce spectra
	fcon_tdiffpr	= MakeWinCond("c_tdiffpr", "Condition Time Difference: positron hit - recoil ion hit", 0, 15000, "Tdiffpr", "Anl");
	fcon_tdiffre	= MakeWinCond("c_tdiffre", "Condition Time Difference: electron hit - recoil ion hit", 0, 15000, "Tdiffre", "Anl");
	// PolyCondition for recoil ion to be set in Analysis Step (time difference condition is already applied)
	Double_t xvalues[5] = {-50, -50, 50, 50, -50};
	Double_t yvalues[5] = {-50, 50, 50, -50, 50};
	fcon_ionXY	= MakePolyCond("c_ionXY", "Condition for recoil ion in analysis step (time difference condition already applied)", 5, xvalues, yvalues, "Xy_conTdiff_r", "Anl");
	
	
	cout << "**** TRemiAnlProc: Created conditions" << endl;
	
	
	//-----------------------------------------//
	// Build picture for iteration calibration //
	//-----------------------------------------//
	
	if (GetPicture("newton")==0)
	{
		fnewton = new TGo4Picture("newton","Momentum Calibration",3,3);
		/** \todo select histograms whihc could be added to this picutre */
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
	// Create momentum objects //
	//-------------------------//
	Pp = std::vector<TRemiPxyz*> (mNumPos);
	for (i=0; i<mNumPos; i++)
		Pp[i] = new TRemiPxyz (kTRUE);
	Pe = std::vector<TRemiPxyz*> (mNumElec);
	for (i=0; i<mNumElec; i++)
		Pe[i] = new TRemiPxyz (kTRUE);
	Pr = std::vector<TRemiPxyz*> (mNumIon);
	for (i=0; i<mNumIon; i++)
		Pr[i] = new TRemiPxyz (kTRUE);
	
	// Create Dissociation handler if required
	if (mUseDissociation)
		fDissociation = new TRemiAnlProcDiss (AnlConf, fParamomr, fParamome);
	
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
		Bool_t flag_e[3], flag_p[3], flag_r;
		Float_t xe[3], ye[3], xp[3], yp[3];
		Float_t te[3], tp[3];
		Float_t xr, yr, tr;
		
		// Electron variables
		Float_t phi_h, alpha;
		Float_t pz_e[3], pr_e[3], px_e[3], py_e[3], phi_e[3], rade[3], en_e[3], e_sum, p_sum;
		
		// Positron variables
		Float_t pz_p[3], pr_p[3], px_p[3], py_p[3], phi_p[3], radp[3], en_p[3];
		
		// Ion variables
		Float_t xr_d,yr_d, px_r, py_r, pz_r, phi_r;
		
		Float_t phi_help;
		
		// Elektron momentum;
		// const Float_t A1 =-0.051;
		const Float_t B1 = 1.508;
		const Float_t C1 =-0.466;
		const Float_t D1 = 0.2558;
		
		// Variables used in Newton algorithm
		Float_t n_epsilon, n_tof, n_dtof, n_te, n_tp;
		Float_t ni_epsilon, ni_tof, ni_dtof, ni_tr;
		Float_t n_delta, n_po, n_psum, n_dpsum, n_to, d_te, d_tr,d_tre;
		Int_t np_i,ne_i, ni_i, nt_i;
		
		// other variables
		Float_t randomhelp;

		//------------------//
		// Read input data  //
		//------------------//
		for(i=0; i<mNumElec; i++)
		{
			flag_e[i]=fInput->fiFlage[i];  
			xe[i]=fInput->fiXe[i];  
			ye[i]=fInput->fiYe[i];
			te[i]=(fInput->fiTe[i]) - fParamome->deltaT;	// <= !!! ATTENTION !!!
		}
		for(i=0; i<mNumPos; i++)
		{
			flag_p[i]=fInput->fiFlagp[i];  
			xp[i]=fInput->fiXp[i];  
			yp[i]=fInput->fiYp[i];
			tp[i]=(fInput->fiTp[i]) - fParamomp->deltaT;	// <= !!! ATTENTION !!!
		}
		flag_r=fInput->fiFlagr[0];  
		xr=fInput->fiXr[0];  
		yr=fInput->fiYr[0];
		tr=fInput->fiTr[0];

		fXYr_input->Fill(xr, yr);

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//      Newton iteration of momenta and time origin        //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
		
		// differences from raw TOFs
		d_te=te[0]-tp[0];	// Time Difference between positron and electron
		d_tr=tr-tp[0];		// Time Difference between positron and recoil ion 
		d_tre=tr-te[0];		// Time Difference between electron and recoil ion 
		fTdiffpe->Fill(d_te);
		fTdiffpr->Fill(d_tr);
		fTdiffre->Fill(d_tre);
				
		// start value for first hit
		n_to = fParanewt->NewtonTo;
		n_po = fParanewt->NewtonPoSum;
		// Iteration precicion
		n_delta = fParanewt->NewtonDelta;
		nt_i = 0;
		
		// check for good <positron/recoil ion>-hit time difference
		if(fcon_tdiffpr->Test(d_tr)){ 
			do
			{
			// reference all times to first hit 
			tp[0]=n_to;	
			te[0]=d_te+n_to;
			tr=d_tr+n_to;

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//          calculate momenta for hexanode hits            //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
			
		//============================================//
		// first hit on positron detector => positron //
		//============================================//
				if(flag_p[0]) 
				{
					flag_p[0]=kFALSE;
					radp[0]=sqrt(pow(xp[0],2)+pow(yp[0],2));

			
			// Longitudinal momentum  for positron in a.u. with Newton
							
					n_tp = tp[0] * fParamomp->scaleT;
					// threshold value at which the equation should be fulfilled
					n_epsilon = n_tp * fParamomp->NewtonEpsilon; 
					// set momentum to start value;
					pz_p[0] = fParamomp->NewtonPo;
					n_arg = pz_p[0]*pz_p[0] + np_twomqu;
					n_sqrtarg = sqrt(n_arg);
					// value of the funktion tof at current pz
					n_tof = n_tp - np_dm / n_sqrtarg - np_twoam / ( pz_p[0] + n_sqrtarg );
					np_i = 0;
					while ( (np_i < fParamomp->NewtonMaxI) && (n_epsilon < fabs(n_tof) ) )
					{
						// value of the derivative dtof/dpz at current pz
						n_dtof = np_dm * pz_p[0] / pow(n_arg, 1.5) + np_twoam / (n_arg + pz_p[0] * n_sqrtarg);
						// Newton step to get new pz
						pz_p[0] = pz_p[0] - n_tof / n_dtof; 
						np_i++;
						n_arg = pz_p[0]*pz_p[0] + np_twomqu;
						n_sqrtarg = sqrt(n_arg);
						// value of the funktion tof at current pz
						n_tof = n_tp - np_dm / n_sqrtarg - np_twoam / ( pz_p[0] + n_sqrtarg ); 
					}
					// final scaling of Pz
					pz_p[0] *= fParamomp->scalePz;
	
			// Transversal momentum of positron in a.u.
					
					if (radp[0] >= fParamomp->cutradius )
					{
						flag_p[0]=kTRUE;
						// angle due to cyclotron motion
						alpha = TWOPI * tp[0] / (fParamomp->cyclotron);
						alpha = fmod((Double_t)alpha, TWOPI);
						if (alpha == 0) alpha = alpha + 0.001;
						pr_p[0] = pptrans_const * radp[0] / ((fParamomp->cyclotron) * fabs(sin(0.5*alpha)));
						phi_h = fFunction->AzimuthalAngle(xp[0],yp[0],0,0);
						// azimuth in rad
						phi_p[0] = fFunction->Modulo( (Double_t)phi_h-0.5*alpha, TWOPI);
						px_p[0] = fParamomp->scalePx * pr_p[0] * cos(phi_p[0]);
						py_p[0] = fParamomp->scalePy * pr_p[0] * sin(phi_p[0]);			
					}
					//else return;
					
					// Positron Energy
					en_p[0]=EP2EV*(pow(pz_p[0],2)+pow(pr_p[0],2));
				}
				
		//===========================================//
		// second hit on positron detector => recoil //
		//===========================================//
			
			// Longitudinal momentum of recoil ion in a.u. with Newton
							
					ni_tr = tr * fParamomr->scaleT;
					// threshold value at which the equation should be fulfilled
					ni_epsilon = ni_tr * fParamomr->NewtonEpsilon; 
					// set momentum to start value;
					pz_r = fParamomr->NewtonPo;
					ni_arg = pz_r*pz_r + ni_twomqu;
					ni_sqrtarg = sqrt(ni_arg);
					// value of the funktion tof at current pz
					ni_tof = ni_tr - ni_dm / ni_sqrtarg - ni_twoam / ( pz_r + ni_sqrtarg );
					ni_i = 0;
					while ( (ni_i < fParamome->NewtonMaxI) && (ni_epsilon < fabs(ni_tof) ) )
					{
						// value of the derivative dtof/dpz at current pz
						ni_dtof = ni_dm * pz_r / pow(ni_arg, 1.5) + ni_twoam / (ni_arg - pz_r * ni_sqrtarg); 
						// Newton step to get new pz
						pz_r = pz_r - ni_tof / ni_dtof; 
						ni_i++;
						ni_arg = pz_r*pz_r + ni_twomqu;
						ni_sqrtarg = sqrt(ni_arg);
						// value of the funktion tof at current pz
						ni_tof = ni_tr - ni_dm / ni_sqrtarg - ni_twoam / ( pz_r + ni_sqrtarg );
					}
					// final scaling of Pz
					pz_r *= fParamomr->scalePz; 
	
			// Transversal momentum of recoil ion in a.u.
					
					xr_d = (xr - fParamomr->xo ) * fParamomr->scalePx;
					yr_d = (yr - fParamomr->yo ) * fParamomr->scalePy;
				
					px_r =  prtrans_const / tr * xr_d;
					py_r =  prtrans_const / tr * yr_d;
				
					phi_r= fFunction->AzimuthalAngle(px_r,py_r,0,0);
					
				
		
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//            calculate momentum for WaSH hit => electron  //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
			if(flag_e[0])
				{
					flag_e[0]=kFALSE;
					rade[0]=sqrt(pow(xe[0],2)+pow(ye[0],2));			
				
			//====================================================================================
			// Longitudinal momentum in a.u. with Newton
					n_te = te[0] * fParamome->scaleT;
					// threshold value at which the equation should be fulfilled
					n_epsilon = n_te * fParamome->NewtonEpsilon; 
					// set momentum to start value;
					pz_e[0] = fParamome->NewtonPo;
					n_arg = pz_e[0]*pz_e[0] + ne_twomqu;
					n_sqrtarg = sqrt(n_arg);
					// value of the funktion tof at current pz
					n_tof = n_te - ne_dm / n_sqrtarg - ne_twoam / (n_sqrtarg - pz_e[0]); 
					ne_i = 0;
					while ( (ne_i < fParamome->NewtonMaxI) && (n_epsilon < fabs(n_tof) ) )
					{
						// value of the derivative dtof/dpz at current pz
						n_dtof = ne_dm * pz_e[0] / pow(n_arg, 1.5) - ne_twoam / (n_arg - pz_e[0] * n_sqrtarg); 
						// Newton step to get new pz
						pz_e[0] = pz_e[0] - n_tof / n_dtof; 
						ne_i++;
						n_arg = pz_e[0]*pz_e[0] + ne_twomqu;
						n_sqrtarg = sqrt(n_arg);
						// value of the funktion tof at current pz
						n_tof = n_te - ne_dm / n_sqrtarg - ne_twoam / (n_sqrtarg - pz_e[0]); 
					}								
					// final scaling of Pz
					pz_e[0] *= fParamome->scalePz;
			
			// Transversal momentum in a.u.
					
					if (rade[0] >= fParamome->cutradius )
					{
						flag_e[0]=kTRUE;
						// angle due to cyclotron motion
						alpha = TWOPI * te[0] / (fParamome->cyclotron);
						alpha = fmod((Double_t)alpha, TWOPI);
						if (alpha == 0) alpha = alpha + 0.001;
						pr_e[0] = petrans_const * rade[0] / ((fParamome->cyclotron) * fabs(sin(0.5*alpha)));
						phi_h = fFunction->AzimuthalAngle(xe[0],ye[0],0,0);
						// azimuth in rad
						phi_e[0] = fFunction->Modulo( (Double_t)phi_h-0.5*alpha, TWOPI);
						px_e[0] = fParamome->scalePx * pr_e[0] * cos(phi_e[0]);
						py_e[0] = fParamome->scalePy * pr_e[0] * sin(phi_e[0]);			
					}
					
					// Electron Energy
					en_e[0]=EP2EV*(pow(pz_e[0],2)+pow(pr_e[0],2));
				}	
			//====================================================================================			
	
			nt_i++;
			// p_sum at current to
			n_psum = n_po - (pz_p[0] + pz_e[0] + pz_r);
			
			// dpsum/dto
			n_dpsum = ( sqrt(np_twomqu)*( ( -pelong_thelp*B1/(tp[0]*tp[0]) + C1/pelong_thelp + D1*cos(tp[0]/pelong_thelp)/pelong_thelp ) + ( -pelong_thelp*B1/(te[0]*te[0]) + C1/pelong_thelp + D1*cos(te[0]/pelong_thelp)/pelong_thelp ) ) + prlong_const );
						
			// Newton step to get new to
			n_to = n_to - n_psum/n_dpsum;
		
		}while( (nt_i < fParanewt->NewtonItNum) && (n_delta < fabs(n_psum)) );// while(to iteration)
		}//end of newton iteration
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                final momentum spectra                   //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
		 
	// iterations spectra
		fNewtonMomEi->Fill(ne_i);
		fNewtonMomPi->Fill(np_i);
		fNewtonMomRi->Fill(ni_i);
		fNewtonTofI->Fill(nt_i);
		fNewtonTo->Fill(n_to);
		
	// momentum spectra
		for(i=0;i<NUM_ELEC;i++){
			fPz_e[i]->Fill(pz_e[i]);    
			fPzr_e[i]->Fill(pz_e[i],pr_e[i]);
			fPxy_e[i]->Fill(px_e[i],py_e[i]);
		}
		
		for(i=0;i<mNumPos;i++){
			fPz_p[i]->Fill(pz_p[i]);    
			fPzr_p[i]->Fill(pz_p[i],pr_p[i]);
			fPxy_p[i]->Fill(px_p[i],py_p[i]);
		}
		
		fXy_r->Fill(xr_d, yr_d);
		fPxy_r->Fill(px_r,py_r);
		fPz_r->Fill(pz_r);  

	// misc.
		if (flag_e[0]) 
			fRad_alpha->Fill(100* te[0] / (fParamome->cyclotron),rade[0]);
		
	// histograms with conditions applied
		if (flag_p[0] && flag_e[0] && flag_r)
		{
			if (fcon_tdiffpr->Test(d_tr) && fcon_tdiffre->Test(d_tre))
			{
				fXy_conTdiff_r->Fill(xr_d, yr_d);
			}
			
			if (fcon_ionXY->Test(xr,yr))
			{                    
				fTdiffpe_conXyr->Fill(d_te);
				fTdiffpr_conXyr->Fill(d_tr);
				fTdiffre_conXyr->Fill(d_tre);
			}
		}  
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
//                only chose true events                    //
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++//

		if(flag_p[0] && flag_e[0] && flag_r && (pr_p[0] < fParamomp->P_Proj) && (pr_e[0] < fParamome->P_Proj) )   // only take tripple-coincidences
		{
			phi_help=fFunction->Modulo((Double_t)(phi_r-phi_e[0]), TWOPI);
			fPhie_phir->Fill(phi_help*RAD2DEG, phi_p[0]*RAD2DEG);
			
			e_sum=en_p[0]+en_e[0];
			p_sum=pz_p[0]+pz_e[0]+pz_r;
		
			fPx_Pxsum->Fill(px_r+px_p[0]+px_e[0],px_r);
			fPy_Pysum->Fill(py_r+py_p[0]+py_e[0],py_r);
			fPx_sum->Fill(px_r+px_p[0]+px_e[0]);
			fPy_sum->Fill(py_r+py_p[0]+py_e[0]);
			fPz_sum->Fill(p_sum,pz_r);
			fPzsum->Fill(p_sum);
			fPxr_Pxepsum->Fill(px_p[0]+px_e[0],px_r);	
			fPyr_Pyepsum->Fill(py_p[0]+py_e[0],py_r);	
			randomhelp=((Float_t)gRandom->Rndm()-0.5)*2*mHistPionMax; // creates a random number between -mHistPionMax and mHistPionMax
			fPxr_Pxepsum->Fill(randomhelp,-1*randomhelp); // creates a diagonal line in Pxr_esum
			fPyr_Pyepsum->Fill(randomhelp,-1*randomhelp); // creates a diagonal line in Pyr_esum
		
			
			// Fill some histograms 
			
			if(fcon_psum->Test(p_sum))
			{
				fE_sum_cpsum->Fill(en_p[0]+en_e[0]);
				fEn_pz->Fill(e_sum,pz_p[0]);
				fEn_pz->Fill(e_sum,pz_e[0]);
				fE_PosElec->Fill(en_p[0],en_e[1]);
			}
			fPhi_ToF->Fill(te[0]-tp[0],radp[0]);
		
			fQ_value->Fill(p_sum,pz_r);
			fE_sum->Fill(en_p[0]+en_e[0]);
			
			if (fcon_esum->Test(e_sum))
			{
				fPxy_con_es->Fill(px_r, py_r);
				fPz_con_es->Fill(pz_r);
			}
			
			Pr[0]->SetXYZ(px_r, py_r, pz_r);
			for (i=0; i<mNumElec; i++)
				Pe[i]->SetXYZ(px_e[i], py_e[i], pz_e[i]);
			for (i=0; i<mNumPos; i++)
				Pp[i]->SetXYZ(px_p[i], py_p[i], pz_p[i]);
		
			// Analyse dissociation
			if (mUseDissociation)
			{
				fDissociation->AnalyseDissociation(Pr[0], Pe);
			}
		
		//----------------------------//
		// Write data to output event //
		//----------------------------//
			for(i=0;i<3;i++)
			{
				poutevt->fiFlage[i]=flag_e[i];
				poutevt->fiPxe[i]=px_e[i];
				poutevt->fiPye[i]=py_e[i];
				poutevt->fiPze[i]=pz_e[i];
				poutevt->fiEne[i]=en_e[i];
			}
			for(i=0;i<3;i++)
			{
				poutevt->fiFlagp[i]=flag_p[i];
				poutevt->fiPxp[i]=px_p[i];
				poutevt->fiPyp[i]=py_p[i];
				poutevt->fiPzp[i]=pz_p[i];
				poutevt->fiEnp[i]=en_p[i];
			}
			poutevt->fiFlagr=flag_r;
			poutevt->fiPxr = Pr[0]->X();
			poutevt->fiPyr = Pr[0]->Y();
			poutevt->fiPzr = Pr[0]->Z();
			if (fcon_esum->Test(e_sum) && fcon_psum->Test(p_sum))  
				poutevt->SetValid(kTRUE);       // events are not stored until kTRUE is set
			else  
				poutevt->SetValid(kFALSE);
		
		} // triple coincidences
	} //  if (inputevt->IsValid())
} // Anl Event Processor

//----------------------------END OF GO4 SOURCE FILE ---------------------



