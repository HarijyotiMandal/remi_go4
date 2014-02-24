//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This is the main processing file for the Calculate step
//----------------------------------------------------------------

#include "TRemiCalcProc.h"

#include "ConfigFile.h"

#include "Riostream.h"
#include "TMath.h"
#include "TRandom3.h"

#include "TClass.h"

/**
* \brief Principal constructor, used by TRemiCalcFact
*/
TRemiCalcProc::TRemiCalcProc(const char* name)
		:TGo4EventProcessor(name), TRemiIncludeFunctions("Calc.conf")
{
	TString basefolder = "Calc", folder, hname, htitle, hxtitle, hytitle, basename, fieldname, paraname;
	Long_t i;

	cout << "**** TRemiCalcProc: Create" << endl;

	//----------------------------------------------------//
	// Load options and constants from configuration file //
	//----------------------------------------------------//

	ConfigFile *CalcConf = new ConfigFile("Calc.conf");

	mNumIon = CalcConf->read ("num_ions", 1);
	mNumElec = CalcConf->read ("num_electrons", 1);


	TString parname_global = CalcConf->read<std::string> ("calc_parname_global", "Par analysis global");

	
	fieldname = "calc_hist_raw_adc_min";
	Int_t calc_hist_raw_adc_min = CalcConf->read(fieldname.Data(), 0);	
	fieldname = "calc_hist_raw_adc_max";
	Int_t calc_hist_raw_adc_max = CalcConf->read(fieldname.Data(), 4095); 	
	fieldname = "calc_hist_raw_adc_bins";
	Int_t calc_hist_raw_adc_bins = CalcConf->read(fieldname.Data(), 4096); 	


	mHistPsumMax = CalcConf->read ("calc_hist_sum_pr_max", 1.);

	mUseDissociation = CalcConf->read ("use_dissociation", false);
	
	fieldname = "calc_num_electron_PrPze_cond";
	mNumConPrPze = CalcConf->read(fieldname.Data(), 2);  
	fieldname = "calc_num_electron_En_cond";
	mNumConEn = CalcConf->read(fieldname.Data(), 2);  
	fieldname = "calc_num_electron_DelayEn_cond";
	mNumConDelayEn = CalcConf->read(fieldname.Data(), 2);  

	// Constants for ion XY-Histogramm values
	basename="calc_";

	fieldname = basename + "ions_" + "hist_xy_min";
	Double_t calc_ions_hist_xy_min = CalcConf->read (fieldname.Data(), -50);
	fieldname = basename + "ions_" + "hist_xy_max";
	Double_t calc_ions_hist_xy_max = CalcConf->read (fieldname.Data(), 50);
	fieldname = basename + "ions_" + "hist_xy_bins";
	Int_t calc_ions_hist_xy_bins = CalcConf->read (fieldname.Data(), 200);    
	
	// Constants for electron XY-Histogramm values
	fieldname = basename + "electrons_" + "hist_xy_min";
	Double_t calc_electrons_hist_xy_min = CalcConf->read (fieldname.Data(), -50);
	fieldname = basename + "electrons_" + "hist_xy_max";
	Double_t calc_electrons_hist_xy_max = CalcConf->read (fieldname.Data(), 50);
	fieldname = basename + "electrons_" + "hist_xy_bins";
	Int_t calc_electrons_hist_xy_bins = CalcConf->read (fieldname.Data(), 200);


	// Constants for energy sum spectra
	fieldname = basename + "hist_sum_esum_min";
// 	Double_t hist_esum_min = CalcConf->read(fieldname.Data(), 0);
	fieldname = basename + "hist_sum_esum_max";
// 	Double_t hist_esum_max = CalcConf->read(fieldname.Data(), 250);

	// Constants for momentum sum spectra
	fieldname = basename + "hist_sum_pz_min";
	Double_t hist_sum_pz_min = CalcConf->read(fieldname.Data(), -2);
	fieldname = basename + "hist_sum_pz_max";
	Double_t hist_sum_pz_max = CalcConf->read(fieldname.Data(), 2);

	fieldname = basename + "hist_sum_pr_max";
	Double_t hist_sum_pr_max = CalcConf->read(fieldname.Data(), 2);
	Double_t hist_sum_pr_min = -1 * hist_sum_pr_max;


	// Constants for ion momentum spectra
	basename = "calc_ions_";

	fieldname = basename + "shortname";
	TString ion_short = CalcConf->read<TString> (fieldname.Data(), "r");
	fieldname = basename + "longname";
	TString ion_long = CalcConf->read<std::string> (fieldname.Data(), "recoil ion");

	fieldname = basename + "hist_pz_min";
	Double_t ion_hist_pz_min = CalcConf->read(fieldname.Data(), -1.);
	fieldname = basename + "hist_pz_max";
	Double_t ion_hist_pz_max = CalcConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_pz_bins";
	Int_t ion_hist_pz_bins = CalcConf->read(fieldname.Data(), 100);

	fieldname = basename + "hist_pr_max";
	Double_t ion_hist_pr_max = CalcConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_pr_bins";
	Int_t ion_hist_pr_bins = CalcConf->read(fieldname.Data(), 100);

	fieldname = basename + "hist_tof_min";
	Double_t ion_hist_tof_min = CalcConf->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_tof_max";
	Double_t ion_hist_tof_max = CalcConf->read(fieldname.Data(), 5000.);
	fieldname = basename + "hist_tof_bins";
	Int_t ion_hist_tof_bins = CalcConf->read(fieldname.Data(), 1000);

	fieldname = basename + "hist_zoom_tof_half_range";
	Double_t ion_hist_zoom_tof_min = -1*CalcConf->read (fieldname.Data(), 0.);
	Double_t ion_hist_zoom_tof_max = CalcConf->read (fieldname.Data(), 25000.);
	fieldname = basename + "hist_zoom_tof_bins";
	Int_t ion_hist_zoom_tof_bins = CalcConf->read(fieldname.Data(), 1000);
	fieldname = basename + "hist_zoom_tof_center";
	ion_hist_zoom_tof_center = CalcConf->read(fieldname.Data(), 12000);

	fieldname = basename + "hist_energy_min";
	Double_t ion_hist_energy_min = CalcConf->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_energy_max";
	Double_t ion_hist_energy_max = CalcConf->read(fieldname.Data(), 0.1);
	fieldname = basename + "hist_energy_bins";
	Int_t ion_hist_energy_bins = CalcConf->read(fieldname.Data(), 100);
	
	fieldname = basename + "hist_angle_bins";
	Double_t ion_hist_angle_bins = CalcConf->read (fieldname.Data(), 210);


	// Constants for electrons
	basename = "calc_electrons_";

	fieldname = basename + "shortname";
	TString electron_short = CalcConf->read<TString> (fieldname.Data(), "e");
	fieldname = basename + "longname";
	TString electron_long = CalcConf->read<std::string> (fieldname.Data(), "electron");

	fieldname = basename + "hist_energy_min";
	Double_t electron_hist_energy_min = CalcConf->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_energy_max";
	Double_t electron_hist_energy_max = CalcConf->read(fieldname.Data(), 200.);
	fieldname = basename + "hist_energy_bins";
	Int_t electron_hist_energy_bins = CalcConf->read(fieldname.Data(), 100);

	fieldname = basename + "hist_pz_bins";
// 	Int_t hist_pz_bins = CalcConf->read(fieldname.Data(), 100);

	fieldname = basename + "hist_pz" + "_min";
	Double_t electron_hist_pz_min = CalcConf->read(fieldname.Data(), -2);
	fieldname = basename + "hist_pz" + "_max";
	Double_t electron_hist_pz_max = CalcConf->read(fieldname.Data(), 2);
	fieldname = basename + "hist_pz" + "_bins";
	Double_t electron_hist_pz_bins = CalcConf->read(fieldname.Data(), 400);

	fieldname = basename + "hist_pr" + "_max";
	Double_t electron_hist_pr_max = CalcConf->read(fieldname.Data(), 1.5);
	fieldname = basename + "hist_pr" + "_bins";
	Double_t electron_hist_pr_bins = CalcConf->read(fieldname.Data(), 400);

	fieldname = basename + "hist_tof_min";
	Double_t electron_hist_tof_min = CalcConf->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_tof_max";
	Double_t electron_hist_tof_max = CalcConf->read(fieldname.Data(), 1000.);
	fieldname = basename + "hist_tof_bins";
	Int_t electron_hist_tof_bins = CalcConf->read(fieldname.Data(), 1000);

	fieldname = basename + "hist_zoom_tof_half_range";
	Double_t electron_hist_zoom_tof_min = -1*CalcConf->read (fieldname.Data(), 0.);
	Double_t electron_hist_zoom_tof_max = CalcConf->read (fieldname.Data(), 1000.);
	fieldname = basename + "hist_zoom_tof_bins";
	Int_t electron_hist_zoom_tof_bins = CalcConf->read(fieldname.Data(), 1000);
	fieldname = basename + "hist_zoom_tof_center";
	electron_hist_zoom_tof_center = CalcConf->read(fieldname.Data(), 150);

 	fieldname = basename + "helper_circle_radius";
// 	Double_t help_circ_rad = CalcConf->read(fieldname.Data(), 30);
	
	fieldname = basename + "hist_angle_bins";
	Double_t electron_hist_angle_bins = CalcConf->read (fieldname.Data(), 210);
	
	// General constants
	basename = "calc_";
	
	fieldname = basename + "hist_angle_bins";
	Double_t calc_hist_angle_bins = CalcConf->read (fieldname.Data(), 210);
	

	//-----------------------------------------------------------------//
	// Creation of parameters (check if restored from auto save file): //
	//-----------------------------------------------------------------//
	folder = basefolder;
	fParaCalc = MakeParam<TRemiCalcParameter> (parname_global, folder);			// TODO

	paraname = "Par " + electron_short + " Energy calibration";
	fParaCalcElecCal = MakeParam<TRemiCalcParameterElecCal> (paraname, folder);

	paraname = "Par " + electron_short + " momentum";
	fParaMomElec = MakeParam<TRemiMomentumParameter> (paraname, folder);

	paraname = "Par " + ion_short + " momentum";
	fParaMomIon = MakeParam<TRemiMomentumParameter> (paraname, folder);

	
	
	
	//-------------------//
	// Create histograms //
	//-------------------//



	// Diagrams dependent on optical delay
	folder = basefolder + "/Ion_Electron/Delay";


	hname = "TotEvts_to_calc_vs_delay";
	htitle = "Total Events transferred to calc step vs Delay";
	fTotEvtsCalcDelay = MakeH1<TH1I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, folder, "delay [bits]", "counts");

	fTofe_delay = std::vector<TH2I*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
	  hname = "Tof_" + electron_short + (i+1) + "_vs_delay";
	  htitle = "Time_of_flight as come from Unpack step " + electron_long + (i+1) + " vs_optical_delay";
	  fTofe_delay[i] = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, electron_hist_tof_bins, electron_hist_tof_min, electron_hist_tof_max, folder, "delay [bits]", "Tof [ns]");
	}

	fZoomTofe_delay = std::vector<TH2I*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
	  hname = "ZoomTof_" + electron_short + (i+1) + "_vs_delay";
	  htitle = "Zoomed Time_of_flight as come from Unpack step " + electron_long + (i+1) + " vs_optical_delay";
	  fZoomTofe_delay[i] = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, electron_hist_zoom_tof_bins, electron_hist_zoom_tof_min, electron_hist_zoom_tof_max, folder, "delay [bits]", "Tof [ns]");
	}

	fTofi_delay = std::vector<TH2I*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  hname = "Tof_" + ion_short + (i+1) + "_vs_delay";
	  htitle = "Time_of_flight as come from Unpack step " + ion_long + (i+1) + " vs_optical_delay";
	  fTofi_delay[i] = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, folder, "delay [bits]", "Tof [ns]");
	}

	fZoomTofi_delay = std::vector<TH2I*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  hname = "ZoomTof_" + ion_short + (i+1) + "_vs_delay";
	  htitle = "Zoomed Time_of_flight as come from Unpack step " + ion_long + (i+1) + " vs_optical_delay";
	  fZoomTofi_delay[i] = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, ion_hist_zoom_tof_bins, ion_hist_zoom_tof_min, ion_hist_zoom_tof_max, folder, "delay [bits]", "Tof [ns]");
	}

	fEne_delay = std::vector<TH2I*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
	  hname = "En_" + electron_short + (i+1) + "_vs_delay";
	  htitle = "Energy " + electron_long + (i+1) + " vs_optical_delay";
	  fEne_delay[i] = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "delay [bits]", "Ee [a.u.]");
	}

	fEni_delay = std::vector<TH2I*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  hname = "En_" + ion_short + (i+1) + "_vs_delay";
	  htitle = "Energy " + ion_long + (i+1) + " vs_optical_delay";
	  fEni_delay[i] = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, folder, "delay [bits]", "Er [eV]");
	}

	fPze_delay = std::vector<TH2I*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
	  hname = "Pz_" + electron_short + (i+1) + "_vs_delay";
	  htitle = "longitudinal "  + electron_long + (i+1) + " momentum" + " vs_optical_delay";
	  fPze_delay[i] = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, folder, "delay [bits]", "Pz [a.u.]");
	}

	fPre_delay = std::vector<TH2I*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
	  hname = "Pr_" + electron_short + (i+1) + "_vs_delay";
	  htitle = "radial transverse "  + electron_long + (i+1) + " momentum" + " vs_optical_delay";
	  fPre_delay[i] = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, electron_hist_pr_bins, 0, electron_hist_pr_max, folder, "delay [bits]", "Pr [a.u.]");
	}

	fPzi_delay = std::vector<TH2I*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  hname = "Pz_" + ion_short + (i+1) + "_vs_delay";
	  htitle = "longitudinal " + ion_long + (i+1) + " momentum" + " vs_optical_delay";
	  fPzi_delay[i] = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, ion_hist_pz_bins, ion_hist_pz_min, ion_hist_pz_max, folder, "delay [bits]", "Pz [a.u.]");
	}

	fPri_delay = std::vector<TH2I*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  hname = "Pr_" + ion_short + (i+1) + "_vs_delay";
	  htitle = "radial transverse " + ion_long + (i+1) + " momentum" + " vs_optical_delay";
	  fPri_delay[i] = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, ion_hist_pr_bins, 0, ion_hist_pr_max, folder, "delay [bits]", "Pr [a.u.]");
	}

	if (mNumElec>0)
	{
	  fThetae_delay = std::vector<TH2I*> (mNumElec);
	  for (i=0; i<mNumElec; i++)
	  {
	    hname = "Theta_" + electron_short + (i+1) + "_vs_delay";
	    htitle = "Angular distribution Pr/Pz " + electron_long + (i+1) + " " + " vs_optical_delay";
	    fThetae_delay[i] = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, electron_hist_angle_bins, 0, 180, folder, "delay [bits]", "Theta [Deg]");
	  }

	  fThetaeSin_delay = std::vector<TH2I*> (mNumElec);
	  for (i=0; i<mNumElec; i++)
	  {
	    hname = "ThetaSin_" + electron_short + (i+1) + "_vs_delay";
	    htitle = "sin-corrected Angular distribution Pr/Pz " + electron_long + (i+1) + " " + " vs_optical_delay";
	    fThetaeSin_delay[i] = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, electron_hist_angle_bins, 0, 180, folder, "delay [bits]", "Theta [Deg]");
	  }

	  fThetaeSinOdial_delay = std::vector<TH2I*> (mNumElec);
	  for (i=0; i<mNumElec; i++)
	  {	
	    hname = "ThetaSinOdial_" + electron_short + (i+1) + "_vs_delay";
	    htitle = "sin-corrected Angular distribution " + electron_long + (i+1) + " " + " vs_optical_delay";
	    fThetaeSinOdial_delay[i] = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, electron_hist_angle_bins, 0, 180, folder, "delay [bits]", "Theta [Deg]");
	  }
	  
	  fPhie_delay = std::vector<TH2I*> (mNumElec);
	  for (i=0; i<mNumElec; i++)
	  {
	    hname = "Phi_" + electron_short + (i+1) + "_vs_delay";
	    htitle = "Polar distribution " + electron_long + (i+1) + " " + " vs_optical_delay";
	    fPhie_delay[i] = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, electron_hist_angle_bins, 0, 360, folder, "delay [bits]", "Phi [Deg]");
	  }
	}
	 
	fThetai_delay = std::vector<TH2I*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  hname = "Theta_" + ion_short + (i+1) + "_vs_delay";
	  htitle = "Angular distribution Pr/Pz " + ion_long + (i+1) + " " + " vs_optical_delay";
	  fThetai_delay[i] = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, ion_hist_angle_bins, 0, 180, folder, "delay [bits]", "Theta [Deg]");
	}

	fThetaiSin_delay = std::vector<TH2I*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  hname = "ThetaSin_" + ion_short + (i+1) + "_vs_delay";
	  htitle = "sin-corrected Angular distribution Pr/Pz " + ion_long + (i+1) + " " + " vs_optical_delay";
	  fThetaiSin_delay[i] = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, ion_hist_angle_bins, 0, 180, folder, "delay [bits]", "Theta [Deg]");
	}

	fThetaiSinOdial_delay = std::vector<TH2I*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{	
	  hname = "ThetaSinOdial_" + ion_short + (i+1) + "_vs_delay";
	  htitle = "sin-corrected Angular distribution " + ion_long + (i+1) + " " + " vs_optical_delay";
	  fThetaiSinOdial_delay[i] = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, ion_hist_angle_bins, 0, 180, folder, "delay [bits]", "Theta [Deg]");
	}
	  
	fPhii_delay = std::vector<TH2I*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  hname = "Phi_" + ion_short + (i+1) + "_vs_delay";
	  htitle = "Polar distribution " + ion_long + (i+1) + " " + " vs_optical_delay";
	  fPhii_delay[i] = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, ion_hist_angle_bins, 0, 360, folder, "delay [bits]", "Phi [Deg]");
	}
 



	// Ion and Electron Energy spectra
	folder = basefolder + "/Ion_Electron/Energy";

	if (mNumElec>0)
	{
	  fEne = std::vector<TH1I*> (mNumElec);
	  for (i=0; i<mNumElec; i++)
	  {
		hname = "En_" + electron_short + (i+1);
		htitle = "Energy " + electron_long + " " + (i+1);
		fEne[i] = MakeH1<TH1I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder);
		//** This adds lines and circles to the above Histogram (eases up alignment)
		hname = "Mask_" + hname;
		htitle = "Energy " + electron_long + (i+1);
		fMaskEne = MakePicture(hname, htitle, folder, 1, 1); ///< has to be defined in .h as TGo4Picture*
		ClearPicture(fMaskEne);
		AddHistToPicture(fEne[0], fMaskEne, 0, 0);
		Double_t offset = fParaCalcElecCal->energy_offset;
		Double_t dist = fParaCalcElecCal->energy_dist;
		Double_t h1 = fParaCalcElecCal->height1;
		Double_t h2 = fParaCalcElecCal->height2;
		Double_t line_x = offset;
		Double_t sb_line_x = line_x;
		AddLineToPicture(line_x, 0, line_x, h1, fMaskEne);
		line_x = line_x + dist;
		AddLineToPicture(line_x, 0, line_x, h1, fMaskEne);
		line_x = line_x + dist;
		AddLineToPicture(line_x, 0, line_x, h1, fMaskEne);
		line_x = line_x + dist;
		AddLineToPicture(line_x, 0, line_x, h1, fMaskEne);
		line_x = line_x + dist;
		AddLineToPicture(line_x, 0, line_x, h1, fMaskEne);
		line_x = line_x + dist;
		AddLineToPicture(line_x, 0, line_x, h1, fMaskEne);
		line_x = line_x + dist;
		AddTF1LineToPicture(line_x, 0, line_x, h1, fMaskEne);

		sb_line_x = sb_line_x + dist/2;
		AddLineToPicture(sb_line_x, 0, sb_line_x, h2, fMaskEne);
		sb_line_x = sb_line_x + dist;
		AddLineToPicture(sb_line_x, 0, sb_line_x, h2, fMaskEne);		
		sb_line_x = sb_line_x + dist;
		AddLineToPicture(sb_line_x, 0, sb_line_x, h2, fMaskEne);
		sb_line_x = sb_line_x + dist;
		AddLineToPicture(sb_line_x, 0, sb_line_x, h2, fMaskEne);
		sb_line_x = sb_line_x + dist;
		AddLineToPicture(sb_line_x, 0, sb_line_x, h2, fMaskEne);
		sb_line_x = sb_line_x + dist;
		AddLineToPicture(sb_line_x, 0, sb_line_x, h2, fMaskEne);
		//** End of MakePicture environment
	  }
	}

	fEnr = std::vector<TH1I*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
		hname = "En_" + ion_short + (i+1);
		htitle = "Energy " + ion_long + " " + (i+1);
		fEnr[i] = MakeH1<TH1I> (hname, htitle, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, folder);
		//** This adds lines and circles to the above Histogram (eases up alignment)
		hname = "Mask_" + hname;
		htitle = "Energy " + ion_long + (i+1);
		fMaskEnr = MakePicture(hname, htitle, folder, 1, 1); ///< has to be defined in .h as TGo4Picture*
		ClearPicture(fMaskEnr);
		AddHistToPicture(fEnr[0], fMaskEnr, 0, 0);
		Double_t offset = fParaCalcElecCal->energy_offset;	// TODO - change name to Elec AND ION calibration variable
		Double_t dist = fParaCalcElecCal->energy_dist;
		Double_t h1 = fParaCalcElecCal->height1;
		Double_t h2 = fParaCalcElecCal->height2;
		Double_t line_x = offset;
		Double_t sb_line_x = line_x;
		AddLineToPicture(line_x, 0, line_x, h1, fMaskEnr);
		line_x = line_x + dist;
		AddLineToPicture(line_x, 0, line_x, h1, fMaskEnr);
		line_x = line_x + dist;
		AddLineToPicture(line_x, 0, line_x, h1, fMaskEnr);
		line_x = line_x + dist;
		AddLineToPicture(line_x, 0, line_x, h1, fMaskEnr);
		line_x = line_x + dist;
		AddLineToPicture(line_x, 0, line_x, h1, fMaskEnr);
		line_x = line_x + dist;
		AddLineToPicture(line_x, 0, line_x, h1, fMaskEnr);
		line_x = line_x + dist;
		AddTF1LineToPicture(line_x, 0, line_x, h1, fMaskEnr);

		sb_line_x = sb_line_x + dist/2;
		AddLineToPicture(sb_line_x, 0, sb_line_x, h2, fMaskEnr);
		sb_line_x = sb_line_x + dist;
		AddLineToPicture(sb_line_x, 0, sb_line_x, h2, fMaskEnr);		
		sb_line_x = sb_line_x + dist;
		AddLineToPicture(sb_line_x, 0, sb_line_x, h2, fMaskEnr);
		sb_line_x = sb_line_x + dist;
		AddLineToPicture(sb_line_x, 0, sb_line_x, h2, fMaskEnr);
		sb_line_x = sb_line_x + dist;
		AddLineToPicture(sb_line_x, 0, sb_line_x, h2, fMaskEnr);
		sb_line_x = sb_line_x + dist;
		AddLineToPicture(sb_line_x, 0, sb_line_x, h2, fMaskEnr);
		//** End of MakePicture environment
	}


	


	// momentum sum and coincidence histograms
	folder = basefolder + "/Coincidence/Momentum_Energy";
	
	if(mNumElec > 0)
	{
// 	  hname = "PzSum_" + ion_short + "plus_PzSum_" + electron_short;
// 	  htitle = "longitudinal momentum sum of 1st " + ion_long + " plus " +"1st " + electron_long;
// 	  fPzSum_i_e = MakeH1<TH1I> (hname, htitle, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, folder, "Sum(Pz) [a.u.]", "Counts");

	  hname = "Pz_" + ion_short + "1_Pz_" + electron_short + "1";
	  htitle = "longitudinal momentum of " + ion_long + " vs " + "long. mom. of " + electron_long + " 1";
	  fPzi_Pze = MakeH2<TH2I> (hname, htitle, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, ion_hist_pz_bins, ion_hist_pz_min, ion_hist_pz_max, folder, "Pz_e1 [a.u.]", "Pz_i1 [a.u.]");

	  hname = "Px_" + ion_short + "1_Px_" + electron_short + "1";
	  htitle = "X momentum of " + ion_long + " vs " + "X mom. of " + electron_long + " 1";
	  fPxi_Pxe = MakeH2<TH2I> (hname, htitle, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, ion_hist_pr_bins, -ion_hist_pr_max, ion_hist_pr_max, folder, "Px_e1 [a.u.]", "Px_i1 [a.u.]");

	  hname = "Py_" + ion_short + "1_Py_" + electron_short + "1";
	  htitle = "Y momentum of " + ion_long + " vs " + "Y mom. of " + electron_long + " 1";
	  fPyi_Pye = MakeH2<TH2I> (hname, htitle, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, ion_hist_pr_bins, -ion_hist_pr_max, ion_hist_pr_max, folder, "Py_e1 [a.u.]", "Py_i1 [a.u.]");

	  hname = "Pr_" + ion_short + "1_Pr_" + electron_short + "1";
	  htitle = "transverse momentum of " + ion_long + " 1 vs " + "trans. mom. of " + electron_long + " 1";
	  fPri_Pre = MakeH2<TH2I> (hname, htitle, electron_hist_pr_bins, 0, electron_hist_pr_max, ion_hist_pr_bins, 0, ion_hist_pr_max, folder, "Pr_e1 [a.u.]", "Pr_i1 [a.u.]");
	
	  hname = "DeltaPhi_vs_Pz_" + ion_short + "1";
	  htitle = "Delta Phi of " + electron_long + " 1 and " + ion_long + " 1 vs. long momentum " + ion_long + " 1";
	  fDPhi_Pzr = MakeH2<TH2I> (hname, htitle, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, calc_hist_angle_bins, -360, 360, folder, "Pz_i1 [a.u.]", "Delta Phi [deg]");
	}


	folder = basefolder + "/Coincidence/ToF";
	  
	if(mNumIon > 1)
	{
	  hname = "ToF_" + ion_short + "1" + "_ToF_" + ion_short + "2";
	  htitle = "Time of Flight of " + ion_long + "#2" + " vs " + "ToF of " + ion_long + "#1";
	  fTofi1_Tofi2 = MakeH2<TH2I> (hname, htitle, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, folder, "ToF_i1 [ns]", "ToF_i2 [ns]");

	  hname = "ToF_" + ion_short + "1" + "_+_ToF_" + ion_short + "2";
	  htitle = "Time of Flight of " + ion_long + "2" + " plus " + "ToF of " + ion_long + "1";
	  fTofi_sum = MakeH1<TH1I> (hname, htitle, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, folder, "ToF_i1 + Tof_i2 [ns]");
	
	  hname = "ZoomToF_" + ion_short + "1" + "_ToF_" + ion_short + "2";
	  htitle = "zoomed Time of Flight of " + ion_long + "#2" + " vs " + "ToF of " + ion_long + "#1";
	  fZoomTofi1_Tofi2 = MakeH2<TH2I> (hname, htitle, ion_hist_zoom_tof_bins, ion_hist_zoom_tof_min, ion_hist_zoom_tof_max, ion_hist_zoom_tof_bins, ion_hist_zoom_tof_min, ion_hist_zoom_tof_max, folder, "ToF_i1 [ns]", "ToFi2 [ns]");
	}
	
	if(mNumElec > 1)
	{
	  hname = "ToF_" + electron_short + "1" + "_ToF_" + electron_short + "2";
	  htitle = "Time of Flight of " + electron_long + "2" + " vs " + "ToF of " + electron_long + "1";
	  fTofe1_Tofe2 = MakeH2<TH2I> (hname, htitle, electron_hist_tof_bins, electron_hist_tof_min, electron_hist_tof_max, electron_hist_tof_bins, electron_hist_tof_min, electron_hist_tof_max, folder, "ToF_e1 [ns]", "ToFe2 [ns]");
	}
	
	
	if(mNumElec > 0)
	{
	  //** This adds lines and circles to the above Histogram (eases up alignment)
	  hname = "Mask_" + hname;
	  htitle = "longitudinal momentum of " + ion_long + " vs " + "long. mom. of " + electron_long;
	  fMaskPzi_Pze = MakePicture(hname, htitle, folder, 1, 1); ///< has to be defined in .h as TGo4Picture*
	  ClearPicture(fMaskPzi_Pze);
	  AddHistToPicture(fPzi_Pze, fMaskPzi_Pze, 0, 0);
	  AddTF1LineToPicture(-2, 2, 2, -2, fMaskPzi_Pze);

	  //** End of MakePicture environment
	}







	folder = basefolder + "/Molecules_Homonuclear/Delay";
	
	if (mNumElec>0)
	{  
	  hname = "Etot_vs_delay";  //only for 2-atomic molecules of the same kind
	  htitle = "Energy_" + electron_long + "_2*_Energy_" + ion_long + "_vs_optical_delay"; 
	  fEn_tot_delay = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "delay [bits]", "Etot [eV]");

	  hname = "Ediff_vs_delay"; //only for 2-atomic molecules of the same kind
	  htitle = "Energy_" + electron_long + "_-_2*_Energy_" + ion_long + "_vs_optical_delay"; 
	  fEn_diff_delay = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, ion_hist_energy_bins, -ion_hist_energy_max, ion_hist_energy_max, folder, "delay [bits]", "Ediff [eV]");

	  hname = "Ang_Molec_Elec_vs_delay"; //only for 2-atomic molecules of the same kind
	  htitle = "Angle of Electron to Molecule vs optical delay";
	  fMolecElecAng_delay = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, calc_hist_angle_bins, 0, 180, folder, "delay [bits]", "Angle [deg]");
	}




	folder = basefolder + "/Molecules_Homonuclear/Energy_Momentum";
	
	if (mNumElec>0)
	{
	  hname = "Etot";  //only for 2-atomic molecules of the same kind
	  htitle = "Energy" + electron_long + " KER " + ion_long + " neutral atom";
	  fEn_tot = MakeH1<TH1I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "Etot [eV]");

	  hname = "Ecorr";  //only for 2-atomic molecules of the same kind
	  htitle = "Energy " + electron_long + " vs. KER " + ion_long + " neutral atom";
	  fEne_2Enr = MakeH2<TH2I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, folder, "Ee [eV]", "KER [eV]");

	  hname = "Ediff";  //only for 2-atomic molecules of the same kind
	  htitle = "Energy" + electron_long + " - KER " + ion_long + " neutral atom";
	  fEn_diff = MakeH1<TH1I> (hname, htitle, ion_hist_energy_bins, -ion_hist_energy_max, ion_hist_energy_max, folder, "Ediff [eV]");  //only for 2-atomic molecules of the same kind

	  hname = "Ang_Molec_Elec";  //only for 2-atomic molecules of the same kind
	  htitle = "Emission Angle of Electron";
	  fMolecElecAng = MakeH1<TH1I> (hname, htitle, calc_hist_angle_bins, 0, 180, folder, "Angle [deg]");

    	  hname = "Ang_Molec_Elec_Odial";  //only for 2-atomic molecules of the same kind
	  htitle = "Emission Angle of Electron Odial";
	  fMolecElecAngOdial = MakeSinusoidalH1<TH1I> (hname, htitle, calc_hist_angle_bins, 0, 180, folder, "Angle [deg]");
	  
	  hname = "Etot_vs_Ang_Molec_Elec";  //only for 2-atomic molecules of the same kind
	  htitle = "Total Energy vs Emission Angle of Electron";
	  fEn_tot_MolecElecAng = MakeH2<TH2I> (hname, htitle, calc_hist_angle_bins, 0, 180, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "Angle [deg]", "Etot [eV]");

	  hname = "Ediff_vs_Ang_Molec_Elec";  //only for 2-atomic molecules of the same kind
	  htitle = "Difference of Energy vs Emission Angle of Electron";
	  fEn_diff_MolecElecAng = MakeH2<TH2I> (hname, htitle, calc_hist_angle_bins, 0, 180, ion_hist_energy_bins, -ion_hist_energy_max, ion_hist_energy_max, folder, "Angle [deg]", "Ediff [eV]");

	  hname = "Etot_vs_Theta_" + ion_short + "1";  //only for 2-atomic molecules of the same kind
	  htitle = "Total Energy vs Theta ion";
	  fEn_tot_Thetai = MakeH2<TH2I> (hname, htitle, calc_hist_angle_bins, 0, 180, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "Angle [deg]", "Etot [eV]");
	  
	  hname = "Etot_vs_Phi_" + ion_short + "1";  //only for 2-atomic molecules of the same kind
	  htitle = "Total Energy vs Phi ion";
	  fEn_tot_Phii = MakeH2<TH2I> (hname, htitle, calc_hist_angle_bins, 0, 360, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "Angle [deg]", "Etot [eV]");
	}
	  




	// Check histograms
	
	folder = basefolder + "/Check_Unpack/Ions";

	hname = "Tof" + ion_short + "_input";
	htitle = ion_long + " time-of-flight as come from Unpack step";
	fTr_input = MakeH1<TH1I> (hname, htitle, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof [ns]");

	hname = "XY" + ion_short + "_input";
	htitle = ion_long + " position as come from Unpack step";
	fXYr_input = MakeH2<TH2I> (hname, htitle, 200, -50, 50, 200, -50, 50, folder, "X [mm]", "Y [mm]");

	hname = "XY" + ion_short + "_scaled";
	htitle = ion_long + " position after scaling and shifing";
	fXYr_scaled = MakeH2<TH2I> (hname, htitle, calc_ions_hist_xy_bins, calc_ions_hist_xy_min, calc_ions_hist_xy_max, calc_ions_hist_xy_bins, calc_ions_hist_xy_min, calc_ions_hist_xy_max, folder, "X [mm]", "Y [mm]");

	//** This adds lines and circles to the above Histogram (eases up alignment)
	hname = "Mask_" + hname;
	htitle = ion_long + " position after scaling and shifing";
	fMaskXYr_scaled = MakePicture(hname, htitle, folder, 1, 1); ///< has to be defined in .h as TGo4Picture*
	ClearPicture(fMaskXYr_scaled);
	AddHistToPicture(fXYr_scaled, fMaskXYr_scaled, 0, 0);
	AddTF1LineToPicture(-40, 0, 40, 0, fMaskXYr_scaled);
	AddTF1LineToPicture(0, -40, 0, 40, fMaskXYr_scaled);
	//** End of MakePicture environment

	hname = "X_ToF" + ion_short + "_scaled";
	htitle = ion_long + " position X vs ToF after scaling and shifing";
	fXTofr_scaled = MakeH2<TH2I> (hname, htitle, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, calc_ions_hist_xy_bins, calc_ions_hist_xy_min, calc_ions_hist_xy_max, folder, "Tof [ns]", "Y [mm]");

	hname = "Y_Tof" + ion_short + "_scaled";
	htitle = ion_long + " position Y vs ToF after scaling and shifing";
	fYTofr_scaled = MakeH2<TH2I> (hname, htitle, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, calc_ions_hist_xy_bins, calc_ions_hist_xy_min, calc_ions_hist_xy_max, folder, "Tof [ns]", "Y [mm]");

	
	folder = basefolder + "/Check_Unpack/Electrons";
	if(mNumElec > 0)  // Obsolete if mNumElec = 0. Sperl & A.F. 31.05.11
	{
	  hname = "XY" + electron_short + "_scaled";
	  htitle = electron_long + " position after scaling and shifing";
	  fXYe_scaled = MakeH2<TH2I> (hname, htitle, calc_electrons_hist_xy_bins, calc_electrons_hist_xy_min, calc_electrons_hist_xy_max, calc_electrons_hist_xy_bins, calc_electrons_hist_xy_min, calc_electrons_hist_xy_max, folder, "X [mm]", "Y [mm]");
	

	  //** This adds lines and circles to the above Histogram (eases up alignment)
	  hname = "Mask_" + hname;
	  htitle = electron_long + " position after scaling and shifing";
	  fMaskXYe_scaled = MakePicture(hname, htitle, folder, 1, 1); ///< has to be defined in .h as TGo4Picture*
	  ClearPicture(fMaskXYe_scaled);
	  AddHistToPicture(fXYe_scaled, fMaskXYe_scaled, 0, 0);
	  AddCircleToPicture(0, 0, 5, fMaskXYe_scaled);
	  AddCircleToPicture(0, 0, 10, fMaskXYe_scaled);
	  AddCircleToPicture(0, 0, 15, fMaskXYe_scaled);
	  AddTF1LineToPicture(0, -20, 0, 20, fMaskXYe_scaled);
	  AddTF1LineToPicture(-20, 0, 20, 0, fMaskXYe_scaled);
	  //** End of MakePicture environment
	
	  hname = "X_ToF" + electron_short + "_scaled";
	  htitle = electron_long + " position X vs ToF after scaling and shifing";
	  fXTofe_scaled = MakeH2<TH2I> (hname, htitle, electron_hist_tof_bins, electron_hist_tof_min, electron_hist_tof_max, calc_electrons_hist_xy_bins, calc_electrons_hist_xy_min, calc_electrons_hist_xy_max, folder, "Tof [ns]", "Y [mm]");
	  
	  hname = "Y_ToF" + electron_short + "_scaled";
	  htitle = electron_long + " position Y vs ToF after scaling and shifing";
	  fYTofe_scaled = MakeH2<TH2I> (hname, htitle, electron_hist_tof_bins, electron_hist_tof_min, electron_hist_tof_max, calc_electrons_hist_xy_bins, calc_electrons_hist_xy_min, calc_electrons_hist_xy_max, folder, "Tof [ns]", "Y [mm]");
	
	  hname = "Rad" + electron_short + "_scaled";
	  htitle = electron_long + " radial position after scaling and shifing";
	  fRade_scaled = MakeH1<TH1I> (hname, htitle, calc_electrons_hist_xy_bins, 0, calc_electrons_hist_xy_max, folder, "Radius [mm]", "Counts");
	  
	}


	// Time Delay Control histograms
	
	folder = basefolder + "/Interferometer";
	
	hname = "Interf3_vs_delay";
	htitle = "Interferometer Channel 3 vs Delay"; 
	fInterf_Adc3_delay = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, calc_hist_raw_adc_bins , calc_hist_raw_adc_min, calc_hist_raw_adc_max, folder, "bits", "bits");

	hname = "Interf5_vs_delay";
	htitle = "Interferometer Channel 5 vs Delay"; 
	fInterf_Adc5_delay = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, calc_hist_raw_adc_bins , calc_hist_raw_adc_min, calc_hist_raw_adc_max, folder, "bits", "bits");

	hname = "Interf7_vs_delay";
	htitle = "Interferometer Channel 7 vs Delay"; 
	fInterf_Adc7_delay = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, calc_hist_raw_adc_bins , calc_hist_raw_adc_min, calc_hist_raw_adc_max, folder, "bits", "bits");

	hname = "Interf9_vs_delay";
	htitle = "Interferometer Channel 9 vs Delay"; 
	fInterf_Adc9_delay = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, calc_hist_raw_adc_bins , calc_hist_raw_adc_min, calc_hist_raw_adc_max, folder, "bits", "bits");

	hname = "Interf3_vs_Interf5";
	htitle = "Interferometer Channel 3 vs Channel 5"; 
	fInterf_Adc3_Interf_Adc5 = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, calc_hist_raw_adc_bins , calc_hist_raw_adc_min, calc_hist_raw_adc_max, folder, "bits", "bits");

