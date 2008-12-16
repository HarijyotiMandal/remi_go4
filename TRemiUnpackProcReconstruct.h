//
// C++ Interface: TRemiUnpackProcReconstruct
//
// Description: 
//
//
// Author: Arne Senftleben <arne.senftleben@mpi-hd.mpg.de>, (C) 2008
//
// Copyright: See COPYING file that comes with this distribution
//
//
#ifndef TREMIUNPACKPROCRECONSTRUCT_H
#define TREMIUNPACKPROCRECONSTRUCT_H

#include "TRemiIncludeFunctions.h"
#include "TRemiReconstructParameter.h"

#include "TGo4WinCond.h"

#include "TString.h"

#include "ConfigFile.h"

#include <vector.h>

/**
 * \brief Handles reconstruction of lost events in the unpack step
 */
class TRemiUnpackProcReconstruct : protected TRemiIncludeFunctions
{
	public:
		TRemiUnpackProcReconstruct();
		TRemiUnpackProcReconstruct(ConfigFile *UnpackConf, TString particle);
		~TRemiUnpackProcReconstruct();
		
		void TsumCheckHits(vector<Int_t> &TdcData1, vector<Int_t> &TdcData2, TGo4WinCond *TsumCondition);
	
	private:
		TRemiReconstructParameter*	fParaReconst; ///< Parameter for reconstruction of this particle
};

#endif
