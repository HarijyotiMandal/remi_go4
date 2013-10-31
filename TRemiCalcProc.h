//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This is the header for the main processing class of the Calculate step
//----------------------------------------------------------------
#ifndef TRemiANLPROCESSOR_H
#define TRemiANLPROCESSOR_H

#include "TRemiCalcProcMomentum.h"
#include "TRemiCalcProcDiss.h"
#include "TRemiCalcProcSumSpectra.h"
#include "TRemiCalcEvent.h"
#include "TRemiCalcParameter.h"
#include "TRemiCalcParameterElecCal.h"
#include "TRemiMomentumParameter.h"
#include "TRemiUnpackEvent.h"
#include "TRemiIncludeFunctions.h"
#include "TRemiPxyz.h"

#include "TGo4EventProcessor.h"
#include "TGo4WinCond.h"
#include "TGo4CondArray.h"

#include "TGo4Picture.h"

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

		TH1I* 			fTotEvtsCalcDelay; 	///< Delay histograms for displaying remaining events vs Delay
		std::vector<TH2I*>	fTofe_delay;		///< Histogram showing electron TOF versus optical delay
		std::vector<TH2I*>	fTofi_delay;		///< Histogram showing ion TOF versus optical delay
		std::vector<TH2I*>	fZoomTofe_delay;	///< Histogram showing zoomed electron TOF versus optical delay
		std::vector<TH2I*>	fZoomTofi_delay;	///< Histogram showing zoomed ion TOF versus optical delay
		std::vector<TH2I*>	fEne_delay;		///< Histogram showing electron Energy versus optical delay
		std::vector<TH2I*>	fEni_delay;		///< Histogram showing ion Energy versus optical delay 
		TH2I*			fEn_tot_delay;		///< Histogram showing KER of 1.ion and neutral of same mass plus electron energy = 2 Er + Ee, only for 2-atomic molecules of the same kind
		TH2I*			fEn_diff_delay;		///< Histogram showing KER of 1.ion and neutral of same mass minus electron energy = 2 Er - Ee, only for 2-atomic molecules of the same kind
		std::vector<TH2I*>	fPze_delay;		///< Histogram showing electron long. momentum versus optical delay
		std::vector<TH2I*>	fPre_delay;		///< Histogram showing electron radial momentum versus optical delay
		std::vector<TH2I*>	fPzi_delay;		///< Histogram showing electron long. momentum versus optical delay
		std::vector<TH2I*>	fPri_delay;		///< Histogram showing electron radial momentum versus optical delay
		std::vector<TH2I*>	fThetae_delay;		///< Histogram showing electron angular distribution versus optical delay
		std::vector<TH2I*>	fThetaeSin_delay;	///< Histogram showing electron  angular distribution versus optical delay
		std::vector<TH2I*>	fThetaeSinOdial_delay;	///< Histogram showing electron  angular distribution versus optical delay
		std::vector<TH2I*>	fPhie_delay;		///< Histogram showing electron polar distribution versus optical delay
		std::vector<TH2I*>	fThetai_delay;		///< Histogram showing electron angular distribution versus optical delay
		std::vector<TH2I*>	fThetaiSin_delay;	///< Histogram showing electron  angular distribution versus optical delay
		std::vector<TH2I*>	fThetaiSinOdial_delay;	///< Histogram showing electron  angular distribution versus optical delay
		std::vector<TH2I*>	fPhii_delay;		///< Histogram showing electron polar distribution versus optical delay
		TH2I*			fMolecElecAng_delay;  	///< Emssion angle of first electron (with respect to molecule) versus molecule axis plottet against delay

		TH2I*	fInterf_Adc3_delay;		///< Histogram showing HeNe-Interferometer Channel 3 vs Delay.
		TH2I*	fInterf_Adc5_delay;		///< Histogram showing HeNe-Interferometer Channel 5 vs Delay.
		TH2I*	fInterf_Adc7_delay;		///< Histogram showing HeNe-Interferometer Channel 7 vs Delay.
		TH2I*	fInterf_Adc9_delay;		///< Histogram showing HeNe-Interferometer Channel 9 vs Delay.
		TH2I*	fInterf_Adc3_Interf_Adc5;	///< Histogram showing HeNe-Interferometer Channel 3 vs Channel 5.
