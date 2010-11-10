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
    TString hname, htitle, folder, basefolder = "Fin";

    cout << "**** TRemiFinishProc: Create" << endl;

    //---------------------------------------//
    // Initialise constants from Config file //
    //---------------------------------------//

    ConfigFile *FinishConf = new ConfigFile ("Finish.conf");
    mNumElec = FinishConf->read ("num_electrons", 1);
    mNumIon = FinishConf->read ("num_ions", 1);

    // here you can read any other property from the Finish.conf config file

    cout << "**** TRemiFinishProc: Loaded configuration settings" << endl;


    //------------------------//
    // Creation of parameters //
    //------------------------//

    fParaFinish = MakeParam<TRemiFinishParameter> ("Par finish", "Finish");
    cout << "**** TRemiFinishProc: Created parameter object 'Par finish'" << endl;

    //------------------------//
    // Creation of Histograms //
    //------------------------//

    // create any histograms here. Please not that you have to define them in the .h file!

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


        poutevt->SetValid(kTRUE);       // events are not stored until kTRUE is set

    } //  if (fInput->IsValid())
    return valid;
} // Finish Processor

