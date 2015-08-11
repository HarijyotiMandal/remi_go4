//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This is the main processing file for the Finish step
//----------------------------------------------------------------
#include "TRemiFinishProc.h"

#include <iostream>
#include <fstream>

#include "TClass.h"

#include "ConfigFile.h"

#include "Riostream.h"



// const double IonMass = 1836.0;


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

	fieldname = basename + "electrons_hist_tof_min";
// 	Int_t electron_hist_tof_min = FinishConf->read(fieldname.Data(), 0);	
	fieldname = basename + "electrons_hist_tof_max";
// 	Int_t electron_hist_tof_max = FinishConf->read(fieldname.Data(), 200); 	
	fieldname = basename + "electrons_hist_tof_bins";
// 	Int_t electron_hist_tof_bins = FinishConf->read(fieldname.Data(), 200); 

	// Number of single conditions in delay condition array
	fieldname = "fin_num_delay_cond";
	mNumConDelayFin = FinishConf->read(fieldname.Data(), 2);	



	//mUseDissociation = FinishConf->read ("use_dissociation", false); commented out by KS 10.11.2010.14:58

//	// Constant for ion mass, not necessary anymore, since 17.05.2013 Ion_mass parameter available
//	fieldname = basename + "ions_mass";
//	mIonMass = FinishConf->read (fieldname.Data(), 0.0);
	
	// PxPyPz recording
	fieldname = basename + "PxPyPz_text_file";	
	mPxPyPz = FinishConf->read (fieldname.Data(), false);	

	// Correction angle of electron coordinate system with respect to ion coordinate system only for 12_03_all_data
	fieldname = basename + "electrons_coordinate_angle";
	mElectronCorrAngle = FinishConf->read (fieldname.Data(), 0.0);
	

	// Constants for ion XY-Histogramm values
	
	fieldname = basename + "ions_" + "hist_xy_min";
// 	Double_t fin_ions_hist_xy_min = FinishConf->read (fieldname.Data() , -50);
	fieldname = basename + "ions_" + "hist_xy_max";
// 	Double_t fin_ions_hist_xy_max = FinishConf->read (fieldname.Data(), 50);
	fieldname = basename + "ions_" + "hist_xy_bins";
// 	Int_t fin_ions_hist_xy_bins = FinishConf->read (fieldname.Data(), 200);    
	

	// Constants for electron XY-Histogramm values

	fieldname = basename + "electrons_" + "hist_xy_min";
// 	Double_t fin_electrons_hist_xy_min = FinishConf->read (fieldname.Data(), -50);
	fieldname = basename + "electrons_" + "hist_xy_max";
// 	Double_t fin_electrons_hist_xy_max = FinishConf->read (fieldname.Data(), 50);
	fieldname = basename + "electrons_" + "hist_xy_bins";
// 	Int_t fin_electrons_hist_xy_bins = FinishConf->read (fieldname.Data(), 200);
	

	// Constants for energy sum spectra

	fieldname = basename + "hist_esum_min";
// 	Double_t hist_esum_min = FinishConf->read (fieldname.Data(), 0.);
	fieldname = basename + "hist_esum_max";
// 	Double_t hist_esum_max = FinishConf->read (fieldname.Data(), 250.);
	
	// Constants for momentum sum spectra

	fieldname = basename + "hist_sum_pz_min";
// 	Double_t hist_sum_pz_min = FinishConf->read (fieldname.Data(), -1.);
	fieldname = basename + "hist_sum_pz_max";
// 	Double_t hist_sum_pz_max = FinishConf->read (fieldname.Data(), 1.);
	
	
	// Constants for ion momentum spectra
	basename = "finish_";
	basename = basename + "ions_";
	
	fieldname = basename + "shortname";
	TString ion_short = FinishConf->read<TString> (fieldname.Data(), "r");
	fieldname = basename + "longname";
	TString ion_long = FinishConf->read<std::string> (fieldname.Data(), "recoil ion");

	fieldname = basename + "hist_energy_min";
	Double_t ion_hist_energy_min = FinishConf->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_energy_max";
	Double_t ion_hist_energy_max = FinishConf->read(fieldname.Data(), 200.);
	fieldname = basename + "hist_energy_bins";
	Int_t ion_hist_energy_bins = FinishConf->read(fieldname.Data(), 100);
	
	fieldname = basename + "hist_pz_min";
	Double_t ion_hist_pz_min = FinishConf->read(fieldname.Data(), -1.);
	fieldname = basename + "hist_pz_max";
	Double_t ion_hist_pz_max = FinishConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_pz_bins";
	Int_t ion_hist_pz_bins = FinishConf->read(fieldname.Data(), 100);

	fieldname = basename + "hist_pr_max";
	Double_t ion_hist_pr_max = FinishConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_pr_bins";
	Int_t ion_hist_pr_bins = FinishConf->read(fieldname.Data(), 100);
	
	fieldname = basename + "hist_angle" + "_bins";
	Double_t ion_hist_angle_bins = FinishConf->read(fieldname.Data(), 210);
	
	fieldname = basename + "hist_tof_min";
// 	Double_t ion_hist_tof_min = FinishConf->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_tof_max";
// 	Double_t ion_hist_tof_max = FinishConf->read(fieldname.Data(), 5000.);
	fieldname = basename + "hist_tof_bins";
// 	Int_t ion_hist_tof_bins = FinishConf->read(fieldname.Data(), 1000);
	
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

	fieldname = basename + "hist_pz_bins";
// 	Int_t hist_pz_bins = FinishConf->read(fieldname.Data(), 100);

	fieldname = basename + "hist_pz" + "_min";
	Double_t electron_hist_pz_min = FinishConf->read(fieldname.Data(), -2);
	fieldname = basename + "hist_pz" + "_max";
	Double_t electron_hist_pz_max = FinishConf->read(fieldname.Data(), 2);
	fieldname = basename + "hist_pz" + "_bins";
	Double_t electron_hist_pz_bins = FinishConf->read(fieldname.Data(), 400);
	
	fieldname = basename + "hist_pr" + "_max";
	Double_t electron_hist_pr_max = FinishConf->read(fieldname.Data(), 2);
	fieldname = basename + "hist_pr" + "_bins";
	Double_t electron_hist_pr_bins = FinishConf->read(fieldname.Data(), 400);
	
	fieldname = basename + "hist_angle" + "_bins";
	Double_t electron_hist_angle_bins = FinishConf->read(fieldname.Data(), 210);
	
	fieldname = basename + "_num_DelayEn_cond";
// 	Double_t mNumConDelayEn_e = FinishConf->read(fieldname.Data(), 1);

	// General constants
	basename = "finish_";
	
	fieldname = basename + "hist_angle" + "_bins";
	Double_t hist_angle_bins = FinishConf->read(fieldname.Data(), 210);

	delete FinishConf; FinishConf = NULL;
	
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


	// Histograms single charged particles (for Ions and/or Electrons)

	folder = basefolder + "/Ion_Electron/Delay";
	basename = "_fin";
	cout << "**** TRemiFinishProc: Folder set to /Fin/Ion_Electron/Delay" << endl;
	
	
	  hname = "Cts_vs_delay" + basename;
	  htitle = "Event_Counts_vs_optical_delay";
	  fCts_delay = MakeH1<TH1I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, folder, "delay [bits]");


	  if(mNumElec > 0)
	  {

		fEne_delay = std::vector<TH2I*> (mNumElec);
		for (i=0; i<mNumElec; i++)
		{
		  hname = "En_" + electron_short + (i+1) + "_vs_delay" + basename;
		  htitle = "Energy " + electron_long + (i+1) + " vs_optical_delay";
		  fEne_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "delay [bits]", "Ee [eV]");
		}



//		Versuch Tof Elec in Fin step
// 		fTofe_delay = std::vector<TH2I*> (mNumElec);
// 		for (i=0; i<mNumElec; i++)
// 		{
// 		  hname = "Tof_" + electron_short + (i+1) + "_vs_delay" + basename;
// 		  htitle = "Time_of_flight_" + electron_long + (i+1) + " vs_optical_delay";
// 		  fTofe_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, electron_hist_tof_bins, electron_hist_tof_min, electron_hist_tof_max, folder, "delay [bits]", "Tof [nsec]");
// 		}

	  }


	  fEnr_delay = std::vector<TH2I*> (mNumIon);
	  for (i=0; i<mNumIon; i++)
	  {
	    hname = "En_" + ion_short + (i+1) + "_vs_delay" + basename;
	    htitle = "Energy " + ion_long + (i+1) + " vs_optical_delay";
	    fEnr_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, folder, "delay [bits]", "Er [eV]");
	  }

// 	  fTofr_delay = std::vector<TH2I*> (mNumIon);
// 	  for (i=0; i<mNumElec; i++)
// 	  {
// 	    hname = "Tof_" + ion_short + (i+1) + "_vs_delay" + basename;
// 	    htitle = "Time_of_flight_" + ion_long + (i+1) + " vs_optical_delay";
// 	    fTofr_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, folder, "delay [bits]", "Tof [nsec]");
// 	  }
	

	  if(mNumElec > 0)
	  {

		fPze_delay = std::vector<TH2I*> (mNumElec);
		for (i=0; i<mNumElec; i++)
		{
		  hname = "Pz_" + electron_short + (i+1) + "_vs_delay" + basename;
		  htitle = "longitudinal "  + electron_long + (i+1) + " momentum" + " vs_optical_delay";
		  fPze_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, folder, "delay [bits]", "Pz [a.u.]");
		}
	
		fPre_delay = std::vector<TH2I*> (mNumElec);
		for (i=0; i<mNumElec; i++)
		{
		  hname = "Pr_" + electron_short + (i+1) + "_vs_delay" + basename;
		  htitle = "radial transverse "  + electron_long + (i+1) + " momentum" + " vs_optical_delay";
		  fPre_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, electron_hist_pr_bins, 0, electron_hist_pr_max, folder, "delay [bits]", "Pr [a.u.]");
		}	
	  }


	  fPzi_delay = std::vector<TH2I*> (mNumIon);
	  for (i=0; i<mNumIon; i++)
	  {
	    hname = "Pz_" + ion_short + (i+1) + "_vs_delay" + basename;
	    htitle = "longitudinal " + ion_long + (i+1) + " momentum" + " vs_optical_delay";
	    fPzi_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, ion_hist_pz_bins, ion_hist_pz_min, ion_hist_pz_max, folder, "delay [bits]", "Pz [a.u.]");
	  }

	  fPri_delay = std::vector<TH2I*> (mNumIon);
	  for (i=0; i<mNumIon; i++)
	  {
	    hname = "Pr_" + ion_short + (i+1) + "_vs_delay" + basename;
	    htitle = "radial transverse " + ion_long + (i+1) + " momentum" + " vs_optical_delay";
	    fPri_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, ion_hist_pr_bins, 0, ion_hist_pr_max, folder, "delay [bits]", "Pr [a.u.]");
	  }


	  if(mNumElec > 0)
	  {

// 		fTheta_e_delay = std::vector<TH2I*> (mNumElec);
// 		for (i=0; i<mNumElec; i++)
// 		{
// 		  hname = "Theta_" + electron_short + (i+1) + "_vs_delay" + basename;
// 		  htitle = "Angular distribution Pr/Pz " + electron_long + (i+1) + " " + " vs_optical_delay";
// 		  fTheta_e_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, electron_hist_angle_bins, 0, 180, folder, "delay [bits]", "Theta [Deg]");
// 		}

// 		fThetaSin_e_delay = std::vector<TH2I*> (mNumElec);
// 		for (i=0; i<mNumElec; i++)
// 		{
// 		  hname = "ThetaSin_" + electron_short + (i+1) + "_vs_delay" + basename;
// 		  htitle = "sin-corrected Angular distribution Pr/Pz " + electron_long + (i+1) + " " + " vs_optical_delay";
// 		  fThetaSin_e_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, electron_hist_angle_bins, 0, 180, folder, "delay [bits]", "Theta [Deg]");
// 		}

		fThetaCos_e_delay = std::vector<TH2I*> (mNumElec);
		for (i=0; i<mNumElec; i++)
		{
		  hname = "ThetaCos_" + electron_short + (i+1) + "_vs_delay" + basename;
		  htitle = "Angular distribution Pr/Pz with cosine correction" + electron_long + (i+1) + " " + " vs_optical_delay";
		  fThetaCos_e_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, electron_hist_angle_bins, -1, 1, folder, "delay [bits]", "Cos(Theta)");
		}

// 		fThetaSinOdial_e_delay = std::vector<TH2I*> (mNumElec);
// 		for (i=0; i<mNumElec; i++)
// 		{
// 		  hname = "ThetaSinOdial_" + electron_short + (i+1) + "_vs_delay" + basename;
// 		  htitle = "Optical_delay_vs_sin-corrected_Angular_distribution_Pr/Pz_" + electron_long + (i+1);
// 		  fThetaSinOdial_e_delay[i] = MakeSphericalH2<TH2I> (hname, htitle, electron_hist_angle_bins, 0, 180, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, folder, "Theta [Deg]", "delay [bits]");
// 		}
		
		fPhi_e_delay = std::vector<TH2I*> (mNumElec);
		for (i=0; i<mNumElec; i++)
		{
		  hname = "Phi_" + electron_short + (i+1) + "_vs_delay" + basename;
		  htitle = "Phi " + electron_long + (i+1) + " " + " vs_optical_delay";
		  fPhi_e_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, electron_hist_angle_bins, 0, 360, folder, "delay [bits]", "Phi [Deg]");
		}
	  }


// 	  fTheta_i_delay = std::vector<TH2I*> (mNumIon);
// 	  for (i=0; i<mNumIon; i++)
//        {
// 	    hname = "Theta_" + ion_short + (i+1) + "_vs_delay" + basename;
// 	    htitle = "Angular distribution Pr/Pz " + ion_long + (i+1) + " " + " vs_optical_delay";
// 	    fTheta_i_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, ion_hist_angle_bins, 0, 180, folder, "delay [bits]", "Theta [Deg]");
// 	  }

// 	  fThetaSin_i_delay = std::vector<TH2I*> (mNumIon);
// 	  for (i=0; i<mNumIon; i++)
// 	  {
// 	    hname = "ThetaSin_" + ion_short + (i+1) + "_vs_delay" + basename;
// 	    htitle = "sin-corrected Angular distribution Pr/Pz " + ion_long + (i+1) + " " + " vs_optical_delay";
// 	    fThetaSin_i_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, ion_hist_angle_bins, 0, 180, folder, "delay [bits]", "Theta [Deg]");
// 	  }

	  fThetaCos_i_delay = std::vector<TH2I*> (mNumIon);
	  for (i=0; i<mNumIon; i++)
	  {
	    hname = "ThetaCos_" + ion_short + (i+1) + "_vs_delay" + basename;
	    htitle = "Angular distribution Pr/Pz with cosine correction" + ion_long + (i+1) + " " + " vs_optical_delay";
	    fThetaCos_i_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, ion_hist_angle_bins, -1, 1, folder, "delay [bits]", "Cos(Theta)");
	  }

