//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		This is the header for the main processing class of the Calculate step
//----------------------------------------------------------------
#ifndef TRemiANLPROCESSOR_H
#define TRemiANLPROCESSOR_H

#define CALCCONFIG "cCalc.conf"


#include "TRemiCalcProcMomentum.h"
#include "TRemiCalcProcCoincidences.h"
#include "../Core/TRemiIncludeFunctions.h"
#include "../Core/Point/TRemiParticle.h"
#include "../Core/Point/TRemiDetectorHit.h"
#include "../Core/Point/TRemiCoincidence.h"
#include "Parameters/TRemiMomentumParameter.h"
#include "TNamed.h"
#include "TGo4Fitter.h"
#include "TGo4FitModelGauss1.h" 
#include "TGo4EventProcessor.h"

#include "TString.h"

#include <vector>

class TRemiCalcParameter;
class TRemiCalcEvent;
class TRemiUnpackEvent;

class TGo4PolyCond;
class TGo4CondArray;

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
		virtual ~TRemiCalcProc();
//		TGo4Fitter CreateFitter(TString histo);
		Double_t EstimateDa(Double_t fpWidth, Double_t fionWidth, Double_t fpDWidth, Double_t fpDa);
		virtual Bool_t BuildEvent(TGo4EventElement* dest);
		/** This method checks if event class is suited for the source */
		virtual Bool_t CheckEventClass(TClass* cl);
		Int_t pCounter, sCounter, ecount, icount, scount, mcount, pXcount, pYcount;
		TH2 *myHisto;
		TNamed *myhisto;
		Double_t ionPos, ionWidth, pWidth, pAccel, elePos, eleWidth, sumPos, sumWidth;
		Double_t pDWidth, Da, pDa, fpDa;
		bool aCalib;
		Int_t flag, flag0, flag1, flag2, flag3, flag4, flag5;
		Int_t mX1, mY1, mZ1, pX1, X1, X2,pY1, pZ1;
		Int_t mX2, mY2, mZ2, pX2, pY2, pZ2, DX, DY, DDX;
		Double_t maxValue1[11], maxValue2[11];
		Int_t maxBinX1[11], maxBinY1[11], maxBinX2[11] ,maxBinY2[11];
		Double_t SmaxBinXw1, SmaxBinXw2, SmaxValue1, SmaxValue2, SmaxBinYw1, SmaxBinYw2;
		Int_t mX1avg, mX2avg, pY1avg, pY2avg, index;
		TString ion_name, ele_name, coinc_name;	
		Int_t iHistMomBins, eHistMomBins, hist_alpha_bins;
		Float_t iHistMomMin, iHistMomMax, eHistMomMin, eHistMomMax, hist_alpha_min, hist_alpha_max, XfirstNode;	
		
		TRemiCalcParameter*	fParaCalc;

	private:

		/** \name Input histograms */
		//@{
		TH2I*	fXYr_input;	///< Display ion position picture as it comes from Unpack step
		TH1I*	fTr_input;	///< Display ion time-of-flight as it comes from Unpack step
		TH2I*	fXYe_input;	///< Display electron position picture as it comes from Unpack step
		TH1I*	fTe_input;	///< Display electron time-of-flight as it comes from Unpack step
		//@}
		
		/** \name Coincidence related objects */
		//@{
		TH2I*	fPiPiCo;	///< ion-ion coincidence plot
        TH2I*   fPiPiUnCo_overall;   ///< ion-ion false coincidence plot - overall
		std::vector<TH2I*>	fPiPiUnCo;	///< ion-ion false coincidence plot
		std::vector<TH2I*>	fPiPiUnCo_all;	///< ion-ion false coincidence plot - all
		// TH2I*	fPiPiUnCo1;	///< ion-ion false coincidence plot 1
		// TH2I*	fPiPiUnCo2;	///< ion-ion false coincidence plot 2
		// TH2I*	fPiPiUnCo_all_0;	///< ion-ion false coincidence plot - all ions of one trigger window with the first (0) ion of the event before
		// TH2I*	fPiPiUnCo3;	///< ion-ion false coincidence plot 3
		// TH2I*	fPiPiUnCo4;	///< ion-ion false coincidence plot 4
		// TH2I*	fPiPiUnCo_all_1;	///< ion-ion false coincidence plot - all ions of one trigger window with the second (1) ion of the event before
		TH2I*	fPePe;	///< electron-electron coincidence plot
		TH2I*	fPePiCo;	///< Ion-Electron coincidence plot
		TH2I*	fPePePiCo;	///< Ion-Electron-Electron coincidence plot
		std::vector<Double_t>	fIonStore;	///< Previous ion store
        // Double_t	fIonStore2;	///< Previous ion store 2
		UShort_t PiPiCoHits;	///< Predefined hits to correlate
		//@}

		
		/** \name Input */
		//@{
		TRemiUnpackEvent 	*fInput; ///< Input event
		UShort_t	mNumIonHits;	///< Actual number of ion hits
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

				/** \name Evolution */
		//@{
		TH2I*	fcounts1;	///< Histogram for evolution of tof ion1
		TH2I*	fcounts2;	///< Histogram for evolution of tof ion2
		TH2I*	fcounts3;	///< Histogram for evolution of tof electron1
		TH2I*	fcounts4;	///< Histogram for evolution of tof electron2
		//@}

	
		
		Int_t counter;
		Int_t counterslow;
		Int_t ion_step;

		Float_t	CEPphase;	///< Value of Pump-probe delay


//		FILE * pFile1; // write data in an external file

		/** \name Output handlers */
		//@{
		std::vector<TRemiCalcProcMomentum*>	fOutputMomCalc;	///< Links to those momentum handlers that are supposed to create output events
		std::vector<TRemiCalcProcCoincidences*>	fOutputCoincHandler;	///< Links to those coincidence handlers that are supposed to create output events
		//@}

		/** \name Delay related objects */
		//@{
		Float_t	mDelay;	///< Value of Pump-probe delay
		TRemiBasicParameter*	fParaDelayShift;	///< Parameter to shift the zero point of the delay
		Bool_t	mUseDelay;		///< Switch if a delay has been used
		Bool_t	mSymmetricDelay;	///< Switch if the delay is symmetric with respect to zero
		//@}


	ClassDef(TRemiCalcProc,1);
};
#endif //TRemiANLPROCESSOR_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

