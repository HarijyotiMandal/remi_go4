//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		Parameter class for position reconstruction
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


