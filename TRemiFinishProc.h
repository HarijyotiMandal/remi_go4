//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This is the main header file for the Finish step
//----------------------------------------------------------------
#ifndef TRemiFDCSPROCESSOR_H
#define TRemiFDCSPROCESSOR_H

#include "TRemiCalcParameterElecCal.h"
#include "TRemiFinishParameter.h"
#include "TRemiFinishEvent.h"
#include "TRemiCalcEvent.h"
#include "TRemiPxyz.h"
#include "TRemiIncludeFunctions.h"
#include "TH2Fsmooth.h"
#include "TRemiPxyz.h"


#include "TGo4EventProcessor.h"
#include "TGo4WinCond.h"
#include "TGo4CondArray.h"
#include "TGo4PolyCond.h"

#include "TH1.h"
#include "TH2.h"

#include <vector>

class TRemiFinishEvent; // This declaration is unavoidable because of a loop inclusion between TRemiFinishProc and TRemiFinishEvent 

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
		
		TH1I* fCts_delay;	///< Histogram showing Event counts versus optical delay

//		Versuch Tof Elec in Fin step
//		std::vector<TH2I*>	fTofe_delay;	///< Histogram showing electron tof versus optical delay
//		std::vector<TH2I*>	fTofr_delay;	///< Histogram showing ion tof versus optical delay

		std::vector<TH2I*>	fEne_delay;	///< Histogram showing electron Energy versus optical delay
		std::vector<TH2I*>	fEnr_delay;	///< Histogram showing ion Energy versus optical delay
		TH2I*			fEne_tot_delay;	///< Histogram showing energy of 1.electron plus energy of 2.electron
//		TH1I*			fMolecElecAngle;  ///< Emssion angle of first electron (with respect to molecule)
		TH1I*			fMolecElecAngleCos;  ///< Emssion angle of first electron (with respect to molecule) with sinosoidal correction
//		TH2I*			fMolecElecAngle_delay;  ///< Emssion angle of first electron (with respect to molecule) versus delay
		TH2I*			fMolecElecAngleCos_delay;  ///< Emssion angle of first electron (with respect to molecule) with sinosoidal correction versus delay
//		TH2I*			fEn_tot_MolecElecAngle;   ///< Total energy vs Emssion angle of first electron (with respect to molecule)
		TH2I*			fEn_tot_MolecElecAngleCos;   ///< Total energy vs Emssion angle of first electron (with respect to molecule)
