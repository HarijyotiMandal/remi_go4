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

/**
 * \brief Principal constructor, used by TRemiCalcFact
 */
TRemiCalcProc::TRemiCalcProc(const char* name)
  :TGo4EventProcessor(name)
{
	TString basefolder = "Calc", folder, hname, htitle, hxtitle, hytitle, basename, fieldname, paraname;
	Long_t i;
	
	cout << "**** TRemiCalcProc: Create" << endl;
	
	// Extract MBS data into arrays for TDC and ADC
//	fExtractor->Extract(fInput, fExtractedEvent);
	
	//----------------------------------------------------//
	// Load options and constants from configuration file //
	//----------------------------------------------------//
	
	ConfigFile *CalcConf = new ConfigFile("Calc.conf");
	
	mNumIon = CalcConf->read ("num_ions", 1);
	mNumElec = CalcConf->read ("num_electrons", 2);
	
	TString parname_global = CalcConf->read<std::string> ("anl_parname_global", "Par analysis global");
	
	mUseDissociation = CalcConf->read ("use_dissociation", false);


	// Constants for ion momentum spectra
	basename = "anl_ions_";
	
	fieldname = basename + "shortname";
	TString ion_short = CalcConf->read<TString> (fieldname.Data(), "r");
	fieldname = basename + "longname";
	TString ion_long = CalcConf->read<std::string> (fieldname.Data(), "recoil ion");
	
	fieldname = basename + "hist_tof_min";
	Double_t ion_hist_tof_min = CalcConf->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_tof_max";
	Double_t ion_hist_tof_max = CalcConf->read(fieldname.Data(), 44000.);
	fieldname = basename + "hist_tof_bins";
	Int_t ion_hist_tof_bins = CalcConf->read(fieldname.Data(), 8800);

	fieldname = basename + "hist_energy_min";
	Double_t ion_hist_energy_min = CalcConf->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_energy_max";
	Double_t ion_hist_energy_max = CalcConf->read(fieldname.Data(), 200.);
	fieldname = basename + "hist_energy_bins";
	Int_t ion_hist_energy_bins = CalcConf->read(fieldname.Data(), 100);

	// Constants for electrons
	basename = "anl_electrons_";
	
	fieldname = basename + "shortname";
	TString electron_short = CalcConf->read<TString> (fieldname.Data(), "e");
	fieldname = basename + "longname";
	TString electron_long = CalcConf->read<std::string> (fieldname.Data(), "electron");
	
	
	
	//-----------------------------------------------------------------//
	// Creation of parameters (check if restored from auto save file): //
	//-----------------------------------------------------------------//
	folder = basefolder;
	fParaCalc = MakeParam<TRemiCalcParameter> (parname_global, folder);
	
	paraname = "Par " + ion_short + " momentum";
	fParaMomIon = MakeParam<TRemiMomentumParameter> (paraname, folder);
	
	//-------------------//
	// Create histograms //
	//-------------------//
	
	// Energy spectra
	folder = basefolder + "/energy";
	
	fEnergyIon = std::vector<TH1I*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
		hname = "En_" + ion_short + (i+1);
		htitle = "Energy " + ion_long + " " + (i+1);
		fEnergyIon[i] = MakeH1<TH1I> (hname, htitle, ion_hist_energy_bins, ion_hist_energy_min, ion_hist_energy_max, folder);
	}
	
	// Check histograms
	folder = basefolder + "/check";
	
	fTr_input = std::vector<TH1I*> (mNumIon);
	fXYr_input = std::vector<TH2I*> (mNumIon);
	fXYr_scaled = std::vector<TH2I*> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
		hname = "Tof" + ion_short + "_input";
		htitle = ion_long + " time-of-flight as come from Unpack step";
		fTr_input[i] = MakeH1<TH1I> (hname, htitle, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof [ns]");
		
		hname = "XY" + ion_short + "_input";
		htitle = ion_long + " position as come from Unpack step";
		fXYr_input[i] = MakeH2<TH2I> (hname, htitle, 200, -50, 50, 200, -50, 50, folder, "X [mm]", "Y [mm]");
		
		hname = "XY" + ion_short + "_scaled";
		htitle = ion_long + " position after scaling and shifing";
		fXYr_scaled[i] = MakeH2<TH2I> (hname, htitle, 200, -50, 50, 200, -50, 50, folder, "X [mm]", "Y [mm]");
	}
	

	cout << "**** TRemiCalcProc: Created histograms" << endl;


  //------------------------//
  // Creation of conditions //
  //------------------------//

	
	cout << "**** TRemiCalcProc: Created conditions" << endl;
	
	//-------------------------//
	// Create member objects //
	//-------------------------//

	mMomElec = std::vector<TRemiPxyz*> (mNumElec);
	mPosElec = std::vector<TRemiXY*> (mNumElec);
	mTofElec = std::vector<Double_t> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
		mMomElec[i] = new TRemiPxyz (kTRUE);
		mPosElec[i] = new TRemiXY (kFALSE);
	}
	mMomIon = std::vector<TRemiPxyz*> (mNumIon);
	mPosIon = std::vector<TRemiXY*> (mNumIon);
	mTofIon = std::vector<Double_t> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
		mMomIon[i] = new TRemiPxyz (kTRUE);
		mPosIon[i] = new TRemiXY (kFALSE);
	}
	
	fMomElec = new TRemiCalcProcMomentum (CalcConf, "electrons");
	fMomIon = new TRemiCalcProcMomentum (CalcConf, "ions");
	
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