// 	  fThetaSinOdial_i_delay = std::vector<TH2I*> (mNumIon);
// 	  for (i=0; i<mNumIon; i++)
// 	  {
// 	    hname = "ThetaSinOdial_" + ion_short + (i+1) + "_vs_delay" + basename;
// 	    htitle = "Optical_delay_vs_sin-corrected Angular_distribution_Pr/Pz_" + ion_long + (i+1);
// 	    fThetaSinOdial_i_delay[i] = MakeSphericalH2<TH2I> (hname, htitle, ion_hist_angle_bins, 0, 180, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, folder, "Theta [Deg]", "delay [bits]");
// 	  }

	  fPhi_i_delay = std::vector<TH2I*> (mNumIon);
	  for (i=0; i<mNumIon; i++)
	  {
	    hname = "Phi_" + ion_short + (i+1) + "_vs_delay" + basename;
	    htitle = "Phi " + ion_long + (i+1) + " " + " vs_optical_delay";
	    fPhi_i_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, ion_hist_angle_bins, 0, 360, folder, "delay [bits]", "Phi [Deg]");
	  }



	// Energy and momentum spectra
	folder = basefolder + "/Ion_Electron/Energy_Momentum";
	
	  if (mNumElec > 0)
	  {
 
	  hname = "En_e_vs_Angle_Molec_Elec_Cos" + basename;
	  htitle = "Electron Energy vs Emission Angle of Electron with cosine correction";
	  fEne_MolecElecAngleCos = MakeH2<TH2I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, hist_angle_bins, -1, 1, folder, "Ene [eV]", "Cos (Angle)");

	  hname = "KER_vs_Angle_Molec_Elec_Cos" + basename;
	  htitle = "KER vs Emission Angle of Electron with cosine correction";
	  fKER_MolecElecAngleCos = MakeH2<TH2I> (hname, htitle, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, hist_angle_bins, -1, 1, folder, "KER [eV]", "Cos (Angle)");
	  
	      fEne = std::vector<TH1I*> (mNumElec);
	      for (i=0; i<mNumElec; i++)
	      {
		hname = "En_" + electron_short + (i+1) + basename;
		htitle = "Energy " + electron_long + " " + (i+1);
		fEne[i] = MakeH1<TH1I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder);
		// This adds lines and circles to the above Histogram (eases up alignment) //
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
	  }


	  fEnr = std::vector<TH1I*> (mNumIon);
	  for (i=0; i<mNumIon; i++)
	  {
		hname = "En_" + ion_short + (i+1) + basename;
		htitle = "Energy " + ion_long + " " + (i+1);
		fEnr[i] = MakeH1<TH1I> (hname, htitle, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, folder);
		// This adds lines and circles to the above Histogram (eases up alignment)
		hname = "Mask_" + hname;
		htitle = "Energy " + ion_long + (i+1);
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
	
	
	  if(mNumElec > 0)	// Added to prevent mMomElec[0].Enabled() to be called if mNumElec = 0. A.F. 31.05.11
	  {

		
		fPxPz_e = std::vector<TH2I*> (mNumElec);
		for (i=0; i<mNumElec; i++)
		{
		  hname = "PxPz_" + electron_short + (i+1) + basename;
		  htitle = "X momentum vs. longitudinal momentum " + electron_long + " " + (i+1);
		  fPxPz_e[i] = MakeH2<TH2I>(hname, htitle, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, 2*electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, folder, "P_z [a.u.]", "P_x [a.u.]");
		}

	    // This adds lines and circles to the above Histogram (eases up alignment)
		  hname = "Mask_" + hname;
		  htitle = electron_long + " X momentum vs. longitudinal momentum ";
		  fMaskPxPz = MakePicture(hname, htitle, folder, 1, 1); ///< has to be defined in .h as TGo4Picture*
		  ClearPicture(fMaskPxPz);
		  AddHistToPicture(fPxPz_e[0], fMaskPxPz, 0, 0);
		  AddCircleToPicture(0, 0, 0.125, fMaskPxPz);
		  AddCircleToPicture(0, 0, 0.25, fMaskPxPz);
		  AddCircleToPicture(0, 0, 0.375, fMaskPxPz);
		  AddCircleToPicture(0, 0, 0.5, fMaskPxPz);
		  AddCircleToPicture(0, 0, 0.625, fMaskPxPz);
		  AddCircleToPicture(0, 0, 0.75, fMaskPxPz);
		  AddCircleToPicture(0, 0, 0.875, fMaskPxPz);
		  AddCircleToPicture(0, 0, 1, fMaskPxPz);
		  AddCircleToPicture(0, 0, 1.125, fMaskPxPz);
		  AddCircleToPicture(0, 0, 1.25, fMaskPxPz);
		  AddCircleToPicture(0, 0, 1.375, fMaskPxPz);
		  AddCircleToPicture(0, 0, 1.5, fMaskPxPz);
		  AddTF1LineToPicture(0, -1.5, 0, 1.5, fMaskPxPz);
		  AddTF1LineToPicture(-1.5, 0, 1.5, 0, fMaskPxPz);
		  AddTF1LineToPicture(-2, 0.5, 2, -0.5, fMaskPxPz);
		  AddTF1LineToPicture(-2, -0.5, 2, 0.5, fMaskPxPz);
		  AddTF1LineToPicture(-2, 1, 2, -1, fMaskPxPz);
		  AddTF1LineToPicture(-2, -1, 2, 1, fMaskPxPz);
		  AddTF1LineToPicture(-2, 1.5, 2, -1.5, fMaskPxPz);
		  AddTF1LineToPicture(-2, -1.5, 2, 1.5, fMaskPxPz);
		  AddTF1LineToPicture(-2, 2, 2, -2, fMaskPxPz);
		  AddTF1LineToPicture(-2, -2, 2, 2, fMaskPxPz);
	    // End of MakePicture environment
	  }
	
// 	if(mNumIon = 2)	// Added to prevent mMomElec[0].Enabled() to be called if mNumElec = 0. A.F. 31.05.11
// 	{
// 	  hname = "En_" + ion_short + "_1_vs_En_" + ion_short + "_2" + basename;  //only for 2-atomic molecules of the same kind
// 	  htitle = "Energy " + ion_long + " 1 vs. Energy " + ion_long + " 2";  //only for 2-atomic molecules of the same kind
// 	  fEnr1_Enr2 = MakeH2<TH2I> (hname, htitle, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, folder, "Er [eV]", "Er [eV]");
// 	}	



	  if(mNumElec > 0)
	  {
	
		fPyPz_e = std::vector<TH2I*> (mNumElec);
		for (i=0; i<mNumElec; i++)
		{
		  hname = "PyPz_" + electron_short + (i+1) + basename;
		  htitle = "Y momentum vs. longitudinal momentum " + electron_long + " " + (i+1);
		  fPyPz_e[i] = MakeH2<TH2I>(hname, htitle, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, 2*electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, folder, "P_z [a.u.]", "P_y [a.u.]");
		}

		  // This adds lines and circles to the above Histogram (eases up alignment)
		  hname = "Mask_" + hname;
		  htitle = electron_long + " Y momentum vs. longitudinal momentum ";
		  fMaskPyPz = MakePicture(hname, htitle, folder, 1, 1); ///< has to be defined in .h as TGo4Picture*
		  ClearPicture(fMaskPyPz);
		  AddHistToPicture(fPyPz_e[0], fMaskPyPz, 0, 0);
		  AddCircleToPicture(0, 0, 0.125, fMaskPyPz);
		  AddCircleToPicture(0, 0, 0.25, fMaskPyPz);
		  AddCircleToPicture(0, 0, 0.375, fMaskPyPz);
		  AddCircleToPicture(0, 0, 0.5, fMaskPyPz);
		  AddCircleToPicture(0, 0, 0.625, fMaskPyPz);
		  AddCircleToPicture(0, 0, 0.75, fMaskPyPz);
		  AddCircleToPicture(0, 0, 0.875, fMaskPyPz);
		  AddCircleToPicture(0, 0, 1, fMaskPyPz);
		  AddCircleToPicture(0, 0, 1.125, fMaskPyPz);
		  AddCircleToPicture(0, 0, 1.25, fMaskPyPz);
		  AddCircleToPicture(0, 0, 1.375, fMaskPyPz);
		  AddCircleToPicture(0, 0, 1.5, fMaskPyPz);
		  AddTF1LineToPicture(0, -1.5, 0, 1.5, fMaskPyPz);
		  AddTF1LineToPicture(-1.5, 0, 1.5, 0, fMaskPyPz);
		  AddTF1LineToPicture(-2, 0.5, 2, -0.5, fMaskPyPz);
		  AddTF1LineToPicture(-2, -0.5, 2, 0.5, fMaskPyPz);
		  AddTF1LineToPicture(-2, 1, 2, -1, fMaskPyPz);
		  AddTF1LineToPicture(-2, -1, 2, 1, fMaskPyPz);
		  AddTF1LineToPicture(-2, 1.5, 2, -1.5, fMaskPyPz);
		  AddTF1LineToPicture(-2, -1.5, 2, 1.5, fMaskPyPz);
		  AddTF1LineToPicture(-2, 2, 2, -2, fMaskPyPz);
		  AddTF1LineToPicture(-2, -2, 2, 2, fMaskPyPz);
		  // End of MakePicture environment
	

		fPxPy_e = std::vector<TH2I*> (mNumElec);
		for (i=0; i<mNumElec; i++)
		{
		  hname = "PxPy_" + electron_short + (i+1) + basename;
		  htitle = "X momentum vs. Y momentum " + electron_long + " " + (i+1);
		  fPxPy_e[i] = MakeH2<TH2I>(hname, htitle, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, 2*electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, folder, "P_x [a.u.]", "P_y [a.u.]");
		}

		fPrPz_e = std::vector<TH2I*> (mNumElec);
		for (i=0; i<mNumElec; i++)
		{
		  hname = "PrPz_" + electron_short + (i+1) + basename;
		  htitle = "Transverse (radial) momentum vs. longitudinal momentum " + electron_long + " " + (i+1);
		  fPrPz_e[i] = MakeH2<TH2I>(hname, htitle, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, 2*electron_hist_pr_bins, 0, electron_hist_pr_max, folder, "P_z [a.u.]", "P_r [a.u.]");
		}

		fSinCorrPrPz_e = std::vector<TH2D*> (mNumElec);
		for (i=0; i<mNumElec; i++)
		{
		  hname = "SinCorrPrPz_" + electron_short + (i+1) + basename;
		  htitle = "Sin-corrected Transverse (radial) momentum vs. longitudinal momentum " + electron_long + " " + (i+1);
		  fSinCorrPrPz_e[i] = MakeH2<TH2D>(hname, htitle, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, 2*electron_hist_pr_bins, 0, electron_hist_pr_max, folder, "P_z [a.u.]", "P_r [a.u.]");
		}

		  // This adds lines and circles to the above Histogram (eases up alignment)
		  hname = "Mask_" + hname;
		  htitle = electron_long + " sin-corrected Transverse (radial) momentum vs. longitudinal momentum ";
		  fMaskSinCorrPrPz = MakePicture(hname, htitle, folder, 1, 1); ///< has to be defined in .h as TGo4Picture*
		  ClearPicture(fMaskSinCorrPrPz);
		  AddHistToPicture(fSinCorrPrPz_e[0], fMaskSinCorrPrPz, 0, 0);
		  AddArcToPicture(0, 0, 0.125, 0, 180, fMaskSinCorrPrPz);
		  AddArcToPicture(0, 0, 0.25, 0, 180, fMaskSinCorrPrPz);
		  AddArcToPicture(0, 0, 0.375, 0, 180, fMaskSinCorrPrPz);
		  AddArcToPicture(0, 0, 0.5, 0, 180, fMaskSinCorrPrPz);
		  AddArcToPicture(0, 0, 0.625, 0, 180, fMaskSinCorrPrPz);
		  AddArcToPicture(0, 0, 0.75, 0, 180, fMaskSinCorrPrPz);
		  AddArcToPicture(0, 0, 0.875, 0, 180, fMaskSinCorrPrPz);
		  AddArcToPicture(0, 0, 1, 0, 180, fMaskSinCorrPrPz);
		  AddArcToPicture(0, 0, 1.125, 0, 180, fMaskSinCorrPrPz);
		  AddArcToPicture(0, 0, 1.25, 0, 180, fMaskSinCorrPrPz);
		  AddArcToPicture(0, 0, 1.375,  0, 180,fMaskSinCorrPrPz);
		  AddArcToPicture(0, 0, 1.5, 0, 180, fMaskSinCorrPrPz);
		  AddTF1LineToPicture(0, 0, 0, 1.5, fMaskSinCorrPrPz);
		  // End of MakePicture environment
	  }


	  fPxPz_i = std::vector<TH2I*> (mNumIon);
	  for (i=0; i<mNumIon; i++)
	  {
	    hname = "PxPz_" + ion_short + (i+1) + basename;
	    htitle = "X momentum vs. longitudinal momentum " + ion_long + " " + (i+1);
	    fPxPz_i[i] = MakeH2<TH2I>(hname, htitle, ion_hist_pz_bins, ion_hist_pz_min, ion_hist_pz_max, 2*ion_hist_pr_bins, -ion_hist_pr_max, ion_hist_pr_max, folder, "P_z [a.u.]", "P_x [a.u.]");
	  }

	  fPyPz_i = std::vector<TH2I*> (mNumIon);
	  for (i=0; i<mNumIon; i++)
	  {
	    hname = "PyPz_" + ion_short + (i+1) + basename;
	    htitle = "Y momentum vs. longitudinal momentum " + ion_long + " " + (i+1);
	    fPyPz_i[i] = MakeH2<TH2I>(hname, htitle, ion_hist_pz_bins, ion_hist_pz_min, ion_hist_pz_max, 2*ion_hist_pr_bins, -ion_hist_pr_max, ion_hist_pr_max, folder, "P_z [a.u.]", "P_y [a.u.]");
	  }

	  fPxPy_i = std::vector<TH2I*> (mNumIon);
	  for (i=0; i<mNumIon; i++)
	  {
	    hname = "PxPy_" + ion_short + (i+1) + basename;
	    htitle = "X momentum vs. Y momentum " + ion_long + " " + (i+1);
	    fPxPy_i[i] = MakeH2<TH2I>(hname, htitle, ion_hist_pr_bins, -ion_hist_pr_max, ion_hist_pr_max, 2*ion_hist_pr_bins, -ion_hist_pr_max, ion_hist_pr_max, folder, "P_x [a.u.]", "P_y [a.u.]");
	  }

	  fPrPz_i = std::vector<TH2I*> (mNumIon);
	  for (i=0; i<mNumIon; i++)
	  {
	    hname = "PrPz_" + ion_short + (i+1) + basename;
	    htitle = "Transverse (radial) momentum vs. longitudinal momentum " + ion_long + " " + (i+1);
	    fPrPz_i[i] = MakeH2<TH2I>(hname, htitle, ion_hist_pz_bins, ion_hist_pz_min, ion_hist_pz_max, 2*ion_hist_pr_bins, 0, ion_hist_pr_max, folder, "P_z [a.u.]", "P_r [a.u.]");
	  }

	  fSinCorrPrPz_i = std::vector<TH2D*> (mNumIon);
	  for (i=0; i<mNumIon; i++)
	  {
	    hname = "SinCorrPrPz_" + ion_short + (i+1) + basename;
	    htitle = "Sin-corrected Transverse (radial) momentum vs. longitudinal momentum " + ion_long + " " + (i+1);
	    fSinCorrPrPz_i[i] = MakeH2<TH2D>(hname, htitle, ion_hist_pz_bins, ion_hist_pz_min, ion_hist_pz_max, 2*ion_hist_pr_bins, 0, ion_hist_pr_max, folder, "P_z [a.u.]", "P_r [a.u.]");
	  }


	  if(mNumElec > 0)	// Added to prevent mMomElec[0].Enabled() to be called if mNumElec = 0. A.F. 31.05.11
	  {
	
		fTheta_e = std::vector<TH1D*> (mNumElec);
		for (i=0; i<mNumElec; i++)
		{
		  hname = "Theta_" + electron_short + (i+1) + basename;
		  htitle = "Angular distribution Pr/Pz " + electron_long + " " + (i+1);
		  fTheta_e[i] = MakeH1<TH1D>(hname, htitle, electron_hist_angle_bins, 0, 180, folder, "Theta [Deg]", "counts");
		}
	
// 		fThetaSin_e = std::vector<TH1D*> (mNumElec);
// 		for (i=0; i<mNumElec; i++)
// 		{
// 		  hname = "ThetaSin_" + electron_short + (i+1) + basename;
// 		  htitle = "sin-corrected Angular distribution Pr/Pz " + electron_long + " " + (i+1);
// 		  fThetaSin_e[i] = MakeH1<TH1D>(hname, htitle, electron_hist_angle_bins, 0, 180, folder, "Theta [Deg]", "counts");
// 		}
		
		fThetaCos_e = std::vector<TH1D*> (mNumElec);
		for (i=0; i<mNumElec; i++)
		{
		  hname = "ThetaCos_" + electron_short + (i+1) + basename;
		  htitle = "Cosinus of Angular distribution Pr/Pz " + electron_long + " " + (i+1);
		  fThetaCos_e[i] = MakeH1<TH1D>(hname, htitle, electron_hist_angle_bins, -1, 1, folder, "Cos(Theta)", "counts");
		}
			
// 		fThetaSinOdial_e = std::vector<TH1D*> (mNumElec);
// 		for (i=0; i<mNumElec; i++)
// 		{
// 		  hname = "ThetaSinOdial_" + electron_short + (i+1) + basename;
// 		  htitle = "sin-corrected Angular distribution Pr/Pz " + electron_long + " " + (i+1);
// 		  fThetaSinOdial_e[i] = MakeSinusoidalH1<TH1D>(hname, htitle, electron_hist_angle_bins, 0, 180, folder, "Theta [Deg]", "counts");
// 		}
	
		fThetaCosEn_e = std::vector<TH2D*> (mNumElec);
		for (i=0; i<mNumElec; i++)
		{
		  hname = "ThetaCosEn_" + electron_short + (i+1) + basename;
		  htitle = "Energy vs. Theta cosine corrected " + electron_long + " " + (i+1);
		  fThetaCosEn_e[i] = MakeH2<TH2D>(hname, htitle, electron_hist_angle_bins, -1, 1, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "Cos(Theta)", "En [eV]");
		}
		
		fPhi_e = std::vector<TH1D*> (mNumElec);
		for (i=0; i<mNumElec; i++)
		{
		  hname = "Phi_" + electron_short + (i+1) + basename;
		  htitle = "Phi " + electron_long + " " + (i+1);
		  fPhi_e[i] = MakeH1<TH1D>(hname, htitle, electron_hist_angle_bins, 0, 360, folder, "Phi [Deg]");
		}

		fPhiEn_e = std::vector<TH2D*> (mNumElec);
		for (i=0; i<mNumElec; i++)
		{
		  hname = "PhiEn_" + electron_short + (i+1) + basename;
		  htitle = "Energy vs. Phi " + electron_long + " " + (i+1);
		  fPhiEn_e[i] = MakeH2<TH2D>(hname, htitle, electron_hist_angle_bins, 0, 360, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "Phi [Deg]", "En [eV]");
		}

		fPhiThetaCos_e = std::vector<TH2D*> (mNumElec);
		for (i=0; i<mNumElec; i++)
		{
		  hname = "PhiThetaCos_" + electron_short + (i+1) + basename;
		  htitle = "Phi vs. Theta cosine corrected" + electron_long + " " + (i+1);
		  fPhiThetaCos_e[i] = MakeH2<TH2D>(hname, htitle, electron_hist_angle_bins, -1, 1, electron_hist_angle_bins, 0, 360, folder, "Cos(Theta)", "Phi [Deg]");
		}

// 		fPhiThetaOdial_e = std::vector<TH2D*> (mNumElec);
// 		for (i=0; i<mNumElec; i++)
// 		{
// 		  hname = "PhiThetaOdial_" + electron_short + (i+1) + basename;
// 		  htitle = "Phi vs. Theta with sinosoidal correction " + electron_long + " " + (i+1);
// 		  fPhiThetaOdial_e[i] = MakeSphericalH2<TH2D>(hname, htitle, electron_hist_angle_bins, 0, 180, electron_hist_angle_bins, 0, 360, folder, "Theta [Deg]", "Phi [Deg]");
// 		}

	  }


	  fTheta_i = std::vector<TH1D*> (mNumIon);
	  for (i=0; i<mNumIon; i++)
	  {
	    hname = "Theta_" + ion_short + (i+1) + basename;
	    htitle = "Angular distribution Pr/Pz " + ion_long + " " + (i+1);
	    fTheta_i[i] = MakeH1<TH1D>(hname, htitle, ion_hist_angle_bins, 0, 180, folder, "Theta [Deg]", "counts");
	  }

// 	  fThetaSin_i = std::vector<TH1D*> (mNumIon);
// 	  for (i=0; i<mNumIon; i++)
// 	  {
// 	    hname = "ThetaSin_" + ion_short + (i+1) + basename;
// 	    htitle = "sin-corrected Angular distribution Pr/Pz " + ion_long + " " + (i+1);
// 	    fThetaSin_i[i] = MakeH1<TH1D>(hname, htitle, ion_hist_angle_bins, 0, 180, folder, "Theta [Deg]", "counts");
// 	  }
	
	  fThetaCos_i = std::vector<TH1D*> (mNumIon);
	  for (i=0; i<mNumIon; i++)
	  {
	    hname = "ThetaCos_" + ion_short + (i+1) + basename;
	    htitle = "Cosine corrected Angular distribution Pr/Pz " + ion_long + " " + (i+1);
	    fThetaCos_i[i] = MakeH1<TH1D>(hname, htitle, ion_hist_angle_bins, -1, 1, folder, "Cos(Theta)", "counts");
	  }
		
// 	  fThetaSinOdial_i = std::vector<TH1D*> (mNumIon);
// 	  for (i=0; i<mNumIon; i++)
// 	  {
// 	    hname = "ThetaSinOdial_" + ion_short + (i+1) + basename;
// 	    htitle = "sin-corrected Angular distribution Pr/Pz " + ion_long + " " + (i+1);
// 	    fThetaSinOdial_i[i] = MakeSinusoidalH1<TH1D>(hname, htitle, ion_hist_angle_bins, 0, 180, folder, "Theta [Deg]", "counts");
// 	  }

	  fThetaCosEn_i = std::vector<TH2D*> (mNumIon);
	  for (i=0; i<mNumIon; i++)
	  {
	    hname = "ThetaCosEn_" + ion_short + (i+1) + basename;
	    htitle = "Energy vs. Theta cosine corrected " + ion_long + " " + (i+1);
	    fThetaCosEn_i[i] = MakeH2<TH2D>(hname, htitle, ion_hist_angle_bins, -1, 1, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, folder, "Cos(Theta)", "En [eV]");
	  }
	
	  fPhi_i = std::vector<TH1D*> (mNumIon);
	  for (i=0; i<mNumIon; i++)
	  {
	    hname = "Phi_" + ion_short + (i+1) + basename;
	    htitle = "Phi " + ion_long + " " + (i+1);
	    fPhi_i[i] = MakeH1<TH1D>(hname, htitle, ion_hist_angle_bins, 0, 360, folder, "Phi [Deg]");
	  }
	
	  fPhiEn_i = std::vector<TH2D*> (mNumIon);
	  for (i=0; i<mNumIon; i++)
	  {
	    hname = "PhiEn_" + ion_short + (i+1) + basename;
	    htitle = "Energy vs. Phi " + ion_long + " " + (i+1);
	    fPhiEn_i[i] = MakeH2<TH2D>(hname, htitle, ion_hist_angle_bins, 0, 360, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, folder, "Phi [Deg]", "En [eV]");
	  }
	
	  fPhiThetaCos_i = std::vector<TH2D*> (mNumIon);
	  for (i=0; i<mNumIon; i++)
	  {
	    hname = "PhiThetaCos_" + ion_short + (i+1) + basename;
	    htitle = "Phi vs. Theta cosine corrected " + ion_long + " " + (i+1);
	    fPhiThetaCos_i[i] = MakeH2<TH2D>(hname, htitle, ion_hist_angle_bins, -1, 1, ion_hist_angle_bins, 0, 360, folder, "Cos(Theta)", "Phi [Deg]");
	  }

// 	  fPhiThetaOdial_i = std::vector<TH2D*> (mNumIon);
// 	  for (i=0; i<mNumIon; i++)
// 	  {
// 	    hname = "PhiThetaOdial_" + ion_short + (i+1) + basename;
// 	    htitle = "Phi vs. Theta with sinosoidal correction" + ion_long + " " + (i+1);
// 	    fPhiThetaOdial_i[i] = MakeSphericalH2<TH2D>(hname, htitle, ion_hist_angle_bins, 0, 180, ion_hist_angle_bins, 0, 360, folder, "Theta [Deg]", "Phi [Deg]");
// 	  }

	  hname = "En_check_" + ion_short + basename;
	  htitle = "Energy_check_" + ion_long;
	  fEn_check_i = MakeH1<TH1I>(hname, htitle, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, folder, "Energy [ev]", "check");

	  hname = "Pz_check_" + ion_short + basename;
	  htitle = "Longitudinal_momentum_check_" + ion_long;
	  fPz_check_i = MakeH1<TH1I>(hname, htitle, ion_hist_pz_bins, ion_hist_pz_min, ion_hist_pz_max, folder, "pz [au]", "check");

	  
	  if(mNumElec > 0)	// Added to prevent mMomElec[0].Enabled() to be called if mNumElec = 0. A.F. 31.05.11
	  {

		fPx_e = std::vector<TH1I*> (mNumElec);	
		for (i=0; i<mNumElec; i++)
		{
		  hname = "Px_" + electron_short + (i+1) + basename;
		  htitle = "X momentum " + electron_long + " " + (i+1);
		  fPx_e[i] = MakeH1<TH1I>(hname, htitle, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, folder, "Px [a.u.]", "counts");
		}

		fPy_e = std::vector<TH1I*> (mNumElec);
		for (i=0; i<mNumElec; i++)
		{
		  hname = "Py_" + electron_short + (i+1) + basename;
		  htitle = "Y momentum " + electron_long + " " + (i+1);
		  fPy_e[i] = MakeH1<TH1I>(hname, htitle, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, folder, "Py [a.u.]", "counts");
		}

		fPz_e = std::vector<TH1I*> (mNumElec);
		for (i=0; i<mNumElec; i++)
		{
		  hname = "Pz_" + electron_short + (i+1) + basename;
		  htitle = "Longitudinal Momentum " + electron_long + " " + (i+1);
		  fPz_e[i] = MakeH1<TH1I>(hname, htitle, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, folder, "Pz [a.u.]", "counts");
		}
		
		fPtot_e = std::vector<TH1I*> (mNumElec);
		for (i=0; i<mNumElec; i++)
		{
		  hname = "Ptot_" + electron_short + (i+1) + basename;
		  htitle = "Total Momentum " + electron_long + " " + (i+1);
		  fPtot_e[i] = MakeH1<TH1I>(hname, htitle, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, folder, "Ptot [a.u.]", "counts");
		}
		
	        hname = "En_check_" + electron_short + basename;
		htitle = "Energy_check " + electron_long;
		fEn_check_e = MakeH1<TH1I>(hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "Energy [ev]", "check");
		
	  }


	  fPx_i = std::vector<TH1I*> (mNumIon);
	  fPy_i = std::vector<TH1I*> (mNumIon);
	  fPz_i = std::vector<TH1I*> (mNumIon);
	  fPtot_i = std::vector<TH1I*> (mNumIon);


	  for(i=0; i<mNumIon; i++)
	  {
	    hname = "Px_" + ion_short + (i+1) + basename;
	    htitle = "X momentum " + ion_long + " " + (i+1);
	    fPx_i[i] = MakeH1<TH1I>(hname, htitle, ion_hist_pr_bins, -ion_hist_pr_max, ion_hist_pr_max, folder, "Px [a.u.]", "counts");
	
	    hname = "Py_" + ion_short + (i+1) + basename;
	    htitle = "Y momentum " + ion_long + " " + (i+1);
	    fPy_i[i] = MakeH1<TH1I>(hname, htitle, ion_hist_pr_bins, -ion_hist_pr_max, ion_hist_pr_max, folder, "Py [a.u.]", "counts");
	
	    hname = "Pz_" + ion_short + (i+1) + basename;
	    htitle = "Z momentum " + ion_long + " " + (i+1);
	    fPz_i[i] = MakeH1<TH1I>(hname, htitle, ion_hist_pz_bins, ion_hist_pz_min, ion_hist_pz_max, folder, "Pz [a.u.]", "counts");
	
	    hname = "Ptot_" + ion_short + (i+1) + basename;
	    htitle = "Total momentum " + ion_long + " " + (i+1);
	    fPtot_i[i] = MakeH1<TH1I>(hname, htitle, ion_hist_pz_bins, ion_hist_pz_min, ion_hist_pz_max, folder, "Ptot [a.u.]", "counts");
	  }






	//coincidence histograms

	folder = basefolder + "/Coincidence/Delay";
	basename = "_fin";
	cout << "**** TRemiFinishProc: Folder set to /Fin/Coincidence/Delay" << endl;	    
	    
	if(mNumElec > 1)
	{
	  hname = "Etot_elec_vs_delay" + basename;
	  htitle = "Energy " + electron_long + "1 plus Energy " + electron_long + "2 vs optical delay";
	  fEne_tot_delay = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "delay [bits]", "Ee1 + Ee2 [eV]");
	}	  
	  

	folder = basefolder + "/Coincidence/Energy_Momentum";
	basename = "_fin";
	cout << "**** TRemiFinishProc: Folder set to /Fin/Coincidence/Energy_Momentum" << endl;
	
	if(mNumElec > 0)		// Added to treat case: mNumElec = 0. Sperl & A.F. 01.06.11
	{
	  
	  fPzi_Pze = std::vector<TH2I*> (mNumElec);
	  for (i=0; i<mNumElec; i++)
	  {
	    hname = "Pz_" + ion_short + "1_vs_Pz_" + electron_short + (i+1) + basename;
	    htitle = "longitudinal momentum of " + ion_long + " vs " + "long. mom. of " + electron_long + (i+1);
	    fPzi_Pze[i] = MakeH2<TH2I> (hname, htitle, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, ion_hist_pz_bins, ion_hist_pz_min, ion_hist_pz_max, folder, "Pz_e [a.u.]", "Pz_i [a.u.]");
	  }
	
	  fPxi_Pxe = std::vector<TH2I*> (mNumElec);
	  for (i=0; i<mNumElec; i++)
	  {
	    hname = "Px_" + ion_short + "1_vs_Px_" + electron_short + (i+1) + basename;
	    htitle = "X momentum of " + ion_long + " vs " + "X mom. of " + electron_long + (i+1);
	    fPxi_Pxe[i] = MakeH2<TH2I> (hname, htitle, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, ion_hist_pr_bins, -ion_hist_pr_max, ion_hist_pr_max, folder, "Px_e [a.u.]", "Px_i [a.u.]");
	  }
	  
	  fPyi_Pye = std::vector<TH2I*> (mNumElec);
	  for (i=0; i<mNumElec; i++)
	  {	  
	    hname = "Py_" + ion_short + "1_vs_Py_" + electron_short + (i+1) + basename;
	    htitle = "Y momentum of " + ion_long + " vs " + "Y mom. of " + electron_long + (i+1);
	    fPyi_Pye[i] = MakeH2<TH2I> (hname, htitle, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, ion_hist_pr_bins, -ion_hist_pr_max, ion_hist_pr_max, folder, "Py_e [a.u.]", "Py_i [a.u.]");
	  }
	  
	  fPri_Pre = std::vector<TH2I*> (mNumElec);
	  for (i=0; i<mNumElec; i++)
	  {	  
	    hname = "Pr_" + ion_short + "1_vs_Pr_" + electron_short + (i+1) + basename;
	    htitle = "transverse momentum of " + ion_long + " vs " + "trans. mom. of " + electron_long + (i+1);
	    fPri_Pre[i] = MakeH2<TH2I> (hname, htitle, electron_hist_pr_bins, 0, electron_hist_pr_max, ion_hist_pr_bins, 0, ion_hist_pr_max, folder, "Pr_e [a.u.]", "Pr_i [a.u.]");
	  }
	  
	  if(mNumElec > 1)
	  {	  
	    hname = "Pz_" + electron_short + "1_vs_Pz_" + electron_short + "2" + basename;
	    htitle = "longitudinal momentum of " + electron_long + " 1 vs " + "long. mom. of " + electron_long + " 2";
	    fPze1_Pze2 = MakeH2<TH2I> (hname, htitle, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, folder, "Pz_e1 [a.u.]", "Pz_e2 [a.u.]");

	    hname = "Pr_" + electron_short + "1_vs_Pr_" + electron_short + "2" + basename;
	    htitle = "transversal momentum of " + electron_long + " 1 vs " + "trans. mom. of " + electron_long + " 2";
	    fPre1_Pre2 = MakeH2<TH2I> (hname, htitle, electron_hist_pr_bins, 0, electron_hist_pr_max, electron_hist_pr_bins, 0, electron_hist_pr_max, folder, "Pr_e1 [a.u.]", "Pr_e2 [a.u.]");

	    hname = "Etot_elec" + basename;
	    htitle = "Energy of " + electron_long + " 1 plus " + "energy of " + electron_long + " 2";
	    fEne_tot = MakeH1<TH1I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "En_e1 + En_e2 [eV]");
	    
	    hname = "En_" + electron_short + "1_vs_En_" + electron_short + "2" + basename;
	    htitle = "Energy of " + electron_long + " 1 vs " + "energy of " + electron_long + " 2";
	    fEne1_Ene2 = MakeH2<TH2I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "En_e1 [eV]", "En_e2 [eV]");
	  
	    hname = "Etot_elec_vs_En_" + electron_short + "1" + basename;
	    htitle = "Energy of " + electron_long + " 1 plus energy of " + electron_long + " 2 versus energy of " + electron_long + " 1";
	    fEne_tot_Ene1 = MakeH2<TH2I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "En_e1 + En_e2 [eV]", "En_e1 [eV]");

	    hname = "Etot_elec_vs_En_" + electron_short + "2" + basename;
	    htitle = "Energy of " + electron_long + " 1 plus energy of " + electron_long + " 2 versus energy of " + electron_long + " 2";
	    fEne_tot_Ene2 = MakeH2<TH2I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "En_e1 + En_e2 [eV]", "En_e2 [eV]");

	    hname = "ThetaCos_" + electron_short + "1_vs_ThetaCos_" + electron_short + "2" + basename;
	    htitle = "Cosine theta of " + electron_long + " 1 vs " + "cos theta of " + electron_long + " 2";
	    fThetaCos_e1_ThetaCos_e2 = MakeH2<TH2I> (hname, htitle, electron_hist_angle_bins, -1, 1, electron_hist_angle_bins, -1, 1, folder, "Cos(Theta)_e1", "Cos(Theta)_e2");

	    hname = "Phi_" + electron_short + "1_vs_Phi_" + electron_short + "2" + basename;
	    htitle = "Phi of " + electron_long + " 1 vs " + "phi of " + electron_long + " 2";
	    fPhi_e1_Phi_e2 = MakeH2<TH2I> (hname, htitle, electron_hist_angle_bins, 0, 360, electron_hist_angle_bins, 0, 360, folder, "Phi_e1 [Deg]", "Phi_e2 [Deg]");

	    hname = "Pz_" + ion_short + "1_+_Pz_" + electron_short + "1_+_Pz_" + electron_short + "2" + basename;
	    htitle = "Pz of " + ion_long + " 1 + Pz of " + electron_long + " 1 + Pz of " + electron_long + " 2";
	    fPzi_Pze1_Pze2_sum = MakeH1<TH1D> (hname, htitle, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, folder, "Pz_i1 + Pz_e1 + Pz_e2 [a.u.]");
	  }	  

	folder = basefolder + "/Coincidence/Reconstructed";
	basename = "_fin";
	cout << "**** TRemiFinishProc: Folder set to /Fin/Coincidence/Reconstructed" << endl;
	
	    hname = "Pz_" + electron_short + "1_vs_Pz_" + electron_short + "2_reconstr" + basename;
	    htitle = "longitudinal momentum of " + electron_long + " 1 vs " + "long. mom. of " + electron_long + " 2 reconstructed from Ion";
	    fPze1_Pze2_reconstr = MakeH2<TH2I> (hname, htitle, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, folder, "Pz_e1 [a.u.]", "Pz_e2 [a.u.]");

	    hname = "Pr_" + electron_short + "1_vs_Pr_" + electron_short + "2_reconstr" + basename;
	    htitle = "transversal momentum of " + electron_long + " 1 vs " + "trans. mom. of " + electron_long + " 2 reconstructed from Ion";
	    fPre1_Pre2_reconstr = MakeH2<TH2I> (hname, htitle, electron_hist_pr_bins, 0, electron_hist_pr_max, electron_hist_pr_bins, 0, electron_hist_pr_max, folder, "Pr_e1 [a.u.]", "Pr_e2 [a.u.]");
	  
	    hname = "ThetaCos_" + electron_short + "1_vs_ThetaCos_" + electron_short + "2_reconstr" + basename;
	    htitle = "Cosine theta of " + electron_long + " 1 vs " + "cos theta of " + electron_long + " 2 reconstructed from Ion";
	    fThetaCos_e1_ThetaCos_e2_reconstr = MakeH2<TH2I> (hname, htitle, electron_hist_angle_bins, -1, 1, electron_hist_angle_bins, -1, 1, folder, "Cos(Theta)_e1", "Cos(Theta)_e2");

	    hname = "Phi_" + electron_short + "1_vs_Phi_" + electron_short + "2_reconstr" + basename;
	    htitle = "Phi of " + electron_long + " 1 vs " + "phi of " + electron_long + " 2 reconstructed from Ion";
	    fPhi_e1_Phi_e2_reconstr = MakeH2<TH2I> (hname, htitle, electron_hist_angle_bins, 0, 360, electron_hist_angle_bins, 0, 360, folder, "Phi_e1 [Deg]", "Phi_e2 [Deg]");
	  

