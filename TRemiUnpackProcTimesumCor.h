//
// C++ Interface: TRemiUnpackProcTimesumCor
//
// Description: 
//
//
// Author: Arne Senftleben <arne.senftleben@mpi-hd.mpg.de>, (C) 2008
//
//
#ifndef TREMIUNPACKPROCTIMESUMCOR_H
#define TREMIUNPACKPROCTIMESUMCOR_H

#include "TRemiTimesumCorParameter.h"
#include "TRemiIncludeFunctions.h"

#include "ConfigFile.h"

#include "TProfile.h"
#include "TString.h"

#include <vector>


/**
 * \brief Class that corrects the time sum for a delay-line wire
*/
class TRemiUnpackProcTimesumCor : public TRemiIncludeFunctions
{
	public:
		TRemiUnpackProcTimesumCor();
		
		TRemiUnpackProcTimesumCor(ConfigFile* UnpackConf, TString particle, TString layer);
	
		~TRemiUnpackProcTimesumCor();
		
		Double_t CorrectTimesum(Double_t coordinate, Double_t timesum, Double_t detSize) const;
	
	protected:
		
		TProfile*	fProfTsumCoord;	///< Profile plot to show position dependent time sum
		TProfile*	fProfTsumCoordCor;	///< Profile plot to show position dependent time sum after correction
		
		TRemiTimesumCorParameter*	fParaTimesumCor;	///< Parameter handling the timesum correction for this wire

	ClassDef(TRemiUnpackProcTimesumCor, 1);
};

#endif
