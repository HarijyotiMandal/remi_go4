//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		This is the header for the main processing class of the Calculate step
//----------------------------------------------------------------
#ifndef TRemiANLPROCESSOR_H
#define TRemiANLPROCESSOR_H

#define CALCCONFIG "cCalc.conf"


#include <fstream>


#include "TRemiCalcProcMomentum.h"
#include "TRemiCalcProcCoincidences.h"
#include "../Core/TRemiIncludeFunctions.h"
#include "../Core/Point/TRemiParticle.h"
#include "../Core/Point/TRemiDetectorHit.h"
#include "../Core/Point/TRemiCoincidence.h"

#include "TGo4EventProcessor.h"

#include "TString.h"

#include <vector>

#include "TRandom3.h"

using namespace std;

class TRemiCalcParameter;
class TRemiCalcEvent;
class TRemiUnpackEvent;

class TGo4PolyCond;
class TGo4WinCond;

class TH2I;
class TH1I;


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
	  
		double** mConversion;
		int mLinenumber;
		
		TH2I*	fXYr_input;	///< Display ion position picture as it comes from Unpack step
		TH1I*	fTr_input;	///< Display ion time-of-flight as it comes from Unpack step
		TH2I*	fXYe_input;	///< Display electron position picture as it comes from Unpack step
		TH1I*	fTe_input;	///< Display electron time-of-flight as it comes from Unpack step	
	  
		/** \name Pipico related objects */
		//@{
	  
		TH2I* fHeNeInterf1_delay; ///< HeNe Interferometer 1
		TH2I* fHeNeInterf2_delay; ///< HeNe Interferometer 2
		TH2I* fTestInterf_delay; ///< Testinterferometer 
		//@}
	  
		/** \name Pipico related objects */
		//@{
		TH2I*	fPiPiCo;	///< Ion-Ion coincidence plot
		TH2I*	fPiPiPiCo;	///< Ion-Ion+Ion coincidence plot
		TH2I*	fPePeCo;	///< Ion-Ion coincidence plot
		TH1I*	fTTCo;
		TH1I*	fTTTCo;
		TGo4PolyCond*	fConPiPiCo;	///< Polygon condition in the Pipico plot
		TH1I*	fDelayPiPiCo;	///< Delay with Pipico condition
		double* tofOld;
		//@}
		
		/** \name Delay related objects */
		//@{
		std::vector<TH2I*>					fKerVsPpDelay;		///< total energy of all particles in coincidence vs delay
		std::vector<TH1I*>					fCtsVsDelay;			///< counts vs delay
		std::vector<TGo4WinCond*>			fConCtsVsDelay;		///< counts vs delay condition
			
		std::vector< std::vector<TH2I*> >	fPz_Delay;			///< Z momentum vs. delay. One for each particle
		std::vector< std::vector<TH2I*> >	fPx_Delay;			///< X momentum vs. delay. One for each particle
		std::vector< std::vector<TH2I*> >	fPy_Delay;			///< Y momentum vs. delay. One for each particles
		std::vector< std::vector<TH2I*> >	fPr_Delay;			///< R momentum vs. delay. One for each particle

		std::vector<TH2I*> 	fPz_Sum_Delay;			///< Z momentum sum vs. delay. 
		std::vector<TH2I*> 	fPx_Sum_Delay;			///< X momentum sum vs. delay.
		std::vector<TH2I*> 	fPy_Sum_Delay;			///< Y momentum sum vs. delay. 


		std::vector< std::vector<TH2I*> >	fEn_Delay;			///< Energy vs. delay. One for each particle
		std::vector< std::vector<TH2I*> >	fToF_Delay;			///< Energy vs. delay. One for each particle
		
		std::vector< std::vector<TH2I*> >	fPhi_Delay;			///< Azimuthal angle vs. delay. One for each particles
		std::vector< std::vector<TH2F*> >	fTheta_Delay;		///< Polar angle vs. delay. One for each particles
		std::vector< std::vector<TH2I*> >	fRelMomentumAngle_Delay;	///< Angle between partile momenta
		//@}
		
		/** \name Asymmetry histograms*/
		//@{
		std::vector< std::vector<TH2F*> >	fAsym_Eni_Enj;		///< Asymmetry energy particle i vs energy particle j
		std::vector< std::vector<TH2D*> >	fAsym_En_Delay;	///< Asymmetry for Energy vs. delay. One for each particle
		//@}
		
		
		/** \name Energy related objects */
		//@{
		std::vector< std::vector<TH2I*> >	fEni_Enj;	///< Energy particle i vs Energy particle j
		//@}
		
		TGo4CondArray*	fConArIntensity;	///< Condition Array for different intensity regimes
		Int_t	mNumConIntensity;	///< No. of Intensity conditions in array
		
		TH2I*	fPePiCo;								///< Ion-Electron coincidence plot
		
		/** \name Input */
		//@{
		TRemiUnpackEvent 	*fInput; ///< Input event
		UShort_t	mNumIonHits;	///< Actual number of ion hits
		UShort_t	mNumIonHitsOld; ///< Number of last events ion hits 
		UShort_t	mNumElecHits;	///< Actual number of electron hits
		//@}
		
		/** \name Output*/
		//@{
		TRemiCalcEvent		*fOutput; ///< Output event
		std::vector<TRemiParticle>	mParticles; ///< Tof, Position and Momenta of all particles
		//@}

		/** \name Momentum calculators */
		//@{
		std::vector<TRemiCalcProcMomentum>	fMomCalc;	///< Object handling momentum calculations
		UShort_t	mNumIonSpecies;	///< No. of different ion species for momentum calculation
		UShort_t	mNumElec;	///< No. of electrons (in terms of different energies ranges) for momentum calculation
		//@}
		
		/** \name Coincidence handlers */
		//@{
		UShort_t	mNumCoincidenceChannels;	///< No. of coincidence channels to analyse
		std::vector<TRemiCalcProcCoincidences>	fCoincidenceHandler;	///< Analyses coincidence channels
		std::vector<TRemiCoincidence>	mCoincidences;	///< Saves coincident particles
		//@}
		
		/** \name Counter histograms */
		//@{
		TH1I*	fNumTotalParticles;	///< Histogram for total no. of particles
		TH1I*	fNumTotalCoincidences;	///< Histogram for total no. of coincidences
		//@}
		
		/** \name Output handlers */
		//@{
		std::vector<TRemiCalcProcMomentum*>	fOutputMomCalc;	///< Links to those momentum handlers that are supposed to create output events
		std::vector<TRemiCalcProcCoincidences*>	fOutputCoincHandler;	///< Links to those coincidence handlers that are supposed to create output events
		//@}
		
		TRemiCalcParameter*	fParaCalc;	///< Global parameter for analysis step
		
		Float_t	mDelayPP;	///< Value of Pump-probe delay
		
		/** \name Random numbers */  
		TRandom3		fRandom; ///< Random number generator
		
		
			
		/** \name Variables needed to export data to ascii files  */
		Bool_t ExportMomToFile;
		ofstream* CoincFilestr;	// Filestream Pointer for coincidence file
		bool* headerWritten;

	ClassDef(TRemiCalcProc, 1);
};
#endif //TRemiANLPROCESSOR_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