/*	  // This adds lines and circles to the above Histogram (eases up alignment)
	  hname = "Mask_" + hname;
	  htitle = "longitudinal momentum of " + ion_long + " vs " + "long. mom. of " + electron_long;
	  fMaskPzi_Pze = MakePicture(hname, htitle, folder, 1, 1); ///< has to be defined in .h as TGo4Picture*
	  ClearPicture(fMaskPzi_Pze);
	  AddHistToPicture(fPzi_Pze, fMaskPzi_Pze, 0, 0);
	  AddTF1LineToPicture(-2, 2, 2, -2, fMaskPzi_Pze);*/
	}
	// End of MakePicture environment




	  //only for 2-atomic homonuclear molecules
	  if (mNumElec > 0)
	  {

	  folder = basefolder + "/Molecules_Homonuclear/Delay";
	  basename = "_fin";
	  cout << "**** TRemiFinishProc: Folder set to /Fin/Molecules_Homonuclear/Delay" << endl;

// 	    	hname = "Angle_Molec_Elec_vs_delay" + basename;
// 	    	htitle = "Emission Angle of Electron vs optical delay";
//	    	fMolecElecAngle_delay = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, hist_angle_bins, 0, 180, folder, "delay [bits]", "Angle [deg]");

		hname = "Angle_Molec_Cos_vs_delay" + basename;
		htitle = "Optical Delay vs Emission Angle of Electron with cosine correction";
		fMolecElecAngleCos_delay = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, hist_angle_bins, -1, 1, folder, "delay [bits]", "Cos (Angle)");
	
		hname = "Etot_vs_delay" + basename;    //only for 2-atomic homonuclear molecules
		htitle = "Energy " + electron_long + " 2*_Energy" + ion_long + " vs_optical_delay"; 
		fEn_tot_delay = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "delay [bits]", "En_tot [eV]");

		hname = "Ediff_vs_delay" + basename;    //only for 2-atomic homonuclear molecules
		htitle = "Energy" + electron_long + "_-_2*_Energy_" + ion_long + "_vs_optical_delay"; 
		fEn_diff_delay = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, electron_hist_energy_bins, -electron_hist_energy_max, electron_hist_energy_max, folder, "delay [bits]", "delta_En [eV]");
	
	
	    
	  folder = basefolder + "/Molecules_Homonuclear/Energy_Momentum";
	  
		hname = "Etot" + basename;
		htitle = "Energy " + electron_long + " KER " + ion_long + " neutral atom";
		fEn_tot = MakeH1<TH1I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "KER [eV]");

