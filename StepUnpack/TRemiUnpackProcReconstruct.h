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
		
		Int_t TsumCheckHits(vector<Int_t> &TdcData1, vector<Int_t> &TdcData2, vector<Int_t> &McpData, TGo4WinCond *TsumCondition, Int_t Hit);
		Int_t TsumCheckHits(vector<Int_t> &TdcData1, vector<Int_t> &TdcData2, vector<Int_t> &McpData, TGo4WinCond *TsumCondition, Int_t McpHit, Int_t DelaylineHit);
		Int_t RecoDelayline(Int_t &Delayline1, Int_t &Delayline2, Int_t McpData, Double_t TsumCenter);
		Int_t RecoMCP(Int_t Delayline1, Int_t Delayline2, Int_t &McpData, Double_t TsumCenter);
	
	private:
		TRemiReconstructParameter*	fParaReconst; ///< Parameter for reconstruction of this particle
		TGo4WinCond*	fcon_tstart;	///< Condition for a valid Tdc contents
};

/**
 * \brief simple class to allow sorting of the found valid time sum events
 */
class TValidTimeSum
{
	public :
		TValidTimeSum() {}
		/** \brief Construct object and initialise members */
		TValidTimeSum(Double_t data1, Double_t data2, Int_t index1, Int_t index2) 
		{
			mData1 = data1; 
			mData2 = data2; 
			mIndex1 = index1;
			mIndex2 = index2;
		}
		~TValidTimeSum() {}
			
		/** \brief returns minimum of the two data components */
		Double_t MinData ()
		{ return mData1<mData2 ? mData1 : mData2; }
			
		/** \brief returns sum of the two indices */
		Int_t IndexSum ()
		{ return mIndex1 + mIndex2; }
			
		/** \brief ordering operator, necessary for sorting */
/*		bool operator< (TValidTimeSum righthandside)
		{
			if (IndexSum() == righthandside.IndexSum())
				return (MinData() > righthandside.MinData());  // secondary ordering criterium: larger minimum time value
			else
				return ( IndexSum() < righthandside.IndexSum() ); // primary ordering criterium: sum of the two hit indices
		}*/

		
		Double_t mData1; ///< Tdc contents 1
		Double_t mData2; ///< Tdc contents 2
		Int_t mIndex1; ///< Index of Tdc contents 1
		Int_t mIndex2; ///< Index of Tdc contents 2
};

bool operator< (TValidTimeSum lefthandside, TValidTimeSum righthandside);


#endif
