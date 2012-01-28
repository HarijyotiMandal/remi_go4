//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This is the main processing file for the Finish step
//----------------------------------------------------------------
#include "TRemiFinishProc.h"

#include "TClass.h"

#include "ConfigFile.h"

#include "Riostream.h"


//insertion sperl 26.01.2012
const double IonMass = 1823.0;
//insertion sperl 26.01.2012


//***********************************************************
/**
 * \brief Principal constructor, is used in TRemiFinishFact
 */
TRemiFinishProc::TRemiFinishProc(const char* name)
		:TGo4EventProcessor(name), TRemiIncludeFunctions("Finish.conf")
{
	Long_t i;
	TString hname, htitle, folder, fieldname, basename = "finish_" , basefolder = "Fin", paraname;

	cout << "**** TRemiFinishProc: Create" << endl;

	//---------------------------------------//
	// Initialise constants from Config file //
	//---------------------------------------//

	ConfigFile *FinishConf = new ConfigFile ("Finish.conf");
	mNumElec = FinishConf->read ("num_electrons", 1);
	mNumIon = FinishConf->read ("num_ions", 1);
	

	// here you can read any other property from the Finish.conf config file

	basename = "finish_";

	fieldname = basename + "hist_raw_adc_min";
	Int_t fin_hist_raw_adc_min = FinishConf->read(fieldname.Data(), 0);	
	fieldname = basename + "hist_raw_adc_max";
	Int_t fin_hist_raw_adc_max = FinishConf->read(fieldname.Data(), 4095); 	
	fieldname = basename + "hist_raw_adc_bins";
	Int_t fin_hist_raw_adc_bins = FinishConf->read(fieldname.Data(), 4096); 	




	//mUseDissociation = FinishConf->read ("use_dissociation", false); commented out by KS 10.11.2010.14:58

	// Constants for ion XY-Histogramm values
	
	fieldname = basename + "ions_" + "hist_xy_min";
	Double_t fin_ions_hist_xy_min = FinishConf->read (fieldname.Data() , -50);
	fieldname = basename + "ions_" + "hist_xy_max";
	Double_t fin_ions_hist_xy_max = FinishConf->read (fieldname.Data(), 50);
	fieldname = basename + "ions_" + "hist_xy_bins";
	Int_t fin_ions_hist_xy_bins = FinishConf->read (fieldname.Data(), 200);    
	

	// Constants for electron XY-Histogramm values

	fieldname = basename + "electrons_" + "hist_xy_min";
	Double_t fin_electrons_hist_xy_min = FinishConf->read (fieldname.Data(), -50);
	fieldname = basename + "electrons_" + "hist_xy_max";
	Double_t fin_electrons_hist_xy_max = FinishConf->read (fieldname.Data(), 50);
	fieldname = basename + "electrons_" + "hist_xy_bins";
	Int_t fin_electrons_hist_xy_bins = FinishConf->read (fieldname.Data(), 200);
	

	// Constants for energy sum spectra

	fieldname = basename + "hist_esum_min";
	Double_t hist_esum_min = FinishConf->read (fieldname.Data(), 0.);
	fieldname = basename + "hist_esum_max";
	Double_t hist_esum_max = FinishConf->read (fieldname.Data(), 250.);
	
	// Constants for momentum sum spectra

	fieldname = basename + "hist_sum_plong_min";
	Double_t hist_sum_plong_min = FinishConf->read (fieldname.Data(), -1.);
	fieldname = basename + "hist_sum_plong_max";
	Double_t hist_sum_plong_max = FinishConf->read (fieldname.Data(), 1.);
	
	
	// Constants for ion momentum spectra
	basename = "finish_";
	basename = basename + "ions_";
	
	fieldname = basename + "shortname";
	TString ion_short = FinishConf->read<TString> (fieldname.Data(), "r");
	fieldname = basename + "longname";
	TString ion_long = FinishConf->read<std::string> (fieldname.Data(), "recoil ion");

	// insertion sperl 26.01.2012
	fieldname = basename + "hist_energy_min";
	Double_t ion_hist_energy_min = FinishConf->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_energy_max";
	Double_t ion_hist_energy_max = FinishConf->read(fieldname.Data(), 200.);
	fieldname = basename + "hist_energy_bins";
	Int_t ion_hist_energy_bins = FinishConf->read(fieldname.Data(), 100);
	// insertion sperl 26.01.2012
	
	fieldname = basename + "hist_plong_min";
	Double_t ion_hist_plong_min = FinishConf->read(fieldname.Data(), -1.);
	fieldname = basename + "hist_plong_max";
	Double_t ion_hist_plong_max = FinishConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_plong_bins";
	Int_t ion_hist_plong_bins = FinishConf->read(fieldname.Data(), 100);

	fieldname = basename + "hist_ptrans_max";
	Double_t ion_hist_ptrans_max = FinishConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_ptrans_bins";
	Int_t ion_hist_ptrans_bins = FinishConf->read(fieldname.Data(), 100);
	
	fieldname = basename + "hist_tof_min";
	Double_t ion_hist_tof_min = FinishConf->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_tof_max";
	Double_t ion_hist_tof_max = FinishConf->read(fieldname.Data(), 5000.);
	fieldname = basename + "hist_tof_bins";
	Int_t ion_hist_tof_bins = FinishConf->read(fieldname.Data(), 1000);
	
	// Constants for electrons
	basename = "finish_";
	basename = basename + "electrons_";
	
	fieldname = basename + "shortname";
	TString electron_short = FinishConf->read<TString> (fieldname.Data(), "e");
	fieldname = basename + "longname";
	TString electron_long = FinishConf->read<std::string> (fieldname.Data(), "electron");
	
	fieldname = basename + "hist_energy_min";
	Double_t electron_hist_energy_min = FinishConf->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_energy_max";
	Double_t electron_hist_energy_max = FinishConf->read(fieldname.Data(), 200.);
	fieldname = basename + "hist_energy_bins";
	Int_t electron_hist_energy_bins = FinishConf->read(fieldname.Data(), 100);

	fieldname = basename + "zoomed_hist_plong_bins"; //Alex insertion 23.11.2010, voll krass
	Int_t zoomed_hist_plong_bins = FinishConf->read(fieldname.Data(), 100);

	fieldname = basename + "zoomed_hist_plong" + "_min";
	Double_t electron_hist_zoom_plong_min = FinishConf->read(fieldname.Data(), -2);
	fieldname = basename + "zoomed_hist_plong" + "_max";
	Double_t electron_hist_zoom_plong_max = FinishConf->read(fieldname.Data(), 2);
	fieldname = basename + "zoomed_hist_plong" + "_bins";
	Double_t electron_hist_zoom_plong_bins = FinishConf->read(fieldname.Data(), 400);
	
	fieldname = basename + "zoomed_hist_ptrans" + "_max";
	Double_t electron_hist_zoom_ptrans_max = FinishConf->read(fieldname.Data(), 1.5);
	fieldname = basename + "zoomed_hist_ptrans" + "_bins";
	Double_t electron_hist_zoom_ptrans_bins = FinishConf->read(fieldname.Data(), 400);
	
	basename = "finish_";
	basename = basename + "ions_";
	
	fieldname = basename + "zoomed_hist_plong" + "_min";
	Double_t ion_hist_zoom_plong_min = FinishConf->read(fieldname.Data(), -10);
	fieldname = basename + "zoomed_hist_plong" + "_max";
	Double_t ion_hist_zoom_plong_max = FinishConf->read(fieldname.Data(), 10);
	fieldname = basename + "zoomed_hist_plong" + "_bins";
	Double_t ion_hist_zoom_plong_bins = FinishConf->read(fieldname.Data(), 2000);
	
	fieldname = basename + "zoomed_hist_ptrans" + "_max";
	Double_t ion_hist_zoom_ptrans_max = FinishConf->read(fieldname.Data(), 5);
	fieldname = basename + "zoomed_hist_ptrans" + "_bins";
	Double_t ion_hist_zoom_ptrans_bins = FinishConf->read(fieldname.Data(), 800);
	
	fieldname = basename + "_electrons_num_DelayEn_e_cond";
	mNumConDelayEn_e = FinishConf->read(fieldname.Data(), 6);	
	
	
	cout << "**** TRemiFinishProc: Loaded configuration settings" << endl;


	//------------------------//
	// Creation of parameters //
	//------------------------//
	folder = basefolder;

	fParaFinish = MakeParam<TRemiFinishParameter> ("Par finish", folder);
	
	paraname = "Par " + electron_short + " Energy calibration";
	fParaCalcElecCal = MakeParam<TRemiCalcParameterElecCal> (paraname, folder);


	
	cout << "**** TRemiFinishProc: Created parameter objects" << endl;

	//------------------------//
	// Creation of Histograms //
	//------------------------//

	// create any histograms here. Please note that you have to define them in the .h file!

	//coincidence histograms

	folder = basefolder + "/mom/coin";
	basename = "_fin";
	cout << "**** TRemiFinishProc: Folder set to /Fin/mom/coin" << endl;
	
	if(mNumElec > 0)		// Added to treat case: mNumElec = 0. Sperl & A.F. 01.06.11
	{
	  hname = "Plong_" + ion_short + "_Plong_" + electron_short + basename;
	  htitle = "longitudinal momentum of " + ion_long + " vs " + "long. mom. of " + electron_long;
	  fPlongi_Plonge = MakeH2<TH2I> (hname, htitle, electron_hist_zoom_plong_bins, electron_hist_zoom_plong_min, electron_hist_zoom_plong_max, ion_hist_zoom_plong_bins, ion_hist_zoom_plong_min, ion_hist_zoom_plong_max, folder, "Pz_e [a.u.]", "Pz_i [a.u.]");

	  hname = "Px_" + ion_short + "_Px_" + electron_short + basename;
	  htitle = "X momentum of " + ion_long + " vs " + "X mom. of " + electron_long;
	  fPxi_Pxe = MakeH2<TH2I> (hname, htitle, electron_hist_zoom_ptrans_bins, -electron_hist_zoom_ptrans_max, electron_hist_zoom_ptrans_max, ion_hist_zoom_ptrans_bins, -ion_hist_zoom_ptrans_max, ion_hist_zoom_ptrans_max, folder, "Px_e [a.u.]", "Px_i [a.u.]");

	  hname = "Py_" + ion_short + "_Py_" + electron_short + basename;
	  htitle = "Y momentum of " + ion_long + " vs " + "Y mom. of " + electron_long;
	  fPyi_Pye = MakeH2<TH2I> (hname, htitle, electron_hist_zoom_ptrans_bins, -electron_hist_zoom_ptrans_max, electron_hist_zoom_ptrans_max, ion_hist_zoom_ptrans_bins, -ion_hist_zoom_ptrans_max, ion_hist_zoom_ptrans_max, folder, "Py_e [a.u.]", "Py_i [a.u.]");

	  hname = "Pr_" + ion_short + "_Pr_" + electron_short + basename;
	  htitle = "transverse momentum of " + ion_long + " vs " + "trans. mom. of " + electron_long;
	  fPri_Pre = MakeH2<TH2I> (hname, htitle, electron_hist_zoom_ptrans_bins, 0, electron_hist_zoom_ptrans_max, ion_hist_zoom_ptrans_bins, 0, ion_hist_zoom_ptrans_max, folder, "Pr_e [a.u.]", "Pr_i [a.u.]");


	  //** This adds lines and circles to the above Histogram (eases up alignment)
	  hname = "Mask_" + hname;
	  htitle = "longitudinal momentum of " + ion_long + " vs " + "long. mom. of " + electron_long;
	  fMaskPlongi_Plonge = MakePicture(hname, htitle, folder, 1, 1); ///< has to be defined in .h as TGo4Picture*
	  ClearPicture(fMaskPlongi_Plonge);
	  AddHistToPicture(fPlongi_Plonge, fMaskPlongi_Plonge, 0, 0);
	  AddTF1LineToPicture(-2, 2, 2, -2, fMaskPlongi_Plonge);
	}

	//** End of MakePicture environment

	// Diagrams dependent on optical delay
	folder = basefolder + "/delay";
	basename = "_fin";
	cout << "**** TRemiFinishProc: Folder set to /Fin/delay" << endl;
	
	
	
	if (mNumElec > 0)
	{
	  hname = "Emission Angle of Electron_vs_delay" + basename;
	  htitle = "Emission Angle of Electron vs_optical delay";
	  fEmissionAngle_delay = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min,
					       fin_hist_raw_adc_max, 180, 0,
					       180, folder, "delay [bits]", "Angle [deg]");
	}
	
	
	// insertion sperl 07.06.2011, 
	hname = "Cts_vs_delay_" + basename;
	htitle = "Event_Counts_vs_optical_delay";
	fCts_delay = MakeH1<TH1I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, folder, "delay [bits]");
	// end of insertion sperl 07.06.2011

	fEne_delay = std::vector<TH2I*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
	  hname = "En_" + electron_short + (i+1) + "_vs_delay" + basename;
	  htitle = "Energy " + electron_long + (i+1) + " vs_optical_delay";
	  fEne_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "delay [bits]", "Ee [a.u.]");
	}

	//insertion sperl 26.01.2012
	fEnr_delay = std::vector<TH2I*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  hname = "En_" + ion_short + (i+1) + "_vs_delay" + basename;
	  htitle = "Energy " + ion_long + (i+1) + " vs_optical_delay";
	  fEnr_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, folder, "delay [bits]", "Er [e.V.]");
	}
	
	

	fEn_tot_delay = std::vector<TH2I*> (1);   //only for 2-atomic molecules of the same kind
	  hname = "En_" + electron_short + "_2*_En" + ion_short + "_vs_delay" + basename;
	  htitle = "Energy " + electron_long + " 2*_Energy" + ion_long + " vs_optical_delay"; 
	  fEn_tot_delay[0] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "delay [bits]", "E_total [e.V.]");
	//insertion sperl 26.01.2012

	fPlonge_delay = std::vector<TH2I*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
	  hname = "Plong_" + electron_short + (i+1) + "_vs_delay" + basename;
	  htitle = "longitudinal "  + electron_long + (i+1) + " momentum" + " vs_optical_delay";
	  fPlonge_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, electron_hist_zoom_plong_bins, electron_hist_zoom_plong_min, electron_hist_zoom_plong_max, folder, "delay [bits]", "Pz [a.u.]");
	}


	fPre_delay = std::vector<TH2I*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
	  hname = "Pr_" + electron_short + (i+1) + "_vs_delay" + basename;
	  htitle = "radial transverse "  + electron_long + (i+1) + " momentum" + " vs_optical_delay";
	  fPre_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, electron_hist_zoom_ptrans_bins, 0, electron_hist_zoom_ptrans_max, folder, "delay [bits]", "Pr [a.u.]");
	}

	fPlongi_delay = std::vector<TH2I*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  hname = "Plong_" + ion_short + (i+1) + "_vs_delay" + basename;
	  htitle = "longitudinal " + ion_long + (i+1) + " momentum" + " vs_optical_delay";
	  fPlongi_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, ion_hist_zoom_plong_bins, ion_hist_zoom_plong_min, ion_hist_zoom_plong_max, folder, "delay [bits]", "Pz [a.u.]");
	}


	fPri_delay = std::vector<TH2I*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  hname = "Pr_" + ion_short + (i+1) + "_vs_delay" + basename;
	  htitle = "radial transverse " + ion_long + (i+1) + " momentum" + " vs_optical_delay";
	  fPri_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, ion_hist_zoom_ptrans_bins, 0, ion_hist_zoom_ptrans_max, folder, "delay [bits]", "Pr [a.u.]");
	}


	fTheta_e_delay = std::vector<TH2I*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
	  hname = "Theta_" + electron_short + (i+1) + "_vs_delay" + basename;
	  htitle = "Angular distribution Pr/Plong " + electron_long + (i+1) + " " + " vs_optical_delay";
	  fTheta_e_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, zoomed_hist_plong_bins, 0, 180, folder, "delay [bits]", "Theta [Deg]");
	}


	fThetaSin_e_delay = std::vector<TH2I*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
	  hname = "ThetaSin_" + electron_short + (i+1) + "_vs_delay" + basename;
	  htitle = "sin-corrected Angular distribution Pr/Plong " + electron_long + (i+1) + " " + " vs_optical_delay";
	  fThetaSin_e_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, zoomed_hist_plong_bins, 0, 180, folder, "delay [bits]", "Theta [Deg]");
	}


	fThetaSinOdial_e_delay = std::vector<TH2I*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
	  hname = "ThetaSinOdial_" + electron_short + (i+1) + "_vs_delay" + basename;
	  htitle = "sin-corrected Angular distribution Pr/Plong " + electron_long + (i+1) + " " + " vs_optical_delay";
	  fThetaSinOdial_e_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, zoomed_hist_plong_bins, 0, 180, folder, "delay [bits]", "Theta [Deg]");
	}



	// begin insertion 26.01.2012
	fTheta_i_delay = std::vector<TH2I*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  hname = "Theta_" + ion_short + (i+1) + "_vs_delay" + basename;
	  htitle = "Angular distribution Pr/Plong " + ion_long + (i+1) + " " + " vs_optical_delay";
	  fTheta_i_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, zoomed_hist_plong_bins, 0, 180, folder, "delay [bits]", "Theta [Deg]");
	}


	fThetaSin_i_delay = std::vector<TH2I*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  hname = "ThetaSin_" + ion_short + (i+1) + "_vs_delay" + basename;
	  htitle = "sin-corrected Angular distribution Pr/Plong " + ion_long + (i+1) + " " + " vs_optical_delay";
	  fThetaSin_i_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, zoomed_hist_plong_bins, 0, 180, folder, "delay [bits]", "Theta [Deg]");
	}


	fThetaSinOdial_i_delay = std::vector<TH2I*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  hname = "ThetaSinOdial_" + ion_short + (i+1) + "_vs_delay" + basename;
	  htitle = "sin-corrected Angular distribution Pr/Plong " + ion_long + (i+1) + " " + " vs_optical_delay";
	  fThetaSinOdial_i_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, zoomed_hist_plong_bins, 0, 180, folder, "delay [bits]", "Theta [Deg]");
	}
	// end insertion 26.01.2012


	// Energy and momentum spectra
	folder = basefolder + "/energy and momentum";
	
	
	if (mNumElec > 0)
	{
	  hname = "Emission Angle of Electron_vs_totE" + basename;
	  htitle = "Emission Angle of Electron vs total Energy";
	  fEmissionAngle_totE = MakeH2<TH2I> (hname, htitle, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max,
					      180, 0, 180,
				              folder, "E [a.u.]", "Angle [deg]");
	}
	

	fEne = std::vector<TH1I*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
		hname = "En_" + electron_short + (i+1) + basename;
		htitle = "Energy " + electron_long + " " + (i+1);
		fEne[i] = MakeH1<TH1I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder);
		//** This adds lines and circles to the above Histogram (eases up alignment)
		hname = "Mask_" + hname;
		htitle = "Energy " + electron_long + (i+1);
		fMaskEneFin = MakePicture(hname, htitle, folder, 1, 1); ///< has to be defined in .h as TGo4Picture*
		ClearPicture(fMaskEneFin);
		AddHistToPicture(fEne[0], fMaskEneFin, 0, 0);
		Double_t offset = fParaCalcElecCal->energy_offset;
		Double_t dist = fParaCalcElecCal->energy_dist;
		Double_t h1 = fParaCalcElecCal->height1;
		Double_t h2 = fParaCalcElecCal->height2;
		Double_t line_x = offset;
		Double_t line_neg_x = offset;
		Double_t sb_line_x = line_x;
		Double_t sb_line_neg_x = line_x;
		line_neg_x = line_neg_x - dist;
		AddLineToPicture(line_neg_x, 0, line_neg_x, h1, fMaskEneFin);
		AddLineToPicture(line_x, 0, line_x, h1, fMaskEneFin);
		line_x = line_x + dist;
		AddLineToPicture(line_x, 0, line_x, h1, fMaskEneFin);
		line_x = line_x + dist;
		AddLineToPicture(line_x, 0, line_x, h1, fMaskEneFin);
		line_x = line_x + dist;
		AddLineToPicture(line_x, 0, line_x, h1, fMaskEneFin);
		line_x = line_x + dist;
		AddLineToPicture(line_x, 0, line_x, h1, fMaskEneFin);
		line_x = line_x + dist;
		AddLineToPicture(line_x, 0, line_x, h1, fMaskEneFin);
		line_x = line_x + dist;
		AddTF1LineToPicture(line_x, 0, line_x, h1, fMaskEneFin);

		sb_line_neg_x = sb_line_neg_x - dist/2;
		AddLineToPicture(sb_line_neg_x, 0, sb_line_neg_x, h2, fMaskEneFin);
		sb_line_x = sb_line_x + dist/2;
		AddLineToPicture(sb_line_x, 0, sb_line_x, h2, fMaskEneFin);
		sb_line_x = sb_line_x + dist;
		AddLineToPicture(sb_line_x, 0, sb_line_x, h2, fMaskEneFin);		
		sb_line_x = sb_line_x + dist;
		AddLineToPicture(sb_line_x, 0, sb_line_x, h2, fMaskEneFin);
		sb_line_x = sb_line_x + dist;
		AddLineToPicture(sb_line_x, 0, sb_line_x, h2, fMaskEneFin);
		sb_line_x = sb_line_x + dist;
		AddLineToPicture(sb_line_x, 0, sb_line_x, h2, fMaskEneFin);
		sb_line_x = sb_line_x + dist;
		AddLineToPicture(sb_line_x, 0, sb_line_x, h2, fMaskEneFin);
		//** End of MakePicture environment

		}


	fEnr = std::vector<TH1I*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
		hname = "En_" + ion_short + (i+1) + basename;
		htitle = "Energy " + ion_long + " " + (i+1);
		fEnr[i] = MakeH1<TH1I> (hname, htitle, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, folder);
		//** This adds lines and circles to the above Histogram (eases up alignment)
		hname = "Mask_" + hname;
		htitle = "Energy " + electron_long + (i+1);
		fMaskEnrFin = MakePicture(hname, htitle, folder, 1, 1); ///< has to be defined in .h as TGo4Picture*
		ClearPicture(fMaskEnrFin);
		AddHistToPicture(fEnr[0], fMaskEnrFin, 0, 0);
		Double_t offset = fParaCalcElecCal->energy_offset;
		Double_t dist = fParaCalcElecCal->energy_dist;
		Double_t h1 = fParaCalcElecCal->height1;
		Double_t h2 = fParaCalcElecCal->height2;
		Double_t line_x = offset;
		Double_t sb_line_x = line_x;
		AddLineToPicture(line_x, 0, line_x, h1, fMaskEnrFin);
		line_x = line_x + dist;
		AddLineToPicture(line_x, 0, line_x, h1, fMaskEnrFin);
		line_x = line_x + dist;
		AddLineToPicture(line_x, 0, line_x, h1, fMaskEnrFin);
		line_x = line_x + dist;
		AddLineToPicture(line_x, 0, line_x, h1, fMaskEnrFin);
		line_x = line_x + dist;
		AddLineToPicture(line_x, 0, line_x, h1, fMaskEnrFin);
		line_x = line_x + dist;
		AddLineToPicture(line_x, 0, line_x, h1, fMaskEnrFin);
		line_x = line_x + dist;
		AddTF1LineToPicture(line_x, 0, line_x, h1, fMaskEnrFin);

		sb_line_x = sb_line_x + dist/2;
		AddLineToPicture(sb_line_x, 0, sb_line_x, h2, fMaskEnrFin);
		sb_line_x = sb_line_x + dist;
		AddLineToPicture(sb_line_x, 0, sb_line_x, h2, fMaskEnrFin);		
		sb_line_x = sb_line_x + dist;
		AddLineToPicture(sb_line_x, 0, sb_line_x, h2, fMaskEnrFin);
		sb_line_x = sb_line_x + dist;
		AddLineToPicture(sb_line_x, 0, sb_line_x, h2, fMaskEnrFin);
		sb_line_x = sb_line_x + dist;
		AddLineToPicture(sb_line_x, 0, sb_line_x, h2, fMaskEnrFin);
		sb_line_x = sb_line_x + dist;
		AddLineToPicture(sb_line_x, 0, sb_line_x, h2, fMaskEnrFin);
		//** End of MakePicture environment

	}
	
	//insertion sperl 25. and 26.01.2012
	fEne_Enr = std::vector<TH2I*> (mNumElec);
	hname = "En_" + electron_short + "_vs_En" + ion_short + basename;
	htitle = "Energy " + electron_long + " vs_Energy" + ion_long;
	fEne_Enr[0] = MakeH2<TH2I> (hname, htitle, electron_hist_energy_bins,
				    electron_hist_energy_min, electron_hist_energy_max,
			            ion_hist_energy_bins, ion_hist_energy_min,
			            ion_hist_energy_max, folder, "Ee [eV]", "Er [eV]");


	fEn_tot = std::vector<TH1I*> (1);  //only for 2-atomic molecules of the same kind
	hname = "En_" + electron_short + "_2*_En" + ion_short + basename;
	htitle = "Energy " + electron_long + " 2*_Energy" + ion_long;
	fEn_tot[0] = MakeH1<TH1I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "En_total [eV]");
	//insertion sperl 25. and 26.01.2012


	fZoomPxPlong_e = std::vector<TH2I*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
	  hname = "ZoomPxPlong_" + electron_short + (i+1) + basename;
	  htitle = "zoomed X momentum vs. longitudinal momentum " + electron_long + " " + (i+1);
	  fZoomPxPlong_e[i] = MakeH2<TH2I>(hname, htitle, electron_hist_zoom_plong_bins, electron_hist_zoom_plong_min, electron_hist_zoom_plong_max, 2*electron_hist_zoom_ptrans_bins, -electron_hist_zoom_ptrans_max, electron_hist_zoom_ptrans_max, folder, "P_z [a.u.]", "P_x [a.u.]");


	  //** This adds lines and circles to the above Histogram (eases up alignment)
	  hname = "Mask_" + hname;
	  htitle = electron_long + " zoomed X momentum vs. longitudinal momentum ";
	  fMaskZoomPxPlong = MakePicture(hname, htitle, folder, 1, 1); ///< has to be defined in .h as TGo4Picture*
	  ClearPicture(fMaskZoomPxPlong);
	  AddHistToPicture(fZoomPxPlong_e[0], fMaskZoomPxPlong, 0, 0);
	  AddCircleToPicture(0, 0, 0.125, fMaskZoomPxPlong);
	  AddCircleToPicture(0, 0, 0.25, fMaskZoomPxPlong);
	  AddCircleToPicture(0, 0, 0.375, fMaskZoomPxPlong);
	  AddCircleToPicture(0, 0, 0.5, fMaskZoomPxPlong);
	  AddCircleToPicture(0, 0, 0.625, fMaskZoomPxPlong);
	  AddCircleToPicture(0, 0, 0.75, fMaskZoomPxPlong);
	  AddCircleToPicture(0, 0, 0.875, fMaskZoomPxPlong);
	  AddCircleToPicture(0, 0, 1, fMaskZoomPxPlong);
	  AddCircleToPicture(0, 0, 1.125, fMaskZoomPxPlong);
	  AddCircleToPicture(0, 0, 1.25, fMaskZoomPxPlong);
	  AddCircleToPicture(0, 0, 1.375, fMaskZoomPxPlong);
	  AddCircleToPicture(0, 0, 1.5, fMaskZoomPxPlong);
	  AddTF1LineToPicture(0, -1.5, 0, 1.5, fMaskZoomPxPlong);
	  AddTF1LineToPicture(-1.5, 0, 1.5, 0, fMaskZoomPxPlong);
	  AddTF1LineToPicture(-2, 0.5, 2, -0.5, fMaskZoomPxPlong);
	  AddTF1LineToPicture(-2, -0.5, 2, 0.5, fMaskZoomPxPlong);
	  AddTF1LineToPicture(-2, 1, 2, -1, fMaskZoomPxPlong);
	  AddTF1LineToPicture(-2, -1, 2, 1, fMaskZoomPxPlong);
	  AddTF1LineToPicture(-2, 1.5, 2, -1.5, fMaskZoomPxPlong);
	  AddTF1LineToPicture(-2, -1.5, 2, 1.5, fMaskZoomPxPlong);
	  AddTF1LineToPicture(-2, 2, 2, -2, fMaskZoomPxPlong);
	  AddTF1LineToPicture(-2, -2, 2, 2, fMaskZoomPxPlong);
	  //** End of MakePicture environment
	}
	

	fZoomPyPlong_e = std::vector<TH2I*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
	  hname = "ZoomPyPlong_" + electron_short + (i+1) + basename;
	  htitle = "zoomed Y momentum vs. longitudinal momentum " + electron_long + " " + (i+1);
	  fZoomPyPlong_e[i] = MakeH2<TH2I>(hname, htitle, electron_hist_zoom_plong_bins, electron_hist_zoom_plong_min, electron_hist_zoom_plong_max, 2*electron_hist_zoom_ptrans_bins, -electron_hist_zoom_ptrans_max, electron_hist_zoom_ptrans_max, folder, "P_z [a.u.]", "P_y [a.u.]");

	  //** This adds lines and circles to the above Histogram (eases up alignment)
	  hname = "Mask_" + hname;
	  htitle = electron_long + " zoomed Y momentum vs. longitudinal momentum ";
	  fMaskZoomPyPlong = MakePicture(hname, htitle, folder, 1, 1); ///< has to be defined in .h as TGo4Picture*
	  ClearPicture(fMaskZoomPyPlong);
	  AddHistToPicture(fZoomPyPlong_e[0], fMaskZoomPyPlong, 0, 0);
	  AddCircleToPicture(0, 0, 0.125, fMaskZoomPyPlong);
	  AddCircleToPicture(0, 0, 0.25, fMaskZoomPyPlong);
	  AddCircleToPicture(0, 0, 0.375, fMaskZoomPyPlong);
	  AddCircleToPicture(0, 0, 0.5, fMaskZoomPyPlong);
	  AddCircleToPicture(0, 0, 0.625, fMaskZoomPyPlong);
	  AddCircleToPicture(0, 0, 0.75, fMaskZoomPyPlong);
	  AddCircleToPicture(0, 0, 0.875, fMaskZoomPyPlong);
	  AddCircleToPicture(0, 0, 1, fMaskZoomPyPlong);
	  AddCircleToPicture(0, 0, 1.125, fMaskZoomPyPlong);
	  AddCircleToPicture(0, 0, 1.25, fMaskZoomPyPlong);
	  AddCircleToPicture(0, 0, 1.375, fMaskZoomPyPlong);
	  AddCircleToPicture(0, 0, 1.5, fMaskZoomPyPlong);
	  AddTF1LineToPicture(0, -1.5, 0, 1.5, fMaskZoomPyPlong);
	  AddTF1LineToPicture(-1.5, 0, 1.5, 0, fMaskZoomPyPlong);
	  AddTF1LineToPicture(-2, 0.5, 2, -0.5, fMaskZoomPyPlong);
	  AddTF1LineToPicture(-2, -0.5, 2, 0.5, fMaskZoomPyPlong);
	  AddTF1LineToPicture(-2, 1, 2, -1, fMaskZoomPyPlong);
	  AddTF1LineToPicture(-2, -1, 2, 1, fMaskZoomPyPlong);
	  AddTF1LineToPicture(-2, 1.5, 2, -1.5, fMaskZoomPyPlong);
	  AddTF1LineToPicture(-2, -1.5, 2, 1.5, fMaskZoomPyPlong);
	  AddTF1LineToPicture(-2, 2, 2, -2, fMaskZoomPyPlong);
	  AddTF1LineToPicture(-2, -2, 2, 2, fMaskZoomPyPlong);
	  //** End of MakePicture environment

	}

	fZoomPxPy_e = std::vector<TH2I*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
	  hname = "ZoomPxPy_" + electron_short + (i+1) + basename;
	  htitle = "zoomed X momentum vs. Y momentum " + electron_long + " " + (i+1);
	  fZoomPxPy_e[i] = MakeH2<TH2I>(hname, htitle, electron_hist_zoom_ptrans_bins, -electron_hist_zoom_ptrans_max, electron_hist_zoom_ptrans_max, 2*electron_hist_zoom_ptrans_bins, -electron_hist_zoom_ptrans_max, electron_hist_zoom_ptrans_max, folder, "P_x [a.u.]", "P_y [a.u.]");
	}

	fZoomPtransPlong_e = std::vector<TH2I*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
	  hname = "ZoomPtransPlong_" + electron_short + (i+1) + basename;
	  htitle = "zoomed Transverse (radial) momentum vs. longitudinal momentum " + electron_long + " " + (i+1);
	  fZoomPtransPlong_e[i] = MakeH2<TH2I>(hname, htitle, electron_hist_zoom_plong_bins, electron_hist_zoom_plong_min, electron_hist_zoom_plong_max, 2*electron_hist_zoom_ptrans_bins, 0, electron_hist_zoom_ptrans_max, folder, "P_z [a.u.]", "P_r [a.u.]");
	}

	fZoomSinCorrPtransPlong_e = std::vector<TH2D*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
	  hname = "ZoomSinCorrPtransPlong_" + electron_short + (i+1) + basename;
	  htitle = "zoomed sin-corrected Transverse (radial) momentum vs. longitudinal momentum " + electron_long + " " + (i+1);
	  fZoomSinCorrPtransPlong_e[i] = MakeH2<TH2D>(hname, htitle, electron_hist_zoom_plong_bins, electron_hist_zoom_plong_min, electron_hist_zoom_plong_max, 2*electron_hist_zoom_ptrans_bins, 0, electron_hist_zoom_ptrans_max, folder, "P_z [a.u.]", "P_r [a.u.]");

	  //** This adds lines and circles to the above Histogram (eases up alignment)
	  hname = "Mask_" + hname;
	  htitle = electron_long + " zoomed sin-corrected Transverse (radial) momentum vs. longitudinal momentum ";
	  fMaskZoomSinCorrPtransPlong = MakePicture(hname, htitle, folder, 1, 1); ///< has to be defined in .h as TGo4Picture*
	  ClearPicture(fMaskZoomSinCorrPtransPlong);
	  AddHistToPicture(fZoomSinCorrPtransPlong_e[0], fMaskZoomSinCorrPtransPlong, 0, 0);
	  AddArcToPicture(0, 0, 0.125, 0, 180, fMaskZoomSinCorrPtransPlong);
	  AddArcToPicture(0, 0, 0.25, 0, 180, fMaskZoomSinCorrPtransPlong);
	  AddArcToPicture(0, 0, 0.375, 0, 180, fMaskZoomSinCorrPtransPlong);
	  AddArcToPicture(0, 0, 0.5, 0, 180, fMaskZoomSinCorrPtransPlong);
	  AddArcToPicture(0, 0, 0.625, 0, 180, fMaskZoomSinCorrPtransPlong);
	  AddArcToPicture(0, 0, 0.75, 0, 180, fMaskZoomSinCorrPtransPlong);
	  AddArcToPicture(0, 0, 0.875, 0, 180, fMaskZoomSinCorrPtransPlong);
	  AddArcToPicture(0, 0, 1, 0, 180, fMaskZoomSinCorrPtransPlong);
	  AddArcToPicture(0, 0, 1.125, 0, 180, fMaskZoomSinCorrPtransPlong);
	  AddArcToPicture(0, 0, 1.25, 0, 180, fMaskZoomSinCorrPtransPlong);
	  AddArcToPicture(0, 0, 1.375,  0, 180,fMaskZoomSinCorrPtransPlong);
	  AddArcToPicture(0, 0, 1.5, 0, 180, fMaskZoomSinCorrPtransPlong);
	  AddTF1LineToPicture(0, 0, 0, 1.5, fMaskZoomSinCorrPtransPlong);

	  //** End of MakePicture environment
	}

