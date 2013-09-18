//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		This is the main header file for the Finish step
//----------------------------------------------------------------
#ifndef TRemiFDCSPROCESSOR_H
#define TRemiFDCSPROCESSOR_H

#define FINISHCONFIG "cFinish.conf"
#define CALCCONFIG "cCalc.conf"


#include "../Core/Point/TRemiPxyz.h"
#include "../Core/TRemiIncludeFunctions.h"

#include "TGo4EventProcessor.h"

#include "Rtypes.h"

#include <vector>

class TRemiFinishParameter;
class TRemiFinishEvent;
class TRemiCalcEvent;

class ConfigFile;

class TH1I;
class TClass;

/**
 * \brief Main class running the Finish step
 */
class TRemiFinishProc : public TGo4EventProcessor, protected TRemiIncludeFunctions
{
	public:
		TRemiFinishProc() ;
		TRemiFinishProc(const char* name);
		virtual ~TRemiFinishProc() ;
		virtual Bool_t BuildEvent(TGo4EventElement* dest);

		/** This method checks if event class is suited for the source */
		virtual Bool_t CheckEventClass(TClass* fl);
	
	private:
		TRemiCalcEvent		*fInput; ///< Input event
		TRemiFinishEvent	*fOutput; ///< Output event
		

		
		int mNumSpecies;	///< numer of output particles defined in cCalc.conf
		TString* mSpeciesShortName; ///< Short name to identify particle in internal object namespace
		string* mSpeciesLongName; ///< Long name of particle species used in Histograms
		TString* mSpeciesType;  ///< Is particle an electron of ion?
		UInt_t* mSpeciesIdentifier;  ///< Create Hash-Index from Shortname
		
		int mNumCoincidences; 	///< numer of output coincidences defined in cCalc.conf
		TString* mCoincidencesShortName; ///< Short name to identify coincidences in internal object namespace
		string* mCoincidencesLongName; ///< Long name of coincidences used in Histograms
		UInt_t* mCoincidencesIdentifier;  ///< Create Hash-Index from Shortname
		int* mCoincidencesNumParticles; ///< No. of particles in given coincidence 
		TString** mCoincidencesParticlesShortName; ///< Short names of particles in given coincidence 
		string** mCoincidencesParticlesLongName; ///< Long names of particles in given coincidence 
		TString** mCoincidencesParticlesType;  ///< Is particle in coincidence an electron of ion?
		UInt_t** mCoincidencesParticlesIdentifier;  ///< Create Hash-Index from Shortname of each particle in coincidence
		
		

		
	
		TRemiFinishParameter *fParaFinish; ///< Parameter Object for Finish step
		
		/** \name Default histograms */
		//@{
		TH1I*	fHistNumParticles;	///< Histogram showing the number of particles per event passed from Calc step
		TH1I*	fHistNumCoincidences;	///< Histogram showing the number of coincidences per event passed from Calc step
		
		TH1I*	fHistTest;	///< Test Histogram
		//@}
		
		/** \name Examples */
		TH1F*	fHistAsymEleEnergy;	///< Example asymmetry plot vs. electron energy
		
		
		/** \name Histograms of non-coincident particles */
		//@}
		std::vector<TH1I*>fHistPz;	///< Pz of Species
		std::vector<TH1I*>fHistPx;	///< Px of Species
		std::vector<TH1I*>fHistPy;	///< Py of Species
		std::vector<TH1I*>fHistEn;	///< Energy of Species
		std::vector<TH1I*>fHistDelay;	///< Counts vs. Delay
		
		/** \name Histograms of coincidences */
		//@}
		std::vector<TH1I*>fHistPzSum;	///< PzSum of coincidence
		std::vector<TH1I*>fHistPxSum;	///< PxSum of coincidence
		std::vector<TH1I*>fHistPySum;	///< PySum of coincidence
		std::vector<TH1I*>fHistEtot;	///< Total energy of all particles in coincidence
		std::vector<TH1I*>fHistKER;	///< Total energy of all IONS (KER) in coincidence
		std::vector<TH1I*>fHistDelayCoinc;	///< Counts in coincidence vs. Delay
		std::vector< std::vector<TH1I*> >fHistPzSingle;	///< Pz of particle in coincidence
		std::vector< std::vector<TH1I*> >fHistPxSingle;	///< Px of particle in coincidence
		std::vector< std::vector<TH1I*> >fHistPySingle;	///< Py of particle in coincidence
		std::vector< std::vector<TH1I*> >fHistEnSingle;	///< Energy of particle in coincidence

	//	TH1I* fHistPz;

	
	
		ClassDef(TRemiFinishProc,1);
};
#endif //TRemiFDCSPROCESSOR_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

