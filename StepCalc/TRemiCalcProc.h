//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This is the header for the main processing class of the Calculate step
//----------------------------------------------------------------
#ifndef TRemiANLPROCESSOR_H
#define TRemiANLPROCESSOR_H

#define CALCCONFIG "cCalc.conf"


#include "TRemiCalcProcMomentum.h"
#include "TRemiCalcProcDiss.h"
#include "TRemiCalcProcCoincidences.h"
#include "TRemiCalcProcSumSpectra.h"
#include "Parameters/TRemiCalcParameter.h"
#include "Parameters/TRemiMomentumParameter.h"
#include "../EventElement/TRemiCalcEvent.h"
#include "../EventElement/TRemiUnpackEvent.h"
#include "../Core/TRemiIncludeFunctions.h"
#include "../Core/Point/TRemiPxyz.h"
#include "../Core/Point/TRemiParticle.h"
#include "../Core/Point/TRemiDetectorHit.h"
#include "../Core/Point/TRemiCoincidence.h"

#include "TGo4EventProcessor.h"
#include "TGo4WinCond.h"

#include "TString.h"

#include <vector>

class TRemiCalcEvent; // This declaration is unavoidable because of a loop inclusion between TRemiCalcProc and TRemiCalcEvent

/**
 * \brief Main class running the Analysis step
 */
class TRemiCalcProc : public TGo4EventProcessor, protected TRemiIncludeFunctions 
{
      
	public:
		TRemiCalcProc() ;
		TRemiCalcProc(const char * name);
		virtual ~TRemiCalcProc() ;
		virtual Bool_t BuildEvent(TGo4EventElement* dest);
		/** This method checks if event class is suited for the source */
		virtual Bool_t CheckEventClass(TClass* cl);
	
	private:
		
		TH2I*	fXYr_input;	///< Display ion position picture as it comes from Unpack step
		TH1I*	fTr_input;	///< Display ion time-of-flight as it comes from Unpack step
	  
		/** \name Pipico related objects */
		//@{
		TH2I*	fPiPiCo;	///< Ion-Ion coincidence plot
		TGo4PolyCond*	fconPiPiCo;	///< Polygon condition in the Pipico plot
		TH1I*	fDelayCoin;	///< Delay with Pipico condition
		//@}
		
		/** \name Input */
		//@{
		TRemiUnpackEvent 	*fInput; ///< Input event
		std::vector<TRemiDetectorHit>	mHitsIon; ///< Input Tof, Position of the ions
		std::vector<TRemiDetectorHit>	mHitsElec; ///< Input Tof, Position of electrons
		UShort_t	mNumIonHits;	///< Actual number of ion hits
		UShort_t	mNumElecHits;	///< Actual number of electron hits
		//@}
		
		/** \name Output*/
		//@{
		TRemiCalcEvent		*fOutput; ///< Output event
		std::vector<TRemiParticle>	mIons; ///< Tof, Position and Momenta of the ions
		std::vector<TRemiParticle>	mElectrons; ///< Tof, Position and Momenta of electrons
		UShort_t	mNumIonMomenta;	///< Actual number of ion momenta
		UShort_t	mNumElecMomenta;	///< Actual number of electron momenta
		//@}

		/** \name Momentum calculators */
		//@{
		std::vector<TRemiCalcProcMomentum*>	fMomIon;	///< Object handling ion momentum calculation
		UShort_t mNumIonSpecies;	///< No. of different ion species for momentum calculation
		TRemiCalcProcMomentum*	fMomElec;	///< Object handling electron momentum calculation
		//@}
		
		UShort_t	mNumCoincidenceChannels;	///< No. of coincidence channels to analyse
		std::vector<TRemiCalcProcCoincidences>	fCoincidenceHandler;	///< Analyses coincidence channels
		std::vector<TRemiCoincidence>	mCoincidences;	///< Saves coincident particles
		
		TRemiCalcProcDiss*	fDissociation; ///< Object to calculated momentum from dissociation
		Bool_t mUseDissociation;	///< Specifies if Dissociation is analysed or not
		
		TRemiCalcParameter*	fParaCalc;	///< Global parameter for analysis step
		
		
		/** \name Objects related to momentum sums */
		//@} 
		
		TRemiPxyz	mMomSum; ///< Total momentum sum
		TRemiPxyz	mMomSumElec;	///< Electron momentum sum
		TRemiPxyz	mMomProj;	///< Momentum of projectile
		
		TGo4WinCond*	fcon_PxSum;	///< X Momentum sum condition
		TGo4WinCond*	fcon_PySum;	///< Y Momentum sum condition
		TGo4WinCond*	fcon_PzSum;	///< Z Momentum sum condition
	
		TRemiCalcProcSumSpectra*	fSumSpectra;	///< Handling of momentum and energy sum spectra
		//@}
	
		Float_t	mDelay;	///< Value of Pump-probe delay
		

	ClassDef(TRemiCalcProc,1);
};
#endif //TRemiANLPROCESSOR_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