// begin insertion sperl 26.01.2012
	fZoomPxPlong_i = std::vector<TH2I*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  hname = "ZoomPxPlong_" + ion_short + (i+1) + basename;
	  htitle = "zoomed X momentum vs. longitudinal momentum " + ion_long + " " + (i+1);
	  fZoomPxPlong_i[i] = MakeH2<TH2I>(hname, htitle, ion_hist_zoom_plong_bins, ion_hist_zoom_plong_min, ion_hist_zoom_plong_max, 2*ion_hist_zoom_ptrans_bins, -ion_hist_zoom_ptrans_max, ion_hist_zoom_ptrans_max, folder, "P_z [a.u.]", "P_x [a.u.]");
	}

	fZoomPyPlong_i = std::vector<TH2I*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  hname = "ZoomPyPlong_" + ion_short + (i+1) + basename;
	  htitle = "zoomed Y momentum vs. longitudinal momentum " + ion_long + " " + (i+1);
	  fZoomPyPlong_i[i] = MakeH2<TH2I>(hname, htitle, ion_hist_zoom_plong_bins, ion_hist_zoom_plong_min, ion_hist_zoom_plong_max, 2*ion_hist_zoom_ptrans_bins, -ion_hist_zoom_ptrans_max, ion_hist_zoom_ptrans_max, folder, "P_z [a.u.]", "P_y [a.u.]");
	}

	fZoomPxPy_i = std::vector<TH2I*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  hname = "ZoomPxPy_" + ion_short + (i+1) + basename;
	  htitle = "zoomed X momentum vs. Y momentum " + ion_long + " " + (i+1);
	  fZoomPxPy_i[i] = MakeH2<TH2I>(hname, htitle, ion_hist_zoom_ptrans_bins, -ion_hist_zoom_ptrans_max, ion_hist_zoom_ptrans_max, 2*ion_hist_zoom_ptrans_bins, -ion_hist_zoom_ptrans_max, ion_hist_zoom_ptrans_max, folder, "P_x [a.u.]", "P_y [a.u.]");
	}

	fZoomPtransPlong_i = std::vector<TH2I*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  hname = "ZoomPtransPlong_" + ion_short + (i+1) + basename;
	  htitle = "zoomed Transverse (radial) momentum vs. longitudinal momentum " + ion_long + " " + (i+1);
	  fZoomPtransPlong_i[i] = MakeH2<TH2I>(hname, htitle, ion_hist_zoom_plong_bins, ion_hist_zoom_plong_min, ion_hist_zoom_plong_max, 2*ion_hist_zoom_ptrans_bins, 0, ion_hist_zoom_ptrans_max, folder, "P_z [a.u.]", "P_r [a.u.]");
	}

	fZoomSinCorrPtransPlong_i = std::vector<TH2D*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  hname = "ZoomSinCorrPtransPlong_" + ion_short + (i+1) + basename;
	  htitle = "zoomed sin-corrected Transverse (radial) momentum vs. longitudinal momentum " + ion_long + " " + (i+1);
	  fZoomSinCorrPtransPlong_i[i] = MakeH2<TH2D>(hname, htitle, ion_hist_zoom_plong_bins, ion_hist_zoom_plong_min, ion_hist_zoom_plong_max, 2*ion_hist_zoom_ptrans_bins, 0, ion_hist_zoom_ptrans_max, folder, "P_z [a.u.]", "P_r [a.u.]");
	}