//		TH2I*			fEn_diff_MolecElecAngle;   ///< Difference of energy vs Emssion angle of first electron (with respect to molecule)
		TH2I*			fEn_diff_MolecElecAngleCos;   ///< Difference of energy vs Emssion angle of first electron (with respect to molecule)
		TH2I*			fEne_MolecElecAngleCos;   ///< Electron energy vs Emssion angle of electron (with respect to molecule)
		TH2I*			fKER_MolecElecAngleCos;   ///< KER vs Emssion angle of electron (with respect to molecule)
		TH2I*			fEn_tot_delay;	///< Histogram showing KER of 1.ion and neutral of same mass plus electron energy = 2 Er + Ee, only for 2-atomic molecules of the same kind		
		TH2I*			fEn_diff_delay;	///< Histogram showing KER of 1.ion and neutral of same mass minus electron energy = 2 Er - Ee, only for 2-atomic molecules of the same kind
		std::vector<TH2I*>	fPze_delay;	///< Histogram showing electron long. momentum versus optical delay
		std::vector<TH2I*>	fPre_delay;	///< Histogram showing electron radial momentum versus optical delay
		std::vector<TH2I*>	fPzi_delay;	///< Histogram showing ion long. momentum versus optical delay

		TH1D*			fAsymPzi;		///< Longitudinal momentum of ion 1, asymmetry
		TH1D*			fAsymPze;		///< Longitudinal momentum of electron 1, asymmetry
		TH2D*			fAsymPzi_Pze;		///< Histogram correlated and anticorrelated, ion long. momentum vs elctr. long. mom., asymmetry
		TH2D*			fAsymPzi_2Enr;		///< Histogram showing ion long. momentum versus KER, asymmetry
		TH1D*			fAsym2Enr;		///< Histogram correlated and anticorrelated KER, asymmetry
		TH1D*			fAsymEne;		///< Histogram correlated and anticorrelated electron energy, asymmetry
		TH1D*			fAsymEntot;		///< Histogram correlated and anticorrelated total energy, asymmetry
		TH1D*			fAsymEndiff;		///< Histogram correlated and anticorrelated energy difference, asymmetry
		TH2D*			fAsymEncorr;		///< Histogram showing electron energy vs KER, asymmetry
		TH2D*			fAsymEtot_KER;		///< Histogram showing KER vs Etot, asymmetry
		TH2D*			fAsymEtot_Ene;		///< Histogram showing Ee vs Etot, asymmetry
		TH1D*			fAsymdelay;		///< Delay, asymmetry
		TH2D*			fAsymPzi_delay;		///< Histogram showing ion long. momentum versus optical delay, asymmetry
		TH2D*			fAsym2Enr_delay;	///< Histogram showing ion 2 * Energy (=KER) versus optical delay, only for 2-atomic molecules of the same kind, asymmetry
		TH2D*			fAsymEne_delay;		///< Histogram correlated and anticorrelated electron energy versus optical delay, only for 2-atomic molecules of the same kind, asymmetry
		TH2D*			fAsymEntot_delay;	///< Histogram correlated and anticorrelated total energy versus optical delay, only for 2-atomic molecules of the same kind, asymmetry
		TH2D*			fAsymEndiff_delay;	///< Histogram correlated and anticorrelated energy difference versus optical delay, only for 2-atomic molecules of the same kind, asymmetry
		TH2D*			fAsym_MFPAD_PxPy_e;	///< Histogram correlated and anticorrelated, Molecular frame - electron x-momentum vs y-momentum, only for 2-atomic molecules of the same kind, asymmetry
		TH2D*			fAsym_MFPAD_PxPz_e;	///< Histogram correlated and anticorrelated, Molecular frame - electron x-momentum vs z-momentum, only for 2-atomic molecules of the same kind, asymmetry
		TH2D*			fAsym_MFPAD_PyPz_e;	///< Histogram correlated and anticorrelated, Molecular frame - electron y-momentum vs z-momentum, only for 2-atomic molecules of the same kind, asymmetry


		std::vector<TH2I*>	fPri_delay;		///< Histogram showing ion radial momentum versus optical delay
//		std::vector<TH2I*>	fTheta_e_delay;		///< Histogram showing electron angular distribution versus optical delay
//		std::vector<TH2I*>	fThetaSin_e_delay;	///< Histogram showing electron angular distribution versus optical delay
		std::vector<TH2I*>	fThetaCos_e_delay;	///< Histogram showing electron angular distribution with cosine correction versus optical delay
//		std::vector<TH2I*>	fThetaSinOdial_e_delay;	///< Histogram showing electron angular distribution versus optical delay
		std::vector<TH2I*>	fPhi_e_delay;		///< Histogram showing electron angular distribution versus optical delay
//		std::vector<TH2I*>	fTheta_i_delay;		///< Histogram showing ion angular distribution versus optical delay
//		std::vector<TH2I*>	fThetaSin_i_delay;	///< Histogram showing ion angular distribution versus optical delay
		std::vector<TH2I*>	fThetaCos_i_delay;	///< Histogram showing ion angular distribution with cosine correction versus optical delay
