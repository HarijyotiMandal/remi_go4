//---------------------------------------------------------------
//        Go4 Release Package v2.8-0 (build 20800) 
//                      23-Sep-2004
//---------------------------------------------------------------
//	 The GSI Online Offline Object Oriented (Go4) Project
//	 Experiment Data Processing at DVEE department, GSI
//---------------------------------------------------------------
//
//Copyright (C) 2000- Gesellschaft f. Schwerionenforschung, GSI
//                    Planckstr. 1, 64291 Darmstadt, Germany
//Contact:            http://go4.gsi.de
//----------------------------------------------------------------
//This software can be used under the license agreements as stated
//in Go4License.txt file which is part of the distribution.
//----------------------------------------------------------------
#ifndef SPARPI_H
#define SPARPI_H

#include "TGo4Parameter.h"

#define __ARRAYSIZE__ 100
#define __MEVX__ 5
#define __MEVY__ 10

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Parameter class for recoil ion momentum calculation and calibration
 */
class TRemiPionParameter : public TGo4Parameter 
{

	public:
		TRemiPionParameter();  
		TRemiPionParameter(const char* name); 
		virtual ~TRemiPionParameter();
		void Init();
		Int_t PrintParameter(Text_t * n, Int_t);
		Bool_t UpdateFrom(TGo4Parameter *);
		
		Float_t scalePx; ///< scaling factor for x momentum
		Float_t scalePy; ///< scaling factor for y momentum
		Float_t scalePz; ///< scaling factor for z momentum
		Float_t scaleT;
		Float_t jetX; ///< [mm] x position of the jet
		Float_t jetPy; ///< [au] Initial momentum of the ions in the jet
		Float_t xo; ///< [mm] x coordinate where Px=0
		Float_t yo; ///< [mm] y coordinate where Py=0
		Float_t to; ///< time where Pz=0
		Float_t U; ///< [V] acceleration voltage 
		Float_t ACCEL; ///< [m] acceleration length
		Float_t DRIFT; ///< [m] drift length
		Int_t MASS; ///< [amu] mass of ion
		Int_t CHARGE; ///< [e] charge of ion
		Int_t MOL_MASS; ///< [amu] mass of the total molecule (only used in dissociation)
		
		Float_t NewtonPo; ///< [a.u] initial momentum
		Float_t NewtonEpsilon; ///< precision
		Int_t NewtonMaxI; ///< max number of iterations
	
	ClassDef(TRemiPionParameter,1);
};

#endif //SPARPI_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