/*		hname = "En_" + electron_short + "_En_" + ion_short + basename;
		htitle = "Energy" + electron_long + " Energy " + ion_long;
		fEeEr = MakeH1<TH1I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "KER [eV]");*/
		
		hname = "Ediff" + basename;
		htitle = "Energy " + electron_long + " - KER " + ion_long + " neutral atom";
		fEn_diff = MakeH1<TH1I> (hname, htitle, electron_hist_energy_bins, -electron_hist_energy_max, electron_hist_energy_max, folder, "delta_En [eV]");

		hname = "Ecorr" + basename;
		htitle = "Energy " + electron_long + " vs. KER " + ion_long + " neutral atom";
		fEn_corr = MakeH2<TH2I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, folder, "Ee [eV]", "KER [eV]");

		hname = "Etot_vs_KER_restframe" + basename;
		htitle = "KER vs Etot in restframe";
		fEn_tot_KER = MakeH2<TH2I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "E_tot [eV] restframe", "KER [eV] restframe");

		hname = "Etot_vs_En" + electron_short + "_restframe" + basename;
		htitle = "Etot vs Ene in restframe";
		fEn_tot_Ene = MakeH2<TH2I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "E_tot [eV] restframe", "Ee [eV]");
		
		hname = "Etot_vs_ThetaCos_" + ion_short + basename;
		htitle = "Energy " + electron_long + " KER " + ion_long + " neutral atom vs. Theta cosine corrected " + ion_long;
		fEn_tot_ThetaCos_i = MakeH2<TH2I> (hname, htitle, ion_hist_angle_bins, -1, 1, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "Cos(Angle)", "KER [eV]");

		hname = "Etot_vs_Phi_" + ion_short + basename;
		htitle = "Energy " + electron_long + " KER " + ion_long + " neutral atom vs. Phi " + ion_long;
		fEn_tot_Phi_i = MakeH2<TH2I> (hname, htitle, ion_hist_angle_bins, 0, 360, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "Angle[Deg]", "KER [eV]");

		hname = "Etot_vs_Pz_" + electron_short + basename;
		htitle = "Energy " + electron_long + " KER " + ion_long + " neutral atom vs. longitudinal momentum " + electron_long;
		fEn_tot_Pz_e = MakeH2<TH2I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, folder, "KER [eV]", "Pz[a.u.]");
		
//		hname = "Angle_Molec" + basename;
//		htitle = "Emission Angle of Electron";
//		fMolecElecAngle = MakeH1<TH1I> (hname, htitle, hist_angle_bins, 0, 180, folder, "Angle [deg]");

		hname = "Angle_Molec_Cos" + basename;
		htitle = "Emission Angle of Electron with cosine correction";
		fMolecElecAngleCos = MakeH1<TH1I> (hname, htitle, hist_angle_bins, -1, 1, folder, "Cos (Angle)");

// 	   	hname = "Etot_vs_Angle_Molec_" + basename;
// 	    	htitle = "Total Energy vs Emission Angle of Electron";
// 	    	fEn_tot_MolecElecAngle = MakeH2<TH2I> (hname, htitle, hist_angle_bins, 0, 180, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "Angle [deg]", "KER [eV]");

		hname = "Etot_vs_Angle_Molec_Cos" + basename;
		htitle = "Total Energy vs Emission Angle of Electron with cosine correction";
		fEn_tot_MolecElecAngleCos = MakeH2<TH2I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, hist_angle_bins, -1, 1, folder, "Etot [eV]", "Cos (Angle)");

