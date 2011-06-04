//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This reconstructs missing delayline and hexanode signals. Note that the detector-specific tasks are cared for in the respective position-calculating classes
//----------------------------------------------------------------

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
TRemiUnpackProcReconstruct::TRemiUnpackProcReconstruct(ConfigFile* UnpackConf, TString particle) :
	TRemiIncludeFunctions(UnpackConf)
{
	TString basefolder = "Unpack";
	
	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//

	TString basename = "unp_";
	TString fieldname = basename + "condname_tdc";
		TString condname_tstart = fConfigFile->read<std::string> (fieldname.Data(), "c_tstart");
	
	basename = basename + particle + "_";
	fieldname = basename + "shortname";
	TString shortname = fConfigFile->read<TString> (fieldname.Data(), TString(particle(0,3)));
	
	//------------------//
	// Create Parameter //
	//------------------//
	TString paraname = "Par " + shortname + " reconstruct";
	TString folder = basefolder + "/" + shortname;
	fParaReconst = MakeParam<TRemiReconstructParameter>(paraname, folder); // Gets parameter from analysis if already existing
	
	//------------------//
	// Create condition //
	//------------------//
	folder = basefolder + "/TDC";
	fcon_tstart = MakeWinCon(condname_tstart, "Condition for good TDC channel contents", 0, 2200000, "Tdc_0_1", folder); // takes the tstart condition formerly created in TRemiUnpackProc or creates a new condition if it is not existing
}


TRemiUnpackProcReconstruct::~TRemiUnpackProcReconstruct()
{
}

/**
* \brief Checks hits of two TDC channels for valid time sums and sorts them
* 
* The "first" valid time sum event will be swapped the original one.
* 
* This fucntion only attempts to find the correct events by its time sum for one single hit of a certain detector/particle. If working with multiple hits, one should repeatedly call this function starting with the first hit. The function itself takes care that no back-swapping takes place once a good event is created in an early hit.
* \param TdcData1 Vector of Tdc Hits from the first data channel of this delayline wire
* \param TdcData2 Vector of Tdc Hits fron the second data channel of this delayline wire
* \param McpData Tdc raw value of the Mcp signal corresponding to this detector
* \param TsumCondition Window condition object that is used to check for a valid time sum
* \param Hit No. of current hit. The first hit has the No. 0
*/
Int_t TRemiUnpackProcReconstruct::TsumCheckHits(vector<Int_t> &TdcData1, vector<Int_t> &TdcData2, vector<Int_t> &McpData, TGo4WinCond *TsumCondition, Int_t Hit)
{
	return TsumCheckHits(TdcData1, TdcData2, McpData, TsumCondition, Hit, Hit);
}

/**
 * \brief Checks hits of two TDC channels for valid time sums and sorts them
 * 
 * The "first" valid time sum event will be swapped the original one.
 * 
 * This fucntion only attempts to find the correct events by its time sum for one single hit of a certain detector/particle. If working with multiple hits, one should repeatedly call this function starting with the first hit. The function itself takes care that no back-swapping takes place once a good event is created in an early hit.
 * \param TdcData1 Vector of Tdc Hits from the first data channel of this delayline wire
 * \param TdcData2 Vector of Tdc Hits fron the second data channel of this delayline wire
 * \param McpData Tdc raw value of the Mcp signal corresponding to this detector
 * \param TsumCondition Window condition object that is used to check for a valid time sum
 * \param McpHit No. of current hit for the MCP signal. The first hit has the No. 0
 * \param DelaylineHit No. of current hit for the delayline signales. The first hit has the No. 0
 */
