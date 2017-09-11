
//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		This is the main header file for the Unpack step
//----------------------------------------------------------------

#ifndef TRemiUNPACKPROCESSOR_H
#define TRemiUNPACKPROCESSOR_H

#define UNPACKCONFIG "cUnpack.conf"

#include "TRemiUnpackProcTof.h"

#include "../Core/Point/TRemiDetectorHit.h"
#include "../Core/TRemiIncludeFunctions.h"

#include "TGo4EventProcessor.h"

#include "TString.h"
#include "Rtypes.h"

#include <vector>

class TRemiUnpackParameter;
class TRemiUnpackProcPos;
class TRemiUnpackProcDelay;
class TRemiUnpackEvent;
class TRemiExtractEvent;

class ConfigFile;

class TH1I;
class TH1F;
class TH2I;


/**
 * \brief Main object for the Unpack step
 */
class TRemiUnpackProc : public TGo4EventProcessor, public TRemiIncludeFunctions
{
	public:
		TRemiUnpackProc() ;
		TRemiUnpackProc(const char* name);
		virtual ~TRemiUnpackProc() ;
		virtual Bool_t BuildEvent(TGo4EventElement* dest);
		/** This method checks if event class is suited for the source */
		virtual Bool_t CheckEventClass(TClass* ul);
		
		Float_t	GetStreakCam();
		Float_t	GetCrossCorr();
		Float_t	GetBam();
		Float_t	GetStreakCamFast();

		
	private:
		TRemiUnpackParameter*	fParaUnpack; ///< Global parameter settings for the Unpack step
		
		TRemiUnpackProcPos* fElectron; ///< Produces time-of-flight and position for electrons
		TRemiUnpackProcPos* fRecoil; ///< Produces time-of-flight and position for electrons
		
		TString mDetElec;	///< Type of electron detector
		TString mDetIon;	///< Type of ion detector
		
		
	// electron related objects
		std::vector<TRemiDetectorHit>	mHit_e;	///< Position of the electrons
	
	// Ion related objects
		std::vector<TRemiDetectorHit>	mHit_r;	///< Position of the ions
		
	// Delay related objects
		TRemiUnpackProcDelay* fDelay;	///< Handles calibration of Delay stage signal
		Bool_t	mUseDelay;	///< Is a delay stage employed?
		Float_t mDelayPP;	///< Value of the pump-probe delay
		
	// Interferometer related objects
		Int_t mAdcHeNeInterf1;	///< ADC Channel of the first HeNe interferometer 
		Float_t mHeNeInterf1;	///< Value of the first HeNe interferometer 
		Int_t mAdcHeNeInterf2;	///< ADC Channel of the second HeNe interferometer 
		Float_t mHeNeInterf2;	///< Value of the second HeNe interferometer 
		Int_t mAdcTestInterf;	///< ADC Channel of the in chamber interferometer 
		Float_t mTestInterf;	///< Value of the in chamber interferometer 

	// other objects
		
		TH1I          *fOutputValid; ///< Count valid output events
		
		TRemiExtractEvent*	fInput;	///< Input event
		TRemiUnpackEvent* fOutput; ///< Output event
		

	//Time dependence histograms
	
	// Interferometer related histograms
	TH2I* fHeNeInterf1_delay; ///< Display HeNe interferometer 1 value vs. delay
	TH2I* fHeNeInterf2_delay; ///< Display HeNe interferometer 2 value vs. delay
	TH2I* fTestInterf_delay; ///< Display test interferometer value vs. delay
	
	
	// Delay dependent histograms
	TH2I*	fToFi_Delay;		///< Display ion ToF vs delay
	TH2I*   fToFe_Delay;		///< Display electron ToF vs. delay
	
	
	ClassDef(TRemiUnpackProc, 1);
};

#endif //TONLUNPACKPROCESSOR_H

//----------------------------END OF GO4 SOURCE FILE ---------------------
