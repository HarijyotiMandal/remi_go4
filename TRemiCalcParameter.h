//
// C++ Interface: TRemiCalcParameter
//
// Description: 
//
//
// Author: Arne Senftleben <arne.senftleben@mpi-hd.mpg.de>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//
#ifndef TREMIANLPARAMETER_H
#define TREMIANLPARAMETER_H

#include "TGo4Parameter.h"

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Global parameter class for the Analysis step
*/
class TRemiCalcParameter : public TGo4Parameter
{
	public:
		TRemiCalcParameter();
		TRemiCalcParameter(const char* name);
		
		~TRemiCalcParameter();
		
		void Init();
		Int_t PrintParameter(Text_t * n, Int_t) const;
		Bool_t UpdateFrom(TGo4Parameter *);
		
		Float_t	P_Proj;	///< [a.u.] Momentum of the projectile (in z-direction)
	
	ClassDef(TRemiCalcParameter, 1);
};

#endif
