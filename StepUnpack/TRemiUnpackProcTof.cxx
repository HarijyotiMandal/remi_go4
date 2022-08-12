//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		Base class for time-of-flight retrieval of a hit. This is the base class for position calculation
//----------------------------------------------------------------

#include "TRemiUnpackProcTof.h"

#include "../EventElement/TRemiExtractEvent.h"
#include "Parameters/TRemiUnpackParameter.h"

#include "../Core/Extern/ConfigFile.h"
#include "../Core/RootMod/TRemiRollingGraph.h"

#include "TGo4PolyCond.h"
#include "TGo4WinCond.h"
#include "../Core/Conditions/TRemiWhitelistCond.h"

#include "TString.h"
#include "TRandom3.h"
#include "TH1.h"
#include "TH2.h"

/**
 * \brief Default constructor. Not to be used!
 * 
 * Is used by objects of derived classes
 */
TRemiUnpackProcTof::TRemiUnpackProcTof() :
	fRandom(0)
{
}

/**
 * \brief Constructor to build a object of this class using configuration file
 */
TRemiUnpackProcTof::TRemiUnpackProcTof(ConfigFile * UnpackConf, TString particle) :
	TRemiIncludeFunctions(UnpackConf)
{
	TString fieldname, basename="unp_", hname, htitle, folder, basefolder = "UnpackFullTrain", cname, ctitle;

	fieldname = "unp_laser_start";
	UInt_t laser_start = fConfigFile->read(fieldname.Data(), 0);
	fieldname = "unp_laser_stop";
	UInt_t laser_stop = fConfigFile->read(fieldname.Data(), 100);
	fieldname = "unp_laser_step";
	UInt_t laser_step = fConfigFile->read(fieldname.Data(), 1);

	fieldname = "unp_fel_start";
	UInt_t fel_start = fConfigFile->read(fieldname.Data(), 0);
	fieldname = "unp_fel_stop";
	UInt_t fel_stop = fConfigFile->read(fieldname.Data(), 100);
	fieldname = "unp_fel_step";
	UInt_t fel_step = fConfigFile->read(fieldname.Data(), 1);

	// Minibunch index conditions
	folder = basefolder + "/Minibunch";
	fconMbLaserOn  = MakeWhitelistCon("mb_laser_on", "Minibunch with laser", laser_start, laser_stop, laser_step, folder);
	fconMbFELOn    = MakeWhitelistCon("mb_FEL_on",   "Minibunch with FEL",   fel_start,   fel_stop,   fel_step,   folder);


	// Reload Minibunch index conditions
	//fconMbLaserOn  = MakeWhitelistCon("mb_laser_on");
	fconMbLaserOff = MakeWhitelistCon("mb_laser_off");



	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//

	fieldname = basename + "use_pulser";
	mUsePulser = fConfigFile->read (fieldname.Data(), true);

	fieldname = basename + "use_delay";
	mUseDelay = fConfigFile->read (fieldname.Data(), false);
	fieldname = basename + "hist_delay_min";
	Double_t hist_delay_min = fConfigFile->read (fieldname.Data(), 0.);
	fieldname = basename + "hist_delay_max";
	Double_t hist_delay_max = fConfigFile->read (fieldname.Data(), 100.);
	fieldname = basename + "hist_delay_bins";
	Int_t hist_delay_bins = fConfigFile->read (fieldname.Data(), 100);

	basename = basename + particle + "_";

	fieldname = basename + "shortname";
	mShortName = fConfigFile->read (fieldname.Data(), TString(particle(0, 3)));
	fieldname = basename + "longname";
	mLongName = fConfigFile->read<std::string> (fieldname.Data(), particle.Data());

	fieldname = basename + "tdc_mcp";
	mTdcChanMCP = fConfigFile->read (fieldname.Data(), 0);
	mTdcBins2ns = fConfigFile->read ("unp_tdc_bin2ns", 1.);
	mTdcChanPulser = fConfigFile-> read("unp_tdc_pulser", 0);
	TString parname_global = fConfigFile->read<std::string> ("unp_parname_global", "Par unpack global");

	fieldname = basename + "hist_tof_min";
	Double_t hist_tof_min = fConfigFile->read (fieldname.Data(), 0.);
	fieldname = basename + "hist_tof_max";
	Double_t hist_tof_max = fConfigFile->read (fieldname.Data(), 1000.);
	fieldname = basename + "hist_tof_bins";
	Int_t hist_tof_bins = fConfigFile->read (fieldname.Data(), 1000);

	fieldname = basename + "graph_hits_num_points";
	Int_t rolling_graph_num = fConfigFile->read (fieldname.Data(), 10);
	fieldname = basename + "graph_hits_num_average";
	Int_t rolling_graph_average = fConfigFile->read(fieldname.Data(), 100);

	fieldname = basename + "hist_hits_bins";
	Int_t hist_hits_bins = fConfigFile->read(fieldname.Data(), 50);

	fieldname = basename + "tof_randomizer_seed";
	Int_t randomizerSeed = fConfigFile->read(fieldname.Data(), 0);
	fRandom = TRandom3(randomizerSeed);
	std::cout << fieldname << ": " << randomizerSeed << std::endl;

	fieldname = basename + "moq_charge";
	mMoQ_Charge = fConfigFile->read(fieldname.Data(), 1);
	fieldname = basename + "moq_intercept";
	mMoQ_Intercept = fConfigFile->read(fieldname.Data(), 0.);
	fieldname = basename + "moq_slope";
	mMoQ_Slope = fConfigFile->read(fieldname.Data(), 0.);
	mUseMoQConversion = (mMoQ_Slope != 0.);

	// Intensity
	mUseIntensity = fConfigFile->read("unp_use_intensity", false);
	mAdcChanIntensity = fConfigFile->read("unp_adc_chan_intensity", -1);

	//Minibunch index
	mAdcChanMbIndex = fConfigFile->read("unp_adc_chan_mbindex", 0);
	mMbIndexMin = fConfigFile->read("unp_hist_mbindex_min", 0);
	mMbIndexMax = fConfigFile->read("unp_hist_mbindex_max", 100);


	//-------------------//
	// Create Parameters //
	//-------------------//

	fParaGlobal = MakeParam<TRemiUnpackParameter> (parname_global, basefolder); // This parameter should usually already be created by TRemiUnpackProc. In this case, no new parameter will be created, but the existing parameter will be taken from the analysis thread


	//-------------------//
	// Create histograms //
	//-------------------//

	folder = basefolder + "/" + mShortName + "_all";
	hname = "Tof_" + mShortName + "_all";
	htitle = mLongName + " time-of-flight all hits";
	fTofAll = MakeH1<TH1I> (hname, htitle, hist_tof_bins, hist_tof_min, hist_tof_max, folder, "[ns]");

	if (mUseMoQConversion)
	{
		hname = "MoQ_" + mShortName + "_all";
		htitle = mLongName + " mass/charge all hits";
		fMoQAll = MakeH1<TH1I> (hname, htitle, hist_tof_bins, Tof2MoQ(hist_tof_min), Tof2MoQ(hist_tof_max), folder, "[amu]");
	}

	hname = "P" + mShortName + "P" + mShortName + "Co_all";
	htitle = "Tof1 vs. Tof2 " + mLongName + " all hits";
	fPiPiCoAll = MakeH2<TH2I>(hname, htitle, hist_tof_bins/4, hist_tof_min, hist_tof_max, hist_tof_bins/4, hist_tof_min, hist_tof_max, folder, "Tof1 [ns]", "Tof2 [ns]");

	hname = "P" + mShortName + "P" + mShortName + "No_all";
	htitle = "Tof1 vs. Tof2 " + mLongName + " all hits for subsequent bunches";
	fPiPiNoAll = MakeH2<TH2I>(hname, htitle, hist_tof_bins/4, hist_tof_min, hist_tof_max, hist_tof_bins/4, hist_tof_min, hist_tof_max, folder, "Tof1 [ns]", "Tof2 [ns]");

	if (mUseDelay)
	{
		folder = basefolder + "/Delay/" + mShortName;

		hname = "DelayTof_" + mShortName + "_all";
		htitle = "Delay vs. " + mLongName + "time-of-flight all hits";
		fDelayTofAll = MakeH2<TH2I>(hname, htitle, hist_tof_bins/2, hist_tof_min, hist_tof_max, hist_delay_bins/2, hist_delay_min, hist_delay_max, folder, "Tof [ns]", "Delay [fs]");

		hname = "Delay_ct_" + mShortName + "_all";
		htitle = "Delay with " + mLongName + " time-of-flight condition for all hits";
		fDelayCTofAll = MakeH1<TH1I>(hname, htitle, hist_delay_bins, hist_delay_min, hist_delay_max, folder, "Delay [fs]");

		hname = "Delay_c_P" + mShortName + "P" + mShortName + "Co_all";
		htitle = "Delay with " + mLongName + " time-of-flight poor mans coincidence condition for all hits";
		fDelayCPiPiCoAll = MakeH1<TH1F>(hname, htitle, hist_delay_bins, hist_delay_min, hist_delay_max, folder, "Delay [fs]");
	}

	if (mUseIntensity)
	{
		folder = basefolder + "/Intensity/";
		hname = "Tof_" + mShortName + "_all_con_Intensity";
		htitle = mLongName + " time-of-flight all hits with intensity condition";
		fTofAllconInt = MakeH1<TH1I> (hname, htitle, hist_tof_bins, hist_tof_min, hist_tof_max, folder, "[ns]");
	}

	folder = basefolder + "/Minibunch/";
	hname = "Tof_" + mShortName + "_all_con_MbIndex";
	htitle = mLongName + " time-of-flight all hits with minibunch index condition";
	fTofAllconMbIndex = MakeH1<TH1I> (hname, htitle, hist_tof_bins, hist_tof_min, hist_tof_max, folder, "[ns]");


	// Total counts spectra
	folder = basefolder + "/" + mShortName + "_all/det/counts";
	hname = "McpHits_" + mShortName;
	htitle = "No. of MCP Hits " + mLongName + " detector";
	fMcpHits = MakeH1<TH1I>(hname, htitle, hist_hits_bins, -.5, static_cast<Float_t>(hist_hits_bins)-.5, folder);

	// Rolling Graph for no. of MCP hits
	folder = basefolder + "/" + mShortName + "/";
	fGraphMcpHits = MakeRollingGraph("CurrentMcpHits_" + mShortName, "No. of MCP Hits " + mLongName + " detector", rolling_graph_num, rolling_graph_average, folder);

	// Neighbouring hits difference spectra
	folder = basefolder + "/" + mShortName + "_all/det/diff";
	hname = "TofDiff_" + mShortName + "_all";
	htitle = "Time-of-flight differences for neighbouring hits on the " + mLongName + " detector";
	TString binsname = basename + "hist_tofdiff_bins";
	TString minname = basename + "hist_tofdiff_min";
	TString maxname = basename + "hist_tofdiff_max";
	fTofDiffAll = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder,  "Tof 2 - Tof 1 [ns]");


	//-------------------//
	// Create conditions //
	//-------------------//

	if (mUseIntensity)
	{
		folder = basefolder + "/Intensity/";
		cname = "c_Intensity_" + mShortName;
		ctitle = "Intensitiy condition for " + mLongName;
		hname = "IntensityValue";
		fconInt = MakeWinCon(cname, ctitle, 0, 100, hname, folder);
	}

	folder = basefolder + "/Minibunch/";
	cname = "c_MbIndex_" + mShortName;
	ctitle = "Minibunch index condition for " + mLongName;
	hname = "MbIndexValue";
	fconMbIndex = MakeWinCon(cname, ctitle, mMbIndexMin, mMbIndexMax, hname, folder);


	// Conditions for the particles' times-of-flight

	folder = basefolder + "/" + mShortName + "/all";
	cname = "c_Tof_" + mShortName + "_all";
	ctitle = mLongName + " Time-of-flight condition for all hits";
	hname = "Tof_" + mShortName + "_all";
	fcon_TofAll = MakeWinCon(cname, ctitle, hist_tof_min, hist_tof_max, hname, folder);

	hname = fPiPiCoAll->GetName();
	cname = "c_" + hname;
	htitle = fPiPiCoAll->GetTitle();
	ctitle = htitle + " condition";
	fconPiPiCoAll = MakePolyCon(cname, ctitle, hname, folder);

	//-----------------------//
	// Create member vectors //
	//-----------------------//

	mTof = std::vector<Double_t>();
	mFlagTofAll = std::vector<Bool_t>();



	// Laser on
	basefolder = "UnpackLOLO/Laser_on_FEL_on";


	//-------------------//
	// Create histograms //
	//-------------------//


	folder = basefolder + "/" + mShortName + "_all";
	hname = "Laser_on_FEL_on_Tof_" + mShortName + "_all";
	htitle = "Laser on " + mLongName + " time-of-flight all hits";
	fLonTofAll = MakeH1<TH1I> (hname, htitle, hist_tof_bins, hist_tof_min, hist_tof_max, folder, "[ns]");


	if (mUseDelay)
	{
		folder = basefolder + "/Delay/" + mShortName;

		hname = "Laser_on_FEL_on_DelayTof_" + mShortName + "_all";
		htitle = "Laser on Delay vs. " + mLongName + "time-of-flight all hits";
		fLonDelayTofAll = MakeH2<TH2I>(hname, htitle, hist_tof_bins/4, hist_tof_min, hist_tof_max, hist_delay_bins/4, hist_delay_min, hist_delay_max, folder, "Tof [ns]", "Delay [fs]");

		hname = "Laser_on_FEL_on_Delay_ct_" + mShortName + "_all";
		htitle = "Laser on Delay with " + mLongName + " time-of-flight condition for all hits";
		fLonDelayCTofAll = MakeH1<TH1I>(hname, htitle, hist_delay_bins, hist_delay_min, hist_delay_max, folder, "Delay [fs]");

	}



	// Total counts spectra
	folder = basefolder + "/" + mShortName + "_all/det/counts";

	hname = "Laser_on_FEL_on_McpHits_" + mShortName;
	htitle = "Laser on No. of MCP Hits " + mLongName + " detector";
	fLonMcpHits = MakeH1<TH1I>(hname, htitle, hist_hits_bins, -.5, static_cast<Float_t>(hist_hits_bins)-.5, folder);

