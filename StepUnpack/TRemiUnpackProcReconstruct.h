//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This reconstructs missing delayline and hexanode signals. Note that the detector-specific tasks are cared for in the respective position-calculating classes
//----------------------------------------------------------------

#ifndef TREMIUNPACKPROCRECONSTRUCT_H
#define TREMIUNPACKPROCRECONSTRUCT_H

#include "../Core/TRemiIncludeFunctions.h"
#include "Parameters/TRemiReconstructParameter.h"
#include "Parameters/TRemiDelaylineSortParameter.h"

#include "../Core/Extern/ConfigFile.h"

#include "TGo4WinCond.h"

#include "TString.h"
#include "TArrayI.h"

#include <vector>

/**
 * \brief Handles reconstruction of lost events in the unpack step
 */
class TRemiUnpackProcReconstruct : protected TRemiIncludeFunctions
{
	public:
		TRemiUnpackProcReconstruct();
		TRemiUnpackProcReconstruct(ConfigFile* UnpackConf, TString particle);
		~TRemiUnpackProcReconstruct();
		
		Int_t TsumCheckHits(TArrayI &TdcData1, TArrayI &TdcData2, TArrayI &McpData, TGo4WinCond *TsumCondition, Int_t Hit);
		Int_t TsumCheckHits(TArrayI &TdcData1, TArrayI &TdcData2, TArrayI &McpData, TGo4WinCond *TsumCondition, Int_t McpHit, Int_t DelaylineHit);
		Int_t RecoDelayline(Int_t &Delayline1, Int_t &Delayline2, Int_t McpData, Double_t TsumCenter);
		Bool_t RecoMCP(std::vector<Float_t>::iterator &List1It, std::vector<Float_t>::iterator &List2It, Float_t& McpValue, std::vector< Float_t >& List1, std::vector< Float_t >& List2, TGo4WinCond* ConTimeSum, TRemiDelaylineSortParameter* ParaSort);
	
	private:
		TRemiReconstructParameter*	fParaReconst; ///< Parameter for reconstruction of this particle
		TGo4WinCond*	fcon_tstart;	///< Condition for a valid Tdc contents
};



#endif
