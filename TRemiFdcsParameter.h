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
#ifndef SPARFDCS_H
#define SPARFDCS_H

#include "TGo4Parameter.h"

#define __ARRAYSIZE__ 100
#define __MEVX__ 5
#define __MEVY__ 10

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Parameter class for the Fdcs step
 */
class TRemiFdcsParameter : public TGo4Parameter 
{
	
	public:
		TRemiFdcsParameter();  
		TRemiFdcsParameter(const char* name); 
		virtual ~TRemiFdcsParameter();
		void Init();
		Int_t PrintParameter(Text_t * n, Int_t);
		Bool_t UpdateFrom(TGo4Parameter *);
		
		Int_t	polycon[4];	///< manages the handling of the polycons
		Float_t	scale_1;	///< scale factor where only the first poly condtion applies
		Float_t scale_2;	///< scale factor where only the second poly condition applies
		Float_t	scale_3;	///< scale factor where only the third poly condition applies
		Float_t scale_12;	///< scale factor where the first and second poly conditions apply
		Float_t scale_13;	///< scale factor where the first and third poly condtions apply
		Float_t scale_23;	///< scale factor where the second and third poly conditions apply
		Float_t	scale_123;	///< scale factor where all poly conditions apply
		Float_t	scale_default;	///< scale factor where no poly conditions applies
		Float_t RadialEfficiencyCorrection;	///< Factor a for an electron detection efficiency depending on the radius R by 1-a/R. Use 0 to deactivate.
		Float_t	P_Proj;	///< [a.u.] Momentum of the projectile
		Float_t	OutOfPlane;	///< [deg] Maximum out-of-plane angle for second electron
		Float_t	AlignedAxisTol;	///< [deg] Maximum off-axis angle for the aligned molecule
		Float_t	OrientedAxisTol;	///< [deg] Maximum off-axis angle for the oriented molecule
		Float_t SmallTransMomentum;	///< [a.u.] Boundary for "small" transverse momentum
		Bool_t useCrossNorm; ///< use cross normalization
		
	ClassDef(TRemiFdcsParameter,1);
};

#endif //SPARFDCS_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