//	// Rolling Graph for no. of MCP hits
//	folder = basefolder + "/" + mShortName + "/";
//	fGraphMcpHits = MakeRollingGraph("CurrentMcpHits_" + mShortName, "No. of MCP Hits " + mLongName + " detector", rolling_graph_num, rolling_graph_average, folder);

	// Neighbouring hits difference spectra
	folder = basefolder + "/" + mShortName + "_all/det/diff";

	hname = "Laser_on_FEL_on_TofDiff_" + mShortName + "_all";
	htitle = "Laser on Time-of-flight differences for neighbouring hits on the " + mLongName + " detector";
	binsname = basename + "hist_tofdiff_bins";
	minname = basename + "hist_tofdiff_min";
	maxname = basename + "hist_tofdiff_max";
	fLonTofDiffAll = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder,  "Tof 2 - Tof 1 [ns]");

	//-------------------//
	// Create conditions //
	//-------------------//

	// Conditions for the particles' times-of-flight

	folder = basefolder + "/" + mShortName + "/all";
	cname = "Laser_on_FEL_on_c_Tof_" + mShortName + "_all";
	ctitle = "Laser on " + mLongName + " Time-of-flight condition for all hits";
	hname = "Laser_on_FEL_on_Tof_" + mShortName + "_all";
	fLonCon_TofAll = MakeWinCon(cname, ctitle, hist_tof_min, hist_tof_max, hname, folder);



	// Laser off
	basefolder = "UnpackLOLO/Laser_off_FEL_on";


	//-------------------//
	// Create histograms //
	//-------------------//


	folder = basefolder + "/" + mShortName + "_all";
	hname = "Laser_off_FEL_on_Tof_" + mShortName + "_all";
	htitle = "Laser off " + mLongName + " time-of-flight all hits";
	fLoffTofAll = MakeH1<TH1I> (hname, htitle, hist_tof_bins, hist_tof_min, hist_tof_max, folder, "[ns]");


	if (mUseDelay)
	{
		folder = basefolder + "/Delay/" + mShortName;

		hname = "Laser_off_FEL_on_DelayTof_" + mShortName + "_all";
		htitle = "Laser off Delay vs. " + mLongName + "time-of-flight all hits";
		fLoffDelayTofAll = MakeH2<TH2I>(hname, htitle, hist_tof_bins/4, hist_tof_min, hist_tof_max, hist_delay_bins/4, hist_delay_min, hist_delay_max, folder, "Tof [ns]", "Delay [fs]");

		hname = "Laser_off_FEL_on_Delay_ct_" + mShortName + "_all";
		htitle = "Laser off Delay with " + mLongName + " time-of-flight condition for all hits";
		fLoffDelayCTofAll = MakeH1<TH1I>(hname, htitle, hist_delay_bins, hist_delay_min, hist_delay_max, folder, "Delay [fs]");

	}



	// Total counts spectra
	folder = basefolder + "/" + mShortName + "_all/det/counts";

	hname = "Laser_off_FEL_on_McpHits_" + mShortName;
	htitle = "Laser off No. of MCP Hits " + mLongName + " detector";
	fLoffMcpHits = MakeH1<TH1I>(hname, htitle, hist_hits_bins, -.5, static_cast<Float_t>(hist_hits_bins)-.5, folder);

