//
// C++ Interface: TRemiAnlMomentum
//
// Description: 
//
//
// Author: Arne Senftleben <arne.senftleben@mpi-hd.mpg.de>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//
#ifndef TREMIANLMOMENTUM_H
#define TREMIANLMOMENTUM_H

#include "TRemiIncludeFunctions.h"
#include "TRemiPxyz.h"
#include "TRemiXY.h"

#include "ConfigFile.h"

#include <vector>

/**
 * \brief Main class to calculate a particle's momentum
*/
class TRemiAnlMomentum : protected TRemiIncludeFunctions
{
	public:
		TRemiAnlMomentum(ConfigFile *AnlConf);
		TRemiAnlMomentum();
		~TRemiAnlMomentum();
		
		void	SetInput (vector<Double_t> Tof, vector<TRemiXY*> Pos);
		
		void	CalculateMomentum ();
		void	FillMomentumHistograms ();
		vector<TRemiPxyz*>	GetMomentum ();
		
	protected:
		vector<TRemiPxyz*>	mMomentum;	///< Momentum vectors of current particle
		
		Int_t	mNumHits;	///< Number of hits to consider
	
	ClassDef(TRemiAnlMomentum, 1);
};

#endif
