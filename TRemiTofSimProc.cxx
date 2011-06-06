//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This is the main processing file for the ExtractMBS step
//----------------------------------------------------------------
#include "TRemiTofSimProc.h"

#include "TMath.h"
#include "TClass.h"


/**
 * \brief Default constructor. Not usable!
 */
TRemiTofSimProc::TRemiTofSimProc ()
: TGo4EventProcessor()
{
}

/**
 * \brief Constructor to be used
 */
TRemiTofSimProc::TRemiTofSimProc(const char* name)
: TGo4EventProcessor(name), TRemiIncludeFunctions("cTofSim.conf")
{
	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//
	
	//-------------------//
	// Create histograms //
	//-------------------//
	
	
	//-------------------//
	// Create parameters //
	//-------------------//
	
	//----------------------//
	// Create other objects //
	//----------------------//
	
	
	gROOT->ProcessLine(".x conpar_online.C()");
}

/**
 * \brief Destructor
 */
TRemiTofSimProc::~TRemiTofSimProc ()
{
}

/**
* \brief Check Event Class
*/
Bool_t TRemiTofSimProc::CheckEventClass(TClass* ul)
{
	return ul->InheritsFrom(TRemiExtractEvent::Class());
}


/**
 * \brief Main processing function: Extract the raw data from the MBS event
 *
 * NOTE: This is not universal but the matched counterpart of the f_user.c program running on the MBS stream servers for reaction microscope data acquisition
 */
Bool_t TRemiTofSimProc::BuildEvent(TGo4EventElement* dest)
{

	fInput = dynamic_cast<TGo4MbsEvent*> (GetInputEvent());
	
	fOutput = dynamic_cast<TRemiExtractEvent*> (dest);
	
	
	return 1;
}

