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

#include "ConfigFile.h"

#include "Riostream.h"
#include "TMath.h"
#include "TRandom3.h"

//***********************************************************
// this one is used in TRemiAnlFact
TRemiAnlProc::TRemiAnlProc(const char* name)
  :TGo4EventProcessor(name)
{
	TString basefolder = "Anl", folder, hname, htitle, hxtitle, hytitle, basename, fieldname, paraname;
	Long_t i;
	
	cout << "**** TRemiAnlProc: Create" << endl;
	
	//----------------------------------------------------//
	// Load options and constants from configuration file //
	//----------------------------------------------------//
	
	ConfigFile *AnlConf = new ConfigFile("Anl.conf");
	
	mNumIon = AnlConf->read ("num_ions", 1);
	mNumElec = AnlConf->read ("num_electrons", 2);
	
	TString parname_global = AnlConf->read<std::string> ("anl_parname_global", "Par analysis global");
	
	mUseDissociation = AnlConf->read ("use_dissociation", false);

	// Constants for energy sum spectra
	Double_t hist_esum_min = AnlConf->read ("anl_hist_esum_min", 0.);
	Double_t hist_esum_max = AnlConf->read ("anl_hist_esum_max", 250.);
	Int_t hist_esum_bins = AnlConf->read ("anl_hist_esum_bins", 500);
	
	// Constants for momentum sum spectra
	Double_t hist_sum_plong_min = AnlConf->read ("anl_hist_sum_plong_min", -1.); 
	Double_t hist_sum_plong_max = AnlConf->read ("anl_hist_sum_plong_max", 1.); 
	Int_t hist_sum_plong_bins = AnlConf->read ("anl_hist_sum_plong_bins", 100);
	
	mHistPsumMax = AnlConf->read ("anl_mHistPsumMax", 1.); 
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
	
	
	//-----------------------------------------------------------------//
	// Creation of parameters (check if restored from auto save file): //
	//-----------------------------------------------------------------//
	folder = basefolder;
	fParaAnl = MakeParameter<TRemiAnlParameter> (parname_global, folder);
	
	paraname = "Par " + electron_short + " momentum";
	fParaMomElec = MakeParameter<TRemiMomentumParameter> (paraname, folder);
	
	paraname = "Par " + ion_short + " momentum";
	fParaMomIon = MakeParameter<TRemiMomentumParameter> (paraname, folder);
	
	//-------------------//
	// Create histograms //
	//-------------------//
	
	// Momentum sum histograms
	folder = basefolder + "/mom/sum";
	
	hname = "Pz" + ion_short + "_Pzsum";
	htitle = "Longitudinal momentum " + ion_long + " vs. momentum sum";
	hytitle = "Pz_" + ion_short + " [a.u.]";
	fPz_Pzsum    = MakeH2<TH2I> (hname, htitle, hist_sum_plong_bins, hist_sum_plong_min, hist_sum_plong_max, ion_hist_plong_bins, ion_hist_plong_min, ion_hist_plong_max, folder, "Sum(Pz) [a.u.]", hytitle);
	
	fPz_sum    = MakeH1<TH1I> ("Pzsum", "Longitudinal momentum sum", hist_sum_plong_bins, hist_sum_plong_min, hist_sum_plong_max, folder, "Sum(Pz) [a.u.]");
	
	hname = "Px" + ion_short + "_Pxsum";
	htitle = "X-direction: momentum " + ion_long + " vs. momentum sum";
	hytitle = "Px_" + ion_short + " [a.u.]";
	fPx_Pxsum    = MakeH2<TH2I> (hname, htitle, 2*hist_sum_ptrans_bins, -mHistPsumMax, mHistPsumMax, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, folder, "Sum(Px) [a.u.]", hytitle);
	
	fPx_sum = MakeH1<TH1I> ("Px_sum", "X-direction momentum sum", 2*hist_sum_ptrans_bins, -mHistPsumMax, mHistPsumMax, folder, "Sum(Px) [a.u.]");
	
	hname = "Py" + ion_short + "_Pysum";
	htitle = "Y-direction: momentum " + ion_long + " vs. momentum sum";
	hytitle = "Py_" + ion_short + " [a.u.]";
	fPy_Pysum    = MakeH2<TH2I> (hname, htitle, 2*hist_sum_ptrans_bins, -mHistPsumMax, mHistPsumMax, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, folder, "Sum(Py) [a.u.]", hytitle);
	
	fPy_sum = MakeH1<TH1I> ("Py_sum", "Y-direction momentum sum", 2*hist_sum_ptrans_bins, -mHistPsumMax, mHistPsumMax, folder, "Sum(Py) [a.u.]");
	
	hname = "Px_" + ion_short + "_" + electron_short + "sum";
	htitle = "X-direction: " + ion_long + " momentum vs. " + electron_long + " sum momentum";
	hxtitle = "Sum(Px_" + electron_short + ") [a.u.]";
	hytitle = "Px_" + ion_short + " [a.u.]";
	fPxr_Pxesum = MakeH2<TH2I> (hname, htitle, 2*hist_sum_plong_bins, -mHistPsumMax, mHistPsumMax, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, folder, hxtitle, hytitle);
	
	hname = "Py_" + ion_short + "_" + electron_short + "sum";
	htitle = "Y-direction: " + ion_long + " momentum vs. " + electron_long + " sum momentum";
	hxtitle = "Sum(Py_" + electron_short + ") [a.u.]";
	hytitle = "Py_" + ion_short + " [a.u.]";
	fPyr_Pyesum = MakeH2<TH2I> (hname, htitle, 2*hist_sum_plong_bins, -mHistPsumMax, mHistPsumMax, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, folder, hxtitle, hytitle);
	
	// Energy spectra
	folder = basefolder + "/energy";
	
	fE_sum = MakeH1<TH1I> ("E_sum", "Energy - sum", hist_esum_bins, hist_esum_min, hist_esum_max, folder, "E_sum [eV]");
	fE_sum_cpsum = MakeH1<TH1I> ("E_sum_cpsum", "Energy - sum, condition for Pz sum applies", hist_esum_bins, hist_esum_min, hist_esum_max, folder, "E_sum [eV]");
	
	htitle = "Longitudinal momentum of " + electron_long + "s vs. Energy sum";
	hytitle = "Pz_" + electron_short + " [a.u.]";
	fEn_pz = MakeH2<TH2I> ("En_pz", htitle, hist_esum_bins, hist_esum_min, hist_esum_max, electron_hist_plong_bins, electron_hist_plong_min, electron_hist_plong_max, folder, "E_sum [eV]", hytitle);
	
	htitle = "X momentum of " + electron_long + "s vs. Energy sum";
	hytitle = "Px_" + electron_short + " [a.u.]";
	fEn_px = MakeH2<TH2I> ("En_px", htitle, hist_esum_bins, hist_esum_min, hist_esum_max, electron_hist_plong_bins, electron_hist_plong_min, electron_hist_plong_max, folder, "E_sum [eV]", hytitle);
	
	htitle = "Y momentum of " + electron_long + "s vs. Energy sum";
	hytitle = "Py_" + electron_short + " [a.u.]";
	fEn_py = MakeH2<TH2I> ("En_py", htitle, hist_esum_bins, hist_esum_min, hist_esum_max, electron_hist_plong_bins, electron_hist_plong_min, electron_hist_plong_max, folder, "E_sum [eV]", hytitle);
	
	hname = "En_" + electron_short + "1_" + electron_short + "2";
	htitle = "Energy " + electron_long + " 2 vs. " + electron_long + " 1";
	hxtitle = "En_" + electron_short + "1 [eV]";
	hytitle = "En_" + electron_short + "2 [eV]";
	fEn1_En2 = MakeH2<TH2I>  (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, hxtitle, hytitle);
	
	// Check histograms
	folder = basefolder + "/check";
	
	hname = "XY" + ion_short + "_input";
	htitle = ion_long + " position as come from Unpack step";
	fXYr_input = MakeH2<TH2I> (hname, htitle, 200, -50, 50, 200, -50, 50, folder, "X [mm]", "Y [mm]");
	
	hname = "XY" + ion_short + "_scaled";
	htitle = ion_long + " position after scaling and shifing";
	fXYr_scaled = MakeH2<TH2I> (hname, htitle, 200, -50, 50, 200, -50, 50, folder, "X [mm]", "Y [mm]");
	
	// Histograms with energy sum condition
	folder = basefolder + "/con_es";
	
	hname = "Pxy_" + ion_short + "_con_es";
	htitle = ion_long + " - transversal momentum with energy sum condition";
	fPxy_con_es = MakeH2<TH2I> (hname, htitle, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, folder, "P_x [a.u.]", "P_y [a.u.]");
	
	hname = "Pz_" + ion_short + "_con_es";
	htitle = ion_long + " - longitudinal momentum with energy sum condition";
	fPz_con_es = MakeH1<TH1I> (hname, htitle, ion_hist_plong_bins, ion_hist_plong_min, ion_hist_plong_max, folder, "P_z [a.u.]");
	
	// Histogram for jet velocity
	folder = basefolder + "/check";
	fJetVelocity = MakeH2<TH2I> ("JetVelocity", "Determine jet velocity if more than one type of ion available", 1000, 0, 5000, 250, 0, 50, folder, "Xi = 2 |sin(omega*t/2)| / omega [ns]", "Rad_r [mm]");
	

	
	cout << "**** TRemiAnlProc: Created histograms" << endl;


  //------------------------//
  // Creation of conditions //
  //------------------------//

	fcon_psum= MakeWinCond("c_psum", "Condition momentum sum", 0, 10, "Pzsum", "Anl");
	fcon_esum= MakeWinCond("c_esum", "Condition Energy sum", 0, 200, "E_sum", "Anl");
	
	cout << "**** TRemiAnlProc: Created conditions" << endl;
	
	//-------------------------//
	// Create member objects //
	//-------------------------//

	mMomElec = vector<TRemiPxyz*> (mNumElec);
	mPosElec = vector<TRemiXY*> (mNumElec);
	mTofElec = vector<Double_t> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
		mMomElec[i] = new TRemiPxyz (kTRUE);
		mPosElec[i] = new TRemiXY (kFALSE);
	}
	mMomIon = vector<TRemiPxyz*> (mNumIon);
	mPosIon = vector<TRemiXY*> (mNumIon);
	mTofIon = vector<Double_t> (mNumIon);
	for (i=0; i<mNumIon; i++)
	{
		mMomIon[i] = new TRemiPxyz (kTRUE);
		mPosIon[i] = new TRemiXY (kFALSE);
	}
	
	mMomSum = new TRemiPxyz (kTRUE);
	mMomSumElec = new TRemiPxyz (kTRUE);
	
	fMomElec = new TRemiAnlProcMomentum (AnlConf, "electrons");
	fMomIon = new TRemiAnlProcMomentum (AnlConf, "ions");
	
	// Create Dissociation handler if required
	if (mUseDissociation)
		fDissociation = new TRemiAnlProcDiss (AnlConf);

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
		Float_t randomhelp;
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
		fXYr_input->Fill(mPosIon[0]->X(), mPosIon[0]->Y());
		fXYr_scaled->Fill( mPosIon[0]->X() - fParaMomIon->shiftX, mPosIon[0]->Y() - fParaMomIon->shiftY );
		
		//------------------------//
		// calculation of momenta //
		//------------------------//
		
		fMomElec->SetInput(mTofElec, mPosElec);
		fMomElec->CalculateMomentum();
		fMomElec->FillMomentumHistograms();
		mMomElec = fMomElec->GetMomentum();
		
		fMomIon->SetInput(mTofIon, mPosIon);
		fMomIon->CalculateMomentum();
		fMomIon->FillMomentumHistograms();
		mMomIon = fMomIon->GetMomentum();
						 
		//------------------//
		// other histograms //
		//------------------//
		
		// obtaining jet velocity
		if (fParaMomIon->MagneticField==0)
			fJetVelocity->Fill(mTofIon[0], mPosIon[i]->R());
		else
		{
			Float_t omega = 1.602176487e-19/9.10938215e-31 * fParaMomIon->CHARGE / fParaMomIon->MASS * fParaMomIon->MagneticField * 1e-4;
			fJetVelocity->Fill(2*TMath::Abs(TMath::Sin(omega*mTofIon[0]*1e-9/2))/omega/1e-9, mPosIon[0]->R());
		}

		//----------------------------------------//
		// spectra with valid triple coincidences //
		//----------------------------------------//
		
		if ( mMomIon[0]->Enabled() && mMomElec[0]->Enabled() && mMomElec[1]->Enabled() && (mMomElec[0]->Z() < fParaAnl->P_Proj) && (mMomElec[1]->Z() < fParaAnl->P_Proj) )
		{
			*mMomSumElec = *mMomElec[0] + *mMomElec[1]; // Sum of electron momenta
			*mMomSum = *mMomSumElec + *mMomIon[0]; // Sum of all momenta
			
			// Fill Momentum sum spectra
			fPx_Pxsum->Fill(mMomSum->X(), mMomIon[0]->X());
			fPy_Pysum->Fill(mMomSum->Y(), mMomIon[0]->Y());
			fPx_sum->Fill(mMomSum->X());
			fPy_sum->Fill(mMomSum->Y());
			fPz_Pzsum->Fill(mMomSum->Z(), mMomIon[0]->Z());
			fPz_sum->Fill(mMomSum->Z());
			fPxr_Pxesum->Fill(mMomSumElec->X(), mMomIon[0]->X());	
			fPyr_Pyesum->Fill(mMomSumElec->Y(), mMomIon[0]->Y());	
			randomhelp=((Float_t)gRandom->Rndm()-0.5)*2*mHistPsumMax; // creates a random number between -mHistPsumMax and mHistPsumMax
			fPxr_Pxesum->Fill(randomhelp,-1*randomhelp); // creates a diagonal line in Pxr_Pxesum
			fPyr_Pyesum->Fill(randomhelp,-1*randomhelp); // creates a diagonal line in Pyr_Pxesum
		
			
			// Fill energy sum related histograms 
			energy_sum = mMomElec[0]->Energy() + mMomElec[1]->Energy();
			if(fcon_psum->Test(mMomSum->Z()))
			{
				fE_sum_cpsum->Fill(energy_sum);
				for (i=0; i<mNumElec; i++)
				{
					fEn_pz->Fill(energy_sum, mMomElec[i]->Z());
					fEn_px->Fill(energy_sum, mMomElec[i]->X());
					fEn_py->Fill(energy_sum, mMomElec[i]->Y());
				}
				fEn1_En2->Fill(mMomElec[0]->Energy(), mMomElec[1]->Energy());
			}
			
			fE_sum->Fill(energy_sum);
			
			if (fcon_esum->Test(energy_sum))
			{
				fPxy_con_es->Fill(mMomIon[0]->X(), mMomIon[0]->Y());
				fPz_con_es->Fill(mMomIon[0]->Z());
			}
			
			// Analyse dissociation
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
			}
			for(i=0; i<mNumIon; i++)
			{
				poutevt->fiFlagr[i] = mMomIon[i]->Enabled();;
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



