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
#include "TRemiFinishProc.h"

#include "ConfigFile.h"

#include "Riostream.h"

#include "TH1.h"
#include "TH2.h"

#include "TGo4WinCond.h"
#include "TGo4CondArray.h"
#include "TGo4PolyCond.h"

#include "TRemiFinishEvent.h"
#include "TRemiCalcEvent.h"
#include "TRemiPxyz.h"
#include "TRemiFinishParameter.h"
#include "TRemiFinishProcAlign.h"

#include "TClass.h"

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

    ConfigFile *FinishConfig = new ConfigFile ("Finish.conf");
    mNumElec = FinishConfig->read ("num_electrons", 1);
    mNumIon = FinishConfig->read ("num_ions", 1);

    // here you can read any other property from the Finish.conf config file

    cout << "**** TRemiFinishProc: Loaded configuration settings" << endl;


    //------------------------//
    // Creation of parameters //
    //------------------------//

    fParafdcs = MakeParam<TRemiFinishParameter> ("Par finish", "Finish Parameter");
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

    Pr = std::vector<TRemiPxyz*> (mNumIon);
    for (i=0; i<mNumIon; i++)
        Pr[i] = new TRemiPxyz (kTRUE);
    Pe = std::vector<TRemiPxyz*> (mNumElec);
    for (i=0; i<mNumElec; i++)
        Pe[i] = new TRemiPxyz (kTRUE);
    Po = new TRemiPxyz (0, 0, fParafdcs->P_Proj, kTRUE);
    Pq = new TRemiPxyz (kTRUE);
    mNormal = new TRemiPxyz (kTRUE);
    mNormalScat = new TRemiPxyz (0, 1, 0, kTRUE);
    mPkick = new TRemiPxyz (kTRUE);
    mRadiusE = std::vector<Double_t> (mNumElec);
		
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
            Pe[i]->SetXYZ (fInput->fiPxe[i], fInput->fiPye[i], fInput->fiPze[i]);
            Pe[i]->SetEnabled (fInput->fiFlage);
            mRadiusE[i] = fInput->fiRe[i];
        }

        // ions
        for (i=0; i<mNumIon; i++)
        {
            Pr[i]->SetXYZ(fInput->fiPxr[0], fInput->fiPyr[0], fInput->fiPzr[0]);
            Pr[i]->SetEnabled(fInput->fiFlagr[0]);
        }

        // Now you have all particles' momenta as 3 dimensional vector objects. And you can do with them whatever you like...


        poutevt->SetValid(kTRUE);       // events are not stored until kTRUE is set

    } //  if (fInput->IsValid())
    return 0;
} // Fin Processor

//----------------------------END OF GO4 SOURCE FILE ---------------------


//----------------------------END OF GO4 SOURCE FILE ---------------------

