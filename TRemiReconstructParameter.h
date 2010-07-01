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
#ifndef SPARRECONSTRUCT_H
#define SPARRECONSTRUCT_H

#include "TGo4Parameter.h"

#define __ARRAYSIZE__ 100
#define __MEVX__ 5
#define __MEVY__ 10

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Parameter class for new reconstruction routines working with delayline and hex-anode detectors
 */
class TRemiReconstructParameter : public TGo4Parameter 
{
	
	public:
		TRemiReconstructParameter();  
		TRemiReconstructParameter(const char* name); 
		virtual ~TRemiReconstructParameter();
		void Init();
		Int_t PrintParameter(Text_t * n, Int_t);
		Bool_t UpdateFrom(TGo4Parameter *);
		
		Bool_t	useTsumCheckHits; ///< should later hits be checked for valid time sums?
		Int_t	TsumCheckFirstHit; ///< First hist to check for valid time sum
		Int_t	TsumCheckLastHit; ///< Last hist to check for valid time sum
		Bool_t	useTsumCheckHitsDoubleMCP; ///< should later delay hits be checked with doubled MCP signals for valid time sums?
		Bool_t	useRecoDelayline; ///< reconstruct delayline signals only one is available?
		Bool_t	useRecoMCP; ///< reconstruct MCP signal if missing?
		Double_t	TsumCenter1; ///< X/U layer deviation of preset Time sum from condition center
		Double_t	TsumCenter2; ///< Y/V layer deviation of preset Time sum from condition center
		Double_t	TsumCenter3; ///< W layer deviation of preset Time sum from condition center
	
	ClassDef(TRemiReconstructParameter,1);
};

#endif //SPARRECOD_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