// 	   	hname = "Ediff_vs_Angle_Molec" + basename;
// 	    	htitle = "Difference of Energy vs Emission Angle of Electron";
// 	    	fEn_diff_MolecElecAngle = MakeH2<TH2I> (hname, htitle, hist_angle_bins, 0, 180, electron_hist_energy_bins, -electron_hist_energy_max, electron_hist_energy_max, folder, "Angle [deg]", "KER [eV]");

		hname = "Ediff_vs_Angle_Molec_Cos" + basename;
		htitle = "Difference of Energy vs Emission Angle of Electron with cosine correction";
		fEn_diff_MolecElecAngleCos = MakeH2<TH2I> (hname, htitle, electron_hist_energy_bins, -electron_hist_energy_max, electron_hist_energy_max, hist_angle_bins, -1, 1, folder, "Ediff [eV]", "Cos (Angle)");

		hname = "En_e_vs_Angle_Molec_Cos" + basename;
		htitle = "Electron Energy vs Emission Angle of Electron with cosine correction";
		fEne_MolecElecAngleCos = MakeH2<TH2I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, hist_angle_bins, -1, 1, folder, "Ene [eV]", "Cos (Angle)");
  
		hname = "KER_vs_Angle_Molec_Cos" + basename;
		htitle = "KER vs Emission Angle of Electron with cosine correction";
		fKER_MolecElecAngleCos = MakeH2<TH2I> (hname, htitle, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, hist_angle_bins, -1, 1, folder, "KER [eV]", "Cos (Angle)");
	 


	  // Asymmetry spectra
	  folder = basefolder + "/Molecules_Homonuclear/Asymmetry";
	
		hname = "Asym_Pz_" + ion_short + basename;
		htitle = "Asymmetry_vs_longitudinal_" + ion_long + "_momentum_restframe";
		fAsymPzi = MakeH1<TH1D> (hname, htitle, ion_hist_pz_bins, ion_hist_pz_min, ion_hist_pz_max, folder, "Pz [a.u.]");

		hname = "Asym_Pz_" + electron_short + basename;
		htitle = "Asymmetry_vs_longitudinal_" + electron_long + "_momentum_restframe";
		fAsymPze = MakeH1<TH1D> (hname, htitle, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, folder, "Pz [a.u.]");
			
		hname = "Asym_Pz_" + ion_short + "_Pz_" + electron_short + basename;
		htitle = "Asymmetry_vs_longitudinal_" + ion_long + "_momentum_vs_longitudinal_" + electron_long + "_momentum";
		fAsymPzi_Pze = MakeH2<TH2D> (hname, htitle, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, ion_hist_pz_bins, ion_hist_pz_min, ion_hist_pz_max, folder, "Pz_e [a.u.]", "Pz_i [a.u.]");

		hname = "Asym_Pz_" + ion_short + "_vs_KER" + basename;
		htitle = "Asymmetry_vs_Pz_" + ion_long + " vs_KER";
		fAsymPzi_2Enr = MakeH2<TH2D> (hname, htitle, ion_hist_pz_bins, ion_hist_pz_min, ion_hist_pz_max, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, folder, "Pz_i [a.u.]", "KER [eV]");
		
		hname = "Asym_KER" + basename;
		htitle = "Asymmetry_vs_2_*_Enr";
		fAsym2Enr = MakeH1<TH1D> (hname, htitle, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, folder, "KER [eV]");

		hname = "Asym_En_" + electron_short + basename;
		htitle = "Asymmetry_vs_Ene";
		fAsymEne = MakeH1<TH1D> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "Ee [eV]");
		
		hname = "Asym_Etot" + basename;
		htitle = "Asymmetry_vs_total_energy";
		fAsymEntot = MakeH1<TH1D> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "En_tot [eV]");

		hname = "Asym_Ediff" + basename;
		htitle = "Asymmetry_vs_difference_energy";
		fAsymEndiff = MakeH1<TH1D> (hname, htitle, electron_hist_energy_bins, -electron_hist_energy_max, electron_hist_energy_max, folder, "En_diff [eV]");
		
		hname = "Asym_Ecorr" + basename;
		htitle = "Asymmetry_vs_Energy_" + electron_long + "_vs_KER";
		fAsymEncorr = MakeH2<TH2D> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, folder, "En_e [eV]", "KER [eV]");

		hname = "Asym_Etot_vs_KER" + basename;
		htitle = "Asymmetry_vs_Etot_vs_KER";
		fAsymEtot_KER = MakeH2<TH2D> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "Etot [eV]", "KER [eV]");

		hname = "Asym_Etot_vs_Ene" + basename;
		htitle = "Asymmetry_vs_Etot_vs_Ee";
		fAsymEtot_Ene = MakeH2<TH2D> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "Etot [eV]", "Ee [eV]");
		
		hname = "Asym_delay" + basename;
		htitle = "Asymmetry_vs_delay";
		fAsymdelay = MakeH1<TH1D> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, folder, "delay [bits]");

		hname = "Asym_Pz_" + ion_short + "_vs_delay" + basename;
		htitle = "Asymmetry_vs_longitudinal_" + ion_long + "_momentum" + " vs_optical_delay";
		fAsymPzi_delay = MakeH2<TH2D> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, ion_hist_pz_bins, ion_hist_pz_min, ion_hist_pz_max, folder, "delay [bits]", "Pz [a.u.]");

		hname = "Asym_KER_vs_delay" + basename;
		htitle = "Asymmetry_vs_KER_vs_optical_delay";
		fAsym2Enr_delay = MakeH2<TH2D> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, folder, "delay [bits]", "KER [eV]");
		
		hname = "Asym_Ene_vs_delay" + basename;
		htitle = "Asymmetry_vs_electron_Energy_vs_optical_delay";
		fAsymEne_delay = MakeH2<TH2D> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "delay [bits]", "En_e [eV]");

		hname = "Asym_Etot_vs_delay" + basename;
		htitle = "Asymmetry_vs_total_Energy_vs_optical_delay";
		fAsymEntot_delay = MakeH2<TH2D> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "delay [bits]", "En_tot [eV]");

		hname = "Asym_Ediff_vs_delay" + basename;
		htitle = "Asymmetry_vs_difference_Energy_vs_optical_delay";
		fAsymEndiff_delay = MakeH2<TH2D> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, electron_hist_energy_bins, -electron_hist_energy_max, electron_hist_energy_max, folder, "delay [bits]", "En_diff [eV]");
		
		hname = "Asym_MFPAD_PxPy_" + electron_short + basename;
		htitle = "Asymmetry_in_MFPAD_vs_Px_vs_Py_" + electron_long;
		fAsym_MFPAD_PxPy_e = MakeH2<TH2D> (hname, htitle, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, folder, "MFPAD_Px [a.u.]", "MFPAD_Py [a.u.]");

		hname = "Asym_MFPAD_PxPz_" + electron_short + basename;
		htitle = "Asymmetry_in_MFPAD_vs_Px_vs_Pz_" + electron_long;
		fAsym_MFPAD_PxPz_e = MakeH2<TH2D> (hname, htitle, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, folder, "MFPAD_Pz [a.u.]", "MFPAD_Px [a.u.]");

		hname = "Asym_MFPAD_PyPz_" + electron_short + basename;
		htitle = "Asymmetry_in_MFPAD_vs_Py_vs_Pz_" + electron_long;
		fAsym_MFPAD_PyPz_e = MakeH2<TH2D> (hname, htitle, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, folder, "MFPAD_Pz [a.u.]", "MFPAD_Py [a.u.]");

		
		
	  folder = basefolder + "/Molecules_Homonuclear/MFPAD";
	  
		hname = "MFPAD_Px_" + electron_short + "_1"+ basename;
		htitle = "MFPAD X momentum " + electron_long + " 1";
		fMFPAD_Px_e = MakeH1<TH1I>(hname, htitle, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, folder, "MFPAD Px [a.u.]", "counts");
	
		hname = "MFPAD_Py_" + electron_short + "_1"+ basename;
		htitle = "MFPAD Y momentum " + electron_long + " 1";
		fMFPAD_Py_e = MakeH1<TH1I>(hname, htitle, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, folder, "MFPAD Py [a.u.]", "counts");	
	
		hname = "MFPAD_PxPy_" + electron_short + "_1"+ basename;
		htitle = "MFPAD X momentum vs. Y momentum " + electron_long + " 1";
		fMFPAD_PxPy_e = MakeH2<TH2I>(hname, htitle, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, folder, "MFPAD P_x [a.u.]", "MFPAD P_y [a.u.]");

		hname = "MFPAD_PxPz_" + electron_short + "_1"+ basename;
		htitle = "MFPAD X momentum vs. Z momentum " + electron_long + " 1";
		fMFPAD_PxPz_e = MakeH2<TH2I>(hname, htitle, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, folder, "MFPAD P_z [a.u.]", "MFPAD P_x [a.u.]");
		  
		hname = "MFPAD_PyPz_" + electron_short + "_1"+ basename;
		htitle = "MFPAD Y momentum vs. Z momentum " + electron_long + " 1";
		fMFPAD_PyPz_e = MakeH2<TH2I>(hname, htitle, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, folder, "MFPAD P_z [a.u.]", "MFPAD P_y [a.u.]");

		hname = "MFPAD_Px_" + electron_short + "_1_delay"+ basename;
		htitle = "MFPAD X momentum " + electron_long + " 1 vs. delay";
		fMFPAD_Pxe_delay = MakeH2<TH2I>(hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, folder, "delay [bits]", "MFPAD P_x [a.u.]");

		hname = "MFPAD_Py_" + electron_short + "_1_delay"+ basename;
		htitle = "MFPAD Y momentum " + electron_long + " 1 vs. delay";
		fMFPAD_Pye_delay = MakeH2<TH2I>(hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, folder, "delay [bits]", "MFPAD P_y [a.u.]");

		hname = "MFPAD_Phi_" + electron_short + "_1" + basename;
		htitle = "MFPAD Phi " + electron_long + " 1";
		fMFPAD_Phi_e = MakeH1<TH1I>(hname, htitle, electron_hist_angle_bins, 0, 360, folder, "MFPAD Phi [Deg]");
		
		hname = "MFPAD_PhiThetaCos_" + electron_short + "_1" + basename;
		htitle = "MFPAD Phi vs. Theta cosine corrected " + electron_long + " 1";
		fMFPAD_PhiThetaCos_e = MakeH2<TH2I>(hname, htitle, electron_hist_angle_bins, -1, 1, electron_hist_angle_bins, 0, 360, folder, "Cos(Theta)", "MFPAD Phi [Deg]");

		hname = "MFPAD_Px_" + ion_short + "_1"+ basename;
		htitle = "MFPAD X momentum " + ion_long + " 1";
		fMFPAD_Px_i = MakeH1<TH1I>(hname, htitle, ion_hist_pr_bins, 0, ion_hist_pr_max, folder, "MFPAD Px [a.u.]", "counts");

// 		hname = "MFPAD_Py_" + ion_short + "_1"+ basename;
// 		htitle = "MFPAD y-Momentum " + ion_long + " 1";
// 		fMFPAD_Py_i = MakeH1<TH1I>(hname, htitle, ion_hist_pr_bins, -ion_hist_pr_max, ion_hist_pr_max, folder, "MFPAD Py [a.u.]", "counts");

		hname = "MFPAD_PxPz_" + ion_short + "_1"+ basename;
		htitle = "MFPAD X momentum vs. Z momentum " + ion_long + " 1";
		fMFPAD_PxPz_i = MakeH2<TH2I>(hname, htitle, ion_hist_pz_bins, ion_hist_pz_min, ion_hist_pz_max, ion_hist_pr_bins, 0, ion_hist_pr_max, folder, "MFPAD P_z [a.u.]", "MFPAD P_x [a.u.]");

// 		hname = "MFPAD_PyPz_" + ion_short + "_1"+ basename;
// 		htitle = "MFPAD y momentum vs. Z momentum " + ion_long + " 1";
// 		fMFPAD_PyPz_i = MakeH2<TH2I>(hname, htitle, ion_hist_pz_bins, ion_hist_pz_min, ion_hist_pz_max, ion_hist_pr_bins, 0, ion_hist_pr_max, folder, "MFPAD P_z [a.u.]", "MFPAD P_y [a.u.]");

		hname = "Total_MFPAD_PxPy_" + electron_short + "_1"+ basename;
		htitle = "Total MFPAD X momentum vs. Y momentum " + electron_long + " 1";
		fMFPAD_Total_PxPy_e = MakeH2<TH2I>(hname, htitle, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, folder, "Total MFPAD P_x [a.u.]", "Total MFPAD P_y [a.u.]");

		hname = "Total_MFPAD_PxPz_" + electron_short + "_1"+ basename;
		htitle = "Total MFPAD X momentum vs. Z momentum " + electron_long + " 1";
		fMFPAD_Total_PxPz_e = MakeH2<TH2I>(hname, htitle, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, folder, "Total MFPAD P_z [a.u.]", "Total MFPAD P_x [a.u.]");
		  
		hname = "Total_MFPAD_PyPz_" + electron_short + "_1"+ basename;
		htitle = "Total MFPAD Y momentum vs. Z momentum " + electron_long + " 1";
		fMFPAD_Total_PyPz_e = MakeH2<TH2I>(hname, htitle, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, electron_hist_pr_bins, -electron_hist_pr_max, electron_hist_pr_max, folder, "Total MFPAD P_z [a.u.]", "Total MFPAD P_y [a.u.]");

		hname = "Total_MFPAD_PxPz_turnphi_" + electron_short + "_1"+ basename;
		htitle = "Total MFPAD turn phi (e) X momentum vs. Z momentum " + electron_long + " 1";
		fMFPAD_Total_PxPz_e_turnphi_e = MakeH2<TH2I>(hname, htitle, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, electron_hist_pr_bins, 0, electron_hist_pr_max, folder, "Total MFPAD P_z [a.u.]", "Total MFPAD P_x [a.u.]");

		hname = "Total_MFPAD_sincorr_PxPz_turnphi_" + electron_short + "_1"+ basename;
		htitle = "Total MFPAD turn phi (e) sinus corrected X momentum vs. Z momentum " + electron_long + " 1";
		fMFPAD_Total_PxPz_e_turnphi_e_sincorr = MakeH2<TH2I>(hname, htitle, electron_hist_pz_bins, electron_hist_pz_min, electron_hist_pz_max, electron_hist_pr_bins, 0, electron_hist_pr_max, folder, "Total MFPAD P_z [a.u.]", "Total MFPAD P_x [a.u.]");
	

	  }
	  
	  


	  if(mNumIon == 2)
	  {
	    folder = basefolder + "/Molecules_Homonuclear/Coulomb_Explosion";

	    hname = "En_" + ion_short + "_1_vs_En_" + ion_short + "_2" + basename;
	    htitle = "Energy " + ion_long + " 1 vs. Energy " + ion_long + " 2";
	    fEnr1_Enr2 = MakeH2<TH2I> (hname, htitle, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, folder, "Er 1 [eV]", "Er 2 [eV]");
	    
	    if (mNumElec > 0)
	    {
	      hname = "KER_" + ion_short + "_vs_En_" + electron_short + "_1" + basename;
	      htitle = "Sum energy " + ion_long + " 1 and 2 vs. Energy " + electron_long + " 1";
	      fEcorr_Coulomb = MakeH2<TH2I> (hname, htitle, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "Ee [eV]", "KER [eV]");
	    }

	    hname = "KER_" + ion_short + "_vs_delay" + basename;
	    htitle = "Energy " + ion_long + " 1 + Energy " + ion_long + " 2 vs optical delay";
	    fSumEnr_delay = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, folder, "delay [bits]", "KER [eV]");

	    hname = "KER_diff_vs_delay" + basename;
	    htitle = "Energy " + ion_long + " 1 - Energy " + ion_long + " 2 vs optical delay";
	    fDiffEnr_delay = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, folder, "delay [bits]", "Er1 - Er2 [eV]");

	    if (mNumElec > 0)
	    {
	      hname = "KER_" + ion_short + "_En_" + electron_short + "_1_vs_delay" + basename;
	      htitle = "Energy " + ion_long + " 1 + Energy " + ion_long + " 2 + Energy " + electron_long + " 1 vs optical delay";
	      fSumEnr_Ene_delay = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, electron_hist_energy_bins, electron_hist_energy_min, ion_hist_energy_max + electron_hist_energy_max, folder, "delay [bits]", "KER + Ee [eV]");
	    }
	  
	  }	
	  
	  
	
	  cout << "**** TRemiFinishProc: Created Histograms" << endl;

	
	
	
	
	
	
	
	// ---------------------- //
	// Creation of conditions //
	// ---------------------- //

	// Create any conditions here. Please not that you have to define them in the .h file!

	folder = basefolder;

	Double_t x_min = -electron_hist_pr_max ;
	Double_t x_max = electron_hist_pr_max ;
	Double_t y_min = -electron_hist_pr_max ;
	Double_t y_max = electron_hist_pr_max ;
	Double_t z_min = electron_hist_pz_min ;
	Double_t z_max = electron_hist_pz_max ;
	TString cname, ctitle;


	hname = "Cts_vs_delay" + basename;
	fconCts_delay = MakeWinCon("c_cts_vs_delay_fin", "Cts vs. delay", fin_hist_raw_adc_min, fin_hist_raw_adc_max, hname, folder);
	
	cname = "Cts vs delay " + basename;
	hname = "Cts_vs_delay" + basename;
	fconAr_Delay_fin = MakeWinConArray(cname, mNumConDelayFin, hname, basefolder);	

	fcon_Px_r = std::vector<TGo4WinCond*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  cname = "c_Px_" + ion_short + (i+1) + basename;
	  ctitle = "Condition X momentum " + ion_long + " " + (i+1);
	  hname = "Px_" + ion_short + (i+1) + basename;
	  fcon_Px_r[i]= MakeWinCon(cname, ctitle, -ion_hist_pr_max, ion_hist_pr_max, hname, folder);
	}
	
	fcon_Py_r = std::vector<TGo4WinCond*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  cname = "c_Py_" + ion_short + (i+1) + basename;
	  ctitle = "Condition Y momentum " + ion_long + " " + (i+1);
	  hname = "Py_" + ion_short + (i+1) + basename;
	  fcon_Py_r[i]= MakeWinCon(cname, ctitle, -ion_hist_pr_max, ion_hist_pr_max, hname, folder);
	}
	
	fcon_Pz_r = std::vector<TGo4WinCond*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  cname = "c_Pz_" + ion_short + (i+1) + basename;
	  ctitle = "Condition longitudinal momentum " + ion_long + " " + (i+1);
	  hname = "Pz_" + ion_short + (i+1) + basename;
	  fcon_Pz_r[i]= MakeWinCon(cname, ctitle, ion_hist_pz_min, ion_hist_pz_max, hname, folder);
	}

	fcon_En_r = std::vector<TGo4WinCond*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
	  cname = "c_En_" + ion_short + (i+1) + basename;
	  ctitle = "Condition Energy_" + ion_long + " " + (i+1);
	  hname = "En_" + ion_short + (i+1) + basename;
	  fcon_En_r[i]= MakeWinCon(cname, ctitle, ion_hist_energy_min, ion_hist_energy_max, hname, folder);
	}


	hname = "ThetaCos_" + ion_short + "1" + basename;
	fconThetaCos_i = MakeWinCon("c_ThetaCos_i_fin", "Theta of 1. ion", -1, 1, hname, folder);

	if(mNumElec > 0)
	{

	  fcon_Px_e = std::vector<TGo4WinCond*> (mNumElec);
	  fcon_Py_e = std::vector<TGo4WinCond*> (mNumElec);
	  fcon_Pz_e = std::vector<TGo4WinCond*> (mNumElec);
	  fcon_En_e = std::vector<TGo4WinCond*> (mNumElec);
//	  fconAr_DelayEn_e = std::vector<TGo4CondArray*> (mNumElec);

	  hname = "Etot" + basename;  //only for 2-atomic homonuclear molecules
	  fconEn_tot = MakeWinCon("c_En_tot_fin", "En_e_2*_En_i", electron_hist_energy_min, electron_hist_energy_max, hname, folder);

	  hname = "Ediff" + basename;  //only for 2-atomic homonuclear molecules
	  fconEn_diff = MakeWinCon("c_En_diff_fin", "En_e_-_2*_En_i", -electron_hist_energy_max, electron_hist_energy_max, hname, folder);

	  ctitle = "Polygon condition for "; ctitle = ctitle +  "Energy of i1 and neutral atom vs. Energy of electron";
	  Double_t xvalues[5] = {electron_hist_energy_min, electron_hist_energy_min, electron_hist_energy_max, electron_hist_energy_max, electron_hist_energy_min};
	  Double_t yvalues[5] = {ion_hist_energy_min, ion_hist_energy_max, ion_hist_energy_max, ion_hist_energy_min, ion_hist_energy_min};
	  hname = "Ecorr" + basename;  //only for 2-atomic homonuclear molecules
	  fconEne_2Enr = MakePolyCon("Poly_En_e_vs_2_En_i_fin", ctitle, 5, xvalues, yvalues, hname, basefolder);

	  Double_t xmvalues[5] = {electron_hist_energy_min, electron_hist_energy_min, electron_hist_energy_max, electron_hist_energy_max, electron_hist_energy_min};
	  Double_t ymvalues[5] = {-1, 1, 1, -1, -1};
	  hname = "En_e_vs_Angle_Molec_Cos" + basename;  //only for 2-atomic homonuclear molecules
	  fconEne_MolecElecAngleCos = MakePolyCon("Poly_En_e_vs_MolecAngle_fin", "Polygon condition for Energy of e1 vs Emission Angle of Electron with cosine correction", 5, xmvalues, ymvalues, hname, basefolder);	  
	  
	  hname = "Angle_Molec_Cos" + basename;  //only for 2-atomic homonuclear molecules
	  fconMolecElecAngleCos = MakeWinCon("c_Emission Angle of Electron Cos", "Emission Angle of Electron with cosine correction", -1, 1, hname, folder);

	  cname = "c_PxMFPAD_" + electron_short + (i+1) + basename;
	  ctitle = "Condition x-momentum MFPAD" + electron_long + " " + (i+1);	 
	  hname = "MFPAD_Px_" + electron_short + "_1"+ basename;
	  fconMFPAD_Px_e = MakeWinCon(cname, ctitle, x_min, x_max, hname, folder);

	  
	  for (i=0; i<mNumElec; i++)
	  {
		cname = "c_Px_" + electron_short + (i+1) + basename;
		ctitle = "Condition x-momentum " + electron_long + " " + (i+1);
		hname = "Px_" + electron_short + (i+1) + basename;
		fcon_Px_e[i] = MakeWinCon(cname, ctitle, x_min, x_max, hname, folder);

		cname = "c_Py_" + electron_short + (i+1) + basename;
		ctitle = "Condition y-momentum " + electron_long + " " + (i+1);
		hname = "Py_" + electron_short + (i+1) + basename;
		fcon_Py_e[i] = MakeWinCon(cname, ctitle, y_min, y_max, hname, folder);

		cname = "c_Pz_" + electron_short + (i+1) + basename;
		ctitle = "Condition longitudinal momentum " + electron_long + " " + (i+1);
		hname = "Pz_" + electron_short + (i+1) + basename;
		fcon_Pz_e[i] = MakeWinCon(cname, ctitle, z_min, z_max, hname, folder);

		cname = "c_En_" + electron_short + (i+1) + basename;
		ctitle = "Condition Energy_" + electron_long + " " + (i+1);
		hname = "En_" + electron_short + (i+1) + basename;
		fcon_En_e[i] = MakeWinCon(cname, ctitle, electron_hist_energy_min, electron_hist_energy_max, hname, folder);

/*		cname = "c_DelayEn_" + electron_short + (i+1);
		ctitle = "Condition Delay " + electron_long + (i+1) + " vs_optical_delay";
		hname = "En_" + electron_short + (i+1) + "_vs_delay" + basename;
		fconAr_DelayEn_e[i] = MakeWinConArray(cname, mNumConDelayEn_e, hname, folder);*/
	  }
	}

	cout << "**** TRemiFinishProc: Created Conditions" << endl;

	
	
	
	//-------------------------//
	// Create momentum objects //
	//-------------------------//

	mMomIon = std::vector<TRemiPxyz> (mNumIon);
	for (i=0; i<mNumIon; i++)
		mMomIon[i] = TRemiPxyz (kTRUE);
	
	if(mNumElec > 0)	// Added to prevent mMomElec[0].Enabled() to be called if mNumElec = 0. A.F. 31.05.11
	{
	  mMomElec = std::vector<TRemiPxyz> (mNumElec);
	  for (i=0; i<mNumElec; i++)
		mMomElec[i] = TRemiPxyz (kTRUE);
	}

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

