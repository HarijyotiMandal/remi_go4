//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This is the main header for the ExtractMBS step
//----------------------------------------------------------------

#ifndef SEXTRACTMBSPROC_H
#define SEXTRACTMBSPROC_H

#include "TRemiIonParameter.h"
#include "TRemiElectronParameter.h"
#include "TRemiSingleParameter.h"
#include "TRemiDoubleParameter.h"
#include "TRemiTripleParameter.h"
#include "TRemiDelayedSingleParameter.h"
#include "TRemiDelayedDoubleParameter.h"
#include "TRemiSpectrometerParameter.h"
#include "TRemiBeamParameter.h"
#include "TRemiODEParameter.h"
#include "TRemiODEElectronParameter.h"
#include "TRemiIncludeFunctions.h"
#include "TRemiExtractEvent.h"
#include "TRemiPxyz.h"
#include "TRemiDetectorHit.h"
#include "TRemiElectronHit.h"

#include "ConfigFile.h"

#include "TGo4Condition.h"
#include "TGo4MbsEvent.h"
#include "TGo4EventProcessor.h"
#include "TGo4Picture.h"

#include "TGraph.h"
#include "TH1.h"
#include "TRandom3.h"

#include "TRemiODESolver.h"
#include "TRemiODEElectronSolver.h"

#include <vector>


/**
 * \brief Step processor for event extraction from MBS TDC and ADC raw data
 */

class TRemiTofSimProc : public TGo4EventProcessor, public TRemiIncludeFunctions
{
	public :
		TRemiTofSimProc();
		TRemiTofSimProc(const char* name);
		~TRemiTofSimProc();
		virtual Bool_t BuildEvent(TGo4EventElement* dest);
		/** This method checks if event class is suited for the source */
		virtual Bool_t CheckEventClass(TClass* ul);		
		
		
	private :
	  
		double** mConversion;
		int mLinenumber;
		double mDeltaConversion;
		TGo4MbsEvent*	fInput;
		TRemiExtractEvent*	fOutput;
		
		
		
		void SimulateParticle(TRemiDetectorHit &Hit, TRemiPxyz Momentum, TRemiIonParameter* ParaIon);
		void SimulateAccelLength(double &time, TRemiPxyz Momentum, TRemiIonParameter* ParaIon);
		double SimulateDecay(double mHalflife);
		void SimulateMother(double &X, double &Y, double &Z, double &time, TRemiPxyz &Momentum, TRemiIonParameter* ParaMother);
		void SimulateMother2(double &X, double &Y, double &Z, double &time, double &accelTime, TRemiPxyz &Momentum, TRemiIonParameter* ParaMother);
		void SimulateDaughter(double X, double Y, double Z, double decayTime, TRemiDetectorHit &Hit, TRemiPxyz Momentum, TRemiIonParameter* ParaDaughter);
		void SimulateDaughter2(double X, double Y, double Z, double decayTime,TRemiDetectorHit &Hit, TRemiPxyz Momentum, TRemiIonParameter* ParaDaughter);
		
		
		void SimulateElectron(TRemiElectronHit &Hit, TRemiPxyz Momentum, TRemiElectronParameter* ParaElectron);
		void SimulateElectronNumerically(TRemiElectronHit &Hit, TRemiPxyz Momentum, TRemiElectronParameter* ParaElectron);
		
		void FillSpectra(TRemiDetectorHit Hit);
		
		void FillElectronSpectra(TRemiElectronHit ElectronHit, TRemiElectronParameter* ParaElectron);
		
		void MomentumCalculation(TRemiElectronHit ElectronHit, TRemiElectronParameter* ParaElectron);
		
		void positioning(double r0[][3], double v0[][3], double distance1, double distance2, double alpha, double sigma[3]);
		
 		void newtonPlot();

		
		void SimulateSingle();

		void SimulateDouble();

		void SimulateTriple();
		
		void SimulateElectrons();
		
		void SimulateDelayedSingle();
		
		void SimulateDelayedDouble();
	
		TF1 *f1;
		TF1 *f2;
		//double 	ROOT::Math::exponential_pdf (double x, double lambda, double x0=0)
				
		TRandom3		fRandom;
		