//	// Rolling Graph for no. of MCP hits
//	folder = basefolder + "/" + mShortName + "/";
//	fGraphMcpHits = MakeRollingGraph("CurrentMcpHits_" + mShortName, "No. of MCP Hits " + mLongName + " detector", rolling_graph_num, rolling_graph_average, folder);

	// Neighbouring hits difference spectra
	folder = basefolder + "/" + mShortName + "_all/det/diff";

	hname = "Laser_off_FEL_on_TofDiff_" + mShortName + "_all";
	htitle = "Laser off Time-of-flight differences for neighbouring hits on the " + mLongName + " detector";
	binsname = basename + "hist_tofdiff_bins";
	minname = basename + "hist_tofdiff_min";
	maxname = basename + "hist_tofdiff_max";
	fLoffTofDiffAll = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder,  "Tof 2 - Tof 1 [ns]");

	//-------------------//
	// Create conditions //
	//-------------------//

	// Conditions for the particles' times-of-flight

	folder = basefolder + "/" + mShortName + "/all";
	cname = "Laser_off_FEL_on_c_Tof_" + mShortName + "_all";
	ctitle = "Laser off " + mLongName + " Time-of-flight condition for all hits";
	hname = "Laser_off_FEL_on_Tof_" + mShortName + "_all";
	fLoffCon_TofAll = MakeWinCon(cname, ctitle, hist_tof_min, hist_tof_max, hname, folder);



	// Laser off all
	basefolder = "UnpackLOLO/Laser_on_FEL_off";


	//-------------------//
	// Create histograms //
	//-------------------//


	folder = basefolder + "/" + mShortName + "_all";
	hname = "Laser_on_FEL_off_Tof_" + mShortName + "_all";
	htitle = "Laser off all " + mLongName + " time-of-flight all hits";
	fLoffAllTofAll = MakeH1<TH1I> (hname, htitle, hist_tof_bins, hist_tof_min, hist_tof_max, folder, "[ns]");


	if (mUseDelay)
	{
		folder = basefolder + "/Delay/" + mShortName;

		hname = "Laser_on_FEL_off_DelayTof_" + mShortName + "_all";
		htitle = "Laser off all Delay vs. " + mLongName + "time-of-flight all hits";
		fLoffAllDelayTofAll = MakeH2<TH2I>(hname, htitle, hist_tof_bins/4, hist_tof_min, hist_tof_max, hist_delay_bins/4, hist_delay_min, hist_delay_max, folder, "Tof [ns]", "Delay [fs]");

		hname = "Laser_on_FEL_off_Delay_ct_" + mShortName + "_all";
		htitle = "Laser off all Delay with " + mLongName + " time-of-flight condition for all hits";
		fLoffAllDelayCTofAll = MakeH1<TH1I>(hname, htitle, hist_delay_bins, hist_delay_min, hist_delay_max, folder, "Delay [fs]");

	}



	// Total counts spectra
	folder = basefolder + "/" + mShortName + "_all/det/counts";

	hname = "Laser_on_FEL_off_McpHits_" + mShortName;
	htitle = "Laser off all No. of MCP Hits " + mLongName + " detector";
	fLoffAllMcpHits = MakeH1<TH1I>(hname, htitle, hist_hits_bins, -.5, static_cast<Float_t>(hist_hits_bins)-.5, folder);