//		std::vector<TH2I*>	fThetaSinOdial_i_delay;	///< Histogram showing ion angular distribution versus optical delay
		std::vector<TH2I*>	fPhi_i_delay;		///< Histogram showing ion angular distribution versus optical delay		
		
		std::vector<TH2I*>	fPzi_Pze;			///< Histogram showing ion long. momentum vs electr. long. mom.
		std::vector<TH2I*>	fPxi_Pxe;			///< Histogram showing ion X momentum vs electr. X mom.
		std::vector<TH2I*>	fPyi_Pye;			///< Histogram showing ion Y momentum vs electr. Y mom.
		std::vector<TH2I*>	fPri_Pre;			///< Histogram showing ion trans. momentum vs electr. trans. mom.
		TH2I*			fPze1_Pze2;			///< Histogram showing electron 1 long. momentum vs electron 2 long. mom.
		TH2I*			fPre1_Pre2;			///< Histogram showing electron 1 long. momentum vs electron 2 long. mom.		
		TH1I*			fEne_tot;			///< Histogram showing electron 1 energy plus electron 2 energy
		TH2I*			fEne1_Ene2;			///< Histogram showing electron 1 energy vs electron 2 energy
		TH2I*			fEne_tot_Ene1;			///< Histogram showing electron 1 energy + electron 2 energy vs + electron 1 energy
		TH2I*			fEne_tot_Ene2;			///< Histogram showing electron 1 energy + electron 2 energy vs + electron 2 energy
		TH2I*			fThetaCos_e1_ThetaCos_e2;	///< Histogram showing electron 1 angle theta vs electron 2 angle theta
		TH2I*			fPhi_e1_Phi_e2;			///< Histogram showing electron 1 angle phi vs electron 2 angle phi
		TH1D*			fPzi_Pze1_Pze2_sum;		///< Histogram showing longitudinal momentum sum of ion 1, electron 1 and electron 2

		TH2I*			fPze1_Pze2_reconstr;			///< Histogram showing electron 1 long. momentum vs electron 2 long. mom. which has been reconstructed from the doubly charged ion
		TH2I*			fPre1_Pre2_reconstr;			///< Histogram showing electron 1 long. momentum vs electron 2 long. mom. which has been reconstructed from the doubly charged ion		
		TH2I*			fThetaCos_e1_ThetaCos_e2_reconstr;	///< Histogram showing electron 1 angle theta vs electron 2 angle theta which has been reconstructed from the doubly charged ion
		TH2I*			fPhi_e1_Phi_e2_reconstr;		///< Histogram showing electron 1 angle phi vs electron 2 angle phi which has been reconstructed from the doubly charged ion

		
		TGo4Picture* fMaskPzi_Pze; ///< Mask for Histogram for alignment ease

		std::vector<TH1I*>	fEne;		///< Showing each electron's energy
		std::vector<TH1I*>	fEnr;		///< Showing each ion's energy
		TH1I*	fEn_tot;			///< Showing KER of 1.ion and neutral of same mass plus electron energy = 2 Er + Ee, only for 2-atomic molecules of the same kind
		TH1I*	fEn_diff;			///< Showing KER of 1.ion and neutral of same mass minus electron energy = 2 Er - Ee, only for 2-atomic molecules of the same kind
		TH2I*	fEn_corr; 			///< KER of ion 1 and neutral atom vs energy electron 1, only for 2-atomic molecules of the same kind