//		TH2I*	fcapazsensor_delay;		///< Histogram showing cpazitive Sensor vs Delay.


		TH2I*	fTofi1_Tofi2;		///< Histogram showing ion1 ToF vs ion2 ToF.
		TH1I*	fTofi_sum;		///< Histogram showing ion1 ToF plus ion2 ToF.		
		TH2I*	fZoomTofi1_Tofi2; 	///< Histogram showing zoomed ion1 ToF vs ion2 ToF.	
		TH2I*	fTofe1_Tofe2;  		///< Histogram showing TOF of electron 1 versus  TOF of electron 2

		TH2I*	fPzi_Pze;		///< Histogram showing ion long. momentum vs elctr. long. mom.
		TH2I*	fPxi_Pxe;		///< Histogram showing ion X momentum vs elctr. X mom.
		TH2I*	fPyi_Pye;		///< Histogram showing ion Y momentum vs elctr. Y mom.
		TH2I*	fPri_Pre;		///< Histogram showing ion trans. momentum vs elctr. trans. mom.
//		TH1I*	fPzSum_i_e;		///< Histogram for longitudinal momentum sum of ion plus electron
		TH2I*	fDPhi_Pzr; 		///< Delta Phi of ion 1 and electron 1 vs longitudinal momentum of electron 1
		
		TH2I*	fXYe_scaled;		///< Histogram showing electron position after scaling and shifting
		TH2I*	fXTofe_scaled;		///< Histogram showing electron X position vs ToF after scaling and shifting
		TH2I*	fYTofe_scaled;		///< Histogram showing electron Y position vs ToF after scaling and shifting
		TH1I*	fRade_scaled;		///< Histogram showing electron radial position after scaling and shifting
		TGo4Picture* fMaskEne; 		///< Mask for Histogram for alignment ease
		TGo4Picture* fMaskEnr; 		///< Mask for Histogram for alignment ease
		TGo4Picture* fMaskXYe_scaled; 	///< Mask for Histogram for alignment ease
		TGo4Picture* fMaskXYr_scaled; 	///< Mask for Histogram for alignment ease
		TGo4Picture* fMaskPzi_Pze; 	///< Mask for Histogram for alignment ease
		TH2I*	fXYr_input;		///< Display ion position picture as it comes from Unpack step
		TH2I*	fXYr_scaled;		///< Histogram showing ion position after scaling and shifting
		TH2I*	fXTofr_scaled;		///< Histogram showing ion X position vs ToF after scaling and shifting
		TH2I*	fYTofr_scaled;		///< Histogram showing ion Y position vs ToF after scaling and shifting
		TH1I*	fTr_input;		///< Display ion time-of-flight as it comes from Unpack step
		
		std::vector<TH1I*>	fEne;	///< Showing each electron's energy
		std::vector<TH1I*>	fEnr;	///< Showing each ion's energy
		TH1I*			fEn_tot;		///< Showing KER of 1.ion and neutral of same mass plus electron energy = 2 Er + Ee, only for 2-atomic molecules of the same kind
		TH1I*			fEn_diff;		///< Showing KER of 1.ion and neutral of same mass minus electron energy = 2 Er - Ee, only for 2-atomic molecules of the same kind
		TH2I*			fEne_2Enr; 		///< KER of ion 1 and neutral atom vs energy electron 1
		TH2I*			fEn_tot_MolecElecAng;   ///<  Total energy plotted against Emssion angle of first electron (with respect to molecule)
		TH2I*			fEn_diff_MolecElecAng;  ///<  Difference energy plotted against Emssion angle of first electron (with respect to molecule)
		TH2I*			fEn_tot_Thetai;   	///<  Total energy plotted against Emssion angle of first ion
		TH2I*			fEn_tot_Phii;   	///<  Total energy plotted against Emssion angle of first ion
		TH1I*			fMolecElecAng;   	///< Emssion angle of first electron (with respect to molecule)
		TH1I*			fMolecElecAngOdial;   	///< Emssion angle of first electron (with respect to molecule)



		// Momentum objects
		std::vector<TRemiPxyz>	mMomIon; 	///< Momenta of the ions
		std::vector<TRemiPxyz>	mMomElec; 	///< Momenta of electrons

		TRemiPxyz	mMomSum; 	///< Total momentum sum
		TRemiPxyz	mMomSumElec;	///< Electron momentum sum
		TRemiPxyz	mMomProj;	///< Momentum of projectile

		// Input objects
		std::vector<TRemiXY>	mPosIon;	///< Positions of the ions
		std::vector<TRemiXY>	mPosElec;	///< Positions of the electrons
		std::vector<Double_t>	mTofIon;	///< Times-of-flight of the ions
		std::vector<Double_t>	mTofElec;	///< Times-of-flight of the electrons

		TRemiCalcProcMomentum*	fMomIon;	///< Object handling ion momentum calculation
		TRemiCalcProcMomentum*	fMomElec;	///< Object handling electron momentum calculation
		TRemiPxyz mMomMolec; 			///< H2 Molecule momentum vectors

		TRemiCalcProcDiss*	fDissociation; 	///< Object to calculated momentum from dissociation

		TRemiCalcParameter*		fParaCalc;		///< Global parameter for analysis step
		TRemiCalcParameterElecCal* 	fParaCalcElecCal; 	///< Global parameter for electron energy calibration in analysis step
		TRemiMomentumParameter*	fParaMomElec;	///< Electron momentum calculation parameter
		TRemiMomentumParameter*	fParaMomIon;	///< Ion momentum calculation parameter

		TRemiUnpackEvent  	*fInput; 	///< Input event
		TRemiCalcEvent		*poutevt; 	///< Output event

		TGo4WinCond*			fcon_delay; 		///< Condition on delay
		std::vector<TGo4PolyCond*>	fcon_ti1_ti2;		///< Poly-Condition on ToF of ion 1 vs ToF of ion 2
		TGo4WinCond*			fcon_tofi_sum; 		///< Condition on tof sum of ion 1 and ion 2
