#include "TRemiUnpackProcReconstruct.h"

#include <algorithm>

/**
 * \brief Default constructor. Not to be used!
 */
TRemiUnpackProcReconstruct::TRemiUnpackProcReconstruct()
{
}

/**
 * \brief Principal constructor using a configuration file object
 */
TRemiUnpackProcReconstruct::TRemiUnpackProcReconstruct(ConfigFile *UnpackConf, TString particle)
{
	TString basefolder = "Unpack";
	
	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//

	TString basename = "unp_" + particle + "_";
	TString fieldname = basename + "shortname";
	TString shortname = UnpackConf->read<TString> (fieldname.Data(), TString(particle(0,3)));
	
	//------------------//
	// Create Parameter //
	//------------------//
	TString paraname = "Par " + shortname + " reconstruct";
	TString folder = basefolder + "/" + shortname;
	fParaReconst = MakeParameter<TRemiReconstructParameter>(paraname, folder); // Gets parameter from analysis if already existing
}


TRemiUnpackProcReconstruct::~TRemiUnpackProcReconstruct()
{
}

/**
 * \brief Checks hits of two TDC channels for valid time sums and sorts them
 * 
 * The "first" valid time sum event will be swapped the original one
 * \param TdcData1 Vector of Tdc Hits from the first data channel of this delayline wire
 * \param TdcData2 Vector of Tdc Hits fron the second data channel of this delayline wire
 * \param McpData Tdc raw value of the Mcp signal corresponding to this detector
 * \param TsumCondition Window condition object that is used to check for a valid time sum
 * \param Hit No. of current hit. The first hit has the No. 0
 */
void TRemiUnpackProcReconstruct::TsumCheckHits(vector<Int_t> &TdcData1, vector<Int_t> &TdcData2, Int_t McpData, TGo4WinCond *TsumCondition, Int_t Hit)
{
	Double_t time_sum = TdcData1[Hit] + TdcData2[Hit] - 2 * McpData;
	
	if (!TsumCondition->Test(time_sum))
	{
		vector<TValidTimeSum*> valid_time_sums;
		TValidTimeSum *sumobject;
		
		// permutate over all possible hit combinations and check for valid time sums
		for (Int_t i=Hit; i<fParaReconst->TsumCheckLastHit; i++)
			for (Int_t j=Hit; j<fParaReconst->TsumCheckLastHit; j++)
			{
				time_sum = TdcData1[i] + TdcData2[j] - 2 * McpData;
				if (TsumCondition->Test(time_sum))
				{
					sumobject = new TValidTimeSum(TdcData1[i], TdcData2[j], i, j);
					valid_time_sums.push_back(sumobject);
				}
			}
			
		// Sort all found combinations 
		sort (valid_time_sums.begin(), valid_time_sums.end()); 
		
		// swap Tdc values of this hit with those fulfilling time sum
		TdcData1[valid_time_sums[0]->mIndex1]=TdcData1[Hit];
		TdcData1[Hit] = TdcData1[valid_time_sums[0]->mIndex1];
		TdcData2[valid_time_sums[0]->mIndex2]=TdcData2[Hit];
		TdcData2[Hit] = TdcData2[valid_time_sums[0]->mIndex2];
		
		// Clear memory
		vector<TValidTimeSum*>::iterator it = valid_time_sums.begin();
		while (it != valid_time_sums.end())
		{
			delete *it;
			it++;
		}
 	}
}


