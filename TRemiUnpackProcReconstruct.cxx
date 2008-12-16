#include "TRemiUnpackProcReconstruct.h"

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
	TString fieldname = fieldname = basename + "shortname";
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
void TRemiUnpackProcReconstruct::TsumCheckHits(vector<Int_t> &TdcData1, vector<Int_t> &TdcData2, TGo4WinCond *TsumCondition)
{
}