//		Versuch Tof Elec in Fin step
//		mTofElec = std::vector<Double_t> (mNumElec);
	
	if (fInput->IsValid())
	{
		Int_t i;
		
		//-----------------//
		// Get input event //
		//-----------------//
		
		
//		Versuch Tof Elec in Fin step		
//		if (mNumElec>0)
//		{
//			fMomElec->GetTime(mTofElec);
//		}		
		
		
		// electrons
		if(mNumElec > 0)	// Added to prevent mMomElec[0].Enabled() to be called if mNumElec = 0. A.F. 31.05.11
		{
		  for(i=0; i<mNumElec; i++)
		  {
			mMomElec[i].SetXYZ (fInput->fiPxe[i], fInput->fiPye[i], fInput->fiPze[i]);
			mMomElec[i].SetEnabled (fInput->fiFlage); // fiFlage[i] didn't change anything TODO: fiFlage oder fiFlage[i]


//		Versuch Tof Elec in Fin step
//			mTofElec[i] = fInput->fiTe[i];
//			fMomElec->SetInput(mTofElec, mPosElec);
//			fMomElec->GetTime(mTofElec);			
		  }
		}

		// ions
		for(i=0; i<mNumIon; i++)
		{
			mMomIon[i].SetXYZ(fInput->fiPxr[i], fInput->fiPyr[i], fInput->fiPzr[i]); // before: mMomIon[i].SetXYZ(fInput->fiPxr[0], fInput->fiPyr[0], fInput->fiPzr[0]); changed by sperl and A.F. 07.06.11, otherwise histograms for ion 1 and 2 are the same.
			mMomIon[i].SetEnabled(fInput->fiFlagr[i]);
		}
		
		// molecules 2-atomic
		if(mNumElec > 0)
		{		
		  mMomMolec = TRemiPxyz (mMomIon[0].X() + 0.5*mMomElec[0].X(), mMomIon[0].Y() + 0.5*mMomElec[0].Y(), mMomIon[0].Z() + 0.5*mMomElec[0].Z(), kTRUE);
		}

		// doubly charged ions, second electron reconstructed
		if(mNumElec > 0)
		{		
		  mMomElec2reconstr = TRemiPxyz (-1*(mMomIon[0].X() + mMomElec[0].X()), -1*(mMomIon[0].Y() + mMomElec[0].Y()), -1*(mMomIon[0].Z() + mMomElec[0].Z()), kTRUE);
		}
		
		
		//-----------------//
		// fin condition flags //
		//-----------------//



		Bool_t flag_Delay_fin = kFALSE;
		for (i=0; i<mNumConDelayFin; i++)    
		  flag_Delay_fin += fconAr_Delay_fin->At(i)->Test(fInput->Delay);



//		    // Now you have all particles' momenta as 3 dimensional vector objects. And you can do with them whatever you like...
		if(mNumElec > 0)
		{
//		  Bool_t flag_DelayEn_e = kFALSE;
//		  Int_t j;
//		  for (i=0; i<mNumElec; i++)
//		      for (j=0; j<mNumConDelayEn_e; j++)    
//			      flag_DelayEn_e += fconAr_DelayEn_e[0]->At(j)->Test(fInput->Delay);

		  if( fconCts_delay->Test(fInput->Delay) * flag_Delay_fin * fcon_En_r[0]->Test(mMomIon[0].Energy(fParaFinish->Ion_mass)) * fconThetaCos_i->Test(TMath::Cos(mMomIon[0].Theta()*3.141592654/180)) * fcon_Px_e[0]->Test(mMomElec[0].X()) * fconMFPAD_Px_e->Test(TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X() + TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y()) * fcon_Py_e[0]->Test(mMomElec[0].Y()) * fcon_Pz_e[0]->Test(mMomElec[0].Z()) * fcon_Px_r[0]->Test(mMomIon[0].X())* fcon_Py_r[0]->Test(mMomIon[0].Y()) * fcon_Pz_r[0]->Test(mMomIon[0].Z()) * fcon_En_e[0]->Test(mMomElec[0].Energy()) * fconEn_tot->Test(mMomElec[0].Energy() + 2 * mMomIon[0].Energy(fParaFinish->Ion_mass)) * fconEn_diff->Test(mMomElec[0].Energy() - 2 * mMomIon[0].Energy(fParaFinish->Ion_mass)) * fconMolecElecAngleCos->Test(TMath::Cos(mMomMolec.Angle(mMomElec[0])*3.141592654/180)) * fconEne_2Enr->Test(mMomElec[0].Energy(), 2 * mMomIon[0].Energy(fParaFinish->Ion_mass)) * fconEne_MolecElecAngleCos->Test(mMomElec[0].Energy(), TMath::Cos(mMomMolec.Angle(mMomElec[0])*3.141592654/180))) //  * flag_DelayEn_e * 
		  { 

		//-----------------//
		// fill histograms //
		//-----------------//

		    // dependent on optical delay
		    
//		Versuch Tof Elec in Fin step
//		    for (i=0; i<mNumElec; i++)
//		      fTofe_delay[i]->Fill(fInput->Delay, fInput->fiTe[i]);
		    for (i=0; i<mNumElec; i++)
		      fEne_delay[i]->Fill(fInput->Delay, mMomElec[i].Energy());		    
		    for (i=0; i<mNumElec; i++)
		      fPze_delay[i]->Fill(fInput->Delay, mMomElec[i].Z());
		    for (i=0; i<mNumElec; i++)
		      fPre_delay[i]->Fill(fInput->Delay, mMomElec[i].Rho());
// 		    for (i=0; i<mNumElec; i++)
// 		      fTheta_e_delay[i]->Fill(fInput->Delay, mMomElec[i].Theta());
// 		    for (i=0; i<mNumElec; i++)
// 		      fThetaSin_e_delay[i]->Fill(fInput->Delay, mMomElec[i].Theta(), (1/(sin((mMomElec[i].Theta())*3.141592654/180))));
		    for (i=0; i<mNumElec; i++)
		      fThetaCos_e_delay[i]->Fill(fInput->Delay, TMath::Cos(mMomElec[i].Theta()*3.141592654/180));
// 		    for (i=0; i<mNumElec; i++)
// 		      fThetaSinOdial_e_delay[i]->Fill(mMomElec[i].Theta(), fInput->Delay);
		    for (i=0; i<mNumElec; i++)
		      fPhi_e_delay[i]->Fill(fInput->Delay, mMomElec[i].Phi());

		    // Energy and momentum spectra

		    for (i=0; i<mNumElec; i++)
		      fPxPz_e[i]->Fill(mMomElec[i].Z(), mMomElec[i].X());
		    for (i=0; i<mNumElec; i++)
		      fPyPz_e[i]->Fill(mMomElec[i].Z(), mMomElec[i].Y());
		    for (i=0; i<mNumElec; i++)
		      fPxPy_e[i]->Fill(mMomElec[i].X(), mMomElec[i].Y());
		    for (i=0; i<mNumElec; i++)
		      fPrPz_e[i]->Fill(mMomElec[i].Z(), mMomElec[i].Rho());
		    for (i=0; i<mNumElec; i++)
		      fSinCorrPrPz_e[i]->Fill(mMomElec[i].Z(), mMomElec[i].Rho(), (1/(mMomElec[i].Rho())));

		    for (i=0; i<mNumElec; i++)
		      fTheta_e[i]->Fill(mMomElec[i].Theta());
// 		    for (i=0; i<mNumElec; i++)
// 		      fThetaSin_e[i]->Fill(mMomElec[i].Theta(), (1/(TMath::Sin((mMomElec[i].Theta())*3.141592654/180))));
		    for (i=0; i<mNumElec; i++)
		      fThetaCos_e[i]->Fill(TMath::Cos((mMomElec[i].Theta())*3.141592654/180));
// 		    for (i=0; i<mNumElec; i++)
// 		      fThetaSinOdial_e[i]->Fill(mMomElec[i].Theta());
		    for (i=0; i<mNumElec; i++) 
		      fThetaCosEn_e[i]->Fill(TMath::Cos(mMomElec[i].Theta()*3.141592654/180), mMomElec[i].Energy());
		    for (i=0; i<mNumElec; i++) 
		      fPhi_e[i]->Fill(mMomElec[i].Phi());
		    for (i=0; i<mNumElec; i++) 
		      fPhiEn_e[i]->Fill(mMomElec[i].Phi(), mMomElec[i].Energy());
		    for (i=0; i<mNumElec; i++) 
		      fPhiThetaCos_e[i]->Fill(TMath::Cos(mMomElec[i].Theta()*3.141592654/180), mMomElec[i].Phi());
// 		    for (i=0; i<mNumElec; i++) 
// 		      fPhiThetaOdial_e[i]->Fill(mMomElec[i].Theta(), mMomElec[i].Phi());

		    for (i=0; i<mNumIon; i++)
		      fEnr_delay[i]->Fill(fInput->Delay, mMomIon[i].Energy(fParaFinish->Ion_mass));
		    for (i=0; i<mNumIon; i++)
		      fPzi_delay[i]->Fill(fInput->Delay, mMomIon[i].Z());

		    for (i=0; i<mNumIon; i++)
		      fPri_delay[i]->Fill(fInput->Delay, mMomIon[i].Rho());
// 		    for (i=0; i<mNumIon; i++)
// 		      fTheta_i_delay[i]->Fill(fInput->Delay, mMomIon[i].Theta());
// 		    for (i=0; i<mNumIon; i++)
// 		      fThetaSin_i_delay[i]->Fill(fInput->Delay, mMomIon[i].Theta(), (1/(sin((mMomIon[i].Theta())*3.141592654/180))));
 		    for (i=0; i<mNumIon; i++)
 		      fThetaCos_i_delay[i]->Fill(fInput->Delay, TMath::Cos(mMomIon[i].Theta()*3.141592654/180));
// 		    for (i=0; i<mNumIon; i++)
// 		      fThetaSinOdial_i_delay[i]->Fill(mMomIon[i].Theta(), fInput->Delay);
		    for (i=0; i<mNumIon; i++)
		      fPhi_i_delay[i]->Fill(fInput->Delay, mMomIon[i].Phi());

		    for (i=0; i<mNumIon; i++)
		      fPxPz_i[i]->Fill(mMomIon[i].Z(), mMomIon[i].X());
		    for (i=0; i<mNumIon; i++)
		      fPyPz_i[i]->Fill(mMomIon[i].Z(), mMomIon[i].Y());
		    for (i=0; i<mNumIon; i++)
		      fPxPy_i[i]->Fill(mMomIon[i].X(), mMomIon[i].Y());
		    for (i=0; i<mNumIon; i++)
		      fPrPz_i[i]->Fill(mMomIon[i].Z(), mMomIon[i].Rho());
		    for (i=0; i<mNumIon; i++)
		      fSinCorrPrPz_i[i]->Fill(mMomIon[i].Z(), mMomIon[i].Rho(), (1/(mMomIon[i].Rho())));

		    for (i=0; i<mNumIon; i++)
		      fTheta_i[i]->Fill(mMomIon[i].Theta());
// 		    for (i=0; i<mNumIon; i++)
// 		      fThetaSin_i[i]->Fill(mMomIon[i].Theta(), (1/(sin((mMomIon[i].Theta())*3.141592654/180))));
		    for (i=0; i<mNumIon; i++)
		      fThetaCos_i[i]->Fill(TMath::Cos(mMomIon[i].Theta()*3.141592654/180));
// 		    for (i=0; i<mNumIon; i++)
// 		      fThetaSinOdial_i[i]->Fill(mMomIon[i].Theta());
		    for (i=0; i<mNumIon; i++) 
		      fThetaCosEn_i[i]->Fill(TMath::Cos(mMomIon[i].Theta()*3.141592654/180), mMomIon[i].Energy(fParaFinish->Ion_mass));
		    for (i=0; i<mNumIon; i++) 
		      fPhi_i[i]->Fill(mMomIon[i].Phi());
		    for (i=0; i<mNumIon; i++) 
		      fPhiEn_i[i]->Fill(mMomIon[i].Phi(), mMomIon[i].Energy(fParaFinish->Ion_mass));
		    for (i=0; i<mNumIon; i++) 
		      fPhiThetaCos_i[i]->Fill(TMath::Cos(mMomIon[i].Theta()*3.141592654/180), mMomIon[i].Phi());
// 		    for (i=0; i<mNumIon; i++) 
// 		      fPhiThetaOdial_i[i]->Fill(mMomIon[i].Theta(), mMomIon[i].Phi());

		    fCts_delay->Fill(fInput->Delay);

		    
//		    fMolecElecAngle_delay->Fill(fInput->Delay, mMomMolec.Angle(mMomElec[0]));
		    fMolecElecAngleCos_delay->Fill(fInput->Delay, TMath::Cos(mMomMolec.Angle(mMomElec[0])*3.141592654/180));
//		    fEn_tot_MolecElecAngle->Fill(mMomMolec.Angle(mMomElec[0]), mMomElec[0].Energy() + 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5 * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5 * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5 * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5 * mMomElec[0].Z()))) / fParaFinish->Ion_mass);
		    fEn_tot_MolecElecAngleCos->Fill(mMomElec[0].Energy() + 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5 * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5 * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5 * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5 * mMomElec[0].Z()))) / fParaFinish->Ion_mass, TMath::Cos(mMomMolec.Angle(mMomElec[0])*3.141592654/180));
