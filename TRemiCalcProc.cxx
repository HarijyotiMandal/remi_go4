//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.0
//
//		This version has been adapted for electron impact (e, 2e)
//		experiments
//----------------------------------------------------------------
#include "TRemiCalcProc.h"

#include "ConfigFile.h"

#include "Riostream.h"
#include "TMath.h"
#include "TRandom3.h"
#include "TRemiCalcEvent.h"
#include "TClass.h"

#include "TGo4Picture.h"
#include "TF1.h"

/**
* \brief Principal constructor, used by TRemiCalcFact
*/
TRemiCalcProc::TRemiCalcProc(const char* name)
  :TGo4EventProcessor(name), TRemiIncludeFunctions("Calc")
{
	TString basefolder = "Calc", folder, hname, htitle, hxtitle, hytitle, basename, fieldname, paraname;
	Long_t i;

	cout << "**** TRemiCalcProc: Create" << endl;

	//----------------------------------------------------//
	// Load options and constants from configuration file //
	//----------------------------------------------------//

// 	ConfigFile *CalcConf = new ConfigFile("Calc.conf");

	mNumIon = fConfigFile->read ("num_ions", 1);
	mNumElec = fConfigFile->read ("num_electrons", 2);

	TString parname_global = fConfigFile->read<std::string> ("anl_parname_global", "Par analysis global");

	mUseDissociation = fConfigFile->read ("use_dissociation", false);
	mUseConparOnline = fConfigFile->read ("read_conpar_online", false);

	// Constants for energy sum spectra
	Double_t hist_esum_min = fConfigFile->read ("anl_hist_esum_min", 0.);
	Double_t hist_esum_max = fConfigFile->read ("anl_hist_esum_max", 250.);
	Int_t hist_esum_bins = fConfigFile->read ("anl_hist_esum_bins", 500);

	// Constants for momentum sum spectra
	Double_t hist_sum_plong_min = fConfigFile->read ("anl_hist_sum_plong_min", -1.);
	Double_t hist_sum_plong_max = fConfigFile->read ("anl_hist_sum_plong_max", 1.);
	Int_t hist_sum_plong_bins = fConfigFile->read ("anl_hist_sum_plong_bins", 100);

	mHistPsumMax = fConfigFile->read ("anl_hist_sum_ptrans_max", 1.);
	Int_t hist_sum_ptrans_bins = fConfigFile->read ("anl_hist_sum_ptrans_bins", 100);

	// Constants for ion momentum spectra
	basename = "anl_ions_";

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
	basename = "anl_electrons_";

	fieldname = basename + "shortname";
	TString electron_short = fConfigFile->read<TString> (fieldname.Data(), "e");
	fieldname = basename + "longname";
	TString electron_long = fConfigFile->read<std::string> (fieldname.Data(), "electron");

	fieldname = basename + "hist_plong_min";
	Double_t electron_hist_plong_min = fConfigFile->read(fieldname.Data(), -1.);
	fieldname = basename + "hist_plong_max";
	Double_t electron_hist_plong_max = fConfigFile->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_plong_bins";
	Int_t electron_hist_plong_bins = fConfigFile->read(fieldname.Data(), 100);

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

	// Momentum sum histograms
	folder = basefolder + "/mom/sum";

	hname = "Pz" + ion_short + "_Pzsum";
	htitle = "Longitudinal momentum " + ion_long + " vs. momentum sum";
	hytitle = "Pz_" + ion_short + " [a.u.]";
	fPz_Pzsum    = MakeH2<TH2I> (hname, htitle, hist_sum_plong_bins, hist_sum_plong_min, hist_sum_plong_max, ion_hist_plong_bins, ion_hist_plong_min, ion_hist_plong_max, folder, "Sum(Pz) [a.u.]", hytitle);

	fPz_sum    = MakeH1<TH1I> ("Pzsum", "Longitudinal momentum sum", hist_sum_plong_bins, hist_sum_plong_min, hist_sum_plong_max, folder, "Sum(Pz) - P_Proj [a.u.]");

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

	hname = "Px_" + ion_short + "_" + electron_short + "psum";
	htitle = "X-direction: " + ion_long + " momentum vs. " + electron_long + " sum momentum";
	hxtitle = "Sum(Px_" + electron_short + ") [a.u.]";
	hytitle = "Px_" + ion_short + " [a.u.]";
	fPxr_Pxesum = MakeH2<TH2I> (hname, htitle, 2*hist_sum_plong_bins, -mHistPsumMax, mHistPsumMax, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, folder, hxtitle, hytitle);

	hname = "Py_" + ion_short + "_" + electron_short + "psum";
	htitle = "Y-direction: " + ion_long + " momentum vs. " + electron_long + " sum momentum";
	hxtitle = "Sum(Py_" + electron_short + ") [a.u.]";
	hytitle = "Py_" + ion_short + " [a.u.]";
	fPyr_Pyesum = MakeH2<TH2I> (hname, htitle, 2*hist_sum_plong_bins, -mHistPsumMax, mHistPsumMax, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, folder, hxtitle, hytitle);

	hname = "Pz_" + ion_short + "_" + electron_short + "psum";
	htitle = "Z-direction: " + ion_long + " momentum vs. " + electron_long + " sum momentum";
	hxtitle = "Sum(Pz_" + electron_short + ") [a.u.]";
	hytitle = "Pz_" + ion_short + " [a.u.]";
	fPzr_Pzesum = MakeH2<TH2I> (hname, htitle, 2*hist_sum_plong_bins, -mHistPsumMax, mHistPsumMax, ion_hist_plong_bins, ion_hist_plong_min, ion_hist_plong_max, folder, hxtitle, hytitle);
	
	hname = "TOF_" + ion_short + "_" + electron_short + "Esum";
	htitle = "Z-direction: " + ion_long + " TOF vs. " + electron_long + " sum momentum";
	hxtitle = "TOF_" + ion_short + " [ns]";
	hytitle = "E_" + electron_short + " [eV]";
	fTofr_Esum = MakeH2<TH2I> (hname, htitle, 2000, 0, 20000, hist_esum_bins, hist_esum_min, hist_esum_max, folder, hxtitle, hytitle);

	// Energy spectra
	folder = basefolder + "/energy";

	fE_sum = MakeH1<TH1I> ("E_sum", "Energy - sum", hist_esum_bins, hist_esum_min, hist_esum_max, folder, "E_sum [eV]");
	fE_bind = MakeH1<TH1I> ("E_bind", "Binding energy", "anl_hist_ebind_bins", "anl_hist_ebind_min", "anl_hist_ebind_max", folder, "E_bind [eV]");
	fE_sum_cpsum = MakeH1<TH1I> ("E_sum_cpsum", "Energy - sum, condition for Pz sum applies", hist_esum_bins, hist_esum_min, hist_esum_max, folder, "E_sum [eV]");
	fE_sum_cres = MakeH1<TH1I> ("E_sum_cres", "Energy - sum, condition for resolution applies", hist_esum_bins, hist_esum_min, hist_esum_max, folder, "E_sum [eV]");

	if(mNumElec==3)
	{
	  fE_sum_triple = MakeH1<TH1I> ("E_sum_triple", "Energy - sum", hist_esum_bins, hist_esum_min, hist_esum_max, folder, "E_sum [eV]");
	  fEn1_En2_En3 = MakeH2<TH2I>  ("En_e1_e2_e3", "Energy electron 1 and 2 vs. electron 3", electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder, "En_e1 + En_e2 [eV]", "En_e3 [eV]");
	}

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

	fEne = std::vector<TH1I*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
		hname = "En_" + electron_short + (i+1);
		htitle = "Energy " + electron_long + " " + (i+1);
		fEne[i] = MakeH1<TH1I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder);
	}
	
	htitle = "Energy sum vs. Longitudinal momentum of " + electron_long + "s";
	hxtitle = "Pz_" + electron_short + " [a.u.]";
	fPz_en = MakeH2<TH2I> ("Pz_en", htitle, electron_hist_plong_bins, electron_hist_plong_min, electron_hist_plong_max, hist_esum_bins, hist_esum_min, hist_esum_max, folder, hxtitle, "E_sum [eV]");
	
	hname = "TOF_" + ion_short + "_" + electron_short + "Esum";
	htitle = "Z-direction: " + ion_long + " TOF vs. " + electron_long + " sum momentum";
	hxtitle = "TOF_" + ion_short + " [ns]";
	hytitle = "E_" + electron_short + " [eV]";
	fTofr_Esum = MakeH2<TH2I> (hname, htitle, ion_hist_tof_bins, ion_hist_tof_min, ion_hist_tof_max, hist_esum_bins, hist_esum_min, hist_esum_max, folder, hxtitle, hytitle);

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

	// Histograms with energy sum condition
	folder = basefolder + "/con_es";

	hname = "Pxy_" + ion_short + "_con_es";
	htitle = ion_long + " - transversal momentum with energy sum condition";
	fPxy_con_es = MakeH2<TH2I> (hname, htitle, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, folder, "P_x [a.u.]", "P_y [a.u.]");

	hname = "Pz_" + ion_short + "_con_es";
	htitle = ion_long + " - longitudinal momentum with energy sum condition";
	fPz_con_es = MakeH1<TH1I> (hname, htitle, ion_hist_plong_bins, ion_hist_plong_min, ion_hist_plong_max, folder, "P_z [a.u.]");

	hname = "Pz_" + ion_short + "_con_es_diff";
	htitle = ion_long + " - longitudinal momentum difference with/wo energy sum condition";
	fPz_con_es_diff = MakeH1<TH1I> (hname, htitle, ion_hist_plong_bins, ion_hist_plong_min, ion_hist_plong_max, folder, "P_z [a.u.]");

	fEne_con_es = std::vector<TH1I*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
		hname = "En_" + electron_short + (i+1) + "con_es";
		htitle = "Energy " + electron_long + " " + (i+1);
		fEne_con_es[i] = MakeH1<TH1I> (hname, htitle, electron_hist_energy_bins, electron_hist_energy_min, electron_hist_energy_max, folder);
	}



	cout << "**** TRemiCalcProc: Created histograms" << endl;


  //------------------------//
  // Creation of conditions //
  //------------------------//

	fcon_psum= MakeWinCon("c_psum", "Condition momentum sum", hist_sum_plong_min, hist_sum_plong_max, "Pzsum", "Calc");
	fcon_esum= MakeWinCon("c_esum", "Condition Energy sum", hist_esum_min, hist_esum_max, "E_sum", "Calc");
	
	Double_t pzvalues[11];
	for (i=0; i<=10; i++)
		pzvalues[i]=0;
	fcon_res = MakeWinConArray("c_en_res", 5, pzvalues, pzvalues, "Pz_en", "Calc");

	TString cname, ctitle;
	fcon_ene = std::vector<TGo4WinCond*> (mNumElec);
	for (i=0; i<mNumElec; i++)
	{
		cname = "c_en" + electron_short + (i+1);
		ctitle = "Condition " + electron_long + " " + (i+1);
		hname = "En_" + electron_short + (i+1);
		fcon_ene[i] = MakeWinCon(cname, ctitle, electron_hist_energy_min, electron_hist_energy_max, hname, "Calc");
	}

	cout << "**** TRemiCalcProc: Created conditions" << endl;

	//--------------------------//
	//     Create pictures      //
	//--------------------------//

	// picture for ion momentum vs energy sum
	fPi_Esum_Pic = MakePicture("Momentum Calib","Spectra for momentum calibration","Analysis",2,3);
	AddHistToPicture(fPxr_Pxesum, fPi_Esum_Pic, 0, 0);
	AddHistToPicture(fPyr_Pyesum, fPi_Esum_Pic, 0, 1);
	AddHistToPicture(fPzr_Pzesum, fPi_Esum_Pic, 0, 2);
	AddCondToPicture(fcon_psum, fPi_Esum_Pic, 1, 0);
	AddHistToPicture(fEn_pz, fPi_Esum_Pic, 1, 1);
	AddCondToPicture(fcon_esum, fPi_Esum_Pic, 1, 2);
	TF1* diag[3]; // line
	TString linename;
	for(Long_t i=0; i<3;i++)
	{
		linename = "line"; linename += i;
		diag[i] = new TF1(linename,"[0]*x",-mHistPsumMax,mHistPsumMax);
		diag[i]->SetParameter(0, TMath::Tan(TMath::DegToRad()*-45));
		diag[i]->SetLineWidth(1);
		fPi_Esum_Pic->Pic(0,i)->AddSpecialObject(diag[i],"same");
	}
	
	
	cout << "**** TRemiCalcProc: Created pictures" << endl;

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

	mMomSum = new TRemiPxyz (kTRUE);
	mMomSumElec = new TRemiPxyz (kTRUE);
	mMomProj = new TRemiPxyz(0, 0, 0, kTRUE);

	fMomElec = new TRemiCalcProcMomentum (fConfigFile, "electrons");
	fMomIon = new TRemiCalcProcMomentum (fConfigFile, "ions");

	// Create Dissociation handler if required
	if (mUseDissociation)
		fDissociation = new TRemiCalcProcDiss (fConfigFile);

	// The following line can be uncommented to execute the parameter and condition setting macro conpar_online.C
	if(mUseConparOnline)
	{
		gROOT->ProcessLine(".x conpar_online.C()");
		cout << "**** TRemiCalcProc: conpar_online macro read!" << endl;
	}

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

