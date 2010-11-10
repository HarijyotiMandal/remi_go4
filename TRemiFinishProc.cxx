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


//***********************************************************
/**
 * \brief Principal constructor, is used in TRemiFinishFact
 */
TRemiFinishProc::TRemiFinishProc(const char* name)
        :TGo4EventProcessor(name)
{
                Long_t i;
		TString hname, htitle, folder, fieldname, basename = "finish_" , basefolder = "Fin";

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
		
		
		
		
		cout << "**** TRemiFinishProc: Loaded configuration settings" << endl;


		//------------------------//
		// Creation of parameters //
		//------------------------//

		fParaFinish = MakeParam<TRemiFinishParameter> ("Par finish", "Finish");
		cout << "**** TRemiFinishProc: Created parameter object 'Par finish'" << endl;

		//------------------------//
		// Creation of Histograms //
		//------------------------//

		// create any histograms here. Please note that you have to define them in the .h file!


		// Diagrams dependent on optical delay
		folder = basefolder + "/delay";
		basename = "_fin";
		cout << "**** TRemiFinishProc: Folder set to /Fin/delay" << endl;
		

		fEne_delay = std::vector<TH2I*> (mNumElec);
		for (i=0; i<mNumElec; i++)
		  {
		    hname = "En_" + electron_short + (i+1) + "_vs_delay" + basename;
		    htitle = "Energy " + electron_long + (i+1) + " vs_optical_delay";
		    fEne_delay[i] = MakeH2<TH2I> (hname, htitle, fin_hist_raw_adc_bins, fin_hist_raw_adc_min, fin_hist_raw_adc_max, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "delay [bits]", "Ee [a.u.]");
		  }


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

		// Energy spectra
		folder = basefolder + "/energy";

		fEne = std::vector<TH1I*> (mNumElec);
		for (i=0; i<mNumElec; i++)
		  {
		    hname = "En_" + electron_short + (i+1) + basename;
		    htitle = "Energy " + electron_long + " " + (i+1);
		    fEne[i] = MakeH1<TH1I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder);
		  }



		cout << "**** TRemiFinishProc: Created Histograms" << endl;

		// ---------------------- //
		// Creation of conditions //
		// ---------------------- //

		// Create any conditions here. Please not that you have to define them in the .h file!

		cout << "**** TRemiFinishProc: Created Conditions" << endl;

		//-------------------------//
		// Create momentum objects //
		//-------------------------//

		mMomIon = std::vector<TRemiPxyz*> (mNumIon);
		for (i=0; i<mNumIon; i++)
		  mMomIon[i] = new TRemiPxyz (kTRUE);
		mMomElec = std::vector<TRemiPxyz*> (mNumElec);
		for (i=0; i<mNumElec; i++)
		  mMomElec[i] = new TRemiPxyz (kTRUE);
		mMomProj = new TRemiPxyz (0, 0, fParaFinish->P_Proj, kTRUE);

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
		    for (i=0; i<mNumElec; i++)
		      {
			mMomElec[i]->SetXYZ (fInput->fiPxe[i], fInput->fiPye[i], fInput->fiPze[i]);
			mMomElec[i]->SetEnabled (fInput->fiFlage);
		      }

		    // ions
		    for (i=0; i<mNumIon; i++)
		      {
			mMomIon[i]->SetXYZ(fInput->fiPxr[0], fInput->fiPyr[0], fInput->fiPzr[0]);
			mMomIon[i]->SetEnabled(fInput->fiFlagr[0]);
		      }




		    // Now you have all particles' momenta as 3 dimensional vector objects. And you can do with them whatever you like...

		    // dependent on optical delay
		    for (i=0; i<mNumElec; i++)
		      fEne_delay[i]->Fill(fInput->Delay, mMomElec[i]->Energy());
		    for (i=0; i<mNumElec; i++)
		      fPlonge_delay[i]->Fill(fInput->Delay, mMomElec[i]->Z());
		    for (i=0; i<mNumElec; i++)
		      fPre_delay[i]->Fill(fInput->Delay, mMomElec[i]->Rho());

		    for (i=0; i<mNumIon; i++)
		      fPlongi_delay[i]->Fill(fInput->Delay, mMomIon[i]->Z());
		    for (i=0; i<mNumIon; i++)
		      fPri_delay[i]->Fill(fInput->Delay, mMomIon[i]->Rho());

		    // Energy spectra
		    for (i=0; i<mNumElec; i++)
		      fEne[i]->Fill(mMomElec[i]->Energy());


		poutevt->SetValid(kTRUE);       // events are not stored until kTRUE is set

    } //  if (fInput->IsValid())
    return valid;
} // Finish Processor