//	// Rolling Graph for no. of MCP hits
//	folder = basefolder + "/" + mShortName + "/";
//	fGraphMcpHits = MakeRollingGraph("CurrentMcpHits_" + mShortName, "No. of MCP Hits " + mLongName + " detector", rolling_graph_num, rolling_graph_average, folder);

	// Neighbouring hits difference spectra
	folder = basefolder + "/" + mShortName + "_all/det/diff";

	hname = "Laser_on_FEL_off_TofDiff_" + mShortName + "_all";
	htitle = "Laser off all Time-of-flight differences for neighbouring hits on the " + mLongName + " detector";
	binsname = basename + "hist_tofdiff_bins";
	minname = basename + "hist_tofdiff_min";
	maxname = basename + "hist_tofdiff_max";
	fLoffAllTofDiffAll = MakeH1<TH1I>(hname, htitle, binsname, minname, maxname, folder,  "Tof 2 - Tof 1 [ns]");

	//-------------------//
	// Create conditions //
	//-------------------//

	// Conditions for the particles' times-of-flight

	folder = basefolder + "/" + mShortName + "/all";
	cname = "Laser_on_FEL_off_c_Tof_" + mShortName + "_all";
	ctitle = "Laser off all " + mLongName + " Time-of-flight condition for all hits";
	hname = "Laser_on_FEL_off_Tof_" + mShortName + "_all";
	fLoffAllCon_TofAll = MakeWinCon(cname, ctitle, hist_tof_min, hist_tof_max, hname, folder);



}

