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


// insertion sperl 11.05.2011
		TH1I* fTotEvtsCalcDelay; ///< Delay histograms for displaying remaining events vs Delay
		std::vector<TH2I*>	fTofe_delay;	///< Histogram showing electron TOF versus optical delay
		std::vector<TH2I*>	fTofi_delay;	///< Histogram showing ion TOF versus optical delay
		std::vector<TH2I*>	fZoomTofe_delay;	///< Histogram showing zoomed electron TOF versus optical delay
		std::vector<TH2I*>	fZoomTofi_delay;	///< Histogram showing zoomed ion TOF versus optical delay
// end of insertion sperl 11.05.2011
		std::vector<TH2I*>	fEne_delay;	///< Histogram showing electron Energy versus optical delay
// begin of insertion sperl 26.01.2012
		std::vector<TH2I*>	fEnr_delay;	///< Histogram showing ion Energy versus optical delay 
		std::vector<TH2I*>	fEn_tot_delay;	///< Histogram showing KER of 1.ion and neutral of same mass plus electron energy = 2 Er + Ee, only for 2-atomic molecules of the same kind
// end of insertion sperl 26.01.2012
		std::vector<TH2I*>	fPlonge_delay;	///< Histogram showing electron long. momentum versus optical delay
		std::vector<TH2I*>	fPre_delay;	///< Histogram showing electron radial momentum versus optical delay
		std::vector<TH2I*>	fPlongi_delay;	///< Histogram showing electron long. momentum versus optical delay
		std::vector<TH2I*>	fPri_delay;	///< Histogram showing electron radial momentum versus optical delay
		std::vector<TH2I*>	fTheta_delay;	///< Histogram showing electron angular distribution versus optical delay
		std::vector<TH2I*>	fThetaSin_delay;	///< Histogram showing electron  angular distribution versus optical delay
		std::vector<TH2I*>	fThetaSinOdial_delay;	///< Histogram showing electron  angular distribution versus optical delay

		TH2I*	fInterfero1_delay;	///< Histogram showing HeNe-Interferometer Channel1 vs Delay.
		TH2I*	fInterfero2_delay;	///< Histogram showing HeNe-Interferometer Channel2 vs Delay.
		TH2I*	fInterfero1_Interfero2;	///< Histogram showing HeNe-Interferometer Channel1 vs Channel2.
		TH2I*	fcapazsensor_delay;	///< Histogram showing cpazitive Sensor vs Delay.

		TH2I*	fPlongi_Plonge;	///< Histogram showing ion long. momentum vs elctr. long. mom.

//KS 27.05.2011
		TH2I*	fTofi1_Tofi2;	///< Histogram showing ion1 ToF vs ion2 ToF.
		TH2I*	fZoomTofi1_Tofi2; ///< Histogram showing zoomed ion1 ToF vs ion2 ToF.	
//end

//insertion sperl 23.11.2010
		TH2I*	fPxi_Pxe;	///< Histogram showing ion X momentum vs elctr. X mom.
		TH2I*	fPyi_Pye;	///< Histogram showing ion Y momentum vs elctr. Y mom.
		TH2I*	fPri_Pre;	///< Histogram showing ion trans. momentum vs elctr. trans. mom.
//insertion sperl 23.11.2010
		TH1I*	fPlongSum_i_e;	///< Histogram for longitudinal momentum sum of ion plus electron
		TH2I*	fXYe_scaled;	///< Histogram showing electron position after scaling and shifting
		TGo4Picture* fMaskEne; ///< Mask for Histogram for alignment ease
		TGo4Picture* fMaskEnr; ///< Mask for Histogram for alignment ease
		TGo4Picture* fMaskXYe_scaled; ///< Mask for Histogram for alignment ease
		TGo4Picture* fMaskXYr_scaled; ///< Mask for Histogram for alignment ease
		TGo4Picture* fMaskPlongi_Plonge; ///< Mask for Histogram for alignment ease
		TH2I*	fXYr_input;	///< Display ion position picture as it comes from Unpack step
		TH2I*	fXYr_scaled;	///< Histogram showing ion position after scaling and shifting
		TH1I*	fTr_input;	///< Display ion time-of-flight as it comes from Unpack step
		std::vector<TH1I*>	fEne;	///< Showing each electron's energy
		std::vector<TH1I*>	fEnr;	///< Showing each ion's energy
// begin of insertion sperl 26.01.2012
		std::vector<TH1I*>	fEn_tot;	///< Showing KER of 1.ion and neutral of same mass plus electron energy = 2 Er + Ee, only for 2-atomic molecules of the same kind
