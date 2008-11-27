//
// C++ Interface: TRemiUnpackProcPos
//
// Description: 
//
//
// Author: Arne Senftleben <arne.senftleben@mpi-hd.mpg.de>, (C) 2008
//
//
#ifndef TREMIUNPACKPROCPOS_H
#define TREMIUNPACKPROCPOS_H

#include "TRemiUnpackProcTof.h"

#include "TRemiXY.h"

#include <vector>

/**
 * \brief Abstract base class for all position-sensitive detector read-out classes
 * 
 * Provides the pure virtual function CalculatePosition() which is used in TRemiUnpackProc::UnpackProcessor() to calculate a particle's position. The implementation of this function has to be made in each extended class for each detector type
 */
class TRemiUnpackProcPos : public TRemiUnpackProcTof
{
	public:
		TRemiUnpackProcPos();
		
		TRemiUnpackProcPos(ConfigFile* UnpackConf, TString particle);
	
		~TRemiUnpackProcPos();
		
		virtual void CalculatePosition() = 0; ///< Has to be overwritten by extended classes
		vector<TRemiXY*> GetPosition();
		vector<Bool_t> GetFlag();
	
	protected:
		vector<TRemiXY*> mPos; ///< Object to store X and Y positions 
		vector<Bool_t> mFlag; ///< Flags if hit is considered 'good' 
		Bool_t mIsHole; ///< HexAnode has hole or not 

	ClassDef(TRemiUnpackProcPos, 1);
};

#endif
