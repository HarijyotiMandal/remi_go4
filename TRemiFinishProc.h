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
		// begin insertion sperl 07.06.2011
		TH1I* fCts_delay;	///< Histogram showing Event counts versus optical delay
		// end of insertion sperl 07.06.2011
		std::vector<TH2I*>	fEne_delay;	///< Histogram showing electron Energy versus optical delay
		// begin insertion sperl 26.01.2012
		std::vector<TH2I*>	fEnr_delay;	///< Histogram showing ion Energy versus optical delay
		std::vector<TH2I*>	fEn_tot_delay;	///< Histogram showing KER of 1.ion and neutral of same mass plus electron energy = 2 Er + Ee, only for 2-atomic molecules of the same kind
		// end insertion sperl 26.01.2012
		std::vector<TH2I*>	fPlonge_delay;	///< Histogram showing electron long. momentum versus optical delay
		std::vector<TH2I*>	fPre_delay;	///< Histogram showing electron radial momentum versus optical delay
		std::vector<TH2I*>	fPlongi_delay;	///< Histogram showing electron long. momentum versus optical delay
		std::vector<TH2I*>	fPri_delay;	///< Histogram showing electron radial momentum versus optical delay
		std::vector<TH2I*>	fTheta_e_delay;	///< Histogram showing electron angular distribution versus optical delay
		std::vector<TH2I*>	fThetaSin_e_delay;	///< Histogram showing electron angular distribution versus optical delay
		std::vector<TH2I*>	fThetaSinOdial_e_delay;	///< Histogram showing electron angular distribution versus optical delay
		// begin insertion sperl 26.01.2012
		std::vector<TH2I*>	fTheta_i_delay;	///< Histogram showing electron angular distribution versus optical delay
		std::vector<TH2I*>	fThetaSin_i_delay;	///< Histogram showing electron angular distribution versus optical delay
		std::vector<TH2I*>	fThetaSinOdial_i_delay;	///< Histogram showing electron angular distribution versus optical delay
		// end insertion sperl 26.01.2012
		// begin insertion sperl 23.11.2010
		TH2I*	fPlongi_Plonge;	///< Histogram showing ion long. momentum vs elctr. long. mom.
		// end insertion sperl 23.11.2010
		TH2I*	fPxi_Pxe;	///< Histogram showing ion X momentum vs elctr. X mom.
		TH2I*	fPyi_Pye;	///< Histogram showing ion Y momentum vs elctr. Y mom.
		TH2I*	fPri_Pre;	///< Histogram showing ion trans. momentum vs elctr. trans. mom.

		TGo4Picture* fMaskPlongi_Plonge; ///< Mask for Histogram for alignment ease

		std::vector<TH1I*>	fEne;	///< Showing each electron's energy
		std::vector<TH1I*>	fEnr;	///< Showing each ion's energy
		// insertion sperl 25 and 26.01.2012
		std::vector<TH1I*>	fEn_tot;	///< Showing KER of 1.ion and neutral of same mass plus electron energy = 2 Er + Ee, only for 2-atomic molecules of the same kind
		std::vector<TH2I*>	fEne_Enr; 	///< Energy ion 1 vs energy electron 1
		// insertion sperl 25. and 26.01.2012

		// begin insertion sperl 23.11.2010
		std::vector<TH2I*>	fZoomPxPlong_e;	///< zoomed Histograms to show X mom vs. longitudinal momentum
		std::vector<TH2I*>	fZoomPyPlong_e;	///< zoomed Histograms to show Y mom vs. longitudinal momentum
		std::vector<TH2I*>	fZoomPxPy_e;	///< zoomed Histograms to show XY momentum
		std::vector<TH2I*>	fZoomPtransPlong_e;	///< Histograms to show transverse vs. longitudinal momentum
		std::vector<TH2D*>	fZoomSinCorrPtransPlong_e;	///< Histograms to show transverse vs. longitudinal momentum
		// begin insertion sperl 26.01.2012
		std::vector<TH2I*>	fZoomPxPlong_i;	///< zoomed Histograms to show X mom vs. longitudinal momentum
		std::vector<TH2I*>	fZoomPyPlong_i;	///< zoomed Histograms to show Y mom vs. longitudinal momentum
		std::vector<TH2I*>	fZoomPxPy_i;	///< zoomed Histograms to show XY momentum
		std::vector<TH2I*>	fZoomPtransPlong_i;	///< Histograms to show transverse vs. longitudinal momentum
		std::vector<TH2D*>	fZoomSinCorrPtransPlong_i;	///< Histograms to show transverse vs. longitudinal momentum
		// end insertion sperl 26.01.2012
	        std::vector<TH1D*>      fTheta_e;         /// Angular distribution
		std::vector<TH1D*>      fThetaSin_e;      /// Angular Dist. devided by sin(Theta)
		std::vector<TH1D*>      fThetaSinOdial_e;      /// Angular Dist. devided by sin(Theta) generated with dedicated Make
		std::vector<TH2D*>	fThetaEn_e;	///< Histograms to show transverse vs. longitudinal momentum
		// begin insertion sperl 26.01.2012
	        std::vector<TH1D*>      fTheta_i;         /// Angular distribution
		std::vector<TH1D*>      fThetaSin_i;      /// Angular Dist. devided by sin(Theta)
		std::vector<TH1D*>      fThetaSinOdial_i;      /// Angular Dist. devided by sin(Theta) generated with dedicated Make
		std::vector<TH2D*>	fThetaEn_i;	///< Histograms to show transverse vs. longitudinal momentum
		// end insertion sperl 26.01.2012
	        std::vector<TH1I*>      fPx_e; ///< electron x-momentum
	        std::vector<TH1I*>      fPy_e; ///< electron y-momentum
	        std::vector<TH1I*>      fPlong_e; ///< electron longitudinal momentum
		std::vector<TH1I*>      fPx_i; ///< ion x-momentum
	        std::vector<TH1I*>      fPy_i; ///< ion y-momentum
	        std::vector<TH1I*>      fPlong_i; ///< ion longitudinal momentum
	        std::vector<TGo4WinCond*> fcon_Px_e; ///< electron x-momentum condition 
	        std::vector<TGo4WinCond*> fcon_Py_e; ///< electron y-momentum condition
	        std::vector<TGo4WinCond*> fcon_Plong_e; ///< electron longitudinal momentum condition
	        std::vector<TGo4WinCond*> fcon_en_e; ///< electron energy condition
		//end of insertion sperl 23.11.2010

		std::vector<TGo4CondArray*>         fconAr_DelayEn_e; ///< Condition array for Delay in Delay - electron Energy Histogram
		Int_t                   mNumConDelayEn_e; ///< Number of conditions in the condition array for the electron's energy vs delay

		TRemiCalcEvent		*fInput; ///< Input event
		TRemiFinishEvent	*poutevt; ///< Output event
		TGo4Picture*            fMaskEneFin; ///< Energy mask for fin
		TGo4Picture* 		fMaskEnrFin; ///< Mask for Histogram for alignment ease
  
		TGo4Picture* fMaskZoomSinCorrPtransPlong; ///< Mask for Histogram for alignment ease
		TGo4Picture* fMaskZoomPxPlong; ///< Mask for Histogram for alignment ease
		TGo4Picture* fMaskZoomPyPlong; ///< Mask for Histogram for alignment ease


		Int_t mNumElec;	///< No. of electrons
		Int_t mNumIon;	///< No. of ions
		

		TRemiFinishParameter *fParaFinish; ///< Parameter Object for Fin step
		TRemiCalcParameterElecCal *fParaCalcElecCal;	///< Parameter from Calc step for electron calibration

		std::vector <TRemiPxyz> mMomIon; ///< Ion momentum vectors
		std::vector <TRemiPxyz> mMomElec; ///< Electron momentum vectors
		TRemiPxyz mMomProj; ///< Initial momentum vector of the projectile;

		Int_t calc_hist_raw_adc_min;	
		Int_t calc_hist_raw_adc_max; 	
		Int_t calc_hist_raw_adc_bins; 	

		ClassDef(TRemiFinishProc,1);
};
#endif //TRemiFDCSPROCESSOR_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

