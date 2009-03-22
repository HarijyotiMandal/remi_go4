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

#include "ConfigFile.h"

/**
 * \brief Main class to calculate a particles momentum
*/
class TRemiAnlMomentum : protected TRemiIncludeFunctions
{
	public:
		TRemiAnlMomentum(ConfigFile *AnlConf);
		
		TRemiAnlMomentum();
	
		~TRemiAnlMomentum();
		
	protected:
		TRemiPxyz *mMomentum; ///< Momentum vector of current particle
	
	ClassDef(TRemiAnlMomentum, 1);
};

#endif
