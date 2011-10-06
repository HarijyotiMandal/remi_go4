//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This is the main header for the ExtractMBS step
//----------------------------------------------------------------

#ifndef SEXTRACTMBSPROC_H
#define SEXTRACTMBSPROC_H

#include "TRemiIonParameter.h"
#include "TRemiSingleParameter.h"
#include "TRemiDoubleParameter.h"
#include "TRemiTripleParameter.h"
#include "TRemiSpectrometerParameter.h"
#include "TRemiBeamParameter.h"
#include "TRemiODEParameter.h"
#include "TRemiIncludeFunctions.h"
#include "TRemiExtractEvent.h"
#include "TRemiPxyz.h"
#include "TRemiDetectorHit.h"

#include "ConfigFile.h"

#include "TGo4Condition.h"
#include "TGo4MbsEvent.h"
#include "TGo4EventProcessor.h"
#include "TGo4Picture.h"

#include "TGraph.h"
#include "TH1.h"
#include "TRandom3.h"

#include "TRemiODESolver.h"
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
		TGo4MbsEvent*	fInput;
		TRemiExtractEvent*	fOutput;
		
		void SimulateParticle(TRemiDetectorHit &Hit, TRemiPxyz Momentum, TRemiIonParameter* ParaIon);
		void FillSpectra(TRemiDetectorHit Hit);
		
		void SimulateSingle();

		void SimulateDouble();

		void SimulateTriple();

		TF1 *f1;
		TF1 *f2;

				
		TRandom3		fRandom;
		
		TRemiDetectorHit	mTempHit;
		TRemiPxyz		mMomentum;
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
		
		TRemiSpectParameter*	fParaSpect;
		TRemiBeamParameter* 	fParaBeam;
		TRemiODEParameter* 	fParaODE;
		
		/** \name Histograms */
		//@{
		
		TH1I* fHistTof;
		TH1I* fHistMom;
		TH2I* fHistXtof;
		TH2I* fHistYtof;
		TH2I* fHistXY;	
		TH2I* fHistTofATofB;	
		TH2I* fHistTofABTofC;	
		//@}
		
	ClassDef( TRemiTofSimProc, 1);
};

#endif