//		TH2I*	fEnr1_Enr2; 			///< Energy of ion 1 vs energy energy of ion 2, only for 2-atomic molecules of the same kind
		TH2I*	fEn_tot_ThetaCos_i; 		///< KER of ion 1 and neutral atom and energy electron 1 = 2 Er + Ee vs Theta of ion 1, only for 2-atomic molecules of the same kind
		TH2I*	fEn_tot_Phi_i; 			///< KER of ion 1 and neutral atom and energy electron 1 = 2 Er + Ee vs Phi of ion 1, only for 2-atomic molecules of the same kind	
		TH2I*	fEn_tot_Pz_e; 			///< KER of ion 1 and neutral atom and energy electron 1 = 2 Er + Ee vs longitudinal momentum of electron 1, only for 2-atomic molecules of the same kind	

		TH2I*	fEn_tot_KER; 			///< KER of ion 1 and neutral atom vs total energy restframe, only for 2-atomic molecules of the same kind
		TH2I*	fEn_tot_Ene; 			///< Energy of electron 1 vs total energy in restframe, only for 2-atomic molecules of the same kind
		TH2I*	fEtot_KER_restframe; 			///< KER of ion 1 and neutral atom vs total energy restframe, only for 2-atomic molecules of the same kind
		TH2I*	fEtot_Ene_restframe; 			///< Energy of electron 1 vs total energy in restframe, only for 2-atomic molecules of the same kind


		std::vector<TH2I*>	fPxPz_e;	///< Histograms to show X mom vs. longitudinal momentum
		std::vector<TH2I*>	fPyPz_e;	///< Histograms to show Y mom vs. longitudinal momentum
		std::vector<TH2I*>	fPxPy_e;	///< Histograms to show XY momentum
		std::vector<TH2I*>	fPrPz_e;	///< Histograms to show transverse vs. longitudinal momentum
		std::vector<TH2D*>	fSinCorrPrPz_e;	///< Histograms to show transverse vs. longitudinal momentum
		std::vector<TH2I*>	fPxPz_i;	///< Histograms to show X mom vs. longitudinal momentum
		std::vector<TH2I*>	fPyPz_i;	///< Histograms to show Y mom vs. longitudinal momentum
		std::vector<TH2I*>	fPxPy_i;	///< Histograms to show XY momentum
		std::vector<TH2I*>	fPrPz_i;	///< Histograms to show transverse vs. longitudinal momentum
		std::vector<TH2D*>	fSinCorrPrPz_i;	///< Histograms to show transverse vs. longitudinal momentum
	        std::vector<TH1D*>      fTheta_e;         /// Angular distribution
//		std::vector<TH1D*>      fThetaSin_e;      /// Angular Dist. devided by sin(Theta)
		std::vector<TH1D*>      fThetaCos_e;      /// Cosinus Angular Distribution
//		std::vector<TH1D*>      fThetaSinOdial_e;      /// Angular Dist. devided by sin(Theta) generated with dedicated Make
		std::vector<TH2D*>	fThetaCosEn_e;	///< Histograms to show transverse vs. longitudinal momentum
		std::vector<TH1D*>      fPhi_e;         /// Angular distribution
		std::vector<TH2D*>	fPhiEn_e;	///< Histograms to show Energy vs Phi
		std::vector<TH2D*>	fPhiThetaCos_e;	///< Histograms to show Phi vs Theta
//		std::vector<TH2D*>	fPhiThetaOdial_e;	///< Histograms to show Phi vs Theta
	        std::vector<TH1D*>      fTheta_i;         /// Angular distribution
//		std::vector<TH1D*>      fThetaSin_i;      /// Angular Dist. devided by sin(Theta)
		std::vector<TH1D*>      fThetaCos_i;      /// Cosinus Angular Distribution of ion
//		std::vector<TH1D*>      fThetaSinOdial_i;      /// Angular Dist. devided by sin(Theta) generated with dedicated Make
		std::vector<TH2D*>	fThetaCosEn_i;	///< Histograms to show transverse vs. longitudinal momentum
		std::vector<TH1D*>      fPhi_i;         /// Angular distribution
		std::vector<TH2D*>	fPhiEn_i;	///< Histograms to show Energy vs Phi
		std::vector<TH2D*>	fPhiThetaCos_i;	///< Histograms to show Phi vs Theta
