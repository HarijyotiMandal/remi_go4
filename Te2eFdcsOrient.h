//
// C++ Interface: Te2eFdcsOrient
//
// Description: 
//
//
// Author: Arne Senftleben <arne.senftleben@mpi-hd.mpg.de>, (C) 2008
//
// Copyright: See COPYING file that comes with this distribution
//
//
#ifndef TE2EFDCSORIENT_H
#define TE2EFDCSORIENT_H

#include <vector>

#include "Te2eIncludeFunctions.h"
#include "ConfigFile.h"


/**
 * \brief Handles special Fdcs spectra for the oriented molecule case
 * 
 */
class Te2eFdcsOrient : protected Te2eIncludeFunctions
{
	
	public:

		Te2eFdcsOrient();
		Te2eFdcsOrient(ConfigFile *FdcsConf);
		~Te2eFdcsOrient();
		
	protected:
		void Init(ConfigFile *FdcsConfig = 0);
		
		TGo4CondArray *fconar_theta_m; ///< Condition Array for molecular axis polar angle
		TGo4CondArray *fconar_phi_m; ///< Condition Array for molecular axis azimuthal angle
		TGo4CondArray *fconar_scat; ///< Condition Array for scattering angle
		TGo4CondArray *fconar_en_e2; ///< Condition Array for second electron energy
		
		TH1F *fPhi; ///< Azimuthal angle of molecular axis
		
		TH1F *fThetaM_pav; ///< Polar angle of molecular axis for averaged phi_M
		vector<TH1F*>	fThetaE1_pav; ///< Angular distribution of first electron for averaged phi_M and varied theta_M
		vector<TH1F*>	fEnE1_pav; ///< Energy distribution of first electron for averaged phi_M and varied theta_M
		vector<TH1F*>	fEnE2_pav; ///< Energy distribution of second electron for averaged phi_M and varied theta_M

		Int_t mNumThetaM;	///< No. of molecular axis polar angle conditions
		Int_t mNumPhiM;	///< No. of molecular axis azimuthal angle conditions
		Int_t mNumScat;	///< No. of scattering angle conditions
		Int_t mNumEn2;	///< No. of second electron energy conditions
		
		Double_t mHistFdcsMin;	///< minimum angle in a FDCS histogram
		Double_t mHistFdcsMax:	///< maximum angle in a FDCS histogram
		Int_t mHistFdcsBins;	///< number of bins in a FDCS histogram

		Double_t mHistScatMin;	///< minimum scattering angle to plot
		Int_t mHistScatMax;	///< maximum scattering angle to plot
				orient_hist_scat_bins = 90		# number of bins in scattering angle histograms

				orient_hist_en1_min = 100		# minimum first electron energy to plot
				orient_hist_en1_max = 200		# maximum first electron energy to plot
				orient_hist_en1_bins = 50		# number of bins in first electron energy histograms

				orient_hist_en2_min = 0		# minimum second electron energy to plot
				orient_hist_en2_max = 30		# maximum second electron energy to plot
				orient_hist_en2_bins = 60		# number of bins in second electron energy histograms

				orient_hist_thetaM_min = 0		# minimum polar angle of mol. axis to plot
				orient_hist_thetaM_max = 90		# maximum polar angle of mol. axis to plot
				orient_hist_thetaM_bins = 90	# number of bins in polar angle of mol. axis histograms

				orient_hist_phiM_min = 0		# minimum azimuthal angle of mol. axis to plot
				orient_hist_phiM_max = 180		# maximum azimuthal angle of mol. axis to plot
				orient_hist_phiM_bins = 90		# number of bins in azimuthal angle of mol. axis histograms


	ClassDef(Te2eFdcsOrient, 1);
};

#endif