// 	hname = "cpazsensor_vs_delay";
// 	htitle = "Capazitive Sensor vs Delay"; 
// 	fcapazsensor_delay = MakeH2<TH2I> (hname, htitle, calc_hist_raw_adc_bins, calc_hist_raw_adc_min, calc_hist_raw_adc_max, calc_hist_raw_adc_bins , calc_hist_raw_adc_min, calc_hist_raw_adc_max, folder, "bits", "bits");



	cout << "**** TRemiCalcProc: Created histograms" << endl;

	
	
	
	
	

	//------------------------//
	// Creation of conditions //
	//------------------------//

	basefolder = "Calc";
	
	
	hname = "TotEvts_to_calc_vs_delay";
	fcon_delay = MakeWinCon("c_Delay", "Total Counts vs. Delay", calc_hist_raw_adc_min, calc_hist_raw_adc_max, hname, basefolder);
	
  
	// Added 03.06.11 Sperl & A.F.
	if(mNumIon > 1)
	{
	  fcon_ti1_ti2 = std::vector<TGo4PolyCond*>(1);
	  folder = basefolder;
	  TString cname = "Poly_"; cname = cname + "ToFi1_ToFi2";
	  TString ctitle = "Polygon condition for "; ctitle = ctitle +  "ToF i1 vs. ToF i2";
	  Double_t xvalues[5] = {-ion_hist_tof_min, -ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_max, -ion_hist_tof_min};
	  Double_t yvalues[5] = {-ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_max, -ion_hist_tof_min, -ion_hist_tof_min};
	  TString hname = "ToF_" + ion_short + "1" + "_ToF_" + ion_short + "2";
	  fcon_ti1_ti2[0] = MakePolyCon(cname, ctitle, 5, xvalues, yvalues, hname, folder);

	  hname = "ToF_" + ion_short + "1" + "_+_ToF_" + ion_short + "2";
	  fcon_tofi_sum = MakeWinCon("c_ToFi1_+_ToFi2", "Condition for ToF i1 plus ToF i2", ion_hist_tof_min, 2 * ion_hist_tof_max, hname, basefolder);	  
	}
	
	