// end insertion sperl 26.01.2012



	fTheta_e = std::vector<TH1D*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
	  hname = "Theta_" + electron_short + (i+1) + basename;
	  htitle = "Angular distribution Pr/Plong " + electron_long + " " + (i+1);
	  fTheta_e[i] = MakeH1<TH1D>(hname, htitle, electron_hist_zoom_plong_bins, 0, 180, folder, "Theta [Deg]", "counts");
	}

	fThetaSin_e = std::vector<TH1D*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
	  hname = "ThetaSin_" + electron_short + (i+1) + basename;
	  htitle = "sin-corrected Angular distribution Pr/Plong " + electron_long + " " + (i+1);
	  fThetaSin_e[i] = MakeH1<TH1D>(hname, htitle, electron_hist_zoom_plong_bins, 0, 180, folder, "Theta [Deg]", "counts");
	}
		
	fThetaSinOdial_e = std::vector<TH1D*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
	  hname = "ThetaSinOdial_" + electron_short + (i+1) + basename;
	  htitle = "sin-corrected Angular distribution Pr/Plong " + electron_long + " " + (i+1);
	  fThetaSinOdial_e[i] = MakeSinusoidalH1<TH1D>(hname, htitle, electron_hist_zoom_plong_bins, 0, 180, folder, "Theta [Deg]", "counts");
	}

	// insertion sperl 02.12.2010
	fThetaEn_e = std::vector<TH2D*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
	  hname = "ThetaEne_" + electron_short + (i+1) + basename;
	  htitle = "Energy vs. Theta " + electron_long + " " + (i+1);
	  fThetaEn_e[i] = MakeH2<TH2D>(hname, htitle, electron_hist_zoom_plong_bins, 0, 180, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "Theta [Deg]", "En [eV]");
	}
	// end of insertion sperl 02.12.2010

	// begin insertion sperl 26.12.2012
	fTheta_i = std::vector<TH1D*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  hname = "Theta_" + ion_short + (i+1) + basename;
	  htitle = "Angular distribution Pr/Plong " + ion_long + " " + (i+1);
	  fTheta_i[i] = MakeH1<TH1D>(hname, htitle, ion_hist_zoom_plong_bins, 0, 180, folder, "Theta [Deg]", "counts");
	}

	fThetaSin_i = std::vector<TH1D*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  hname = "ThetaSin_" + ion_short + (i+1) + basename;
	  htitle = "sin-corrected Angular distribution Pr/Plong " + ion_long + " " + (i+1);
	  fThetaSin_i[i] = MakeH1<TH1D>(hname, htitle, ion_hist_zoom_plong_bins, 0, 180, folder, "Theta [Deg]", "counts");
	}
		
	fThetaSinOdial_i = std::vector<TH1D*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  hname = "ThetaSinOdial_" + ion_short + (i+1) + basename;
	  htitle = "sin-corrected Angular distribution Pr/Plong " + ion_long + " " + (i+1);
	  fThetaSinOdial_i[i] = MakeSinusoidalH1<TH1D>(hname, htitle, ion_hist_zoom_plong_bins, 0, 180, folder, "Theta [Deg]", "counts");
	}

	fThetaEn_i = std::vector<TH2D*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  hname = "ThetaEne_" + ion_short + (i+1) + basename;
	  htitle = "Energy vs. Theta " + ion_long + " " + (i+1);
	  fThetaEn_i[i] = MakeH2<TH2D>(hname, htitle, ion_hist_zoom_plong_bins, 0, 180, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, folder, "Theta [Deg]", "En [eV]");
	}
	// end of insertion sperl 26.12.2012

	fPx_e = std::vector<TH1I*> (mNumElec);	
	for (i=0; i<mNumElec; i++)
	{
	  hname = "Px_" + electron_short + (i+1) + basename;
	  htitle = "X-Momentum " + electron_long + " " + (i+1);
	  fPx_e[i] = MakeH1<TH1I>(hname, htitle, electron_hist_zoom_ptrans_bins, -electron_hist_zoom_ptrans_max, electron_hist_zoom_ptrans_max, folder, "Px [a.u.]", "counts");
	}

	fPy_e = std::vector<TH1I*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
	  hname = "Py_" + electron_short + (i+1) + basename;
	  htitle = "Y-Momentum " + electron_long + " " + (i+1);
	  fPy_e[i] = MakeH1<TH1I>(hname, htitle, electron_hist_zoom_ptrans_bins, -electron_hist_zoom_ptrans_max, electron_hist_zoom_ptrans_max, folder, "Py [a.u.]", "counts");
	}

	fPlong_e = std::vector<TH1I*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
	  hname = "Plong_" + electron_short + (i+1) + basename;
	  htitle = "Longitudinal Momentum " + electron_long + " " + (i+1);
	  fPlong_e[i] = MakeH1<TH1I>(hname, htitle, electron_hist_zoom_plong_bins, electron_hist_zoom_plong_min, electron_hist_zoom_plong_max, folder, "Pz [a.u.]", "counts");
	}
	
	fPx_i = std::vector<TH1I*> (mNumIon);
	fPy_i = std::vector<TH1I*> (mNumIon);
	fPlong_i = std::vector<TH1I*> (mNumIon);

	for(i=0; i<mNumIon; i++)
	{
	  hname = "Px_" + ion_short + (i+1) + basename;
	  htitle = "X-Momentum " + ion_long + " " + (i+1);
	  fPx_i[i] = MakeH1<TH1I>(hname, htitle, ion_hist_zoom_ptrans_bins, -ion_hist_zoom_ptrans_max, ion_hist_zoom_ptrans_max, folder, "Px [a.u.]", "counts");
	
	  hname = "Py_" + ion_short + (i+1) + basename;
	  htitle = "Y-Momentum " + ion_long + " " + (i+1);
	  fPy_i[i] = MakeH1<TH1I>(hname, htitle, ion_hist_zoom_ptrans_bins, -ion_hist_zoom_ptrans_max, ion_hist_zoom_ptrans_max, folder, "Py [a.u.]", "counts");
	
	  hname = "Plong_" + ion_short + (i+1) + basename;
	  htitle = "Longitudinal Momentum " + ion_long + " " + (i+1);
	  fPlong_i[i] = MakeH1<TH1I>(hname, htitle, ion_hist_zoom_plong_bins, ion_hist_zoom_plong_min, ion_hist_zoom_plong_max, folder, "Pz [a.u.]", "counts");
	
	}

	cout << "**** TRemiFinishProc: Created Histograms" << endl;

	// ---------------------- //
	// Creation of conditions //
	// ---------------------- //

	// Create any conditions here. Please not that you have to define them in the .h file!
	folder = basefolder + "/observation_input_filter" ;

	Double_t x_min = -electron_hist_zoom_ptrans_max ;
	Double_t x_max = electron_hist_zoom_ptrans_max ;
	Double_t y_min = -electron_hist_zoom_ptrans_max ;
	Double_t y_max = electron_hist_zoom_ptrans_max ;
	Double_t z_min = electron_hist_zoom_plong_min ;
	Double_t z_max = electron_hist_zoom_plong_max ;
	TString cname, ctitle;
	fcon_Px_e = std::vector<TGo4WinCond*> (mNumElec);
	fcon_Py_e = std::vector<TGo4WinCond*> (mNumElec);
	fcon_Plong_e = std::vector<TGo4WinCond*> (mNumElec);
	fcon_en_e = std::vector<TGo4WinCond*> (mNumElec);
	fconAr_DelayEn_e = std::vector<TGo4CondArray*> (mNumElec);
	for (i=0; i<mNumElec; i++) // changed from: "for (i=0; i<1; i++)" (01.06.11). Sperl 01.06.11
	{
	  cname = "c_Px_" + electron_short + (i+1);
	  ctitle = "Condition x-momentum " + electron_long + " " + (i+1);
	  hname = "Px_" + electron_short + (i+1) + basename;
	  fcon_Px_e[i]= MakeWinCon(cname, ctitle, x_min, x_max, hname, folder);
  
	  cname = "c_Py_" + electron_short + (i+1);
	  ctitle = "Condition y-momentum " + electron_long + " " + (i+1);
	  hname = "Py_" + electron_short + (i+1) + basename;
	  fcon_Py_e[i]= MakeWinCon(cname, ctitle, y_min, y_max, hname, folder);

	  cname = "c_Plong_" + electron_short + (i+1);
	  ctitle = "Condition longitudinal momentum " + electron_long + " " + (i+1);
	  hname = "Plong_" + electron_short + (i+1) + basename;
	  fcon_Plong_e[i]= MakeWinCon(cname, ctitle, z_min, z_max, hname, folder);

	  cname = "c_en_" + electron_short + (i+1);
	  ctitle = "Condition Energy_" + electron_long + " " + (i+1);
	  hname = "En_" + electron_short + (i+1) + basename;
	  fcon_en_e[i] = MakeWinCon(cname, ctitle, electron_hist_energy_min, electron_hist_energy_max, hname, folder);

	  cname = "c_DelayEn_" + electron_short + (i+1);
	  //		ctitle = "Condition Delay " + electron_long + (i+1) + " vs_optical_delay";
	  hname = "En_" + electron_short + (i+1) + "_vs_delay" + basename;
	  fconAr_DelayEn_e[i] = MakeWinConArray(cname, mNumConDelayEn_e, hname, folder);
	}


	cout << "**** TRemiFinishProc: Created Conditions" << endl;

	//-------------------------//
	// Create momentum objects //
	//-------------------------//

	mMomIon = std::vector<TRemiPxyz> (mNumIon);
	for (i=0; i<mNumIon; i++)
		    mMomIon[i] = TRemiPxyz (kTRUE);
	mMomElec = std::vector<TRemiPxyz> (mNumElec);
	for (i=0; i<mNumElec; i++)
		mMomElec[i] = TRemiPxyz (kTRUE);
	mMomProj = TRemiPxyz (0, 0, fParaFinish->P_Proj, kTRUE);

}
//***********************************************************
TRemiFinishProc::TRemiFinishProc()
        : TGo4EventProcessor("RemiFinishishProc"),fInput(0)
{
}
//***********************************************************
TRemiFinishProc::~TRemiFinishProc()
{
}
//***********************************************************

