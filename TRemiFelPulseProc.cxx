//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This is the main processing file for the ExtractMBS step
//----------------------------------------------------------------
#include "TRemiFelPulseProc.h"

#include "TClass.h"


/**
 * \brief Default constructor. Not usable!
 */
TRemiFelPulseProc::TRemiFelPulseProc ()
: TGo4EventProcessor()
{
}

/**
 * \brief Constructor to be used
 */
TRemiFelPulseProc::TRemiFelPulseProc(const char* name)
: TGo4EventProcessor(name), TRemiIncludeFunctions("cExtractMbs.conf")
{
	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//
	
	mNumPoints = fConfigFile->read("num_input_points", 10);
	Double_t input_points_frequency_diff = fConfigFile->read("input_points_frequency_diff", 1.);

	//-------------------//
	// Create histograms //
	//-------------------//
	
	//-------------------//
	// Create parameters //
	//-------------------//
	fParaInput = MakeParam<TRemiGaussParameter>("Par Input Gauss", "");
	fParaTimeFilter = MakeParam<TRemiGaussParameter>("Par Time Filter", "");
	
	//----------------------//
	// Create other objects //
	//----------------------//
	
	mFrequencyAxis = std::vector<Double_t>(mNumPoints);
	mTimeAxis = std::vector<Double_t>(mNumPoints);
	mSpectralIntensity = std::vector<Double_t>(mNumPoints);
	mSpectralEfield = std::vector<TComplex>(mNumPoints);
	mTemporalEfield = std::vector<TComplex>(mNumPoints);
	mTimeFilter = std:: vector<Double_t>(mNumPoints);
	for (Int_t i =0; i<mNumPoints; i++)
	{
		mFrequencyAxis[i] = -.5 * mNumPoints * input_points_frequency_diff + i * input_points_frequency_diff;
	}
	
}

/**
 * \brief Destructor
 */
TRemiFelPulseProc::~TRemiFelPulseProc ()
{
}

/**
* \brief Check Event Class
*/
Bool_t TRemiFelPulseProc::CheckEventClass(TClass* ul)
{
	return ul->InheritsFrom(TRemiExtractEvent::Class());
}


/**
 * \brief Main processing function: Extract the raw data from the MBS event
 *
 * NOTE: This is not universal but the matched counterpart of the f_user.c program running on the MBS stream servers for reaction microscope data acquisition
 */
Bool_t TRemiFelPulseProc::BuildEvent(TGo4EventElement* dest)
{

	fInput = dynamic_cast<TGo4MbsEvent*> (GetInputEvent());
	
	fOutput = dynamic_cast<TRemiExtractEvent*> (dest);
	
	
	
	return 1;
}