//		    fEn_diff_MolecElecAngle->Fill(mMomMolec.Angle(mMomElec[0]), mMomElec[0].Energy() - 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5 * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5 * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5 * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5 * mMomElec[0].Z()))) / fParaFinish->Ion_mass);
		    fEn_diff_MolecElecAngleCos->Fill(mMomElec[0].Energy() - 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5 * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5 * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5 * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5 * mMomElec[0].Z()))) / fParaFinish->Ion_mass, TMath::Cos(mMomMolec.Angle(mMomElec[0])*3.141592654/180));
		    fEne_MolecElecAngleCos->Fill(mMomElec[0].Energy(), TMath::Cos(mMomMolec.Angle(mMomElec[0])*3.141592654/180));  //only for 2-atomic molecules of the same kind
		    fKER_MolecElecAngleCos->Fill(27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5 * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5 * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5 * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5 * mMomElec[0].Z()))) / fParaFinish->Ion_mass, TMath::Cos(mMomMolec.Angle(mMomElec[0])*3.141592654/180));
		    fMolecElecAngleCos->Fill(TMath::Cos(mMomMolec.Angle(mMomElec[0])*3.141592654/180));  //only for 2-atomic molecules of the same kind
		
		    if(mNumElec > 1)
		    {
		      fEne_tot_delay->Fill(fInput->Delay, mMomElec[0].Energy() + mMomElec[1].Energy());
		    }  
		    fEn_tot->Fill(mMomElec[0].Energy() + 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5 * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5 * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5 * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5 * mMomElec[0].Z()))) / fParaFinish->Ion_mass);
		    fEn_diff->Fill(mMomElec[0].Energy() - 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5 * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5 * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5 * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5 * mMomElec[0].Z()))) / fParaFinish->Ion_mass);
		    fEn_corr->Fill(mMomElec[0].Energy(), 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5 * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5 * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5 * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5 * mMomElec[0].Z()))) / fParaFinish->Ion_mass);
		    if(mNumIon == 2)
		    {
		      fEnr1_Enr2->Fill(mMomIon[0].Energy(fParaFinish->Ion_mass), mMomIon[1].Energy(fParaFinish->Ion_mass));  //only for 2-atomic molecules of the same kind		
		      fEcorr_Coulomb->Fill(mMomElec[0].Energy(), mMomIon[0].Energy(fParaFinish->Ion_mass) + mMomIon[1].Energy(fParaFinish->Ion_mass));  //only for 2-atomic molecules of the same kind		
		      fSumEnr_delay->Fill(fInput->Delay, mMomIon[0].Energy(fParaFinish->Ion_mass) + mMomIon[1].Energy(fParaFinish->Ion_mass));  //only for 2-atomic molecules of the same kind		
		      fDiffEnr_delay->Fill(fInput->Delay, mMomIon[0].Energy(fParaFinish->Ion_mass) - mMomIon[1].Energy(fParaFinish->Ion_mass));  //only for 2-atomic molecules of the same kind		
		      fSumEnr_Ene_delay->Fill(fInput->Delay, mMomIon[0].Energy(fParaFinish->Ion_mass) + mMomIon[1].Energy(fParaFinish->Ion_mass) + mMomElec[0].Energy());  //only for 2-atomic molecules of the same kind		
		    }
		    
		    fEn_tot_ThetaCos_i->Fill(TMath::Cos(mMomIon[0].Theta()*3.141592654/180), mMomElec[0].Energy() + 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5 * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5 * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5 * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5 * mMomElec[0].Z()))) / fParaFinish->Ion_mass);
		    fEn_tot_Phi_i->Fill(mMomIon[0].Phi(), mMomElec[0].Energy() + 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5 * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5 * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5 * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5 * mMomElec[0].Z()))) / fParaFinish->Ion_mass);
		    fEn_tot_Pz_e->Fill(mMomElec[0].Energy() + 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5 * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5 * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5 * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5 * mMomElec[0].Z()))) / fParaFinish->Ion_mass, mMomElec[0].Z());
		    fEn_tot_delay->Fill(fInput->Delay, mMomElec[0].Energy() + 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5 * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5 * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5 * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5 * mMomElec[0].Z()))) / fParaFinish->Ion_mass);
		    fEn_diff_delay->Fill(fInput->Delay, mMomElec[0].Energy() - 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5 * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5 * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5 * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5 * mMomElec[0].Z()))) / fParaFinish->Ion_mass);
		  
		    for (i=0; i<mNumElec; i++)
		      fPx_e[i]->Fill(mMomElec[i].X());
		    for (i=0; i<mNumElec; i++)
		      fPy_e[i]->Fill(mMomElec[i].Y());
		    for (i=0; i<mNumElec; i++)
		      fPz_e[i]->Fill(mMomElec[i].Z());
		    for (i=0; i<mNumElec; i++)
		      fPtot_e[i]->Fill( TMath::Sqrt( (mMomElec[i].Z() * mMomElec[i].Z()) + (mMomElec[i].Rho() * mMomElec[i].Rho())) );
		    for (i=0; i<mNumElec; i++)
		      fEne[i]->Fill(mMomElec[i].Energy());
		    
		    fEn_check_i->Fill(mMomIon[0].Energy(fParaFinish->Ion_mass), ((mMomIon[0].Z() > 0) ? 1 : -1));
		    fEn_check_e->Fill(mMomElec[0].Energy(), ((mMomElec[0].Z() > 0) ? 1 : -1));
		    fPz_check_i->Fill(mMomIon[0].Z() + 0.5 * mMomElec[0].Z());
		    
		    for (i=0; i<mNumIon; i++)
		      fPx_i[i]->Fill(mMomIon[i].X());
		    for (i=0; i<mNumIon; i++)
		      fPy_i[i]->Fill(mMomIon[i].Y());
		    for (i=0; i<mNumIon; i++)
		      fPz_i[i]->Fill(mMomIon[i].Z());
		    for (i=0; i<mNumIon; i++)
		      fPtot_i[i]->Fill( TMath::Sqrt( (mMomIon[i].Z() * mMomIon[i].Z()) + (mMomIon[i].Rho() * mMomIon[i].Rho())) );
		    for (i=0; i<mNumIon; i++)
		      fEnr[i]->Fill(mMomIon[i].Energy(fParaFinish->Ion_mass));

		    for (i=0; i<mNumElec; i++)		      
		      fPzi_Pze[i]->Fill(mMomElec[i].Z(), mMomIon[0].Z());
		    for (i=0; i<mNumElec; i++)	
		      fPxi_Pxe[i]->Fill(mMomElec[i].X(), mMomIon[0].X());		   		    
		    for (i=0; i<mNumElec; i++)			    
		      fPyi_Pye[i]->Fill(mMomElec[i].Y(), mMomIon[0].Y());
		    for (i=0; i<mNumElec; i++)	
		      fPri_Pre[i]->Fill(mMomElec[i].Rho(), mMomIon[0].Rho());
		    if(mNumElec > 1)
		    {
		      fPze1_Pze2->Fill(mMomElec[0].Z(), mMomElec[1].Z());
		      fPre1_Pre2->Fill(mMomElec[0].Rho(), mMomElec[1].Rho());
		      fEne_tot->Fill(mMomElec[0].Energy() + mMomElec[1].Energy());		      
		      fEne1_Ene2->Fill(mMomElec[0].Energy(), mMomElec[1].Energy());
		      fEne_tot_Ene1->Fill(mMomElec[0].Energy() + mMomElec[1].Energy(), mMomElec[0].Energy());
		      fEne_tot_Ene2->Fill(mMomElec[0].Energy() + mMomElec[1].Energy(), mMomElec[1].Energy());
		      fThetaCos_e1_ThetaCos_e2->Fill(TMath::Cos(mMomElec[0].Theta()*3.141592654/180), TMath::Cos(mMomElec[1].Theta()*3.141592654/180));
		      fPhi_e1_Phi_e2->Fill(mMomElec[0].Phi(), mMomElec[1].Phi());
		      fPzi_Pze1_Pze2_sum->Fill(mMomIon[0].Z() + mMomElec[0].Z() + mMomElec[1].Z());
		    }


		      fPze1_Pze2_reconstr->Fill(mMomElec[0].Z(), mMomElec2reconstr.Z());
		      fPre1_Pre2_reconstr->Fill(mMomElec[0].Rho(), mMomElec2reconstr.Rho());
		      fThetaCos_e1_ThetaCos_e2_reconstr->Fill(TMath::Cos(mMomElec[0].Theta()*3.141592654/180), TMath::Cos(mMomElec2reconstr.Theta()*3.141592654/180));
		      fPhi_e1_Phi_e2_reconstr->Fill(mMomElec[0].Phi(), mMomElec2reconstr.Phi());


		    fEn_corr->Fill(mMomElec[0].Energy(), 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5 * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5 * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5 * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5 * mMomElec[0].Z()))) / fParaFinish->Ion_mass);
		    fEn_tot->Fill(mMomElec[0].Energy() + 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5 * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5 * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5 * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5 * mMomElec[0].Z()))) / fParaFinish->Ion_mass);
		    fEn_diff->Fill(mMomElec[0].Energy() - 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5 * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5 * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5 * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5 * mMomElec[0].Z()))) / fParaFinish->Ion_mass);
		    fEn_tot_KER->Fill(mMomElec[0].Energy() + 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5 * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5 * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5 * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5 * mMomElec[0].Z()))) / fParaFinish->Ion_mass, 27.2 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5 * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5 * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5 * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5 * mMomElec[0].Z()))) / fParaFinish->Ion_mass);
		    fEn_tot_Ene->Fill(mMomElec[0].Energy() + 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5 * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5 * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5 * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5 * mMomElec[0].Z()))) / fParaFinish->Ion_mass, mMomElec[0].Energy());

		    fAsymPzi->Fill(mMomIon[0].Z() + 0.5  * mMomElec[0].Z(), ((mMomMolec.Angle(mMomElec[0])) < 90) ? 1 : -1);
		    fAsymPze->Fill(mMomElec[0].Z(), ((mMomMolec.Angle(mMomElec[0])) < 90) ? 1 : -1);		    
		    fAsymPzi_Pze->Fill(mMomElec[0].Z(), mMomIon[0].Z() + 0.5 * mMomElec[0].Z(), ((mMomMolec.Angle(mMomElec[0])) < 90) ? 1 : -1);
		    fAsymPzi_2Enr->Fill(mMomIon[0].Z() + 0.5 * mMomElec[0].Z(), 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5  * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5  * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5  * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5  * mMomElec[0].Z()))) / fParaFinish->Ion_mass, ((mMomMolec.Angle(mMomElec[0])) < 90) ? 1 : -1);
		    fAsym2Enr->Fill( 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5  * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5  * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5  * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5  * mMomElec[0].Z()))) / fParaFinish->Ion_mass, ((mMomMolec.Angle(mMomElec[0])) < 90) ? 1 : -1);
		    fAsymEne->Fill(mMomElec[0].Energy(), ((mMomMolec.Angle(mMomElec[0])) < 90) ? 1 : -1);
		    fAsymEntot->Fill(mMomElec[0].Energy() + 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5  * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5  * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5  * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5  * mMomElec[0].Z()))) / fParaFinish->Ion_mass, ((mMomMolec.Angle(mMomElec[0])) < 90) ? 1 : -1);
		    fAsymEndiff->Fill(mMomElec[0].Energy() -  27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5  * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5  * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5  * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5  * mMomElec[0].Z()))) / fParaFinish->Ion_mass, ((mMomMolec.Angle(mMomElec[0])) < 90) ? 1 : -1);
		    fAsymEncorr->Fill(mMomElec[0].Energy(), 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5  * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5  * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5  * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5  * mMomElec[0].Z()))) / fParaFinish->Ion_mass, ((mMomMolec.Angle(mMomElec[0])) < 90) ? 1 : -1);
		    fAsymEtot_KER->Fill(mMomElec[0].Energy() + 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5  * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5  * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5  * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5  * mMomElec[0].Z()))) / fParaFinish->Ion_mass, 27.2 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5  * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5  * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5  * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5  * mMomElec[0].Z()))) / fParaFinish->Ion_mass, ((mMomMolec.Angle(mMomElec[0])) < 90) ? 1 : -1);
		    fAsymEtot_Ene->Fill(mMomElec[0].Energy() + 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5  * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5  * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5  * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5  * mMomElec[0].Z()))) / fParaFinish->Ion_mass, mMomElec[0].Energy(), ((mMomMolec.Angle(mMomElec[0])) < 90) ? 1 : -1);
		    fAsymdelay->Fill(fInput->Delay, ((mMomMolec.Angle(mMomElec[0])) < 90) ? 1 : -1);
		    fAsymPzi_delay->Fill(fInput->Delay, mMomIon[0].Z() + 0.5 * mMomElec[0].Z(), ((mMomMolec.Angle(mMomElec[0])) < 90) ? 1 : -1);
		    fAsym2Enr_delay->Fill(fInput->Delay, 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5  * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5  * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5  * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5  * mMomElec[0].Z()))) / fParaFinish->Ion_mass, ((mMomMolec.Angle(mMomElec[0])) < 90) ? 1 : -1);
		    //fAsymEtot_KER_restframe->Fill(mMomElec[0].Energy() + 27.2 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5  * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5  * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5  * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5  * mMomElec[0].Z()))) / mIonMass, 27.2 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5  * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5  * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5  * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5  * mMomElec[0].Z()))) / mIonMass, ((mMomMolec.Angle(mMomElec[0])) < 90) ? 1 : -1);
		    //fAsymEtot_Ene_restframe->Fill(mMomElec[0].Energy() + 27.2 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5  * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5  * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5  * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5  * mMomElec[0].Z()))) / mIonMass, mMomElec[0].Energy(), ((mMomMolec.Angle(mMomElec[0])) < 90) ? 1 : -1);
		    fAsymEne_delay->Fill(fInput->Delay, mMomElec[0].Energy(), ((mMomMolec.Angle(mMomElec[0])) < 90) ? 1 : -1);
		    fAsymEntot_delay->Fill(fInput->Delay, mMomElec[0].Energy() + 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5  * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5  * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5  * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5  * mMomElec[0].Z()))) / fParaFinish->Ion_mass, ((mMomMolec.Angle(mMomElec[0])) < 90) ? 1 : -1);
		    fAsymEndiff_delay->Fill(fInput->Delay, mMomElec[0].Energy() - 27.211 * (((mMomIon[0].X() + 0.5 * mMomElec[0].X()) * (mMomIon[0].X() + 0.5 * mMomElec[0].X())) + ((mMomIon[0].Y() + 0.5  * mMomElec[0].Y()) * (mMomIon[0].Y() + 0.5  * mMomElec[0].Y())) + ((mMomIon[0].Z() + 0.5  * mMomElec[0].Z()) * (mMomIon[0].Z() + 0.5  * mMomElec[0].Z()))) / fParaFinish->Ion_mass, ((mMomMolec.Angle(mMomElec[0])) < 90) ? 1 : -1);
		    fAsym_MFPAD_PxPy_e->Fill(TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X() + TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y(),  TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y() - TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X(), ((mMomMolec.Angle(mMomElec[0])) < 90) ? 1 : -1);
		    fAsym_MFPAD_PxPz_e->Fill(mMomElec[0].Z(), TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X() + TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y(), ((mMomMolec.Angle(mMomElec[0])) < 90) ? 1 : -1);
		    fAsym_MFPAD_PyPz_e->Fill(mMomElec[0].Z(), TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y() - TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X(), ((mMomMolec.Angle(mMomElec[0])) < 90) ? 1 : -1);
	    
		    fMFPAD_Px_e->Fill(TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X() + TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y());
		    fMFPAD_Py_e->Fill(TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y() - TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X());
		    fMFPAD_Px_i->Fill((TMath::Cos(mMomIon[0].Phi()*TMath::DegToRad())*mMomIon[0].X() + TMath::Sin(mMomIon[0].Phi()*TMath::DegToRad())*mMomIon[0].Y())/*, (1/mMomIon[0].Rho())*/);
