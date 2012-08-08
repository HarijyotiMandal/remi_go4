//
// C++ Interface: TRemiFdcsProcRandom
//
// Description: 
//
//
// Author: Arne Senftleben <arne.senftleben@mpi-hd.mpg.de>, (C) 2008
//
// Copyright: See COPYING file that comes with this distribution
//
//
#ifndef TE2EFDCSRANDM_H
#define TE2EFDCSRANDM_H

#include "TRemiIncludeFunctions.h"
#include "TRemiPxyz.h"
#include "TRemiFdcsParameter.h"
#include "TH2Fsmooth.h"

#include "ConfigFile.h"

#include <vector>


/**
 * \brief Handles special Fdcs spectra for the oriented molecule case
 * 
 */
class TRemiFdcsProcRandom : protected TRemiIncludeFunctions
{
	
	public:

		TRemiFdcsProcRandom();
		TRemiFdcsProcRandom(ConfigFile *FdcsConf);
		~TRemiFdcsProcRandom();
		
		void RandomizeEvent(std::vector<TRemiPxyz*> &Pelec);
		
	protected:
		void Init(ConfigFile *FdcsConfig = 0);
		
		std::vector<TH1F*>	fRndmPx;	///< Hist for rndm x momentum
		std::vector<TH1F*>	fRndmPy;	///< Hist for rndm y momentum
		std::vector<TH1F*>	fRndmPz;	///< hist for rndm z momentum
		std::vector<TH1F*>	fRndmTheta;	///< Hist for rndm theta angle
		std::vector<TH1F*>	fRndmPhi;	///< Hist for rndm phi angle
		
		std::vector<TGo4Picture*> fPicRndmAll;	///< Picture containing all rndm histograms
		
		Int_t mNumElec;

	ClassDef(TRemiFdcsProcRandom, 1);
};

#endif