/**
 * \brief Destructor
 */
TRemiUnpackProcTof::~TRemiUnpackProcTof()
{
}

/**
 * \brief Set the pointer to the current input object
 */
void TRemiUnpackProcTof::SetInput(TRemiExtractEvent *Input)
{
	fRawData = Input;
	mNumTofHits = fRawData->fiTDC[mTdcChanMCP].size();
	mFlagTofAll.resize(mNumTofHits);
	mTof.resize(mNumTofHits);

	// Intensity
	if (mUseIntensity)
		fIntensity = Input->fiADC[mAdcChanIntensity];

	// Minibunch index
	mMbIndex = Input->fiADC[mAdcChanMbIndex];
}

/** 
 * \brief Set Delay value
 */
void TRemiUnpackProcTof::SetDelay(Float_t delay)
{
	mDelayValue = delay;
}

/**
 * \brief return number of ToF hits
 */
UInt_t TRemiUnpackProcTof::GetNumTofHits()
{
	return mNumTofHits;
}


/**
 * \brief calculate Tofs of current event
 */
void TRemiUnpackProcTof::CalculateTof()
{
	mTofPrevious = mTof;

	for (UInt_t i=0; i < mNumTofHits; i++)
	{
		mTof[i] = CalculateSingleTof (fRawData->fiTDC[mTdcChanMCP][i]);
	}

}

