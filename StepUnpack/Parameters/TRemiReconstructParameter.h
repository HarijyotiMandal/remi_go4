//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		Parameter class for position reconstruction
//----------------------------------------------------------------

#ifndef SPARRECONSTRUCT_H
#define SPARRECONSTRUCT_H

#include "TGo4Parameter.h"

/**
 * \brief Parameter class for new reconstruction routines working with delayline and hex-anode detectors
 */
class TRemiReconstructParameter : public TGo4Parameter 
{
	
	public:
		TRemiReconstructParameter() : TGo4Parameter("RemiReconstructParameter")	{ Init(); }
		TRemiReconstructParameter(const char* name) : TGo4Parameter(name)	{ Init(); }
		virtual ~TRemiReconstructParameter() {}
		
		Bool_t	useTsumCheckHits; ///< should later hits be checked for valid time sums?
		Int_t	TsumCheckFirstHit; ///< First hist to check for valid time sum
		Int_t	TsumCheckLastHit; ///< Last hist to check for valid time sum
		Bool_t	useTsumCheckHitsDoubleMCP; ///< should later delay hits be checked with doubled MCP signals for valid time sums?
		Bool_t	useRecoDelayline; ///< reconstruct delayline signals only one is available?
		Bool_t	useRecoMCP; ///< reconstruct MCP signal if missing?
		Double_t	TsumCenter1; ///< X/U layer deviation of preset Time sum from condition center
		Double_t	TsumCenter2; ///< Y/V layer deviation of preset Time sum from condition center
		Double_t	TsumCenter3; ///< W layer deviation of preset Time sum from condition center
	
	private:
		/** \brief Setting default values */
		void Init()
		{
			useTsumCheckHits = kFALSE;
			TsumCheckFirstHit = 1;
			TsumCheckLastHit = 1;
			useTsumCheckHitsDoubleMCP = kFALSE;
			useRecoDelayline = kFALSE;
			useRecoMCP = kFALSE;
			TsumCenter1 = 0;
			TsumCenter2 = 0;
			TsumCenter3 = 0;
		}
		
	ClassDef(TRemiReconstructParameter,1);
};

#endif //SPARRECOD_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