Int_t TRemiUnpackProcReconstruct::TsumCheckHits(vector<Int_t> &TdcData1, vector<Int_t> &TdcData2, vector<Int_t> &McpData, TGo4WinCond *TsumCondition, Int_t McpHit, Int_t DelaylineHit)
{
	
	
	Double_t time_sum = TdcData1[DelaylineHit] + TdcData2[DelaylineHit] - 2 * McpData[McpHit];
	Int_t counter = 0;
	
	if (!TsumCondition->Test(time_sum))
	{
		std::vector<TValidTimeSum> valid_time_sums = std::vector<TValidTimeSum> ();
		TValidTimeSum sumobject;
		
		// permutate over all possible hit combinations and check for valid time sums. 
		// A delay line hit is considered for a possibly valid time sum if either
		//  - the delay line signal has an equal or higher hit number than the considered MCP signal
		//  - the delay line signal has a smaller hit number than the considered MCP signal and the earlier hit's time sum was not matching the time sum condition
		for (Int_t i=fParaReconst->TsumCheckFirstHit-1; i<fParaReconst->TsumCheckLastHit; i++)
			if ( (fcon_tstart->Test(TdcData1[i])) && ( (i>=DelaylineHit) || (!(TsumCondition->Test(TdcData1[i] + TdcData2[i] - 2*McpData[i]))) ) )
				for (Int_t j=fParaReconst->TsumCheckFirstHit-1; j<fParaReconst->TsumCheckLastHit; j++)
					if ( (fcon_tstart->Test(TdcData2[j])) && ( (j>=DelaylineHit) || (!(TsumCondition->Test(TdcData1[j] + TdcData2[j] - 2*McpData[j]))) ) )
					{
						time_sum = TdcData1[i] + TdcData2[j] - 2 * McpData[McpHit];
						if (TsumCondition->Test(time_sum))
						{
							sumobject = TValidTimeSum(TdcData1[i], TdcData2[j], i, j);
							valid_time_sums.push_back(sumobject);
						}
					}
			
		if (valid_time_sums.size() > 0)
		{
			// Sort all found combinations 
			sort (valid_time_sums.begin(), valid_time_sums.end()); 
			
			// swap Tdc values of this hit with those fulfilling time sum
			if (valid_time_sums[0].mIndex1 != DelaylineHit) // only swap if the correct value is not in present hit. 
			{
				TdcData1[valid_time_sums[0].mIndex1] = TdcData1[DelaylineHit];
				TdcData1[DelaylineHit] = valid_time_sums[0].mData1;
				counter++;
			}
			if (valid_time_sums[0].mIndex2 != DelaylineHit) // only swap if the correct value is not in present hit. 
			{
				TdcData2[valid_time_sums[0].mIndex2] = TdcData2[DelaylineHit];
				TdcData2[DelaylineHit] = valid_time_sums[0].mData2;
				counter++;
			}
			
			// Clear memory
/*			std::vector<TValidTimeSum>::iterator it = valid_time_sums.begin();
			while (it != valid_time_sums.end())
			{
				delete *it;
				it++;
			}*/
		}
 	}
	return counter;
}

/**
 * \brief Reconstructs a missing delayline signal if the other delayline signal and the MCP signal are existing
 * 
 * This function does not perform a check if the MCP signal is valid. This has to be done beforehand.
 * \param Delayline1 delayline signal from the left end of the wire
 * \param Delayline2 delayline signal from the right end of the wire
 * \param McpData MCP signal belonging to this hit
 * \param TsumCenter defined time sum of the reconstructed event
 */
Int_t TRemiUnpackProcReconstruct::RecoDelayline(Int_t &Delayline1, Int_t &Delayline2, Int_t McpData, Double_t TsumCenter)
{
	if (fcon_tstart->Test(Delayline1))
	{
		if (!fcon_tstart->Test(Delayline2)) // Delayline signal 1 is existing, 2 is missing
		{
			Delayline2 = TsumCenter - Delayline1 + 2 * McpData;
			return 1;
		}
	}
	else if (fcon_tstart->Test(Delayline2)) // Delayline signal 1 is missing, 2 is existing
	{
		Delayline1 = TsumCenter - Delayline2 + 2 * McpData;
		return -1;
	}
	return 0;
}

/**
 * \brief Reconstructs a missing MCP signal if the two delayline signal are existing
 * 
 * This function does not perform a check if the MCP signal is valid or not. This has to be done beforehand.
 * \param Delayline1 delayline signal from the left end of the wire
 * \param Delayline2 delayline signal from the right end of the wire
 * \param McpData MCP signal belonging to this hit
 * \param TsumCenter defined time sum of the reconstructed event
 */
Int_t TRemiUnpackProcReconstruct::RecoMCP(Int_t Delayline1, Int_t Delayline2, Int_t &McpData, Double_t TsumCenter)
{
	if (fcon_tstart->Test(Delayline1) && fcon_tstart->Test(Delayline2))
	{
		McpData = .5 * Delayline1 + .5 * Delayline2 - TsumCenter;
		return 1;
	}
	return 0;
}

/** \brief ordering operator, necessary for sorting */
bool operator< (TValidTimeSum lefthandside, TValidTimeSum righthandside)
{
	if (lefthandside.IndexSum() == righthandside.IndexSum())
		return (lefthandside.MinData() > righthandside.MinData());  // secondary ordering criterium: larger minimum time value
		else
			return ( lefthandside.IndexSum() < righthandside.IndexSum() ); // primary ordering criterium: sum of the two hit indices
}