/**
* \brief calculates single Tof in current event
*/
Double_t TRemiUnpackProcTof::CalculateSingleTof(Float_t McpTime)
{
	if ( mUsePulser && fRawData->fiTDC[mTdcChanPulser].size() )
		return ( mTdcBins2ns * static_cast<Double_t>(McpTime - fRawData->fiTDC[mTdcChanPulser].front()) - fParaGlobal->to );
	else 
		return ( mTdcBins2ns * static_cast<Float_t>(McpTime) - fParaGlobal->to );
}


/**
 * \brief Test time-of-flight window conditions
 */
void TRemiUnpackProcTof::TestTofCond()
{
	for (UInt_t i=0; i<mNumTofHits; i++)
		mFlagTofAll[i] = fcon_TofAll->Test(mTof[i]);
}

/**
 * \brief Fill time-of-flight histograms
 */
void TRemiUnpackProcTof::FillTofHistograms()
{
	fMcpHits->Fill(mNumTofHits);
	fGraphMcpHits->Fill(mNumTofHits);

	for (UInt_t i=0; i<mNumTofHits; ++i)
	{
		fTofAll->Fill(mTof[i]);

		if (mUseIntensity)
		{
			if (fconInt->Test(fIntensity))
			{
				fTofAllconInt->Fill(mTof[i]);
			}
		}

		if (fconMbIndex->Test( (Float_t) mMbIndex) )
		{
			fTofAllconMbIndex->Fill(mTof[i]);
		}

		if (mUseMoQConversion)
		{
			fMoQAll->Fill(Tof2MoQ(mTof[i]));
		}

		for (UInt_t j=i+1; j<mNumTofHits; ++j)
		{
			if (mUseDelay)
			{
				if (fconPiPiCoAll->Test(mTof[i], mTof[j]))
				{
					fDelayCPiPiCoAll->Fill(mDelayValue);
				}
			}
			fPiPiCoAll->Fill(mTof[i], mTof[j]);
		}

		for (UInt_t j=0; j<mTofPrevious.size(); ++j)
		{
			if (mTof[i] < mTofPrevious[j])
			{
				fPiPiNoAll->Fill(mTof[i], mTofPrevious[j]);
			}
		}

		if (mUseDelay)
		{
			fDelayTofAll->Fill(mTof[i], mDelayValue);

			if (mFlagTofAll[i])
			{
				fDelayCTofAll->Fill(mDelayValue);
			}
		}
	}

	for (UInt_t i=1; i<mNumTofHits; ++i)
		fTofDiffAll->Fill(mTof[i] - mTof[i-1]);


   	//std::cout<<mMbIndex<<std::endl;
	// Laser on FEL on
	if (fconMbLaserOn->Test(mMbIndex) && fconMbFELOn->Test(mMbIndex))
	{
		//std::cout<<"LaserONFELON"<<std::endl;
        	fLonMcpHits->Fill(mNumTofHits);
//		fLonGraphMcpHits->Fill(mNumTofHits);
		for (UInt_t i=0; i<mNumTofHits; i++)
		{
			fLonTofAll->Fill(mTof[i]);

			if (mUseDelay)
			{
				fLonDelayTofAll->Fill(mTof[i], mDelayValue);

				if (mFlagTofAll[i])
				{
					fLonDelayCTofAll->Fill(mDelayValue);
				}
			}
		}
		for (UInt_t i=1; i<mNumTofHits; i++)
			fLonTofDiffAll->Fill(mTof[i]-mTof[i-1]);
	}


	// Laser off FEL on
	if (!fconMbLaserOn->Test(mMbIndex) && fconMbFELOn->Test(mMbIndex))
	{
        	//std::cout<<"LaserOFFFELON"<<std::endl;
		fLoffMcpHits->Fill(mNumTofHits);
//		fLoffGraphMcpHits->Fill(mNumTofHits);
		for (UInt_t i=0; i<mNumTofHits; i++)
		{
			fLoffTofAll->Fill(mTof[i]);

			if (mUseDelay)
			{
				fLoffDelayTofAll->Fill(mTof[i], mDelayValue);

				if (mFlagTofAll[i])
				{
					fLoffDelayCTofAll->Fill(mDelayValue);
				}
			}
		}
		for (UInt_t i=1; i<mNumTofHits; i++)
			fLoffTofDiffAll->Fill(mTof[i]-mTof[i-1]);
	}


	// Laser on FEL off
	if ( fconMbLaserOn->Test(mMbIndex) && !fconMbFELOn->Test(mMbIndex))
	{
        	//std::cout<<"LaserONFELOFF"<<std::endl;
		fLoffAllMcpHits->Fill(mNumTofHits);
//		fLoffAllGraphMcpHits->Fill(mNumTofHits);
		for (UInt_t i=0; i<mNumTofHits; i++)
		{
			fLoffAllTofAll->Fill(mTof[i]);

			if (mUseDelay)
			{
				fLoffAllDelayTofAll->Fill(mTof[i], mDelayValue);

				if (mFlagTofAll[i])
				{
					fLoffAllDelayCTofAll->Fill(mDelayValue);
				}
			}
		}

		for (UInt_t i=1; i<mNumTofHits; i++)
			fLoffAllTofDiffAll->Fill(mTof[i]-mTof[i-1]);
	}
}

