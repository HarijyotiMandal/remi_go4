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
// #include "../../../bin/go4-4.5.4/include/TGo4CondArray.h"
#include "../include/TGo4CondArray.h"

#include "TGo4EventProcessor.h"

#include "Rtypes.h"

#include <vector>

class TRemiFinishParameter;
class TRemiFinishEvent;
class TRemiCalcEvent;

class ConfigFile;

class TGo4WinCond;
class TGo4PolyCond;
class TGo4CondArray;

class TH2I;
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
    void Cos();
	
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
		int* mCoincidencesNumIons; ///< No. of ions in given coincidence 
		int* mCoincidencesNumElectrons; ///< No. of electrons in given coincidence 
		int* mCoincidencesNumNeutrals; ///< No. of electrons in given coincidence 
		TString** mCoincidencesParticlesShortName; ///< Short names of particles in given coincidence 
		string** mCoincidencesParticlesLongName; ///< Long names of particles in given coincidence 
		TString** mCoincidencesParticlesType;  ///< Is particle in coincidence an electron of ion?
		UInt_t** mCoincidencesParticlesIdentifier;  ///< Create Hash-Index from Shortname of each particle in coincidence
		TString** mCoincidencesNeutralsShortName; ///< Short names of neutrals in given coincidence 
		string** mCoincidencesNeutralsLongName; ///< Long names of neutrals in given coincidence 
		UInt_t** mCoincidencesNeutralsIdentifier;  ///< Create Hash-Index from Shortname of each neutrals in coincidence
		UInt_t** mCoincidencesNeutralsMass;  ///< Mass of each neutrals in coincidence
		

		
	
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
		//@}	
		
		/** \name Histograms of coincidences */
		//@}
		std::vector<TH1I*>fHistPzSum;	///< PzSum of coincidence
		std::vector<TH1I*>fHistPxSum;	///< PxSum of coincidence
		std::vector<TH1I*>fHistPySum;	///< PySum of coincidence
		std::vector<TH1I*>fHistEtot;	///< Total energy of all particles in coincidence
		std::vector<TH1I*>fHistKER;	///< Total energy of all IONS (KER) in coincidence
		std::vector<TH2I*>fHistKERvsEeTot;	///< Total energy of all IONS (KER) vs. total energy of all electrons in coincidence
		std::vector<TH2I*>fHistKERvsEtot;	///< Total energy of all IONS (KER) vs. total energy of all electrons in coincidence
		std::vector<TH2I*>fHistKERvsEtotCorrected;	///< Total energy of all IONS (KER) vs. total energy of all electrons in coincidence
		std::vector<TH2I*>fHistEeTotvsEtot;	///< Total energy of all IONS (KER) vs. total energy of all electrons in coincidence
		std::vector<TH1I*>fHistDelayCoinc;	///< Counts in coincidence vs. Delay
		std::vector<TH2I*>fHistKERvsDelay;	///< KER vs. Delay
		std::vector<TH2I*>fHistEeTotvsDelay;	///< Ee total vs. Delay
		std::vector<TH1I*>fHistDeltaPhi;	///< Delta Phi in a two particle Coincidence
		//@}
		
		/** \name Histograms of single particle in coincidence */
		//@}
		//Mom and energy histograms
		std::vector< std::vector<TH1I*> >fHistPzSingle;	///< Pz of particle in coincidence
		std::vector< std::vector<TH1I*> >fHistPxSingle;	///< Px of particle in coincidence
		std::vector< std::vector<TH1I*> >fHistPySingle;	///< Py of particle in coincidence
		std::vector< std::vector<TH1I*> >fHistEnSingle;	///< Energy of particle in coincidence
		
		//Delay related		
		std::vector< std::vector<TH2I*> >fHistPtotVsDelaySingle;///< En vs. Delay of particle in coincidence
		std::vector< std::vector<TH2I*> >fHistEnVsDelaySingle;///< En vs. Delay of particle in coincidence
		std::vector< std::vector<TH2I*> >fHistThetaVsDelaySingle;///< Theta vs. Delay of particle in coincidence
		
		//Lab-frame angular distribution histograms
		std::vector< std::vector<TH1I*> >fHistThetaSingle;	///< Theta of particle in coincidence
		std::vector< std::vector<TH1I*> >fHistPhiSingle;	///< Phi of particle in coincidence
		std::vector< std::vector<TH2I*> >fHistThetaVsPhiSingle;///< Theta vs. Phi of particle in coincidence
		std::vector< std::vector<TH2I*> >fHistThetaVsEnSingle;///< Theta vs. Energy of particle in coincidence
		
		
		std::vector< std::vector<TH1I*> >fHistMFPADIonthetaPer;///< Theta of ion for perpendicular MFPADs (can be used as condition)
		//Molecular frame photoelectron angular dist (MFPAD) histograms (for perpendicular transitions)
		std::vector< std::vector<TH2I*> >fHistMFPADzxPer;///< MFPAD in xz of electron in coincidence
		std::vector< std::vector<TH2I*> >fHistMFPADxyPer;///< MFPAD in xy of electron in coincidence
		std::vector< std::vector<TH2I*> >fHistMFPADzyPer;///< MFPAD in yz of electron in coincidence
		std::vector< std::vector<TH1I*> >fHistMFPADthetaPer;///< MFPAD theta (between mom and molecular axis) of electron in coincidence
		std::vector< std::vector<TH1I*> >fHistMFPADphiPer;///< MFPAD phi of electron in coincidence
		std::vector< std::vector<TH2I*> >fHistMFPADthetaVsDelayPer;///< MFPAD theta (between mom and molecular axis) of electron in coincidence vs delay
		std::vector< std::vector<TH2I*> >fHistMFPADthetaVsEePer;///< MFPAD theta (between mom and molecular axis) of electron in coincidence vs delay
		std::vector< std::vector<TH2I*> >fHistMFPADthetaVsKERPer;///< MFPAD theta (between mom and molecular axis) of electron in coincidence vs delay
		std::vector< std::vector<TH2D*> >fHistMFPADthetaKerVsEePer;///< MFPAD KER vs Ee filled by 1 if |cos(theta)|>0.5, -1 else
		std::vector< std::vector<TH2I*> >fHistMFPADphiVsDelayPer;///< MFPAD phi of electron in coincidence vs delay
		std::vector< std::vector<TH2I*> >fHistMFPADphiVsEePer;///< MFPAD phi of electron in coincidence vs delay
		std::vector< std::vector<TH2I*> >fHistMFPADphiVsKERPer;///< MFPAD phi of electron in coincidence vs delay
		std::vector< std::vector<TH2D*> >fHistMFPADphiKerVsEePer;///< MFPAD KER vs Ee filled by 1 if |phi-180|>135 || |phi-180|<45, -1 else
		
		// irreguläre MFPADs (weitere Drehung um theta_ion, dann liegen alle p_ion in x-achse (und nicht in xz-Ebene)
		std::vector< std::vector<TH2I*> >fHistMFPADzxPerIrreg;///< MFPAD in xz of electron in coincidence
		std::vector< std::vector<TH2I*> >fHistMFPADxyPerIrreg;///< MFPAD in xy of electron in coincidence
		std::vector< std::vector<TH2I*> >fHistMFPADzyPerIrreg;///< MFPAD in yz of electron in coincidence
		std::vector< std::vector<TH1I*> >fHistMFPADthetaPerIrreg;///< MFPAD theta (between mom and molecular axis) of electron in coincidence
		std::vector< std::vector<TH1I*> >fHistMFPADphiPerIrreg;///< MFPAD phi of electron in coincidence
		std::vector< std::vector<TH2I*> >fHistMFPADthetaVsDelayPerIrreg;///< MFPAD theta (between mom and molecular axis) of electron in coincidence vs delay
		std::vector< std::vector<TH2I*> >fHistMFPADthetaVsEePerIrreg;///< MFPAD theta (between mom and molecular axis) of electron in coincidence vs delay
		std::vector< std::vector<TH2I*> >fHistMFPADthetaVsKERPerIrreg;///< MFPAD theta (between mom and molecular axis) of electron in coincidence vs delay
		std::vector< std::vector<TH2D*> >fHistMFPADthetaKerVsEePerIrreg;///< MFPAD KER vs Ee filled by 1 if |cos(theta)|>0.5, -1 else
		std::vector< std::vector<TH2I*> >fHistMFPADphiVsDelayPerIrreg;///< MFPAD phi of electron in coincidence vs delay
		std::vector< std::vector<TH2I*> >fHistMFPADphiVsEePerIrreg;///< MFPAD phi of electron in coincidence vs delay
		std::vector< std::vector<TH2I*> >fHistMFPADphiVsKERPerIrreg;///< MFPAD phi of electron in coincidence vs delay
		std::vector< std::vector<TH2D*> >fHistMFPADphiKerVsEePerIrreg;///< MFPAD KER vs Ee filled by 1 if |phi-180|>135 || |phi-180|<45, -1 else
		
		
		
		std::vector< std::vector<TH1I*> >fHistMFPADIonthetaPar;///< Theta of ion for parallel MFPADs (can be used as condition)
		//Molecular frame photoelectron angular dist (MFPAD) histograms (for parallel transitions)
		std::vector< std::vector<TH2I*> >fHistMFPADzrPar;///< MFPAD in z vs. R of electron in coincidence
		std::vector< std::vector<TH1I*> >fHistMFPADthetaPar;///< MFPAD theta (between mom and molecular axis) of electron in coincidence
		std::vector< std::vector<TH2I*> >fHistMFPADthetaVsDelayPar;///< MFPAD theta (between mom and molecular axis) of electron in coincidence vs delay
		std::vector< std::vector<TH2I*> >fHistMFPADthetaVsEePar;///< MFPAD theta (between mom and molecular axis) of electron in coincidence vs delay
		std::vector< std::vector<TH2I*> >fHistMFPADthetaVsKERPar;///< MFPAD theta (between mom and molecular axis) of electron in coincidence vs delay
		std::vector< std::vector<TH2D*> >fHistMFPADthetaKerVsEePar;///< MFPAD KER vs Ee filled by 1 if |cos(theta)|>0.5, -1 else

		// irreguläre MFPADs (Drehung um theta_ion und phi_ion, dann liegen alle p_ion in z-achse (und nicht in Konus um z-Achse)
		std::vector< std::vector<TH2I*> >fHistMFPADzrParIrreg;///< MFPAD in z vs. R of electron in coincidence
		std::vector< std::vector<TH1I*> >fHistMFPADthetaParIrreg;///< MFPAD theta (between mom and molecular axis) of electron in coincidence
		std::vector< std::vector<TH2I*> >fHistMFPADthetaVsDelayParIrreg;///< MFPAD theta (between mom and molecular axis) of electron in coincidence vs delay
		std::vector< std::vector<TH2I*> >fHistMFPADthetaVsEeParIrreg;///< MFPAD theta (between mom and molecular axis) of electron in coincidence vs delay
		std::vector< std::vector<TH2I*> >fHistMFPADthetaVsKERParIrreg;///< MFPAD theta (between mom and molecular axis) of electron in coincidence vs delay
		std::vector< std::vector<TH2D*> >fHistMFPADthetaKerVsEeParIrreg;///< MFPAD KER vs Ee filled by 1 if |cos(theta)|>0.5, -1 else
	
		//Vs. Sum Histograms
		std::vector< std::vector<TH2I*> >fHistDeltaPhiVsPz;	///< Delta Phi in a two particle Coincidence
		
		// Asymmetry plots
		std::vector< std::vector<TH1*> >fHistAsym;///< MFPAD in z vs. R of electron in coincidence
		std::vector<TH2D* >fHistAsymKERvsEe;///< MFPAD in z vs. R of electron in coincidence
		
		
		//@}
		
		
		/** \name Momentum sum and KER conditions of coincidences */
		//@{
		std::vector<TGo4WinCond*> fConPzSum;///< PzSum Condition
		std::vector<TGo4WinCond*> fConPxSum;///< PxSum condition
		std::vector<TGo4WinCond*> fConPySum;///< PySum condition
		std::vector<TGo4WinCond*> fConEtot; ///< Total energy condition
		std::vector<TGo4PolyCond*> fConKERvsEeTot;	///< Condtion KER vs. total electron energy
		std::vector<TGo4WinCond*> fConDelayCoinc; ///<  Delay Condition in coinc
		
		//@}
		
		/** \name Single particle conditions of coincidences */
		//@{
		std::vector< std::vector<TGo4WinCond*> > fConPzSingle;///< Pz condition of particle in coinc
		std::vector< std::vector<TGo4WinCond*> > fConPxSingle;///< Px condition of particle in coinc
		std::vector< std::vector<TGo4WinCond*> > fConPySingle;///< Py condition of particle in coinc
		std::vector< std::vector<TGo4CondArray*> > fConArrayEnSingle;
		std::vector< std::vector<TGo4WinCond*> > fConEnSingle; ///< Energy of particle in coinc
		std::vector< std::vector<TGo4WinCond*> > fConThetaSingle; ///< Energy of particle in coinc	
		std::vector< std::vector<TGo4PolyCond*> > fConThetaVsEnSingle; ///< Theta vs. Energy of particle in coinc
		std::vector< std::vector<TGo4WinCond*> > fConPhiSingle; ///< Energy of particle in coinc	
		std::vector< std::vector<TGo4WinCond*> > fConMFPADIonthetaPer; ///< Theta of ion for perpendicular MFPADs	
		std::vector< std::vector<TGo4WinCond*> > fConMFPADIonthetaPar; ///< Theta of ion for parallel MFPADs				
		//@}

	//	TH1I* fHistPz;

	
	
		ClassDef(TRemiFinishProc,1);
};
#endif //TRemiFDCSPROCESSOR_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