// end of insertion sperl 26.01.2012

		// Momentum objects
		std::vector<TRemiPxyz>	mMomIon; ///< Momenta of the ions
		std::vector<TRemiPxyz>	mMomElec; ///< Momenta of electrons

		TRemiPxyz	mMomSum; ///< Total momentum sum
		TRemiPxyz	mMomSumElec;	///< Electron momentum sum
		TRemiPxyz	mMomProj;	///< Momentum of projectile

		// Input objects
		std::vector<TRemiXY>	mPosIon;	///< Positions of the ions
		std::vector<TRemiXY>	mPosElec;	///< Positions of the electrons
		std::vector<Double_t>	mTofIon;	///< Times-of-flight of the ions
		std::vector<Double_t>	mTofElec;	///< Times-of-flight of the electrons

		TRemiCalcProcMomentum*	fMomIon;	///< Object handling ion momentum calculation
		TRemiCalcProcMomentum*	fMomElec;	///< Object handling electron momentum calculation

		TRemiCalcProcDiss*	fDissociation; ///< Object to calculated momentum from dissociation

		TRemiCalcParameter*		fParaCalc;		///< Global parameter for analysis step
		TRemiCalcParameterElecCal* 	fParaCalcElecCal; 	///< Global parameter for electron energy calibration in analysis step
		TRemiMomentumParameter*	fParaMomElec;	///< Electron momentum calculation parameter
		TRemiMomentumParameter*	fParaMomIon;	///< Ion momentum calculation parameter

		TRemiUnpackEvent  	*fInput; ///< Input event
		TRemiCalcEvent		*poutevt; ///< Output event

		std::vector<TGo4PolyCond*>	fcon_ti1_ti2;	///< Poly-Condition on ToF of ion 1 vs ToF of ion 2
		TGo4WinCond*			fcon_plongsum; 	///< Condition on Z momentum sum
		TGo4WinCond*			fcon_Pze; 	///< Condition Z momentum electron 
		TGo4WinCond*			fcon_PxSum;	///< X Momentum sum condition
		TGo4WinCond*			fcon_PySum;	///< Y Momentum sum condition
		TGo4WinCond*			fcon_PzSum;	///< Z Momentum sum condition
		std::vector<TGo4WinCond*>	fcon_ene;	///< Conditions on electron energies
// insertion sperl 25 and 26.01.2012
		std::vector<TGo4WinCond*>	fcon_enr;	///< Conditions on ion energies
		std::vector<TGo4WinCond*>	fcon_en_tot;	///< Conditions on ion energies
// end of insertion sperl 25 and 26.01.2012
		
		TGo4CondArray*	fconAr_Pelong;	///< Condition array for the electron's longitudinal momentum to remove ranges with bad resolution
		Int_t mNumConPeLong;	///< Number of conditions in the condition array for the electron's longitudinal momentum

// insertion sperl 27.11.2010
		TGo4CondArray*	fconAr_Ener;	///< Condition array for the electron's energy
		Int_t mNumConEner;	///< Number of conditions in the condition array for the electron's energy
// end of insertion sperl 27.11.2010

// insertion sperl 29.11.2010
		TGo4CondArray*	fconAr_AdcEner;	///< Condition array for the electron's energy vs delay
		Int_t mNumConAdcEner;	///< Number of conditions in the condition array for the electron's energy vs delay
// end of insertion sperl 29.11.2010


		Double_t	mHistPsumMax;	///< Maximum value in momentum sum histograms

		bool mUseDissociation;	///< Specifies if Dissociation is analysed or not


		TRemiCalcProcSumSpectra*	fSumSpectra;	///< Handling of momentum and energy sum spectra

		Int_t 	mNumElec; ///< No. of electrons to analyse
		Int_t	mNumIon; ///< No. of ions to analyse
 
		Int_t adc_chan_opticaldelay;    
		Int_t adc_chan_opticaldelay_ref1;   
		Int_t adc_chan_opticaldelay_ref2;
		Int_t adc_chan_opticaldelay_ref3;

		Int_t calc_hist_raw_adc_min;	
		Int_t calc_hist_raw_adc_max; 	
		Int_t calc_hist_raw_adc_bins; 	

// insertion sperl 11.05.2011
		Int_t electron_hist_zoom_tof_center;
		Int_t ion_hist_zoom_tof_center;
// end of insertion sperl 11.05.2011

		Double_t help_circ_rad;

		Int_t calc_num_electron_plong_cond; ///< for the nice Plonge_Pre condition array



	ClassDef(TRemiCalcProc,1);
};
#endif //TRemiANLPROCESSOR_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

