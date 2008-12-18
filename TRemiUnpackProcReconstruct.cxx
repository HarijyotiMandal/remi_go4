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
 */
void TRemiUnpackProcReconstruct::TsumCheckHits(vector<Int_t> &TdcData1, vector<Int_t> &TdcData2, Int_t McpData, TGo4WinCond *TsumCondition, Int_t Hit)
{
	
	vector<TValidTimeSum*> valid_time_sums;
	Double_t time_sum;
	
	// permutate over all possible hit combinations and check for valid time sums
	for (Int_t i=0; i<fParaReconst->TsumCheckLastHit; i++)
		for (Int_t j=0; j<fParaReconst->TsumCheckLastHit; j++)
		{
			time_sum = TdcData1[i] + TdcData2[j] - 2 * McpData;
			if (TsumCondition->Test(time_sum))
				valid_time_sums.push_back(new TValidTimeSum(TdcData1[i], TdcData2[j], i, j));
		}
		
	// Sort all found combinations 
	sort (valid_time_sums.begin(), valid_time_sums.end()); 
	
	// swap Tdc values of this hit with those fulfilling time sum
}


