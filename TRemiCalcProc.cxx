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
        :TGo4EventProcessor(name)
{
    TString basefolder = "Calc", folder, hname, htitle, hxtitle, hytitle, basename, fieldname, paraname;
    Long_t i;

    cout << "**** TRemiCalcProc: Create" << endl;

    //----------------------------------------------------//
    // Load options and constants from configuration file //
    //----------------------------------------------------//

    ConfigFile *CalcConf = new ConfigFile("Calc.conf");

    mNumIon = CalcConf->read ("num_ions", 1);
    mNumElec = CalcConf->read ("num_electrons", 2);

    TString parname_global = CalcConf->read<std::string> ("calc_parname_global", "Par analysis global");

    mUseDissociation = CalcConf->read ("use_dissociation", false);

    // Constants for energy sum spectra
    Double_t hist_esum_min = CalcConf->read ("calc_hist_esum_min", 0.);
    Double_t hist_esum_max = CalcConf->read ("calc_hist_esum_max", 250.);

    // Constants for momentum sum spectra
    Double_t hist_sum_plong_min = CalcConf->read ("calc_hist_sum_plong_min", -1.);
    Double_t hist_sum_plong_max = CalcConf->read ("calc_hist_sum_plong_max", 1.);


    // Constants for ion momentum spectra
    basename = "calc_ions_";

    fieldname = basename + "shortname";
    TString ion_short = CalcConf->read<TString> (fieldname.Data(), "r");
    fieldname = basename + "longname";
    TString ion_long = CalcConf->read<std::string> (fieldname.Data(), "recoil ion");

    fieldname = basename + "hist_plong_min";
    Double_t ion_hist_plong_min = CalcConf->read(fieldname.Data(), -1.);
    fieldname = basename + "hist_plong_max";
    Double_t ion_hist_plong_max = CalcConf->read(fieldname.Data(), 1.);
    fieldname = basename + "hist_plong_bins";
    Int_t ion_hist_plong_bins = CalcConf->read(fieldname.Data(), 100);

    fieldname = basename + "hist_ptrans_max";
    Double_t ion_hist_ptrans_max = CalcConf->read(fieldname.Data(), 1.);
    fieldname = basename + "hist_ptrans_bins";
    Int_t ion_hist_ptrans_bins = CalcConf->read(fieldname.Data(), 100);

    fieldname = basename + "hist_tof_min";
    Double_t ion_hist_tof_min = CalcConf->read(fieldname.Data(), 0.);
    fieldname = basename + "hist_tof_max";
    Double_t ion_hist_tof_max = CalcConf->read(fieldname.Data(), 5000.);
    fieldname = basename + "hist_tof_bins";
    Int_t ion_hist_tof_bins = CalcConf->read(fieldname.Data(), 1000);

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

    // Energy spectra
    folder = basefolder + "/energy";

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

    // Histograms with energy sum condition
    folder = basefolder + "/con_es";

    hname = "Pxy_" + ion_short + "_con_es";
    htitle = ion_long + " - transversal momentum with energy sum condition";
    fPxy_con_es = MakeH2<TH2I> (hname, htitle, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, 2*ion_hist_ptrans_bins, -ion_hist_ptrans_max, ion_hist_ptrans_max, folder, "P_x [a.u.]", "P_y [a.u.]");

    hname = "Pz_" + ion_short + "_con_es";
    htitle = ion_long + " - longitudinal momentum with energy sum condition";
    fPz_con_es = MakeH1<TH1I> (hname, htitle, ion_hist_plong_bins, ion_hist_plong_min, ion_hist_plong_max, folder, "P_z [a.u.]");

    cout << "**** TRemiCalcProc: Created histograms" << endl;


    //------------------------//
    // Creation of conditions //
    //------------------------//

    fcon_psum= MakeWinCon("c_psum", "Condition momentum sum", hist_sum_plong_min, hist_sum_plong_max, "Pzsum", "Calc");
    fcon_esum= MakeWinCon("c_esum", "Condition Energy sum", hist_esum_min, hist_esum_max, "E_sum", "Calc");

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

    mMomSum = new TRemiPxyz (kTRUE);
    mMomSumElec = new TRemiPxyz (kTRUE);
    mMomProj = new TRemiPxyz(0, 0, fParaCalc->P_Proj, kTRUE);

    fMomElec = new TRemiCalcProcMomentum (CalcConf, "electrons");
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
        fTr_input->Fill(mTofIon[0]);
        fXYr_input->Fill(mPosIon[0]->X(), mPosIon[0]->Y());
        fXYr_scaled->Fill( mPosIon[0]->X() - fParaMomIon->shiftX, mPosIon[0]->Y() - fParaMomIon->shiftY );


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
            fEne[i]->Fill(mMomElec[i]->Energy());


        //-------------------------------------------//
        // spectra with coincidences and sum spectra //
        //-------------------------------------------//

        // Here the condition has to be applied which is counted as a useful coincidence
        // The Default setting is: There must be one ion momentum object and one electron momentum object and the electron must satisfy an Energy condition
        if ( mMomIon[0]->Enabled() && mMomElec[0]->Enabled() && fcon_ene[0]->Test(mMomElec[0]->Energy()) )
        {
            // Calculation of momentum sum. Change this if necessary
            *mMomSumElec = *mMomProj * (-1); // First set electron momentum sum to the negative projetile momentum (can be zero)
            for (i=0; i<mNumElec; i++)
                *mMomSumElec += *mMomElec[i]; // Add all electron's momenta to it

            *mMomSum = *mMomSumElec;
            for (i=0; i<mNumIon; i++)
                *mMomSum += *mMomIon[i]; // Sum of all momenta: Add all ion's momenta to the electron momentum sum

            // Fill Momentum sum spectra
            fSumSpectra->FillMomentumSumSpectra(mMomSumElec, mMomSum, mMomIon[0]);

            // Calculate energy sum. Change this if necessary
            energy_sum = 0;
            for (i=0; i<mNumElec; i++)
                energy_sum += mMomElec[i]->Energy();

            // Fill Energy sum spectra
            fSumSpectra->FillEnergySumSpectra(energy_sum, mMomSum, mMomElec);

            // Fill spectrum comparing the first to electrons' energies
            if ( (mNumElec>1) && mMomElec[0]->Enabled() && mMomElec[1]->Enabled() )
                fEn1_En2->Fill(mMomElec[0]->Energy(), mMomElec[1]->Energy());

            // Fill spectra with energy sum condition
            if (fcon_esum->Test(energy_sum))
            {
                fPxy_con_es->Fill(mMomIon[0]->X(), mMomIon[0]->Y());
                fPz_con_es->Fill(mMomIon[0]->Z());
            }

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
                poutevt->fiFlage[i] = mMomElec[i]->Enabled();
                poutevt->fiPxe[i] = mMomElec[i]->X();
                poutevt->fiPye[i] = mMomElec[i]->Y();
                poutevt->fiPze[i] = mMomElec[i]->Z();
                poutevt->fiRe[i] = mPosElec[i]->R();
            }
            for (i=0; i<mNumIon; i++)
            {
                poutevt->fiFlagr[i] = mMomIon[i]->Enabled();;
                poutevt->fiPxr[i] = mMomIon[i]->X();
                poutevt->fiPyr[i] = mMomIon[i]->Y();
                poutevt->fiPzr[i] = mMomIon[i]->Z();
            }
            if (fcon_esum->Test(energy_sum) && fcon_psum->Test(mMomSum->Z()))
                valid = kTRUE;       // events are not stored until kTRUE is set

			poutevt->SetValid(valid);
        } // coincidences
    } //  if (inputevt->IsValid())
    return valid;
} // Calc Event Processor

//----------------------------END OF GO4 SOURCE FILE ---------------------