/**
 * \brief Check Event Class
 */
Bool_t TRemiFinishProc::CheckEventClass(TClass* fl)
{
                return fl->InheritsFrom(TRemiFinishEvent::Class());
}

/**
 * \brief Event processor
 *
 * This functions is called once for every event
 */
Bool_t TRemiFinishProc::BuildEvent(TGo4EventElement* dest)
{
	Bool_t valid=0; // Have a valid output event?
	
	fInput  = (TRemiCalcEvent*) GetInputEvent();
	poutevt = dynamic_cast<TRemiFinishEvent*> (dest);
	
	if (fInput->IsValid())
	{
		Int_t i;
		
		//-----------------//
		// Get input event //
		//-----------------//
		
		// electrons
		for(i=0; i<mNumElec; i++)
		{
			mMomElec[i].SetXYZ (fInput->fiPxe[i], fInput->fiPye[i], fInput->fiPze[i]);
			mMomElec[i].SetEnabled (fInput->fiFlage); // fiFlage[i] din't change anything TODO: fiFlage oder fiFlage[i]
		}
		
		// ions
		for(i=0; i<mNumIon; i++)
		{
			mMomIon[i].SetXYZ(fInput->fiPxr[i], fInput->fiPyr[i], fInput->fiPzr[i]); // before: mMomIon[i].SetXYZ(fInput->fiPxr[0], fInput->fiPyr[0], fInput->fiPzr[0]); changed by sperl and A.F. 07.06.11, otherwise histograms for ion 1 and 2 are the same.

			mMomIon[i].SetEnabled(fInput->fiFlagr[i]);
		}
		


		    // Now you have all particles' momenta as 3 dimensional vector objects. And you can do with them whatever you like...
		if(mNumElec > 0)
		{
		  Bool_t flag_DelayEn_e = kFALSE;
		  Int_t j;
		  for (i=0; i<mNumElec; i++)
		      for (j=0; j<mNumConDelayEn_e; j++)    
			      flag_DelayEn_e += fconAr_DelayEn_e[0]->At(j)->Test(fInput->Delay);

		  if( fcon_Px_e[0]->Test(mMomElec[0].X()) * fcon_Py_e[0]->Test(mMomElec[0].Y()) * fcon_Plong_e[0]->Test(mMomElec[0].Z()) * fcon_en_e[0]->Test(mMomElec[0].Energy()) * flag_DelayEn_e )
		  {
		    // dependent on optical delay
		    for (i=0; i<mNumElec; i++)
		      fEne_delay[i]->Fill(fInput->Delay, mMomElec[i].Energy());
			// begin insertion sperl 26.01.2012
		    for (i=0; i<mNumIon; i++)
		      fEnr_delay[i]->Fill(fInput->Delay, mMomIon[i].Energy(IonMass));
			// end insertion sperl 26.01.2012
		    for (i=0; i<mNumElec; i++)
		      fPlonge_delay[i]->Fill(fInput->Delay, mMomElec[i].Z());
		    for (i=0; i<mNumElec; i++)
		      fPre_delay[i]->Fill(fInput->Delay, mMomElec[i].Rho());

		    for (i=0; i<mNumIon; i++)
		      fPlongi_delay[i]->Fill(fInput->Delay, mMomIon[i].Z());
		    for (i=0; i<mNumIon; i++)
		      fPri_delay[i]->Fill(fInput->Delay, mMomIon[i].Rho());

		    for (i=0; i<mNumElec; i++)
		      fTheta_e_delay[i]->Fill(fInput->Delay, mMomElec[i].Theta());
		    for (i=0; i<mNumElec; i++)
		      fThetaSin_e_delay[i]->Fill(fInput->Delay, mMomElec[i].Theta(), (1/(sin((mMomElec[i].Theta())*3.141592654/180))));
		    for (i=0; i<mNumElec; i++)
		      fThetaSinOdial_e_delay[i]->Fill(fInput->Delay, mMomElec[i].Theta());
			// begin insertion sperl 26.01.2012
		    for (i=0; i<mNumIon; i++)
		      fTheta_i_delay[i]->Fill(fInput->Delay, mMomIon[i].Theta());
		    for (i=0; i<mNumIon; i++)
		      fThetaSin_i_delay[i]->Fill(fInput->Delay, mMomIon[i].Theta(), (1/(sin((mMomIon[i].Theta())*3.141592654/180))));
		    for (i=0; i<mNumIon; i++)
		      fThetaSinOdial_i_delay[i]->Fill(fInput->Delay, mMomIon[i].Theta());
			// end insertion sperl 26.01.2012





		    // Energy and momentum spectra

		    for (i=0; i<mNumElec; i++)
		      fZoomPxPlong_e[i]->Fill(mMomElec[i].Z(), mMomElec[i].X());
		    for (i=0; i<mNumElec; i++)
		      fZoomPyPlong_e[i]->Fill(mMomElec[i].Z(), mMomElec[i].Y());
		    for (i=0; i<mNumElec; i++)
		      fZoomPxPy_e[i]->Fill(mMomElec[i].X(), mMomElec[i].Y());
		    for (i=0; i<mNumElec; i++)
		      fZoomPtransPlong_e[i]->Fill(mMomElec[i].Z(), mMomElec[i].Rho());
		    for (i=0; i<mNumElec; i++)
		      fZoomSinCorrPtransPlong_e[i]->Fill(mMomElec[i].Z(), mMomElec[i].Rho(), (1/(mMomElec[i].Rho())));
			// begin insertion sperl 26.01.2012
		    for (i=0; i<mNumIon; i++)
		      fZoomPxPlong_i[i]->Fill(mMomIon[i].Z(), mMomIon[i].X());
		    for (i=0; i<mNumIon; i++)
		      fZoomPyPlong_i[i]->Fill(mMomIon[i].Z(), mMomIon[i].Y());
		    for (i=0; i<mNumIon; i++)
		      fZoomPxPy_i[i]->Fill(mMomIon[i].X(), mMomIon[i].Y());
		    for (i=0; i<mNumIon; i++)
		      fZoomPtransPlong_i[i]->Fill(mMomIon[i].Z(), mMomIon[i].Rho());
		    for (i=0; i<mNumIon; i++)
		      fZoomSinCorrPtransPlong_i[i]->Fill(mMomIon[i].Z(), mMomIon[i].Rho(), (1/(mMomIon[i].Rho())));
			// end insertion sperl 26.01.2012
		    for (i=0; i<mNumElec; i++)
		      fTheta_e[i]->Fill(mMomElec[i].Theta());
		    for (i=0; i<mNumElec; i++)
		      fThetaSin_e[i]->Fill(mMomElec[i].Theta(), (1/(sin((mMomElec[i].Theta())*3.141592654/180))));
		    for (i=0; i<mNumElec; i++)
		      fThetaSinOdial_e[i]->Fill(mMomElec[i].Theta());
		    for (i=0; i<mNumElec; i++) 
		      fThetaEn_e[i]->Fill(mMomElec[i].Theta(), mMomElec[i].Energy());
			// begin insertion sperl 26.01.2012
		    for (i=0; i<mNumIon; i++)
		      fTheta_i[i]->Fill(mMomIon[i].Theta());
		    for (i=0; i<mNumIon; i++)
		      fThetaSin_i[i]->Fill(mMomIon[i].Theta(), (1/(sin((mMomIon[i].Theta())*3.141592654/180))));
		    for (i=0; i<mNumIon; i++)
		      fThetaSinOdial_i[i]->Fill(mMomIon[i].Theta());
		    for (i=0; i<mNumIon; i++) 
		      fThetaEn_i[i]->Fill(mMomIon[i].Theta(), mMomIon[i].Energy(IonMass));
			// end insertion sperl 26.01.2012


		} //end if
		  
		  
		  // insertion sperl 07.06.2011, 
		  fCts_delay->Fill(fInput->Delay);
		  // end of insertion sperl 07.06.2011,
		  if(mNumElec > 0)
		  {
		    fEmissionAngle_delay->Fill(fInput->Delay, mMomIon[0].Angle(mMomElec[0]));
		    fEmissionAngle_totE->Fill(mMomElec[0].Energy() + 2 * mMomIon[0].Energy(IonMass), mMomIon[0].Angle(mMomElec[0]));
		  }

 		    //insertion sperl 25. and 26.01.2012
		  fEne_Enr[0]->Fill(mMomElec[0].Energy(), mMomIon[0].Energy(IonMass));
		  fEn_tot[0]->Fill(mMomElec[0].Energy() + 2 * mMomIon[0].Energy(IonMass));  //only for 2-atomic molecules of the same kind
		  fEn_tot_delay[0]->Fill(fInput->Delay, mMomElec[0].Energy() + 2 * mMomIon[0].Energy(IonMass));  //only for 2-atomic molecules of the same kind
		    //insertion sperl 25. and 26.01.2012  

		  for (i=0; i<mNumElec; i++)
		    fPx_e[i]->Fill(mMomElec[i].X());
		  for (i=0; i<mNumElec; i++)
		    fPy_e[i]->Fill(mMomElec[i].Y());
		  for (i=0; i<mNumElec; i++)
		    fPlong_e[i]->Fill(mMomElec[i].Z());
		  for (i=0; i<mNumElec; i++)
		    fEne[i]->Fill(mMomElec[i].Energy());
		  for (i=0; i<mNumIon; i++)
		    fEnr[i]->Fill(mMomIon[i].Energy(IonMass));  // TODO: Enter mass of ion considered in finish step. Has to be automated!!!
		  
	
		  for (i=0; i<mNumIon; i++)
		    fPx_i[i]->Fill(mMomIon[i].X());
		  for (i=0; i<mNumIon; i++)
		    fPy_i[i]->Fill(mMomIon[i].Y());
		  for (i=0; i<mNumIon; i++)
		    fPlong_i[i]->Fill(mMomIon[i].Z());
		  for (i=0; i<mNumIon; i++)
		    fEnr[i]->Fill(mMomIon[i].Energy(IonMass));
		  

		      // Coincidence spectra

		  fPlongi_Plonge->Fill(mMomElec[0].Z(),  mMomIon[0].Z());
		  fPxi_Pxe->Fill(mMomElec[0].X(),  mMomIon[0].X());
		  fPyi_Pye->Fill(mMomElec[0].Y(),  mMomIon[0].Y());
		  fPri_Pre->Fill(mMomElec[0].Rho(),  mMomIon[0].Rho());
		  
		  


		  poutevt->SetValid(kTRUE);       // events are not stored until kTRUE is set
		}
		else
		{
		  // insertion sperl 07.06.2011, 
		  fCts_delay->Fill(fInput->Delay);
		  // end of insertion sperl 07.06.2011,
		  for (i=0; i<mNumIon; i++)
		    fPlongi_delay[i]->Fill(fInput->Delay, mMomIon[i].Z());
		  for (i=0; i<mNumIon; i++)
		    fPri_delay[i]->Fill(fInput->Delay, mMomIon[i].Rho());
		  
		  for (i=0; i<mNumIon; i++)
		    fEnr[i]->Fill(mMomIon[i].Energy(IonMass));
		  
		  poutevt->SetValid(kTRUE);       // events are not stored until kTRUE is set
		}

	} //  if (fInput->IsValid())
    return valid;
} // Finish Processor