/*	Double_t xrvalues[5] = {calc_ions_hist_xy_min, calc_ions_hist_xy_min, calc_ions_hist_xy_max, calc_ions_hist_xy_max, calc_ions_hist_xy_min};
	Double_t yrvalues[5] = {calc_ions_hist_xy_min, calc_ions_hist_xy_max, calc_ions_hist_xy_max, calc_ions_hist_xy_min, calc_ions_hist_xy_min};
	hname = "XY" + ion_short + "_scaled";
	fcon_XYr_scaled = MakePolyCon("Poly_XY_ion_1_scaled", "Polygon condition for ion 1 position XY", 5, xrvalues, yrvalues, hname, basefolder);*/
	
	
	if(mNumElec > 0)
	{
//	  hname = "PzSum_" + ion_short + "plus_PzSum_" + electron_short;
//	  fcon_pzsum = MakeWinCon("c_Pzsum", "Condition 1st. e+i momentum sum", electron_hist_pz_min, electron_hist_pz_max, hname, basefolder);
	  fcon_PxSum = MakeWinCon("c_PxSum", "Condition X momentum sum of ion 1 and electron 1 (not of all charged particles yet)", hist_sum_pr_min, hist_sum_pr_max, "Pxsum", basefolder);
	  fcon_PySum = MakeWinCon("c_PySum", "Condition Y momentum sum of ion 1 and electron 1 (not of all charged particles yet)", hist_sum_pr_min, hist_sum_pr_max, "Pysum", basefolder);
	  fcon_PzSum = MakeWinCon("c_PzSum", "Condition Z momentum sum of ion 1 and electron 1 (not of all charged particles yet)", hist_sum_pz_min, hist_sum_pz_max, "Pzsum", basefolder);
	}
	  TString cname, ctitle;
	  fcon_ene = std::vector<TGo4WinCond*> (mNumElec);
	  for (i=0; i<mNumElec; i++)
	    {
		cname = "c_En" + electron_short + (i+1);
		ctitle = "Condition " + electron_long + " " + (i+1);
		hname = "En_" + electron_short + (i+1);
		fcon_ene[i] = MakeWinCon(cname, ctitle, electron_hist_energy_min, electron_hist_energy_max, hname, basefolder);
	    }
	
	if(mNumElec > 0)	// Added to resolve problems with mNumElec = 0. Sperl & A.F. 31.05.11
	{	  
	  hname = "Rad" + electron_short + "_scaled";
	  fcon_Rade_scaled =  MakeWinCon("c_Rad_e_scaled", "Condition 1st. e radial position", 0, calc_electrons_hist_xy_max, hname, basefolder);
	}
	
	fcon_enr = std::vector<TGo4WinCond*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
		cname = "c_En" + ion_short + (i+1);
		ctitle = "Condition " + ion_long + " " + (i+1);
		hname = "En_" + ion_short + (i+1);
		fcon_enr[i] = MakeWinCon(cname, ctitle, ion_hist_energy_min, ion_hist_energy_max, hname, basefolder);
	}

	if(mNumElec > 0)	// Added to resolve problems with mNumElec = 0. Sperl & A.F. 31.05.11
	{

	  fcon_en_tot = std::vector<TGo4WinCond*> (1);  //only for 2-atomic molecules of the same kind
	  cname = "c_En_tot";
	  ctitle = "Condition on total Energy: Ee+2*Er";
	  hname = "Etot";
	  fcon_en_tot[0] = MakeWinCon(cname, ctitle, electron_hist_energy_min, electron_hist_energy_max, hname, basefolder);  //only for 2-atomic molecules of the same kind

	  fcon_ene_2enr = std::vector<TGo4PolyCond*>(1);  //only for 2-atomic molecules of the same kind
	  cname = "Poly_"; cname = cname + "En_e_vs_2_En_i";
	  ctitle = "Polygon condition for "; ctitle = ctitle +  "Energy of i1 and neutral atom vs. Energy of electron";
	  Double_t xvalues[5] = {electron_hist_energy_min, electron_hist_energy_min, electron_hist_energy_max, electron_hist_energy_max, electron_hist_energy_min};
	  Double_t yvalues[5] = {ion_hist_energy_min, ion_hist_energy_max, ion_hist_energy_max, ion_hist_energy_min, ion_hist_energy_min};
	  hname = "Ecorr";
	  fcon_ene_2enr[0] = MakePolyCon(cname, ctitle, 5, xvalues, yvalues, hname, basefolder);

	  cname = "c_En_diff";  //only for 2-atomic molecules of the same kind
	  ctitle = "Condition on difference of Energy: Ee-2*Er";
	  hname = "Ediff";
	  fcon_en_diff = MakeWinCon(cname, ctitle, -ion_hist_energy_max, ion_hist_energy_max, hname, basefolder);

	  cname = "Poly_"; cname = cname + "Pr_e_vs_Pz_e";
	  ctitle = "Polygon condition for transversal momentum vs. longtudinal momentum of e1";
	  Double_t xxvalues[5] = {electron_hist_pz_min, electron_hist_pz_min, electron_hist_pz_max, electron_hist_pz_max, electron_hist_pz_min};
	  Double_t yyvalues[5] = {0, electron_hist_pr_max, electron_hist_pr_max, 0, 0};
	  hname = "PrPz_" + electron_short + "1";
	  fcon_pre_pze = MakePolyCon(cname, ctitle, 5, xxvalues, yyvalues, hname, basefolder);

	  cname = "c_En_" + electron_short;
	  hname = "En_" + electron_short + (Long_t)1;
	  fconAr_En = MakeWinConArray(cname, mNumConEn, hname, basefolder);

	  // insertion sperl 29.11.2010	hname is probably: hname = "En_" + electron_short + (i+1) + "_vs_delay";
	  cname = "c_DelayEn_" + electron_short;
	  hname = "En_" + electron_short + (Long_t)1 + "_vs_delay";
	  fconAr_DelayEn = MakeWinConArray(cname, mNumConDelayEn, hname, basefolder);
	  // end of insertion sperl 29.11.2010

	  cname = "c_PrPz_" + electron_short;
	  hname = "PrPz_" + electron_short + (Long_t)1;
	  fconAr_PrPze = MakeWinConArray(cname, mNumConPrPze, hname, basefolder);
	}

	cout << "**** TRemiCalcProc: Created conditions" << endl;

	//-------------------------//
	// Create member objects //
	//-------------------------//

	mMomElec = std::vector<TRemiPxyz> (mNumElec);
	mPosElec = std::vector<TRemiXY> (mNumElec);
	mTofElec = std::vector<Double_t> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
		mMomElec[i] = TRemiPxyz (kTRUE);
		mPosElec[i] = TRemiXY (kFALSE);
	}
	mMomIon = std::vector<TRemiPxyz> (mNumIon);
	mPosIon = std::vector<TRemiXY> (mNumIon);
	mTofIon = std::vector<Double_t> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
		mMomIon[i] = TRemiPxyz (kTRUE);
		mPosIon[i] = TRemiXY (kFALSE);
	}
	
	if(mNumElec > 0)	// Added to prevent mMomElec[0].Enabled() to be called if mNumElec = 0. A.F. 31.05.11
	{
	  mMomElec = std::vector<TRemiPxyz> (mNumElec);
	  for (i=0; i<mNumElec; i++)
		mMomElec[i] = TRemiPxyz (kTRUE);
	}

	mMomSum = TRemiPxyz (kTRUE);
	mMomSumElec = TRemiPxyz (kTRUE);
	mMomProj = TRemiPxyz(0, 0, fParaCalc->P_Proj, kTRUE);

	if (mNumElec > 0)
		fMomElec = new TRemiCalcProcMomentum (CalcConf, "electrons");
	if (mNumIon > 0)
		fMomIon = new TRemiCalcProcMomentum (CalcConf, "ions");

	fSumSpectra = new TRemiCalcProcSumSpectra(CalcConf, "ions", "electrons");

	// Create Dissociation handler if required
	if (mUseDissociation)
		fDissociation = new TRemiCalcProcDiss (CalcConf);

}
//***********************************************************
TRemiCalcProc::TRemiCalcProc()
		: TGo4EventProcessor("RemiCalcProc"),fInput(0)
{
}
//***********************************************************
TRemiCalcProc::~TRemiCalcProc()
{
}