		TRemiDetectorHit	mTempHit;
		TRemiElectronHit	mTempElectronHit;
		TRemiPxyz		mMomentum;
		TRemiPxyz		mMomentumA;
		TRemiPxyz		mMomentumB;
		TRemiPxyz		mMomentumC;
		TRemiPxyz		mMomentumAnew;
		TRemiPxyz		mMomentumBnew;
		TRemiPxyz		mMomentumCnew;
		TRemiPxyz		mMomentumSum;
		TRemiPxyz		mNewtonMomentumA;
		TRemiPxyz		mNewtonMomentumB;
		TRemiPxyz		mNewtonMomentumC;
		TRemiPxyz		mMotherMomentum;
		TRemiPxyz		mBeamMomentum;
		TRemiPxyz		mTempMomentum;
		TRemiPxyz		mAnisotropMomentum;
		TRemiPxyz		mCoulombMomentum;
		TRemiPxyz		mCoulombMomentumA;
		TRemiPxyz		mCoulombMomentumB;
		TRemiPxyz		mCoulombMomentumC;
				
		/** \name Single Ion objects */
		//@{
		Int_t mNumSingle;
		std::vector<TRemiIonParameter*>	fSingleParaIon;
		std::vector<TRemiSingleParameter*>	fSinglePara;

		//@}

		/** \name Double Ion objects */
		Int_t mNumDouble;
		std::vector<TRemiIonParameter*>	fDoubleParaIonA;
		std::vector<TRemiIonParameter*>	fDoubleParaIonB;
		std::vector<TRemiDoubleParameter*>	fDoublePara;

		/** \name Triple Ion objects */
		Int_t mNumTriple;
		std::vector<TRemiIonParameter*>	fTripleParaIonA;
		std::vector<TRemiIonParameter*>	fTripleParaIonB;
		std::vector<TRemiIonParameter*>	fTripleParaIonC;
		std::vector<TRemiTripleParameter*>	fTriplePara;

		/** \name Electron objects */		
		Int_t mNumElectron;
		std::vector<TRemiElectronParameter*>	fParaElectron;
		
		TRemiSpectParameter*	fParaSpect;
		TRemiBeamParameter* 	fParaBeam;
		TRemiODEParameter* 	fParaODE;
		TRemiODEElectronParameter*	fParaODEElectron;
		
		/** \name Delayed Single Ion objects */		
		Int_t mNumDelayedSingle;
		std::vector<TRemiIonParameter*>	fDelayedSingleIonMother;
		std::vector<TRemiIonParameter*>	fDelayedSingleIonA;
		std::vector<TRemiDelayedSingleParameter*>	fDelayedSinglePara;
		
		/** \name Delayed Single Ion objects */		
		Int_t mNumDelayedDouble;
		std::vector<TRemiIonParameter*>	fDelayedDoubleIonMother;
		std::vector<TRemiIonParameter*>	fDelayedDoubleIonA;
		std::vector<TRemiIonParameter*>	fDelayedDoubleIonB;
		std::vector<TRemiDelayedDoubleParameter*>	fDelayedDoublePara;

		
		
		
		
		/** \name Histograms */
		//@{
		// Ion hits
		TH1I* fHistTof;
		TH1I* fHistMom;
		TH2I* fHistXtof;
		TH2I* fHistYtof;
		TH2I* fHistXY;	
		TH2I* fHistTofATofB;
		TH2I* fHistTofATofB1;	
		TH2I* fHistTofABTofC;	
		TH2I* fNewtonPlotA;
		TH2I* fNewtonPlotB;
		TH2I* fNewtonPlotC;
		TH1I* fPsumX;
		TH1I* fPsumY;
		TH1I* fPsumZ;
		TH1I* fKER;
		TH2I* fHistTofvsTau;
		TH1I* fHistTauA;
		TH1I* fHistTauB;
		
		
		// Electron Hits
		TH1I* fHistElectronTof;
		TH1I* fHistElectronRadius;
		TH2I* fHistElectronXtof;
		TH2I* fHistElectronYtof;
		TH2I* fHistElectronRtof;
		TH2I* fHistElectronRTofOverTomega;
		TH2I* fHistElectronXY;
		TH2I* fHistElectronPxPy;
		TH2I* fHistElectronPxPz;
		TH2I* fHistElectronPyPz;
		TH2I* fHistElectronPxPyOriginal;
		TH2I* fHistElectronPxPzOriginal;
		TH2I* fHistElectronPyPzOriginal;
		TH1I* fHistElectronEnergy;
		TH2I* fHistElectronPzEn;
		TH2I* fHistElectronPxEn;
		TH2I* fHistElectronPyEn;
		
		
		//Test Histos
		TH1I* fHistTest;
		TH2I* fHist2dTest;
		TH2I* fHistTofATofBCtest;	
		TH2I* fHistTofBTofCAtest;	
		TH2I* fHistTofCTofABtest;	
		
		//@}
		
	ClassDef( TRemiTofSimProc, 1);
};

#endif
