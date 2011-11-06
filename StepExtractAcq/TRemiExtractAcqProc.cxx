//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This is the main processing file for the ExtractMBS step
//----------------------------------------------------------------
#include "TRemiExtractAcqProc.h"

#include "../EventElement/TRemiExtractEvent.h"

#include "../Core/Extern/ConfigFile.h"

#include "TClass.h"


/**
 * \brief Default constructor. Not usable!
 */
TRemiExtractAcqProc::TRemiExtractAcqProc ()
: TGo4EventProcessor()
{
}

/**
 * \brief Constructor to be used
 */
TRemiExtractAcqProc::TRemiExtractAcqProc(const char* name)
: TGo4EventProcessor(name), TRemiIncludeFunctions(ACQIRISCONFIG)
{
	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//

	mNumAdcChan = fConfigFile->read ("num_adc_chan", 16);
	mNumTdcChan = fConfigFile->read ("num_tdc_chan", 16);
	mNumTdcHits = fConfigFile->read ("num_tdc_hits", 10);
	
}

/**
 * \brief Destructor
 */
TRemiExtractAcqProc::~TRemiExtractAcqProc ()
{
}

/**
* \brief Check Event Class
*/
Bool_t TRemiExtractAcqProc::CheckEventClass(TClass* ul)
{
	return ul->InheritsFrom(TRemiExtractEvent::Class());
}


/**
 * \brief Main processing function: Actually just passes the data from TRemiAcqirisEventSource to the next step
 */
Bool_t TRemiExtractAcqProc::BuildEvent(TGo4EventElement* dest)
{

	fInput = dynamic_cast<TRemiExtractEvent*> (GetInputEvent());
	
	fOutput = dynamic_cast<TRemiExtractEvent*> (dest);
	fOutput->CheckSizes(mNumAdcChan, mNumTdcChan, mNumTdcHits);
	
	for (Int_t i=0; i<mNumAdcChan; i++)
		fOutput->fiADC[i] = fInput->fiADC[i];
	
	for (Int_t i=0; i<mNumTdcChan; i++)
	{
		fOutput->fiTdcHits[i] = fInput->fiTdcHits[i];
		if (fOutput->fiTdcHits[i] > mNumTdcHits)
		{
			mNumTdcHits += 10;
			fOutput->CheckSizes(mNumAdcChan, mNumTdcChan, mNumTdcHits);
		}
		for (Int_t j=0; j<fOutput->fiTdcHits[i]; j++)
			fOutput->fiTDC[i][j] = fInput->fiTDC[i][j];
	}
	
	return 1;
}

