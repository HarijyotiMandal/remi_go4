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

#include "TH1.h"

#include "Te2eIncludeFunctions.h"
#include "ConfigFile.h"


/**
 * Handles special Fdcs spectra for the oriented molecule case
 * 
 */
class Te2eFdcsOrient : protected Te2eIncludeFunctions
{
	
	public:

		Te2eFdcsOrient();
		Te2eFdcsOrient(ConfigFile FdcsConf);
		~Te2eFdcsOrient();
		
	protected:
		void Init();
		
		
		
		Int_t mNumThetaI; ///< No. of ion polar angle conditions
		Int_t mNumPhiI; ///< No. of ion azimuthal angle conditions
		Int_t mNumScat; ///< No. of scattering angle conditions
		Int_t mNumEn2; ///< No. of second electron energy conditions

	ClassDef(Te2eFdcsOrient, 1);
};

#endif