//******************************//
// Start of the Event processor //
//------------------------------//

void TRemiCalcProc::CalcProcessor(TRemiCalcEvent* poutevt) 
{
	fInput  = (TRemiUnpackEvent*) GetInputEvent();
	
	if (fInput->IsValid())
	{
		Int_t i;
		Float_t energy_sum;

	
		//-----------------//
		// Read input data //
		//-----------------//
		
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
		for (i=0; i<mNumIon; i++)
		{
			fTr_input[i]->Fill(mTofIon[0]);
			fXYr_input[i]->Fill(mPosIon[0]->X(), mPosIon[0]->Y());
			fXYr_scaled[i]->Fill( mPosIon[0]->X() - fParaMomIon->shiftX, mPosIon[0]->Y() - fParaMomIon->shiftY );
		}
		
		
		//------------------------//
		// calculation of momenta //
		//------------------------//
		
		fMomElec->SetInput(mTofElec, mPosElec);
		fMomElec->CalculateMomentum();
		fMomElec->FillMomentumHistograms();
		mMomElec = fMomElec->GetMomentum();
		mPosElec = fMomElec->GetPosition();
		mTofElec = fMomElec->GetTime();
		
		fMomIon->SetInput(mTofIon, mPosIon);
		fMomIon->CalculateMomentum();
		fMomIon->FillMomentumHistograms();
		mMomIon = fMomIon->GetMomentum();
		mPosIon = fMomIon->GetPosition();
		mTofIon = fMomIon->GetTime();
		
		//!NGJ_begin
		//association of momentum and phase 
//		for (i=0; i<mNumIon; i++) ///need to update in order to supress the zeros and account for all hits!
//		{
		  if(mMomIon[0]->Z()<10000. && double(fInput->fiTr[0])>2153.8 && double(fInput->fiTr[0])<2663.5)
		  {
/*	      FILE *fout1;
	      fout1=fopen("MOMandPhase.dat","a");
	      fprintf(fout1," %lf %lf %lf \n",double(fInput->fiPhaseX[0]), double(fInput->fiPhaseY[0]),  mMomIon[i]->Z());
	      fclose(fout1);  */
	      
	       FILE *fout1;
	      fout1=fopen("xyzMOMandPhase.dat","a");
	      fprintf(fout1," %lf %lf %lf %lf %lf %lf %lf \n", double(fInput->fiDelay[0]), double(fInput->fiTr[0]), double(fInput->fiPhaseX[0]), double(fInput->fiPhaseY[0]), mMomIon[0]->X(), mMomIon[0]->Y(), mMomIon[0]->Z());
	      fclose(fout1);
		  }
//		}//!NGJ_end
	  
		
		// Energy spectra
		for (i=0; i<mNumIon; i++)
			fEnergyIon[i]->Fill(mMomIon[i]->Energy(fParaMomIon->MASS));
						 
		
		//-------------------------------------------//
		// spectra with coincidences and sum spectra //
		//-------------------------------------------//
		
		// Here the condition has to be applied which is counted as a useful coincidence
		// The Default setting is: There must be one ion momentum object and one electron momentum object and the electron must satisfy an Energy condition
		if ( mMomIon[0]->Enabled() )
		{
			
			// Analyse dissociation if necessary
			if (mUseDissociation)
			{
				fDissociation->AnalyseDissociation(mMomIon[0], mMomElec);
			}
		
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
			for(i=0; i<mNumIon; i++)
			{
				poutevt->fiFlagr[i] = mMomIon[i]->Enabled();;
				poutevt->fiPxr[i] = mMomIon[i]->X();
				poutevt->fiPyr[i] = mMomIon[i]->Y();
				poutevt->fiPzr[i] = mMomIon[i]->Z();
			}
			poutevt->SetValid(kTRUE);       // events are not stored until kTRUE is set
		
		} // coincidences
	} //  if (inputevt->IsValid())
} // Calc Event Processor

//----------------------------END OF GO4 SOURCE FILE ---------------------



