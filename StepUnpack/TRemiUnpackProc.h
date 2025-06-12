
//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		This is the main header file for the Unpack step
//----------------------------------------------------------------

#ifndef GUARD_TREMI_UNPACK_PROC_H
#define GUARD_TREMI_UNPACK_PROC_H

#define UNPACKCONFIG "cUnpack.conf"

#include "TRemiUnpackProcTof.h"

#include "../Core/Point/TRemiDetectorHit.h"
#include "../Core/TRemiIncludeFunctions.h"
#include "../Core/Rolling/TRemiRollingRatio.h"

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
		Float_t mDelay;	///< Value of the a.c. delay
		Int_t mMbIndex;		///Value of Minibunch Index

	// other objects
		
		TH1I          *fOutputValid; ///< Count valid output events
		
		TRemiExtractEvent*	fInput;	///< Input event
		TRemiUnpackEvent* fOutput; ///< Output event
		
		Int_t mAdcChanMbIndex; ///Mb-Index of single shot event
		
		TH1I*	fHistMbIndex;	///< Histogram of the Mb-Index of single shot event without any conditions
		TH1I*	fHistMbIndexISort;	///< Histogram of the Mb-Index for sorted ions only
		TH2I*	fHistMbIndexTofISort;	///< Mb-index vs. Tof for sorted ions

		TH1I*	fLonHistMbIndex;	///< Histogram of the Mb-Index of single shot event with Laser On and FEL On
		TH1I*	fLoffHistMbIndex;	///< Histogram of the Mb-Index of single shot event with Laser Off and FEL On
		TH1I*	fLoffAllHistMbIndex;	///< Histogram of the Mb-Index of single shot event with Laser On and FEL Off
		

		/** \name /(p[ie])+co/ related objects */
		//@{
		TH2I*	fPiPiCo;	///< Ion-Ion coincidence plot
		TH2I*	fPePiCo;	///< Ion-Electron coincidence plot
		TH2I*	fPePePiCo;	///< Ion-Electron-Electron coincidence plot
		TH2I*	fTriPiCo1;	///< Ion-Ion-Ion coincidence plot
		TH2I*	fTriPiCo2;	///< Ion-Ion-Ion coincidence plot
		TH2I*	fTriPiCo3;	///< Ion-Ion-Ion coincidence plot

		TGo4PolyCond*	fconPiPiCo;	///< Polygon condition in the Pipico plot
		TGo4PolyCond*	fconPePiCo;
		TGo4PolyCond*	fconPePePiCo;
		TGo4PolyCond*	fconPePiPiCo;

		TGo4PolyCond*	fconPos_r; // fSortConPos from TRemiUnpackProcPos for recoil ions
		TGo4PolyCond*	fconPos_e; // fSortConPos from TRemiUnpackProcPos for electrons
		TGo4WinCond*	fconTof_r; // fcon_TofAll from TRemiUnpackProcTof for recoil ions
		TGo4WinCond*    fLonConTof_r;	// fLonCon_TofAll from TRemiUnpackProcTof for recoil ions
		TGo4PolyCond*	fLonConPos_r;	// fLonSortConPos from TRemiUnpackProcPos for recoil ions

		TGo4WinCond*	fconTof_e; // fcon_TofAll from TRemiUnpackProcTof for electrons
		TGo4WinCond*	fconY_e;   // fcon_YSort  from TRemiUnpackProcTof for electrons

		TRemiWhitelistCond*	fconMbLaserOn;
		TRemiWhitelistCond*	fconMbFELOn;

		TH2I*	fLonPiPiCo;
		TH2I*	fLoffPiPiCo;
		TH2I*	fLoffAllPiPiCo;

		TH2I*	fLonPePiCo;
		TH2I*	fLoffPePiCo;
		TH2I*	fLoffAllPePiCo;

		TH2I*	fLonPePePiCo;
		TH2I*	fLoffPePePiCo;
		TH2I*	fLoffAllPePePiCo;

		TH2I*	fPiPiCo_conPos;
		TH1I*	fDelay_conPiPiCo;	///< Delay with Pipico condition
		TH2I*	fPos_conPiPiCo;

		TH2I*	fPePiCo_conPos;
		TH1I*	fDelay_conTof;
		TH1I*	fDelay_conPePiCo;
		TH2I*	fPos_r_conTof;
		TH2I*	fPos_r_conPePiCo;
		TH2I*	fPos_e_conTof;
		TH2I*	fPos_e_conPePiCo;
		TH2I*	fX_r_Delay_conTof;
		TH2I*	fX_r_Delay_conPePiCo;
		TH2I*	fX_e_Delay_conTof;
		TH2I*	fX_e_Delay_conPePiCo;
		TH2I*	fX_e_Delay_conTofconY;

		TH2I*	fPePePiCo_conPos;
		TH2I*	fPePePiCo_conTof;
		TH2I*	fPePePiCo_conTofPos;
		TH1I*	fDelay_conPePePiCo;
		TH2I*	fPos_r_conPePePiCo;
		TH2I*	fPos_e_conPePePiCo;

		TH2I*	fPePiPiCo;
		TH2I*	fPePiPiCo_conPos;
		TH2I*	fPePiPiCo_conTof;
		TH1I*	fDelay_conPePiPiCo;
		TH2I*	fPos_e_conPePiPiCo;
		TH2I*	fPos_r_conPePiPiCo;

		TH1I*	fMbIndex_r;
		TH1I*	fMbIndex_e;
		TH1I*	fTof_r_MbLaserOn;
		TH1I*	fTof_r_MbLaserOff;
		TH1I*	fTof_r_MbLaser;
		TRemiRollingRatio*	fRollingRatio;
		//@}


	// Intensity related objects
		Bool_t	mUseIntensity;	///< Switch whether intensity signal is used
		Bool_t	mUseExternalIntensity;	///< Switch whether intensity signal was external
		Short_t	mAdcChanIntensity;	///< ADC channel with intensity signal
		Float_t mIntensity;
		TH1I*	fHistIntensity;
		Bool_t	mUsePhotonEnergy;	///< Switch whether photon energy signal is used
		TH1I*	fHistPhotonEnergy;
		TH2I*	fHistPhotE_Tof;
		TH2I*	fHistPhotEvsX_ConTof;
		TH2I*	fHistIntensityPhotonEnergy;
		TH2I*	fHistPhotEvsX_ConTof_LonFon;
        TH2I*   fHistPhotE_Tof_LonFon;

		TH2I*	fHistDelayPhotonEnergy_LonFon;
		TH2I*	fHistDelayPhotonEnergy_i_LonFon;
		TH2I*	fHistDelayPhotonEnergy_conTof_i_LonFon;
        TH2I*   fHistDelayPhotonEnergy_conLonTof_conPos_i_LonFon;
        TH2I*   fHistDelayPhotonEnergy_conLonTof_conLonPos_i_LonFon;


	ClassDef(TRemiUnpackProc, 1);
};

#endif // GUARD_TREMI_UNPACK_PROC_H

//----------------------------END OF GO4 SOURCE FILE ---------------------
