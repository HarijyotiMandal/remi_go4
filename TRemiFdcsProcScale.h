#ifndef TRemiFDCSSCALE_H
#define TRemiFDCSSCALE_H

#include "TRemiIncludeFunctions.h"
#include "TRemiPxyz.h"

#include "ConfigFile.h"

#include "TGo4CondArray.h"
#include "TGo4Picture.h"

#include "TH1.h"
#include "TH2.h"
#include "TString.h"

#include <vector>

/**
 * \brief Class to create and fill histograms used to scale the different measurement sets in the Fdcs step
 */

class TRemiFdcsProcScale : protected TRemiIncludeFunctions
{
	public:
		TRemiFdcsProcScale();
		TRemiFdcsProcScale(ConfigFile *FdcsConf);
		~TRemiFdcsProcScale();
		
		void FillScaleHistograms(TRemiPxyz* Pe2);
		
	private:
		Int_t	mNumRadCuts;	///< No. of radial cuts through fPzr_overl
		Int_t	mNumHorCuts;	///< No. of horizontal cuts through fPzr_overl
		Int_t	mNumComb;	///< Number of Combinations of measurement sets
		
		TGo4CondArray	*fConarHorCut;	///< Condition array defining horizontal cuts in fPzr_overl
		TGo4CondArray	*fConarRadCut;	///< condition array defining radial cuts in fPzr_overl
		TGo4CondArray	*fConarPoly;	///< Condition array of polyconditions to select momentum space for each measurement
		
		std::vector<TGo4Picture*>	fPicCutRad;	///< Picture for momentum cuts - radial
		std::vector<TGo4Picture*>	fPicCutRad2pi;	///< Picture for momentum cuts - radial
		std::vector<TGo4Picture*>	fPicCutHor;	///< Picture for momentum cuts - horizontal
		
		TGo4Picture* fPicOverlComb;	///< Picture to show all overlay histograms for all combinations
		TGo4Picture* fPicScatPlaneComb;	///< Picture to show all scattering plane overlay histograms for all combinations
		
		std::vector< TGo4Picture* >	fPicScatPlaneSingle; 	///< Picture to show all scattering plane overlay histograms for a single combination
		
		std::vector< std::vector<TH1I*> >	fPzr_cut_rad;	///< Radial cuts through fPzr_overl
		std::vector< std::vector<TH1I*> >	fPzr_cut_rad2pi;	///< Radial cuts through fPzr_overl
		std::vector< std::vector<TH1I*> >	fPzr_cut_hor;	///< Horizontal cuts through fPzr_overl
		
		std::vector<TH2I*>	fPzr_overl;	///< Second electron momenta overlayed
		
		std::vector<TH2I*>	fPzr_scatplane;	///< Second electron momenta in the scattering plane overlayed 
		
		ClassDef(TRemiFdcsProcScale, 1);
};
#endif
