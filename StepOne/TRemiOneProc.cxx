//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.0
//
//		This is the main processing file for the ExtractMBS step
//----------------------------------------------------------------
#include "TRemiOneProc.h"

#include "../EventElement/TRemiOneEvent.h"

#include "TGo4WinCond.h"
#include "TGo4MbsEvent.h"

#include "TClass.h"
#include "TH1.h"

#include <algorithm>
#include <cstdlib>

/**
 * \brief Default constructor. Not usable!
 */
TRemiOneProc::TRemiOneProc ()
: TGo4EventProcessor()
{
}

/**
 * \brief Constructor to be used
 */
TRemiOneProc::TRemiOneProc(const char* name)
: TGo4EventProcessor(name), TRemiIncludeFunctions(ONECONFIG),
fRandom(0)
{
	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//

// 	mNumAdcChan = fConfigFile->read ("num_adc_chan", 16);

	//-------------------//
	// Create histograms //
	//-------------------//

	TString hname, htitle, folder, basefolder = "";



	//-------------------//
	// Create conditions //
	//-------------------//


	// Enable rescaling of Fill 'n' Go histograms
	EnableRescaleFillToHist();
	
}

/**
 * \brief Destructor
 */
TRemiOneProc::~TRemiOneProc ()
{
}

/**
* \brief Check Event Class
*/
Bool_t TRemiOneProc::CheckEventClass(TClass* ul)
{
	return ul->InheritsFrom(TRemiOneEvent::Class());
}


/**
 * \brief Main processing function: 
 */
Bool_t TRemiOneProc::BuildEvent(TGo4EventElement* dest)
{

	fInput = dynamic_cast<TGo4MbsEvent*> (GetInputEvent());
	
	fOutput = dynamic_cast<TRemiOneEvent*> (dest);

		
	return 1;
}

ClassImp (TRemiOneProc);