//		std::vector<TH2D*>	fPhiThetaOdial_i;	///< Histograms to show Phi vs Theta

	        std::vector<TH1I*>      fPx_e; ///< electron x-momentum
	        std::vector<TH1I*>      fPy_e; ///< electron y-momentum
	        std::vector<TH1I*>      fPz_e; ///< electron longitudinal momentum
	        std::vector<TH1I*>      fPtot_e; ///< electron total momentum
		std::vector<TH1I*>      fPx_i; ///< ion x-momentum
	        std::vector<TH1I*>      fPy_i; ///< ion y-momentum
	        std::vector<TH1I*>      fPz_i; ///< ion longitudinal momentum
       	        std::vector<TH1I*>      fPtot_i; ///< ion total momentum
       	        TH1I*  	fEn_check_i; ///< ion check energy
       	        TH1I*   fEn_check_e; ///< electron check energy
       	        TH1I*  	fPz_check_i; ///< ion check momentum


	        TH1I*      		fMFPAD_Px_e; 	///< Molecular frame - electron x-momentum
	        TH1I*      		fMFPAD_Py_e; 	///< Molecular frame - electron y-momentum
		TH1I*      		fMFPAD_Px_i; 	///< Molecular frame - ion x-momentum
//		TH1I*      		fMFPAD_Py_i; 	///< Molecular frame - ion y-momentum - all counts have to be at py = 0
	        TH2I*      		fMFPAD_PxPy_e; 	///< Molecular frame - electron x-momentum vs y-momentum
	        TH2I*      		fMFPAD_PxPz_e; 	///< Molecular frame - electron y-momentum vs z-momentum
	        TH2I*      		fMFPAD_PyPz_e; 	///< Molecular frame - electron y-momentum vs z-momentum
		TH2I*      		fMFPAD_PxPz_i; 	///< Molecular frame - ion x-momentum vs z-momentum
