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
#include "TRemiCalcProcSumSpectra.h"
#include "Parameters/TRemiCalcParameter.h"
#include "Parameters/TRemiMomentumParameter.h"
#include "../EventElement/TRemiCalcEvent.h"
#include "../EventElement/TRemiUnpackEvent.h"
#include "../Core/TRemiIncludeFunctions.h"
#include "../Core/Point/TRemiPxyz.h"
#include "../Core/Point/TRemiDetectorHit.h"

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
		
		TH2I*	fEn1_En2;		///< Histogram showing energy of first electron vs. energy of second electron
		TH2I*	fXYr_input;	///< Display ion position picture as it comes from Unpack step
		TH2I*	fXYr_scaled;	///< Histogram showing ion position after scaling and shifting
		TH1I*	fTr_input;	///< Display ion time-of-flight as it comes from Unpack step
		std::vector<TH1I*>	fEne;	///< Showing each electron's energy
	  
	  // Histograms after energy sum condition
		TH2I*	fPxy_con_es; ///< Ion transversal momentum with energy sum condition
		TH1I*	fPz_con_es; ///< Ion longitudinal momentum with energy sum condition
		
		// Pipico related objects
		TH2I*	fPiPiCo;	///< Ion-Ion coincidence plot
		TGo4PolyCond*	fconPiPiCo;	///< Polygon condition in the Pipico plot
		TH1I*	fDelayCoin;	///< Delay with Pipico condition
		
		// Momentum objects
		std::vector<TRemiPxyz>	mMomIon; ///< Momenta of the ions
		std::vector<TRemiPxyz>	mMomElec; ///< Momenta of electrons
		
		TRemiPxyz	mMomSum; ///< Total momentum sum
		TRemiPxyz	mMomSumElec;	///< Electron momentum sum
		TRemiPxyz	mMomProj;	///< Momentum of projectile
		
		// Input objects
		Int_t	mNumIonHits;	///< Actual number of ion hits
		Int_t	mNumElecHits;	///< Actual number of electron hits
		std::vector<TRemiDetectorHit>	mHitsIon;	///< Complete hits of the ions
		std::vector<TRemiDetectorHit>	mHitsElec;	///< Complete hits of the electrons
		std::vector<TRemiXY>	mPosIon;	///< Positions of the ions
		std::vector<TRemiXY>	mPosElec;	///< Positions of the electrons
		std::vector<Double_t>	mTofIon;	///< Times-of-flight of the ions
		std::vector<Double_t>	mTofElec;	///< Times-of-flight of the electrons
	  
		TRemiCalcProcMomentum*	fMomIon;	///< Object handling ion momentum calculation
		TRemiCalcProcMomentum*	fMomElec;	///< Object handling electron momentum calculation
		
		TRemiCalcProcDiss*	fDissociation; ///< Object to calculated momentum from dissociation
		
		TRemiCalcParameter*	fParaCalc;	///< Global parameter for analysis step
		TRemiMomentumParameter*	fParaMomElec;	///< Electron momentum calculation parameter
		TRemiMomentumParameter*	fParaMomIon;	///< Ion momentum calculation parameter
      
		TRemiUnpackEvent  *fInput; ///< Input event
		TRemiCalcEvent		*fOutput; ///< Output event
		
		TGo4WinCond*	fcon_PxSum;	///< X Momentum sum condition
		TGo4WinCond*	fcon_PySum;	///< Y Momentum sum condition
		TGo4WinCond*	fcon_PzSum;	///< Z Momentum sum condition
		TGo4WinCond		*fcon_esum; ///< Condition on energy sum
		std::vector<TGo4WinCond*>	fcon_ene;	///< Conditions on electron energies
	
		Bool_t mUseDissociation;	///< Specifies if Dissociation is analysed or not
		
		TRemiCalcProcSumSpectra*	fSumSpectra;	///< Handling of momentum and energy sum spectra
	
		Int_t 	mNumElec; ///< No. of electrons to analyse
		Int_t	mNumIon; ///< No. of ions to analyse
		
		Float_t	mDelay;	///< Value of Pump-probe delay
		

	ClassDef(TRemiCalcProc,1);
};
#endif //TRemiANLPROCESSOR_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