//		TGo4WinCond*			fcon_pzsum; 		///< Condition on Z momentum sum
		TGo4WinCond*			fcon_PxSum;		///< Condition on X Momentum sum of all charged particles
		TGo4WinCond*			fcon_PySum;		///< Condition on Y Momentum sum of all charged particles
		TGo4WinCond*			fcon_PzSum;		///< Condition on Z Momentum sum of all charged particles
		TGo4WinCond*			fcon_Rade_scaled;	///< Condition on electron radial position after scaling and shifting
		std::vector<TGo4WinCond*>	fcon_ene;		///< Conditions on electron energies
		std::vector<TGo4WinCond*>	fcon_enr;		///< Conditions on ion energies
		std::vector<TGo4WinCond*>	fcon_en_tot;		///< Conditions on total energy, only for 2-atomic molecules of the same kind
		TGo4WinCond*			fcon_en_diff;		///< Conditions on difference of energy, only for 2-atomic molecules of the same kind
		std::vector<TGo4PolyCond*>	fcon_ene_2enr;		///< Poly-Condition on Energy of electron 1 vs KER of ion 1 + neutral atom
		TGo4PolyCond*			fcon_pre_pze;		///< Poly-Condition on transversal momentum vs longitudinal momentum of electron 1
//		TGo4PolyCond*			fcon_XYr_scaled;	///< Poly-Condition on ion position scaled

		TGo4CondArray*	fconAr_PrPze;	///< Condition array for the electron's longitudinal momentum to remove ranges with bad resolution
		Int_t mNumConPrPze;		///< Number of conditions in the condition array for the electron's longitudinal momentum

		TGo4CondArray*	fconAr_En;	///< Condition array for the electron's energy
		Int_t mNumConEn;		///< Number of conditions in the condition array for the electron's energy

		TGo4CondArray*	fconAr_DelayEn;	///< Condition array for the electron's energy vs delay
		Int_t mNumConDelayEn;		///< Number of conditions in the condition array for the electron's energy vs delay


		Double_t	mHistPsumMax;	///< Maximum value in momentum sum histograms

		bool mUseDissociation;		///< Specifies if Dissociation is analysed or not


		TRemiCalcProcSumSpectra*	fSumSpectra;	///< Handling of momentum and energy sum spectra

		Int_t 	mNumElec; 	///< No. of electrons to analyse
		Int_t	mNumIon; 	///< No. of ions to analyse
 
		Int_t adc_chan_opticaldelay;
		Int_t adc_chan_opticaldelay_ref1;
		Int_t adc_chan_opticaldelay_ref2;
		Int_t adc_chan_opticaldelay_ref3;
		Int_t adc_chan_opticaldelay_ref4;
		Int_t adc_chan_opticaldelay_ref5;
		Int_t adc_chan_opticaldelay_ref6;
		Int_t adc_chan_opticaldelay_ref7;
		Int_t adc_chan_opticaldelay_ref8;
		Int_t adc_chan_opticaldelay_ref9;
		Int_t adc_chan_opticaldelay_ref10;
		Int_t adc_chan_opticaldelay_ref11;
		Int_t adc_chan_opticaldelay_ref12;

		Int_t calc_hist_raw_adc_min;
		Int_t calc_hist_raw_adc_max;
		Int_t calc_hist_raw_adc_bins;


		Int_t electron_hist_zoom_tof_center;
		Int_t ion_hist_zoom_tof_center;


		Double_t help_circ_rad;


	ClassDef(TRemiCalcProc,1);
};
#endif //TRemiANLPROCESSOR_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

