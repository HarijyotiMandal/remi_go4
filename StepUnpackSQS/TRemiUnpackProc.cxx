//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		This is the main processing file for the Unpack step
//----------------------------------------------------------------

#include "TRemiUnpackProc.h"

#include "../EventElement/TRemiUnpackEvent.h"
#include "../EventElement/TSQSRemiRawEvent.h"

#include "TGo4Log.h"
#include "TGo4PolyCond.h"
#include "TGo4WinCond.h"

#include "TH1.h"
#include "TH2.h"
#include "TClass.h"
#include "TROOT.h"

/**
 * \brief Default constructor, not used
 */
TRemiUnpackProc::TRemiUnpackProc() :
  TGo4EventProcessor()
{
}

/**
 * \brief Principal constructor, used in TRemiUnpackFact.cxx
 */
TRemiUnpackProc::TRemiUnpackProc(const char* name) :
TGo4EventProcessor(name), TRemiIncludeFunctions(UNPACKCONFIG)
{
	TGo4Log::LogfileEnable(kTRUE);
	std::cout << "**** TRemiUnpackProc: Create" << std::endl;

	// Definitions
	TString basefolder = "Unpack", folder, hname, htitle, cname, ctitle, fieldname, basename;
	
} // end of constructor

/**
 * \brief Destructor
 */
TRemiUnpackProc::~TRemiUnpackProc()
{
}

/**
 * \brief Check Event Class
 */
Bool_t TRemiUnpackProc::CheckEventClass(TClass* ul)
{
   return ul->InheritsFrom(TRemiUnpackEvent::Class());
}

/**
 * \brief Main event processing routine of the Unpack step
 */
Bool_t TRemiUnpackProc::BuildEvent(TGo4EventElement* dest)
{

	UInt_t j;

	fOutput = dynamic_cast<TRemiUnpackEvent*> (dest);

	fInput = dynamic_cast<TSQSRemiRawEvent*> (GetInputEvent());

	Bool_t valid=kTRUE;
		
	if (valid)
	{
		for (TRemiDetectorHit thisHit : fInput->fiIonHits)
			fOutput->AddIon(thisHit);
		for (TRemiDetectorHit thisHit : fInput->fiElectronHits)
			fOutput->AddElectron(thisHit);

		fOutput->fiDelay = fInput->fiDelay;
		fOutput->fiIntensity = fInput->fiIntensity;
		fOutput->fiPhotonEnergy = fInput->fiPhotonEnergy;
		fOutput->fiMinibunchIndex = fInput->fiMinibunchIndex;
		fOutput->fiPulseID = fInput->fiPulseID;
	}
	
	fOutput->SetValid(valid);
  return valid;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------
