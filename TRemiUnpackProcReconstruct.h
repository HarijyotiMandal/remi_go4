//
// C++ Interface: TRemiUnpackProcReconstruct
//
// Description: 
//
//
// Author: Arne Senftleben <arne.senftleben@mpi-hd.mpg.de>, (C) 2008
//
// Copyright: See COPYING file that comes with this distribution
//
//
#ifndef TREMIUNPACKPROCRECONSTRUCT_H
#define TREMIUNPACKPROCRECONSTRUCT_H

#include "TRemiIncludeFunctions.h"
#include "TRemiReconstructParameter.h"

#include "TGo4WinCond.h"

#include "TString.h"

#include "ConfigFile.h"

#include <vector.h>

/**
 * \brief Handles reconstruction of lost events in the unpack step
 */
class TRemiUnpackProcReconstruct : protected TRemiIncludeFunctions
{
	public:
		TRemiUnpackProcReconstruct();
		TRemiUnpackProcReconstruct(ConfigFile *UnpackConf, TString particle);
		~TRemiUnpackProcReconstruct();
		
		void TsumCheckHits(vector<Int_t> &TdcData1, vector<Int_t> &TdcData2, Int_t McpData, TGo4WinCond *TsumCondition, Int_t Hit);
	
	private:
		TRemiReconstructParameter*	fParaReconst; ///< Parameter for reconstruction of this particle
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
		bool operator< (TValidTimeSum &righthandside)
		{
			if (IndexSum() == righthandside.IndexSum())
				return (MinData() < righthandside.MinData());
			else
				return ( IndexSum() < righthandside.IndexSum() );
		}
	private :
		Double_t mData1; ///< Tdc contents 1
		Double_t mData2; ///< Tdc contents 2
		Int_t mIndex1; ///< Index of Tdc contents 1
		Int_t mIndex2; ///< Index of Tdc contents 2
};



#endif
