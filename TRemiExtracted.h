//
// C++ Interface: TRemiExtracted
//
// Description: 
//
//
// Author: Arne Senftleben <arne.senftleben@mpi-hd.mpg.de>, (C) 2008
//
// Copyright: See COPYING file that comes with this distribution
//
//
#ifndef TREMIEXTRACTED_H
#define TREMIEXTRACTED_H

#include <vector.h>

#include "ConfigFile.h"

#include "TSystem.h"

/**
 * \brief Object class for raw data extracted by TRemiUnpackProcExtract
 */
class TRemiExtracted
{
	public:
		TRemiExtracted();
		TRemiExtracted(ConfigFile *UnpackConf);
	
		~TRemiExtracted();
		
	private:
		vector<Int_t> mADC;	///< contents of the ADC channels
		vector< vector<Int_t> > mTDC;	///< contents of the TDC channels
};

#endif