/**
 * \brief returns Tofs of current event
 */
void TRemiUnpackProcTof::GetTof(std::vector<Double_t> &Tof) const
{
	Tof.resize(mNumTofHits);
	for (UInt_t i=0; i<mNumTofHits; i++)
		Tof[i]=mTof[i];
}

/**
 * \brief returns the vector of boolean values for the Time-of-flight condition flags
 */
void TRemiUnpackProcTof::GetCondTof(std::vector<Bool_t> &CondTof) const
{
	CondTof.resize(mNumTofHits);
	for (UInt_t i=0; i<mNumTofHits; i++)
		CondTof[i]=mFlagTofAll[i];
}

/**
 * \brief Set the internal vector of time-of-flight values to a new value
 */
void TRemiUnpackProcTof::SetTof(std::vector<Double_t> tof)
{
	mTof = tof;
}

/**
* \brief Test if a single Tof value fulfills the time-of-flight condition
*/
Bool_t TRemiUnpackProcTof::TestTofCondition(Float_t Tof)
{
	return fcon_TofAll->Test(Tof);
}

/**
* \brief Convert Tof value to mass/charge ratio
*/
Float_t TRemiUnpackProcTof::Tof2MoQ(Float_t Tof)
{
	Float_t SqrtMoQ = mMoQ_Slope * Tof + mMoQ_Intercept;
	Float_t MoQ = SqrtMoQ * SqrtMoQ;
	return MoQ / mMoQ_Charge;
}


ClassImp(TRemiUnpackProcTof);
