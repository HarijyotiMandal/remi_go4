//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This is the main processing file for the Calculate step
//----------------------------------------------------------------

#include "TRemiCalcProc.h"

#include "../Core/Extern/ConfigFile.h"

#include "Riostream.h"
#include "TMath.h"
#include "TRandom3.h"

#include "TClass.h"

/**
* \brief Principal constructor, used by TRemiCalcFact
*/
TRemiCalcProc::TRemiCalcProc(const char* name)
		:TGo4EventProcessor(name), 
		TRemiIncludeFunctions(CALCCONFIG)
{
	TString basefolder = "Calc", folder, hname, htitle, hxtitle, hytitle, basename, fieldname, paraname, cname, ctitle;
	Long_t i;

	cout << "**** TRemiCalcProc: Create" << endl;

	//----------------------------------------------------//
	// Load options and constants from configuration file //
	//----------------------------------------------------//

	TString parname_global = fConfigFile->read<std::string> ("calc_parname_global", "Par analysis global");

	mUseDissociation = fConfigFile->read ("use_dissociation", false);

	// Constants for momentum sum spectra
	Double_t hist_sum_plong_min = fConfigFile->read ("calc_hist_sum_plong_min", -1.);
	Double_t hist_sum_plong_max = fConfigFile->read ("calc_hist_sum_plong_max", 1.);
	
	Double_t hist_sum_ptrans_max = fConfigFile->read ("calc_hist_sum_ptrans_max", 1.);
	Double_t hist_sum_ptrans_min = -1 * hist_sum_ptrans_max;


	// Constants for ion momentum spectra
	basename = "calc_ions_";

	fieldname = basename + "shortname";
	TString ion_short = fConfigFile->read<TString> (fieldname.Data(), "r");
	fieldname = basename + "longname";
	TString ion_long = fConfigFile->read<std::string> (fieldname.Data(), "recoil ion");

	fieldname = basename + "hist_plong_min";
	Double_t ion_hist_plong_min = fConfigFile->read(fieldname.Data(), -1.);
	fieldname = basename + "hist_plong_max";
	Double_t ion_hist_plong_max = fConfigFile->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_plong_bins";
	Int_t ion_hist_plong_bins = fConfigFile->read(fieldname.Data(), 100);

	fieldname = basename + "hist_ptrans_max";
	Double_t ion_hist_ptrans_max = fConfigFile->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_ptrans_bins";
	Int_t ion_hist_ptrans_bins = fConfigFile->read(fieldname.Data(), 100);

	fieldname = basename + "hist_tof_min";
	Double_t ion_hist_tof_min = fConfigFile->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_tof_max";
	Double_t ion_hist_tof_max = fConfigFile->read(fieldname.Data(), 5000.);
	fieldname = basename + "hist_tof_bins";
	Int_t ion_hist_tof_bins = fConfigFile->read(fieldname.Data(), 1000);

	// Constants for electrons
	basename = "calc_electrons_";

	fieldname = basename + "shortname";
	TString electron_short = fConfigFile->read<TString> (fieldname.Data(), "e");
	fieldname = basename + "longname";
	TString electron_long = fConfigFile->read<std::string> (fieldname.Data(), "electron");

	fieldname = basename + "hist_energy_min";
	Double_t electron_hist_energy_min = fConfigFile->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_energy_max";
	Double_t electron_hist_energy_max = fConfigFile->read(fieldname.Data(), 200.);
	fieldname = basename + "hist_energy_bins";
	Int_t electron_hist_energy_bins = fConfigFile->read(fieldname.Data(), 100);


	//-----------------------------------------------------------------//
	// Creation of parameters (check if restored from auto save file): //
	//-----------------------------------------------------------------//
	folder = basefolder;
	fParaCalc = MakeParam<TRemiCalcParameter> (parname_global, folder);

	paraname = "Par " + electron_short + " momentum";
	fParaMomElec = MakeParam<TRemiMomentumParameter> (paraname, folder);

	paraname = "Par " + ion_short + " momentum";
	fParaMomIon = MakeParam<TRemiMomentumParameter> (paraname, folder);

	//-------------------//
	// Create histograms //
	//-------------------//

	// Ion-Ion Coincidence histograms
	folder = basefolder + "/Coin_" + ion_short;
	hname = "TofCoin_" + ion_short;
	htitle = ion_long + " Coincidences";
	fPiPiCo = MakeH2<TH2I>(hname, htitle, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_bins/4, ion_hist_tof_min, ion_hist_tof_max, folder, "Tof 1 [ns]", "Tof 2 [ns]");
	
	hname = "DelayCoin_"  + ion_short;
	htitle = "Delay with " + ion_long + " coincidence condition";
	fDelayCoin = MakeH1<TH1I>(hname, htitle, "calc_hist_delay_bins", "calc_hist_delay_min", "calc_hist_delay_max", folder, "Delay [fs]");
	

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

	cout << "**** TRemiCalcProc: Created histograms" << endl;


	//------------------------//
	// Creation of conditions //
	//------------------------//
	folder = basefolder;

	fcon_PxSum= MakeWinCon("c_PxSum", "Condition X momentum sum", hist_sum_ptrans_min, hist_sum_ptrans_max, "Pxsum", folder);
	fcon_PySum= MakeWinCon("c_PySum", "Condition Y momentum sum", hist_sum_ptrans_min, hist_sum_ptrans_max, "Pysum", folder);
	fcon_PzSum= MakeWinCon("c_PzSum", "Condition Z momentum sum", hist_sum_plong_min, hist_sum_plong_max, "Pzsum", folder);

	cname = "c_TofCoin_" + ion_short;
	ctitle = ion_long + " Coincidence condition";
	hname = "TofCoin_" + ion_short;
	Double_t xvalues[5] = {ion_hist_tof_min, ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_max, ion_hist_tof_min};
	Double_t yvalues[5] = {ion_hist_tof_min, ion_hist_tof_max, ion_hist_tof_max, ion_hist_tof_min, ion_hist_tof_min};
	fconPiPiCo = MakePolyCon(cname, ctitle, 5, xvalues, yvalues, hname, folder);
	

	cout << "**** TRemiCalcProc: Created conditions" << endl;

	//-------------------------//
	// Create member objects //
	//-------------------------//
	
	mHitsElec = std::vector<TRemiDetectorHit> ();
	mMomElec = std::vector<TRemiPxyz> ();
	mHitsIon = std::vector<TRemiDetectorHit> ();
	mMomIon = std::vector<TRemiPxyz> ();

	mMomSum = TRemiPxyz (kTRUE);
	mMomSumElec = TRemiPxyz (kTRUE);
	mMomProj = TRemiPxyz(0, 0, fParaCalc->P_Proj, kTRUE);

	fMomElec = new TRemiCalcProcMomentum (fConfigFile, "electrons");
	fMomIon = new TRemiCalcProcMomentum (fConfigFile, "ions");

	fSumSpectra = new TRemiCalcProcSumSpectra(fConfigFile, "ions", "electrons");

	// Create Dissociation handler if required
	if (mUseDissociation)
		fDissociation = new TRemiCalcProcDiss (fConfigFile);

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
	
	fOutput = dynamic_cast<TRemiCalcEvent*> (dest);

	Bool_t valid = 0; // Have a valid output event?

	if (fInput->IsValid())
	{
		Int_t i;

		//-----------------//
		// Read input data //
		//-----------------//

		mNumElecHits = fInput->finumElecHits;
		mHitsElec.resize(mNumElecHits);
		for (i=0; i<mNumElecHits; i++)
		{
			mHitsElec[i].SetXY(fInput->fiXe[i], fInput->fiYe[i]);
			mHitsElec[i].SetTof(fInput->fiTe[i]);
			
		}
		mNumIonHits = fInput->finumIonHits;
		mHitsIon.resize(mNumIonHits);
		for (i=0; i<mNumIonHits; i++)
		{
			mHitsIon[i].SetXY(fInput->fiXr[i], fInput->fiYr[i]);
			mHitsIon[i].SetTof(fInput->fiTr[i]);
		}
		mDelay = fInput->fiDelay;
		
		// Input histograms
		for (i=0; i<mNumIonHits; i++)
		{
			fTr_input->Fill(mHitsIon[i].Tof());
			fXYr_input->Fill(mHitsIon[i].X(), mHitsIon[i].Y());
			fXYr_scaled->Fill( (mHitsIon[i].X() - fParaMomIon->shiftX) * fParaMomIon->scaleX, (mHitsIon[i].Y() - fParaMomIon->shiftY) * fParaMomIon->scaleY );
		}
		
		// Coincidence histograms
		for (i=0; i<mNumIonHits; i++)
			for (Int_t j=i+1; j<mNumIonHits; j++)
		{
			fPiPiCo->Fill(mHitsIon[i].Tof(), mHitsIon[j].Tof());
			if (fconPiPiCo->Test(mHitsIon[i].Tof(), mHitsIon[j].Tof()))
			{
				fDelayCoin->Fill(mDelay);
			}
		}
		

		//------------------------//
		// calculation of momenta //
		//------------------------//

// 		if (mNumElec>0)
// 		{
// 			fMomElec->SetInput(mTofElec, mPosElec);
// 			fMomElec->CalculateMomentum();
// 			fMomElec->FillMomentumHistograms();
// 			fMomElec->GetMomentum(mMomElec);
// 			fMomElec->GetPosition(mPosElec);
// 			fMomElec->GetTime(mTofElec);
// 		}
// 
// 		if (mNumIon>0)
// 		{
// 			fMomIon->SetInput(mTofIon, mPosIon);
// 			fMomIon->CalculateMomentum();
// 			fMomIon->FillMomentumHistograms();
// 			fMomIon->GetMomentum(mMomIon);
// 			fMomIon->GetPosition(mPosIon);
// 			fMomIon->GetTime(mTofIon);
// 		}


		//-------------------------------------------//
		// spectra with coincidences and sum spectra //
		//-------------------------------------------//

		// Here the condition has to be applied which is counted as a useful coincidence
		// The Default setting is: There must be one ion momentum object and one electron momentum object and the electron must satisfy an Energy condition
// 		if ( mMomIon[0].Enabled() && mMomElec[0].Enabled() && fcon_ene[0]->Test(mMomElec[0].Energy()) )
// 		{
// 			Calculation of momentum sum. Change this if necessary
// 			mMomSumElec = mMomProj * (-1); // First set electron momentum sum to the negative projetile momentum (can be zero)
// 			for (i=0; i<mNumElec; i++)
// 				mMomSumElec += mMomElec[i]; // Add all electron's momenta to it
// 
// 			mMomSum = mMomSumElec;
// 			for (i=0; i<mNumIon; i++)
// 				mMomSum += mMomIon[i]; // Sum of all momenta: Add all ion's momenta to the electron momentum sum
// 
// 			Fill Momentum sum spectra
// 			fSumSpectra->FillMomentumSumSpectra(mMomSumElec, mMomSum, mMomIon[0]);
// 
// 			Calculate energy sum. Change this if necessary
// 			energy_sum = 0;
// 			for (i=0; i<mNumElec; i++)
// 				energy_sum += mMomElec[i].Energy();
// 
// 			Fill Energy sum spectra
// 			fSumSpectra->FillEnergySumSpectra(energy_sum, mMomSum, mMomElec);
// 
// 			Fill spectrum comparing the first to the second electrons' energies
// 			if ( (mNumElec>1) && mMomElec[0].Enabled() && mMomElec[1].Enabled() )
// 				fEn1_En2->Fill(mMomElec[0].Energy(), mMomElec[1].Energy());
// 
// 			Fill spectra with energy sum condition
// 			if (fcon_esum->Test(energy_sum))
// 			{
// 				fPxy_con_es->Fill(mMomIon[0].X(), mMomIon[0].Y());
// 				fPz_con_es->Fill(mMomIon[0].Z());
// 			}
// 
// 			Analyse dissociation if necessary
// 			if (mUseDissociation)
// 			{
// 				fDissociation->AnalyseDissociation(mMomIon[0], mMomElec);
// 			}

			//----------------------------//
			// Write data to output event //
			//----------------------------//
			
			fOutput->CheckSizes(mNumElecMomenta, mNumIonMomenta);
			for (i=0;i<mNumElecMomenta;i++)
			{
				fOutput->fiFlage[i] = mMomElec[i].Enabled();
				fOutput->fiPxe[i] = mMomElec[i].X();
				fOutput->fiPye[i] = mMomElec[i].Y();
				fOutput->fiPze[i] = mMomElec[i].Z();
			}
			for (i=0; i<mNumIonMomenta; i++)
			{
				fOutput->fiFlagr[i] = mMomIon[i].Enabled();;
				fOutput->fiPxr[i] = mMomIon[i].X();
				fOutput->fiPyr[i] = mMomIon[i].Y();
				fOutput->fiPzr[i] = mMomIon[i].Z();
			}


			if ( fcon_PxSum->Test(mMomSum.X()) && fcon_PySum->Test(mMomSum.Y()) && fcon_PzSum->Test(mMomSum.Z()))
				valid = kTRUE;       // events are not stored until kTRUE is set
			
		 // coincidences
	} //  if (inputevt->IsValid())
	return valid;
} // Calc Event Processor

//----------------------------END OF GO4 SOURCE FILE ---------------------



