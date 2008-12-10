//
// C++ Interface: TRemiUnpackProcTac
//
// Description: 
//
//
// Author: Arne Senftleben <arne.senftleben@mpi-hd.mpg.de>, (C) 2008
//
// Copyright: See COPYING file that comes with this distribution
//
//
#ifndef TREMIUNPACKPROCTAC_H
#define TREMIUNPACKPROCTAC_H

#include "TRemiIncludeFunctions.h"
#include "TRemiTacParameter.h"

#include "TString.h"

#include "ConfigFile.h"

/**
 * \brief Calculates Time of flight by use of a Time-to-amplitude converter and a subsequent ADC
 */
class TRemiUnpackProcTac : protected TRemiIncludeFunctions
{
	public:
		TRemiUnpackProcTac();
		
		TRemiUnpackProcTac(ConfigFile *UnpackConf);
	
		~TRemiUnpackProcTac();
		
		Double_t GetTofWithTac();
		
		
	protected:
		TRemiTacParameter *fParaTac;
	
	ClassDef(TRemiUnpackProcTac, 1);
};

#endif