//		TH2I*      		fMFPAD_PyPz_i; 	///< Molecular frame - ion y-momentum vs z-momentum - al counts have to be at py = 0
		TH1I*			fMFPAD_Phi_e;	///< Molecular frame - Histograms to show azimut Phi of electron
		TH2I*			fMFPAD_PhiThetaCos_e;	///< Molecular frame - Histograms to show azimut Phi vs polar Theta

	        TH2I*      		fMFPAD_Pxe_delay; 	///< Molecular frame - electron x-momentum vs delay
	        TH2I*      		fMFPAD_Pye_delay; 	///< Molecular frame - electron y-momentum vs delay

	        TH2I*      		fMFPAD_Total_PxPy_e; 	///< Total Molecular frame - electron x-momentum vs y-momentum
	        TH2I*      		fMFPAD_Total_PxPz_e; 	///< Total Molecular frame - electron y-momentum vs z-momentum
	        TH2I*      		fMFPAD_Total_PyPz_e; 	///< Total Molecular frame - electron y-momentum vs z-momentum
	        TH2I*      		fMFPAD_Total_PxPz_e_turnphi_e; 	///< Total Molecular frame - electron y-momentum vs z-momentum
	        TH2I*      		fMFPAD_Total_PxPz_e_turnphi_e_sincorr; 	///< Total Molecular frame - electron y-momentum vs z-momentum
	        
		TH2I*	fEnr1_Enr2; 			///< Energy of ion 1 vs energy of ion 2, only for 2-atomic molecules of the same kind
		TH2I*	fEcorr_Coulomb; 		///< Sum Energy of ion 1 and 2 vs energy of electron 1, only for 2-atomic molecules of the same kind
		TH2I*	fSumEnr_delay; 			///< Sum Energy of ion 1 and 2 vs delay, only for 2-atomic molecules of the same kind
		TH2I*	fDiffEnr_delay; 		///< Difference Energy of ion 1 and 2 vs delay, only for 2-atomic molecules of the same kind
		TH2I*	fSumEnr_Ene_delay;		///< Sum Energy of ion 1, 2 and of electron 1 vs delay, only for 2-atomic molecules of the same kind



		// all finish step conditions commented, since they don't affect all histograms at the same time

		TGo4WinCond* fconCts_delay; 			///< cts vs delay condition

	        std::vector<TGo4WinCond*> fcon_Px_e;		///< electron x-momentum condition
	        TGo4WinCond* fconMFPAD_Px_e;		///< electron x-momentum condition 	        
	        std::vector<TGo4WinCond*> fcon_Py_e;		///< electron y-momentum condition
	        std::vector<TGo4WinCond*> fcon_Pz_e;		///< electron longitudinal momentum condition
	        std::vector<TGo4WinCond*> fcon_Px_r;		///< ion x-momentum condition 
	        std::vector<TGo4WinCond*> fcon_Py_r;		///< ion y-momentum condition
	        std::vector<TGo4WinCond*> fcon_Pz_r;		///< ion longitudinal momentum condition
	        std::vector<TGo4WinCond*> fcon_En_e;		///< electron energy condition
		std::vector<TGo4WinCond*> fcon_En_r;		///< ion energy condition
		TGo4WinCond*	fconThetaCos_i;			///< Condition on Polar angle of 1.ion

		std::vector<TGo4CondArray*> fconAr_DelayEn_e; 	///< Condition array for Delay in Delay - electron Energy Histogram
		Int_t mNumConDelayEn_e; 			///< Number of conditions in the condition array for the electron's energy vs delay

		TGo4WinCond*	fconEn_tot;			///< Condition on KER of 1.ion and neutral plus electron energy = 2 Er + Ee, only for 2-atomic molecules of the same kind
		TGo4WinCond*	fconEn_diff;			///< Condition on KER of 1.ion and neutral minus electron energy = 2 Er - Ee, only for 2-atomic molecules of the same kind
		TGo4PolyCond*	fconEne_2Enr; 			///< Poly-Condition on KER of ion 1 and neutral atom vs energy electron 1, only for 2-atomic molecules of the same kind
		TGo4PolyCond*   fconEne_MolecElecAngleCos;	///< Poly-Condition on Energy of electron 1 vs angle between molecule and electron, only for 2-atomic molecules of the same kind
		TGo4WinCond*	fconMolecElecAngleCos; 		///< Condition on Emssion angle of first electron (with respect to molecule), only for 2-atomic molecules of the same kind

		TGo4CondArray*	fconAr_Delay_fin;	///< Condition array for the delay
		Int_t mNumConDelayFin;			///< Number of conditions in the condition array for the delay

		TRemiCalcEvent		*fInput; 	///< Input event
		TRemiFinishEvent	*poutevt; 	///< Output event
		TGo4Picture*            fMaskEneFin; 	///< Energy mask for fin
		TGo4Picture* 		fMaskEnrFin; 	///< Mask for Histogram for alignment ease
  
		TGo4Picture* fMaskSinCorrPrPz; 	///< Mask for Histogram for alignment ease
		TGo4Picture* fMaskPxPz; 	///< Mask for Histogram for alignment ease
		TGo4Picture* fMaskPyPz; 	///< Mask for Histogram for alignment ease


		Int_t mNumElec;	///< No. of electrons
		Int_t mNumIon;	///< No. of ions

//		Versuch Tof Elec in Fin step
//		std::vector<Double_t>	mTofElec;	///< Times-of-flight of the electrons

		TRemiFinishParameter *fParaFinish; ///< Parameter Object for Fin step
		TRemiCalcParameterElecCal *fParaCalcElecCal;	///< Parameter from Calc step for electron calibration

		std::vector <TRemiPxyz> mMomIon; ///< Ion momentum vectors
		std::vector <TRemiPxyz> mMomElec; ///< Electron momentum vectors
		TRemiPxyz mMomMolec; ///< H2 Molecule momentum vectors
		TRemiPxyz mMomElec2reconstr; ///< 2nd electron momentum vectors, if momentum of second electron has to be reconstructed from ion and 1st electron momenta
		TRemiPxyz mMomProj; ///< Initial momentum vector of the projectile;

		Int_t calc_hist_raw_adc_min;	
		Int_t calc_hist_raw_adc_max; 	
		Int_t calc_hist_raw_adc_bins; 	
		
//		Double_t mIonMass;
		Double_t mElectronCorrAngle;
		Bool_t mPxPyPz;

		ClassDef(TRemiFinishProc,1);
};
#endif //TRemiFDCSPROCESSOR_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

