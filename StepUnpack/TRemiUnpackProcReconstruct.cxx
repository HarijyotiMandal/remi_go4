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
 * \param List1It (output) Iterator pointing to the retrieved value from first list
 * \param List2It (output) Iterator pointing to the retrieved value from second list
 * \param McpValue (output) calculated time of the MCP hit to test
 * \param List1 List of time values from one end of the delay-line
 * \param List2 List of time values from the other end of the delay-line
 * \param ConTimeSum Current time sum condition
 * \param ParaSort Current sorting parameter
 * 
 * Note that the second iterator has to be incremented externally if the last McpValue calculated did was not used.
 */
Bool_t TRemiUnpackProcReconstruct::RecoMCP(std::vector<Float_t>::iterator &List1It, std::vector<Float_t>::iterator &List2It, Float_t& McpValue, std::vector< Float_t >& List1, std::vector< Float_t >& List2, TGo4WinCond* ConTimeSum, TRemiDelaylineSortParameter* ParaSort)
{
	Float_t maxdiff = ( ParaSort->Time1End - ParaSort->Time1Start + ParaSort->Time2End - ParaSort->Time2Start) /2;	// maximum difference between signals
	while (List1It != List1.end())
	{
		// check if second iterator has been reset
		if (List2It == List2.begin())
			List2It = lower_bound(List2.begin(), List2.end(), *List1It - maxdiff);
		
		// If a second signal is in the desired range, calculate MCP signal and return
		while ( (List2It != List2.end()) && (*List2It < *List1It + maxdiff))
		{
			McpValue = .5 * (*List1It + *List2It - (ConTimeSum->GetXUp() - ConTimeSum->GetXLow()) / 2.);
			
			// Check if MCP value is in the allowed range relative to the delayline signals
			if ( (*List1It - McpValue > ParaSort->Time1Start) && (*List1It - McpValue < ParaSort->Time1End) )
				return kTRUE;
			else
				++List2It;
		}
		
		// If no suitable second signal was found, go to next value of first list and reset iterator of second list
		++List1It;
		List2It = List2.begin();
	}
	
	// If this point has been reached, no signals were found
	return kFALSE;
}