//		    fMFPAD_Py_i->Fill(TMath::Cos(mMomIon[0].Phi()*TMath::DegToRad())*mMomIon[0].Y() - TMath::Sin(mMomIon[0].Phi()*TMath::DegToRad())*mMomIon[0].X());
		    fMFPAD_PxPy_e->Fill(TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X() + TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y(),  TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y() - TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X());		    
		    fMFPAD_PxPz_e->Fill(mMomElec[0].Z(), TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X() + TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y());		    
		    fMFPAD_PyPz_e->Fill(mMomElec[0].Z(), TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y() - TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X());		    
		    fMFPAD_PxPz_i->Fill(mMomIon[0].Z(), TMath::Cos(mMomIon[0].Phi()*TMath::DegToRad())*mMomIon[0].X() + TMath::Sin(mMomIon[0].Phi()*TMath::DegToRad())*mMomIon[0].Y()/*, (1/mMomIon[0].Rho())*/);
//		    fMFPAD_PyPz_i->Fill(mMomIon[0].Z(), TMath::Cos(mMomIon[0].Phi()*TMath::DegToRad())*mMomIon[0].Y() - TMath::Sin(mMomIon[0].Phi()*TMath::DegToRad())*mMomIon[0].X());		    
		    fMFPAD_Phi_e->Fill(mMomElec[0].Phi() + mElectronCorrAngle - mMomIon[0].Phi());
		    fMFPAD_PhiThetaCos_e->Fill(TMath::Cos(mMomElec[0].Theta()*3.141592654/180), mMomElec[0].Phi() + mElectronCorrAngle - mMomIon[0].Phi());		    
		    fMFPAD_Pxe_delay->Fill(fInput->Delay, TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X() + TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y());		    
		    fMFPAD_Pye_delay->Fill(fInput->Delay, TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y() - TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X());		    

		    fMFPAD_Total_PxPy_e->Fill((TMath::Cos(mMomIon[0].Theta() * TMath::DegToRad()) * TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad()) * mMomElec[0].X()) + (TMath::Cos(mMomIon[0].Theta() * TMath::DegToRad()) * TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad()) * mMomElec[0].Y()) - (TMath::Sin(mMomIon[0].Theta() * TMath::DegToRad()) * mMomElec[0].Z()), ((TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad()) * mMomElec[0].Y()) - (TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad()) * mMomElec[0].X())));
		    fMFPAD_Total_PxPz_e->Fill((TMath::Sin(mMomIon[0].Theta() * TMath::DegToRad()) * TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad()) * mMomElec[0].X()) + (TMath::Sin(mMomIon[0].Theta() * TMath::DegToRad()) * TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad()) * mMomElec[0].Y()) + (TMath::Cos(mMomIon[0].Theta() * TMath::DegToRad()) * mMomElec[0].Z()), (TMath::Cos(mMomIon[0].Theta() * TMath::DegToRad()) * TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad()) * mMomElec[0].X()) + (TMath::Cos(mMomIon[0].Theta() * TMath::DegToRad()) * TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad()) * mMomElec[0].Y()) - (TMath::Sin(mMomIon[0].Theta() * TMath::DegToRad()) * mMomElec[0].Z()));		    
		    fMFPAD_Total_PyPz_e->Fill((TMath::Sin(mMomIon[0].Theta() * TMath::DegToRad()) * TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad()) * mMomElec[0].X()) + (TMath::Sin(mMomIon[0].Theta() * TMath::DegToRad()) * TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad()) * mMomElec[0].Y()) + (TMath::Cos(mMomIon[0].Theta() * TMath::DegToRad()) * mMomElec[0].Z()), ((TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad()) * mMomElec[0].Y()) - (TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad()) * mMomElec[0].X())));		    
		    fMFPAD_Total_PxPz_e_turnphi_e->Fill(mMomElec[0].Z(), TMath::Cos((mMomElec[0].Phi() + mElectronCorrAngle - mMomIon[0].Phi()) * TMath::DegToRad()) * ((TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X() + TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y())) + TMath::Sin((mMomElec[0].Phi() + mElectronCorrAngle - mMomIon[0].Phi()) * TMath::DegToRad()) * ((TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y() - TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X())) );
		    fMFPAD_Total_PxPz_e_turnphi_e_sincorr->Fill(mMomElec[0].Z(), TMath::Cos((mMomElec[0].Phi() + mElectronCorrAngle - mMomIon[0].Phi()) * TMath::DegToRad()) * ((TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X() + TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y())) + TMath::Sin((mMomElec[0].Phi() + mElectronCorrAngle - mMomIon[0].Phi()) * TMath::DegToRad()) * ((TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y() - TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X())), (1/(sin((mMomElec[0].Theta())*TMath::DegToRad()))) );

//		//  Definition of 1st electron momenta in molecular frame MFPAD and total molecular frame TotalMFPAD  		    
//		    pxe'= (TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X() + TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y())
//		    pye'= (TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y() - TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X())
//		    pze'= mMomElec[0].Z()
//		    phi_e'= (mMomElec[0].Phi() + mElectronCorrAngle - mMomIon[0].Phi())
//		    
//		    pxe''= ((TMath::Cos(mMomIon[0].Theta()*TMath::DegToRad())) * (TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X() + TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y())) - ((TMath::Sin(mMomIon[0].Theta()*TMath::DegToRad())) * mMomElec[0].Z())
//		    Pye''= TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y() - TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X()
//		    Pze''= TMath::Sin(mMomIon[0].Theta()*TMath::DegToRad())*mMomElec[0].X() + TMath::Cos(mMomIon[0].Theta()*TMath::DegToRad())*mMomElec[0].Z()
//		    cos(phi)= TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())
//		    sin(phi)= TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())
//		    cos(theta)= TMath::Cos(mMomIon[0].Theta() * TMath::DegToRad())
//		    sin(theta)= TMath::Sin(mMomIon[0].Theta() * TMath::DegToRad())
//		    pxe= mMomElec[0].X()
//		    pye= mMomElec[0].Y()
//		    pze= mMomElec[0].Z()


		    if(mPxPyPz == true)
		    {
		      ofstream filestr;
		      filestr.open("Mom.txt", std::ios_base::app);

//		     // Px Py Pz of 1st electron in laboratory frame to txt file - please uncomment two of the three parts
//			double x_lab = TMath::Cos((mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X() + TMath::Sin((mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y();
//		      	double y_lab = TMath::Cos((mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y() - TMath::Sin((mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X();
//		      	filestr <<  x_lab << "\t" << y_lab << "\t" << mMomElec[0].Z() << endl;		      
		      
		     // Px Py Pz of 1st electron in molecular frame (MFPAD) to txt file - please uncomment two of the three parts
		      	double x_MFPAD = TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X() + TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y();
		      	double y_MFPAD = TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y() - TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X();
		      	filestr <<  x_MFPAD << "\t" << y_MFPAD << "\t" << mMomElec[0].Z() << endl;

//		     // Px Py Pz of 1st electron in "Total" molecular frame (Total MFPAD) to txt file - please uncomment two of the three parts
//			double x_TotalMFPAD = (TMath::Cos(mMomIon[0].Theta() * TMath::DegToRad()) * TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad()) * mMomElec[0].X()) + (TMath::Cos(mMomIon[0].Theta() * TMath::DegToRad()) * TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad()) * mMomElec[0].Y()) - (TMath::Sin(mMomIon[0].Theta() * TMath::DegToRad()) * mMomElec[0].Z());
//			double y_TotalMFPAD = (TMath::Sin(mMomIon[0].Theta() * TMath::DegToRad()) * TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad()) * mMomElec[0].X()) + (TMath::Sin(mMomIon[0].Theta() * TMath::DegToRad()) * TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad()) * mMomElec[0].Y()) + (TMath::Cos(mMomIon[0].Theta() * TMath::DegToRad()) * mMomElec[0].Z());
//			double z_TotalMFPAD = ((TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad()) * mMomElec[0].Y()) - (TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad()) * mMomElec[0].X()));
//			filestr <<  x_TotalMFPAD << "\t" << y_TotalMFPAD << "\t" << z_TotalMFPAD << endl;
		      
		      filestr.close();
		    }
		    
		    

		  }
		  poutevt->SetValid(kTRUE);       // events are not stored until kTRUE is set
		}
	
		else
		{
		  if( fconCts_delay->Test(fInput->Delay) * flag_Delay_fin * fcon_En_r[0]->Test(mMomIon[0].Energy(fParaFinish->Ion_mass)) * fconThetaCos_i->Test(TMath::Cos(mMomIon[0].Theta()*3.141592654/180)) * fcon_Px_r[0]->Test(mMomIon[0].X()) * fcon_Py_r[0]->Test(mMomIon[0].Y()) * fcon_Pz_r[0]->Test(mMomIon[0].Z()) )
		  { 
// 		    for (i=0; i<mNumIon; i++)
//		      fTofr_delay[i]->Fill(fInput->Delay, fInput->fiTe[i]);
		    for (i=0; i<mNumIon; i++)
		      fEnr_delay[i]->Fill(fInput->Delay, mMomIon[i].Energy(fParaFinish->Ion_mass));
		    for (i=0; i<mNumIon; i++)
		      fPzi_delay[i]->Fill(fInput->Delay, mMomIon[i].Z());
		    for (i=0; i<mNumIon; i++)
		      fPri_delay[i]->Fill(fInput->Delay, mMomIon[i].Rho());
// 		    for (i=0; i<mNumIon; i++)
// 		      fTheta_i_delay[i]->Fill(fInput->Delay, mMomIon[i].Theta());
// 		    for (i=0; i<mNumIon; i++)
// 		      fThetaSin_i_delay[i]->Fill(fInput->Delay, mMomIon[i].Theta(), (1/(sin((mMomIon[i].Theta())*3.141592654/180))));
 		    for (i=0; i<mNumIon; i++)
 		      fThetaCos_i_delay[i]->Fill(fInput->Delay, TMath::Cos(mMomIon[i].Theta()*3.141592654/180));
// 		    for (i=0; i<mNumIon; i++)
// 		      fThetaSinOdial_i_delay[i]->Fill(mMomIon[i].Theta(), fInput->Delay);
		    for (i=0; i<mNumIon; i++)
		      fPhi_i_delay[i]->Fill(fInput->Delay, mMomIon[i].Phi());

		    for (i=0; i<mNumIon; i++)
		      fPxPz_i[i]->Fill(mMomIon[i].Z(), mMomIon[i].X());
		    for (i=0; i<mNumIon; i++)
		      fPyPz_i[i]->Fill(mMomIon[i].Z(), mMomIon[i].Y());
		    for (i=0; i<mNumIon; i++)
		      fPxPy_i[i]->Fill(mMomIon[i].X(), mMomIon[i].Y());
		    for (i=0; i<mNumIon; i++)
		      fPrPz_i[i]->Fill(mMomIon[i].Z(), mMomIon[i].Rho());
		    for (i=0; i<mNumIon; i++)
		      fSinCorrPrPz_i[i]->Fill(mMomIon[i].Z(), mMomIon[i].Rho(), (1/(mMomIon[i].Rho())));

		    for (i=0; i<mNumIon; i++)
		      fTheta_i[i]->Fill(mMomIon[i].Theta());
// 		    for (i=0; i<mNumIon; i++)
// 		      fThetaSin_i[i]->Fill(mMomIon[i].Theta(), (1/(sin((mMomIon[i].Theta())*3.141592654/180))));
		    for (i=0; i<mNumIon; i++)
		      fThetaCos_i[i]->Fill(TMath::Cos(mMomIon[i].Theta()*3.141592654/180));
// 		    for (i=0; i<mNumIon; i++)
// 		      fThetaSinOdial_i[i]->Fill(mMomIon[i].Theta());
		    for (i=0; i<mNumIon; i++) 
		      fThetaCosEn_i[i]->Fill(TMath::Cos(mMomIon[i].Theta()*3.141592654/180), mMomIon[i].Energy(fParaFinish->Ion_mass));
		    for (i=0; i<mNumIon; i++) 
		      fPhi_i[i]->Fill(mMomIon[i].Phi());
		    for (i=0; i<mNumIon; i++) 
		      fPhiEn_i[i]->Fill(mMomIon[i].Phi(), mMomIon[i].Energy(fParaFinish->Ion_mass));
		    for (i=0; i<mNumIon; i++) 
		      fPhiThetaCos_i[i]->Fill(TMath::Cos(mMomIon[i].Theta()*3.141592654/180), mMomIon[i].Phi());
// 		    for (i=0; i<mNumIon; i++) 
// 		      fPhiThetaOdial_i[i]->Fill(mMomIon[i].Theta(), mMomIon[i].Phi());

		    fCts_delay->Fill(fInput->Delay);

		    for (i=0; i<mNumIon; i++)
		      fPx_i[i]->Fill(mMomIon[i].X());
		    for (i=0; i<mNumIon; i++)
		      fPy_i[i]->Fill(mMomIon[i].Y());
		    for (i=0; i<mNumIon; i++)
		      fPz_i[i]->Fill(mMomIon[i].Z());
		    for (i=0; i<mNumIon; i++)
		      fPtot_i[i]->Fill( TMath::Sqrt( (mMomIon[i].Z() * mMomIon[i].Z()) + (mMomIon[i].Rho() * mMomIon[i].Rho())) );
		    for (i=0; i<mNumIon; i++)
		      fEnr[i]->Fill(mMomIon[i].Energy(fParaFinish->Ion_mass));

		    fEn_check_i->Fill(mMomIon[0].Energy(fParaFinish->Ion_mass), ((mMomIon[0].Z() > 0) ? 1 : -1));
		    if(mNumIon == 2)
		    {
		      fEnr1_Enr2->Fill(mMomIon[0].Energy(fParaFinish->Ion_mass), mMomIon[1].Energy(fParaFinish->Ion_mass));  //only for 2-atomic molecules of the same kind		
		      fSumEnr_delay->Fill(fInput->Delay, mMomIon[0].Energy(fParaFinish->Ion_mass) + mMomIon[1].Energy(fParaFinish->Ion_mass));  //only for 2-atomic molecules of the same kind		
		      fDiffEnr_delay->Fill(fInput->Delay, mMomIon[0].Energy(fParaFinish->Ion_mass) - mMomIon[1].Energy(fParaFinish->Ion_mass));  //only for 2-atomic molecules of the same kind		
		    }
		    
/*		    if (mNumIon = 2)
		    {
		      fEnr1_Enr2->Fill(mMomIon[0].Energy(mIonMass), mMomIon[1].Energy(mIonMass));  //only for 2-atomic molecules of the same kind		
		    }*/
		    
		  }
		  poutevt->SetValid(kTRUE);       // events are not stored until kTRUE is set 
		}

	} //  if (fInput->IsValid())
    return valid;
} // Finish Processor