/**
* \brief Check Event Class
*/
Bool_t TRemiCalcProc::CheckEventClass(TClass* cl)
{
return cl->InheritsFrom(TRemiCalcEvent::Class());
}

//******************************//
// Start of the Event processor //
//------------------------------//

Bool_t TRemiCalcProc::BuildEvent(TGo4EventElement* dest)
{
	fInput  = (TRemiUnpackEvent*) GetInputEvent();
	poutevt = dynamic_cast<TRemiCalcEvent*> (dest);

	Bool_t valid = 0; // Have a valid output event?

	if (fInput->IsValid())
	{
		Int_t i;
		Float_t energy_sum;


		//-----------------//
		// Read input data //
		//-----------------//

		for (i=0; i<mNumElec; i++)
		{
			if (fInput->fiFlage[i])
			{
				mPosElec[i].Enable();
				mPosElec[i].SetXY(fInput->fiXe[i], fInput->fiYe[i]);
				mTofElec[i] = fInput->fiTe[i];
			}
			else
				mPosElec[i].Disable();
		}
		for (i=0; i<mNumIon; i++)
		{
			if (fInput->fiFlagr)
			{
				mPosIon[i].Enable();
				mPosIon[i].SetXY(fInput->fiXr[i], fInput->fiYr[i]);
				mTofIon[i] = fInput->fiTr[i];
			}
			else
				mPosIon[i].Disable();
		}

		// Input histograms
		fTr_input->Fill(mTofIon[0]);
		fXYr_input->Fill(mPosIon[0].X(), mPosIon[0].Y());
		fXYr_scaled->Fill( (mPosIon[0].X() - fParaMomIon->shiftX + fParaMomIon->LincorshiftX * mTofIon[0]) * fParaMomIon->scaleX, (mPosIon[0].Y() - fParaMomIon->shiftY + fParaMomIon->LincorshiftY * mTofIon[0]) * fParaMomIon->scaleY );
		fXTofr_scaled->Fill( mTofIon[0] - fParaMomIon->shiftT, (mPosIon[0].X() - fParaMomIon->shiftX + fParaMomIon->LincorshiftX * mTofIon[0]) * fParaMomIon->scaleX );
		fYTofr_scaled->Fill( mTofIon[0] - fParaMomIon->shiftT, (mPosIon[0].Y() - fParaMomIon->shiftY + fParaMomIon->LincorshiftY * mTofIon[0]) * fParaMomIon->scaleY );
		
		
		if(mNumElec > 0)
		{
		  fXYe_scaled->Fill( (mPosElec[0].X() - fParaMomElec->shiftX + fParaMomElec->LincorshiftX * mTofElec[0]) * fParaMomElec->scaleX, (mPosElec[0].Y() - fParaMomElec->shiftY + fParaMomElec->LincorshiftX * mTofElec[0]) * fParaMomElec->scaleY );
		  fXTofe_scaled->Fill( mTofElec[0] - fParaMomElec->shiftT, (mPosElec[0].X() - fParaMomElec->shiftX + fParaMomElec->LincorshiftX * mTofElec[0]) * fParaMomElec->scaleX );
		  fYTofe_scaled->Fill( mTofElec[0] - fParaMomElec->shiftT, (mPosElec[0].Y() - fParaMomElec->shiftY + fParaMomElec->LincorshiftY * mTofElec[0]) * fParaMomElec->scaleY );
		}

		if(mNumIon > 1)
		{
		  fTofi1_Tofi2->Fill(fInput->fiTofIon[0], fInput->fiTofIon[1]);
		  fTofi_sum->Fill(fInput->fiTofIon[0] + fInput->fiTofIon[1]);
		  fZoomTofi1_Tofi2->Fill(fInput->fiTofIon[0]-ion_hist_zoom_tof_center, fInput->fiTofIon[1]-ion_hist_zoom_tof_center);
		}
		
		if(mNumElec > 1)
		{
		  fTofe1_Tofe2->Fill(fInput->fiTe[0], fInput->fiTe[1]);		
		}
//end			

		//******** Following seczion became obsolet through lines and circles in Picture environment
		//		Double_t randomhelp=((Float_t)gRandom->Rndm()-0.5)*2;
		//       	Double_t x0=0;
		//		Double_t y0=0;
		//		fXYe_scaled->Fill(randomhelp,-1*randomhelp);
		//		fXYe_scaled->Fill(randomhelp,randomhelp);
		//		fXYe_scaled->Fill(x0,20*randomhelp);
		//		fXYe_scaled->Fill(20*randomhelp,y0);
		//		fXYe_scaled->Fill(5*sin(90*randomhelp),5*cos(90*randomhelp));
		//	       	fXYe_scaled->Fill(10*sin(90*randomhelp),10*cos(90*randomhelp));
		//		fXYe_scaled->Fill(15*sin(90*randomhelp),15*cos(90*randomhelp));
		//********* End of obsolete section


		//------------------------//
		// calculation of momenta //
		//------------------------//

		if (mNumElec>0)
		{
			fMomElec->SetInput(mTofElec, mPosElec);
			fMomElec->CalculateMomentum();
			fMomElec->FillMomentumHistograms();
			fMomElec->GetMomentum(mMomElec);
			fMomElec->GetPosition(mPosElec);
			fMomElec->GetTime(mTofElec);
	  
			mMomMolec = TRemiPxyz (mMomIon[0].X() + 0.5*mMomElec[0].X(), mMomIon[0].Y() + 0.5*mMomElec[0].Y(), mMomIon[0].Z() + 0.5*mMomElec[0].Z(), kTRUE);
			
		  fRade_scaled->Fill(mPosElec[0].R());
		}

		if (mNumIon>0)
		{
			fMomIon->SetInput(mTofIon, mPosIon);
			fMomIon->CalculateMomentum();
			fMomIon->FillMomentumHistograms();
			fMomIon->GetMomentum(mMomIon);
			fMomIon->GetPosition(mPosIon);
			fMomIon->GetTime(mTofIon);
		}

		// dependent on optical delay

		fTotEvtsCalcDelay->Fill(fInput->Delay);
		fInterf_Adc3_delay->Fill(fInput->Delay, fInput->Delay_ref3);
		fInterf_Adc5_delay->Fill(fInput->Delay, fInput->Delay_ref5);
		fInterf_Adc7_delay->Fill(fInput->Delay, fInput->Delay_ref7);
		fInterf_Adc9_delay->Fill(fInput->Delay, fInput->Delay_ref9);
		fInterf_Adc3_Interf_Adc5->Fill(fInput->Delay_ref5, fInput->Delay_ref3);
//		fcapazsensor_delay->Fill(fInput->Delay, fInput->Delay_ref7);

		for (i=0; i<mNumElec; i++)
		  fTofe_delay[i]->Fill(fInput->Delay, fInput->fiTe[i]);
		for (i=0; i<mNumElec; i++)
		  fZoomTofe_delay[i]->Fill(fInput->Delay, fInput->fiTe[i]-electron_hist_zoom_tof_center);
		for (i=0; i<mNumElec; i++)
		  fEne_delay[i]->Fill(fInput->Delay, mMomElec[i].Energy());
		for (i=0; i<mNumIon; i++)
		  fEni_delay[i]->Fill(fInput->Delay, mMomIon[i].Energy(fParaMomIon->MASS));
		for (i=0; i<mNumElec; i++)
		  fPze_delay[i]->Fill(fInput->Delay, mMomElec[i].Z());
		for (i=0; i<mNumElec; i++)
		  fPre_delay[i]->Fill(fInput->Delay, mMomElec[i].Rho());
		for (i=0; i<mNumIon; i++)
		  fTofi_delay[i]->Fill(fInput->Delay, fInput->fiTr[i]);
		for (i=0; i<mNumIon; i++)
		  fZoomTofi_delay[i]->Fill(fInput->Delay, fInput->fiTr[i]-ion_hist_zoom_tof_center);
		for (i=0; i<mNumIon; i++)
		  fPzi_delay[i]->Fill(fInput->Delay, mMomIon[i].Z());
		for (i=0; i<mNumIon; i++)
		  fPri_delay[i]->Fill(fInput->Delay, mMomIon[i].Rho());
		for (i=0; i<mNumElec; i++)
		  fThetae_delay[i]->Fill(fInput->Delay, mMomElec[i].Theta());
		for (i=0; i<mNumElec; i++)
		  fThetaeSin_delay[i]->Fill(fInput->Delay, mMomElec[i].Theta(), (1/(sin((mMomElec[i].Theta())*3.141592654/180))));
		for (i=0; i<mNumElec; i++)
		  fThetaeSinOdial_delay[i]->Fill(fInput->Delay, mMomElec[i].Theta());
		for (i=0; i<mNumElec; i++)
		  fPhie_delay[i]->Fill(fInput->Delay, mMomElec[i].Phi());
		for (i=0; i<mNumIon; i++)
		  fThetai_delay[i]->Fill(fInput->Delay, mMomIon[i].Theta());
		for (i=0; i<mNumIon; i++)
		  fThetaiSin_delay[i]->Fill(fInput->Delay, mMomIon[i].Theta(), (1/(sin((mMomIon[i].Theta())*3.141592654/180))));
		for (i=0; i<mNumIon; i++)
		  fThetaiSinOdial_delay[i]->Fill(fInput->Delay, mMomIon[i].Theta());
		for (i=0; i<mNumIon; i++)
		  fPhii_delay[i]->Fill(fInput->Delay, mMomIon[i].Phi());
		if (mNumElec>0)
		  fMolecElecAng_delay->Fill(fInput->Delay, mMomMolec.Angle(mMomElec[0]));


		// Energy spectra
		for (i=0; i<mNumElec; i++)
			fEne[i]->Fill(mMomElec[i].Energy());

		for (i=0; i<mNumIon; i++)
			fEnr[i]->Fill(mMomIon[i].Energy(fParaMomIon->MASS));

		//-------------------------------------------//
		// spectra with coincidences and sum spectra //
		//-------------------------------------------//


		// Here the condition has to be applied which is counted as a useful coincidence
		// The Default setting is: There must be one ion momentum object and one electron momentum object and the electron must satisfy an Energy condition
		if(mNumElec > 0)	// Added to prevent mMomElec[0].Enabled() to be called if mNumElec = 0. A.F. 31.05.11
		{
		  if ( mMomIon[0].Enabled() && mMomElec[0].Enabled() )
		  {
			  // Calculation of momentum sum. Change this if necessary
			  mMomSumElec = mMomProj * (-1); // First set electron momentum sum to the negative projetile momentum (can be zero)
			  for (i=0; i<mNumElec; i++)
				  mMomSumElec += mMomElec[i]; // Add all electron's momenta to it

			  mMomSum = mMomSumElec;
			  for (i=0; i<mNumIon; i++)
				  mMomSum += mMomIon[i]; // Sum of all momenta: Add all ion's momenta to the electron momentum sum

			  // Fill Momentum sum spectra
			  fSumSpectra->FillMomentumSumSpectra(mMomSumElec, mMomSum, mMomIon[0]);
//			  fPzSum_i_e->Fill(mMomIon[0].Z() + mMomElec[0].Z());


			  fPzi_Pze->Fill(mMomElec[0].Z(),  mMomIon[0].Z());
			  fPxi_Pxe->Fill(mMomElec[0].X(),  mMomIon[0].X());
			  fPyi_Pye->Fill(mMomElec[0].Y(),  mMomIon[0].Y());
			  fPri_Pre->Fill(mMomElec[0].Rho(),  mMomIon[0].Rho());
			  fDPhi_Pzr->Fill(mMomIon[0].Z(), mMomElec[0].Phi() - mMomIon[0].Phi());
			  
			  fEne_2Enr->Fill(mMomElec[0].Energy(), 2 * mMomIon[0].Energy(fParaMomIon->MASS));  //only for 2-atomic molecules of the same kind
			  fEn_tot->Fill(mMomElec[0].Energy() + 2 * mMomIon[0].Energy(fParaMomIon->MASS));  //only for 2-atomic molecules of the same kind
			  fEn_diff->Fill(mMomElec[0].Energy() - 2 * mMomIon[0].Energy(fParaMomIon->MASS));  //only for 2-atomic molecules of the same kind
			  fEn_tot_delay->Fill(fInput->Delay, mMomElec[0].Energy() + 2 * mMomIon[0].Energy(fParaMomIon->MASS));  //only for 2-atomic molecules of the same kind
			  fEn_diff_delay->Fill(fInput->Delay, mMomElec[0].Energy() - 2 * mMomIon[0].Energy(fParaMomIon->MASS));  //only for 2-atomic molecules of the same kind
			  fMolecElecAng->Fill(mMomMolec.Angle(mMomElec[0]));  //only for 2-atomic molecules of the same kind
 			  fMolecElecAngOdial->Fill(mMomMolec.Angle(mMomElec[0]));  //only for 2-atomic molecules of the same kind , (1/(sin((mMomMolec.Angle(mMomElec[0]))*3.141592654/180)))
			  fEn_tot_MolecElecAng->Fill(mMomMolec.Angle(mMomElec[0]), mMomElec[0].Energy() + 2 * mMomIon[0].Energy(fParaMomIon->MASS));  //only for 2-atomic molecules of the same kind
			  fEn_diff_MolecElecAng->Fill(mMomMolec.Angle(mMomElec[0]), mMomElec[0].Energy() - 2 * mMomIon[0].Energy(fParaMomIon->MASS));  //only for 2-atomic molecules of the same kind
			  fEn_tot_Thetai->Fill(mMomIon[0].Theta(), mMomElec[0].Energy() + 2 * mMomIon[0].Energy(fParaMomIon->MASS));  //only for 2-atomic molecules of the same kind
			  fEn_tot_Phii->Fill(mMomIon[0].Phi(), mMomElec[0].Energy() + 2 * mMomIon[0].Energy(fParaMomIon->MASS));  //only for 2-atomic molecules of the same kind
			  
			  //******** following section has become obsolte ->MakePicture
			  //			Double_t randomhelp=((Float_t)gRandom->Rndm()-0.5)*2*mHistPsumMax; // creates a random number between -mHistPsumMax and mHistPsumMax
			  //			fPzi_Pze->Fill(randomhelp,-1*randomhelp); // creates a diagonal line in Pzi_Pze
			  //end of obsolete section

			  // Calculate energy sum. Change this if necessary
			  energy_sum = 0;
			  for (i=0; i<mNumElec; i++)
				  energy_sum += mMomElec[i].Energy();

			  // Fill Energy sum spectra
			 fSumSpectra->FillEnergySumSpectra(energy_sum, mMomSum, mMomElec);

			  // Analyse dissociation if necessary
			  if (mUseDissociation)
			  {
				  fDissociation->AnalyseDissociation(mMomIon[0], mMomElec);
			  }

			  //----------------------------//
			  // Write data to output event //
			  //----------------------------//
			  for (i=0;i<mNumElec;i++)
			  {
				  poutevt->fiFlage[i] = mMomElec[i].Enabled();
				  poutevt->fiPxe[i] = mMomElec[i].X();
				  poutevt->fiPye[i] = mMomElec[i].Y();
				  poutevt->fiPze[i] = mMomElec[i].Z();
				  poutevt->fiRe[i] = mPosElec[i].R();
			  }
			  for (i=0; i<mNumIon; i++)
			  {
				  poutevt->fiFlagr[i] = mMomIon[i].Enabled();;
				  poutevt->fiPxr[i] = mMomIon[i].X();
				  poutevt->fiPyr[i] = mMomIon[i].Y();
				  poutevt->fiPzr[i] = mMomIon[i].Z();
			  }
			  
			  // Set condtions to transfer event to the finish step
			  // Current setting is:
			  // - longitudinal momentum sum condition for first electron + first ion has to be fulfilled
  // 			// - the first electron's longitudinal momentum has to be in one of the windows of the fconAr_PrPze condtion array
  // 			Bool_t flag_PrPz_e = kTRUE;
			  Bool_t flag_PrPz_e = kFALSE;
			  for (i=0; i<mNumConPrPze; i++)    
				  flag_PrPz_e += fconAr_PrPze->At(i)->Test(mMomElec[0].Z());

  // insertion sperl 27.11.2010
  // 			Bool_t flag_En_e = kTRUE;
			  Bool_t flag_En_e = kFALSE;
			  for (i=0; i<mNumConEn; i++)    
				  flag_En_e += fconAr_En->At(i)->Test(mMomElec[0].Energy());
  // end of insertion sperl 27.11.2010

  // insertion sperl 29.11.2010	
  // 			Bool_t flag_DelayEn_e = kTRUE;
			  Bool_t flag_DelayEn_e = kFALSE;
			  for (i=0; i<mNumConDelayEn; i++)    
				  flag_DelayEn_e += fconAr_DelayEn->At(i)->Test(fInput->Delay);
  // end of insertion sperl 29.11.2010
			
			  // Here all conditions are combined as Boolean expression
			  // Only if valid is true (eg all conditions are fulfilled), the output event will be filled
			  if(mNumIon > 1)	// A.F. 04.06.11: Poly-Cond can only be used if mNumIon > 1.
			    valid = fcon_delay->Test(fInput->Delay) * flag_PrPz_e * fcon_pre_pze->Test(mMomElec[0].Z(), mMomElec[0].Rho()) * fcon_ene[0]->Test(mMomElec[0].Energy()) * fcon_Rade_scaled->Test(mPosElec[0].R()) * fcon_enr[0]->Test(mMomIon[0].Energy(fParaMomIon->MASS)) * flag_En_e * flag_DelayEn_e * fcon_PzSum->Test(mMomElec[0].Z() + mMomIon[0].Z()) * fcon_PxSum->Test(mMomElec[0].X() + mMomIon[0].X()) * fcon_PySum->Test(mMomElec[0].Y() + mMomIon[0].Y()) * fcon_ti1_ti2[0]->Test(fInput->fiTofIon[0], fInput->fiTofIon[1]) * fcon_tofi_sum->Test(fInput->fiTofIon[0] + fInput->fiTofIon[1])  * fcon_ene_2enr[0]->Test(mMomElec[0].Energy(), 2 * mMomIon[0].Energy(fParaMomIon->MASS)) * fcon_en_tot[0]->Test(mMomElec[0].Energy() + 2 * mMomIon[0].Energy(fParaMomIon->MASS)) * fcon_en_diff->Test(mMomElec[0].Energy() - 2 * mMomIon[0].Energy(fParaMomIon->MASS)) /* * fcon_XYr_scaled->Test( (mPosIon[0].X() - fParaMomIon->shiftX) * fParaMomIon->scaleX, (mPosIon[0].Y() - fParaMomIon->shiftY) * fParaMomIon->scaleY ) * fcon_pzsum->Test(mMomElec[0].Z() + mMomIon[0].Z())*/;
			  else
			    valid = fcon_delay->Test(fInput->Delay) * flag_PrPz_e * fcon_pre_pze->Test(mMomElec[0].Z(), mMomElec[0].Rho()) * fcon_ene[0]->Test(mMomElec[0].Energy()) * fcon_Rade_scaled->Test(mPosElec[0].R()) * fcon_enr[0]->Test(mMomIon[0].Energy(fParaMomIon->MASS)) * flag_En_e * flag_DelayEn_e * fcon_PzSum->Test(mMomElec[0].Z() + mMomIon[0].Z()) * fcon_PxSum->Test(mMomElec[0].X() + mMomIon[0].X()) * fcon_PySum->Test(mMomElec[0].Y() + mMomIon[0].Y()) * fcon_ene_2enr[0]->Test(mMomElec[0].Energy(), 2 * mMomIon[0].Energy(fParaMomIon->MASS)) * fcon_en_tot[0]->Test(mMomElec[0].Energy() + 2 * mMomIon[0].Energy(fParaMomIon->MASS)) * fcon_en_diff->Test(mMomElec[0].Energy() - 2 * mMomIon[0].Energy(fParaMomIon->MASS)) /* * fcon_XYr_scaled->Test( (mPosIon[0].X() - fParaMomIon->shiftX) * fParaMomIon->scaleX, (mPosIon[0].Y() - fParaMomIon->shiftY) * fParaMomIon->scaleY ) * fcon_pzsum->Test(mMomElec[0].Z() + mMomIon[0].Z()) */;
			  //TODO: c_Pzsum, c_Pxsum, c_Pysum only include ion 1 and electron 1
			  poutevt->Delay = static_cast<Double_t>( fInput->Delay );
			  poutevt->Delay_ref1 = static_cast<Double_t>( fInput->Delay_ref1 );
			  poutevt->Delay_ref2 = static_cast<Double_t>( fInput->Delay_ref2 );
			  poutevt->Delay_ref3 = static_cast<Double_t>( fInput->Delay_ref3 );
			  poutevt->Delay_ref4 = static_cast<Double_t>( fInput->Delay_ref4 );
			  poutevt->Delay_ref5 = static_cast<Double_t>( fInput->Delay_ref5 );
			  poutevt->Delay_ref6 = static_cast<Double_t>( fInput->Delay_ref6 );
			  poutevt->Delay_ref7 = static_cast<Double_t>( fInput->Delay_ref7 );
			  poutevt->Delay_ref8 = static_cast<Double_t>( fInput->Delay_ref8 );
			  poutevt->Delay_ref9 = static_cast<Double_t>( fInput->Delay_ref9 );
			  poutevt->Delay_ref10 = static_cast<Double_t>( fInput->Delay_ref10 );
			  poutevt->Delay_ref11 = static_cast<Double_t>( fInput->Delay_ref11 );
			  poutevt->Delay_ref12 = static_cast<Double_t>( fInput->Delay_ref12 );

			  poutevt->SetValid(valid);
		  } // coincidences
		}
		else	// Light version of aboves test, If mNumelec = 0, not all tests can be performed. A.F. 31.05.11
		{
		  if ( mMomIon[0].Enabled())
		  {
			  // Calculation of momentum sum. Change this if necessary
			  mMomSum = mMomProj * (-1); // First set electron momentum sum to the negative projetile momentum (can be zero) TODO: Check if these operations yield the correct/or wanted histograms
			 
			  for (i=0; i<mNumIon; i++)
				  mMomSum += mMomIon[i]; // Sum of all momenta: Add all ion's momenta to the electron momentum sum

			  // Fill Momentum sum spectra
			  fSumSpectra->FillMomentumSumSpectraNoElec(mMomSum, mMomIon[0]);	// TODO: put Spectra in Functions - Also the ones in the above case
			 
			  //----------------------------//
			  // Write data to output event //
			  //----------------------------//
			  for (i=0;i<mNumElec;i++)
			  {
				  poutevt->fiFlage[i] = mMomElec[i].Enabled();
				  poutevt->fiPxe[i] = mMomElec[i].X();
				  poutevt->fiPye[i] = mMomElec[i].Y();
				  poutevt->fiPze[i] = mMomElec[i].Z();
				  poutevt->fiRe[i] = mPosElec[i].R();
			  }
			  for (i=0; i<mNumIon; i++)
			  {
				  poutevt->fiFlagr[i] = mMomIon[i].Enabled();;
				  poutevt->fiPxr[i] = mMomIon[i].X();
				  poutevt->fiPyr[i] = mMomIon[i].Y();
				  poutevt->fiPzr[i] = mMomIon[i].Z();
			  }
			  
			  // Set condtions to transfer event to the finish step
			  // Current setting is:
			 

			  // Here all conditions are combined as Boolean expression
			  // Only if valid is true (eg all conditions are fulfilled), the output event will be filled
			  if(mNumIon > 1)	// A.F. 04.06.11: Poly-Cond can only be used if mNumIon > 1.
			    valid = fcon_ti1_ti2[0]->Test(fInput->fiTofIon[0], fInput->fiTofIon[1]) * fcon_tofi_sum->Test(fInput->fiTofIon[0] + fInput->fiTofIon[1]) ;
			  else			// A.F. 04.06.11
			    valid = kTRUE;
			  
						  
			  poutevt->Delay = static_cast<Double_t>( fInput->Delay );
			  poutevt->Delay_ref1 = static_cast<Double_t>( fInput->Delay_ref1 );
			  poutevt->Delay_ref2 = static_cast<Double_t>( fInput->Delay_ref2 );
			  poutevt->Delay_ref3 = static_cast<Double_t>( fInput->Delay_ref3 );
			  poutevt->Delay_ref4 = static_cast<Double_t>( fInput->Delay_ref4 );
			  poutevt->Delay_ref5 = static_cast<Double_t>( fInput->Delay_ref5 );
			  poutevt->Delay_ref6 = static_cast<Double_t>( fInput->Delay_ref6 );
			  poutevt->Delay_ref7 = static_cast<Double_t>( fInput->Delay_ref7 );
			  poutevt->Delay_ref8 = static_cast<Double_t>( fInput->Delay_ref8 );
			  poutevt->Delay_ref9 = static_cast<Double_t>( fInput->Delay_ref9 );
			  poutevt->Delay_ref10 = static_cast<Double_t>( fInput->Delay_ref10 );
			  poutevt->Delay_ref11 = static_cast<Double_t>( fInput->Delay_ref11 );
			  poutevt->Delay_ref12 = static_cast<Double_t>( fInput->Delay_ref12 );

			  poutevt->SetValid(valid);
		  } // coincidences
		}
	} //  if (inputevt->IsValid())
	return valid;
} // Calc Event Processor

//----------------------------END OF GO4 SOURCE FILE ---------------------