/**
 * \brief Main event processing routine of the Calc step
 */
Bool_t TRemiCalcProc::BuildEvent(TGo4EventElement* dest)
{
	fInput  = (TRemiUnpackEvent*) GetInputEvent();
	fInput->CheckSizes(mNumElec, mNumIon);
	fOutput = dynamic_cast<TRemiCalcEvent*> (dest);
	fOutput->CheckSizes(mNumElec, mNumIon);
	
	Bool_t valid=kFALSE;

	if (fInput->IsValid())
	{

		Int_t i;
		Float_t energy_sum, energy_dep;
		
		//-----------------//
		// Read input data //
		//-----------------//
		//initialize projectile momentum
		mMomProj->SetZ(fParaCalc->P_Proj);
		
		for(i=0; i<mNumElec; i++)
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
			if (fInput->fiFlagr[i])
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
		fXYr_scaled->Fill( mPosIon[0].X() - fParaMomIon->shiftX, mPosIon[0].Y() - fParaMomIon->shiftY );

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

		// Energy spectra
		for (i=0; i<mNumElec; i++)
			fEne[i]->Fill(mMomElec[i].Energy());

		//----------------------------------------//
		// spectra with valid triple coincidences //
		//----------------------------------------//
		
		// check validity of particle coincindence
		valid=kTRUE;
		for (i=0; i<mNumElec; i++)
		{
			valid *= mMomElec[i].Enabled();
			if( (fParaCalc->P_Proj) != 0 )
				valid *= (mMomElec[i].Z() < fParaCalc->P_Proj);
		}
		for (i=0; i<mNumIon; i++)
		{
			valid *= mMomIon[i].Enabled();
		}

		if (valid)
		{
			// Sum of electron momenta and energy
			mMomSumElec->SetXYZ(0,0,0);
			energy_sum = 0;
			energy_dep = 0;
			for(i=0; i<mNumElec; i++)
			{
				*mMomSumElec += mMomElec[i];
				energy_sum += mMomElec[i].Energy();
				energy_dep = mMomProj->Energy() - energy_sum;
			}
			*mMomSumElec -= *mMomProj;
			*mMomSum = *mMomSumElec + mMomIon[0]; // Sum of all momenta

			// Fill Momentum sum spectra
			fPx_Pxsum->Fill(mMomSum->X(), mMomIon[0].X());
			fPy_Pysum->Fill(mMomSum->Y(), mMomIon[0].Y());
			fPx_sum->Fill(mMomSum->X());
			fPy_sum->Fill(mMomSum->Y());
			fPz_Pzsum->Fill(mMomSum->Z(), mMomIon[0].Z());
			fPz_sum->Fill(mMomSum->Z());
			fPxr_Pxesum->Fill(mMomSumElec->X(), mMomIon[0].X());
			fPyr_Pyesum->Fill(mMomSumElec->Y(), mMomIon[0].Y());
			fPzr_Pzesum->Fill(mMomSumElec->Z(), mMomIon[0].Z());
			fTofr_Esum->Fill(mTofIon[0], energy_sum);

			// Fill energy sum related histograms
			if(fcon_psum->Test(mMomSum->Z()) && mNumElec>1)
			{
				fE_sum_cpsum->Fill(energy_sum);
				if( (fcon_res->At(0)->Test(mMomElec[0].Z()) || fcon_res->At(1)->Test(mMomElec[0].Z()) ||
					fcon_res->At(2)->Test(mMomElec[0].Z()) || fcon_res->At(3)->Test(mMomElec[0].Z()) ||
					fcon_res->At(4)->Test(mMomElec[0].Z())) &&
					(fcon_res->At(0)->Test(mMomElec[1].Z()) || fcon_res->At(1)->Test(mMomElec[1].Z()) ||
					fcon_res->At(2)->Test(mMomElec[1].Z()) || fcon_res->At(3)->Test(mMomElec[1].Z()) ||
					fcon_res->At(4)->Test(mMomElec[1].Z())) )
						fE_sum_cres->Fill(energy_sum);
				for (i=0; i<mNumElec; i++)
				{
					fPz_en->Fill(mMomElec[i].Z(), energy_sum);
					fEn_pz->Fill(energy_sum, mMomElec[i].Z());
					fEn_px->Fill(energy_sum, mMomElec[i].X());
					fEn_py->Fill(energy_sum, mMomElec[i].Y());
				}
				fEn1_En2->Fill(mMomElec[0].Energy(), mMomElec[1].Energy());
			}
			// -------------------------
			fE_sum->Fill(energy_sum);
			fE_bind->Fill(energy_dep);
			// -------------------------
		
			// --------------------------
			// triple electron energy sum
			if(mNumElec==3 && mMomElec[2].Enabled())
			{
			  fE_sum_triple->Fill(mMomElec[0].Energy() + mMomElec[1].Energy() + mMomElec[2].Energy());
			  fEn1_En2_En3->Fill(mMomElec[0].Energy() + mMomElec[1].Energy(), mMomElec[2].Energy());
			}
			// --------------------------

			if (fcon_esum->Test(energy_sum))
			{
				fPxy_con_es->Fill(mMomIon[0].X(), mMomIon[0].Y());
				fPz_con_es->Fill(mMomIon[0].Z());
				for(i=0;i<mNumElec;i++)
				  fEne_con_es[i]->Fill(mMomElec[i].Energy());
				// fill long momentum difference spectrum w-w/o energy sum condition
				fPz_con_es_diff->Fill(mMomIon[0].Z(),-1);
			}else fPz_con_es_diff->Fill(mMomIon[0].Z());

			// other histograms
// 			fRad_e2[0]->Fill(mPosElec[0].R());
// 			fRad_e2[1]->Fill(mPosElec[1].R());

			// Analyse dissociation
			if (mUseDissociation)
			{
				fDissociation->AnalyseDissociation(mMomIon, mMomElec);
			}

		//----------------------------//
		// Write data to output event //
		//----------------------------//
			for(i=0;i<mNumElec;i++)
			{
				fOutput->fiFlage[i] = mMomElec[i].Enabled();
				fOutput->fiPxe[i] = mMomElec[i].X();
				fOutput->fiPye[i] = mMomElec[i].Y();
				fOutput->fiPze[i] = mMomElec[i].Z();
				fOutput->fiRe[i] = mPosElec[i].R();
			}
			for(i=0; i<mNumIon; i++)
			{
				fOutput->fiFlagr[i] = mMomIon[i].Enabled();;
				fOutput->fiPxr[i] = mMomIon[i].X();
				fOutput->fiPyr[i] = mMomIon[i].Y();
				fOutput->fiPzr[i] = mMomIon[i].Z();
			}
			if (fcon_esum->Test(energy_sum) && fcon_psum->Test(mMomSum->Z()))
			{
				valid = kTRUE;	// NOTE: events are not stored until kTRUE is set
			}else{
				valid = kFALSE;	// NOTE: events are not stored until kTRUE is set
			}
			fOutput->SetValid(valid);
		} // triple coincidences
	} //  if (inputevt->IsValid())
	return valid;
} // Calc Event Processor

//----------------------------END OF GO4 SOURCE FILE ---------------------



