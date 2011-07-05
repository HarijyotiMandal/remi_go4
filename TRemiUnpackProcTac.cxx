//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This enables time-of-flight measurement with an additional time-to-amplitude converter
//----------------------------------------------------------------

#include "TRemiUnpackProcTac.h"

#include "TRandom3.h"

/**
 * \brief Default constructor. Not to be used!
 */
TRemiUnpackProcTac::TRemiUnpackProcTac()
{
}

/**
 * \brief Principal constructor
 */
TRemiUnpackProcTac::TRemiUnpackProcTac(ConfigFile *UnpackConf, TString particle, Long_t hit)
{
	TString fieldname, basename="unp_", hname, htitle, folder, basefolder = "Unpack", paraname;

	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//
	
	basename = basename + particle + "_";
	
	fieldname = basename + "shortname";
	mShortName = UnpackConf->read (fieldname.Data(), TString(particle(0, 3)));
	fieldname = basename + "longname";
	mLongName = UnpackConf->read<std::string> (fieldname.Data(), particle.Data());
	
	Double_t r_hist_tac_min, r_hist_tac_max; Int_t r_hist_tac_bins;
	mAdcChanTac = UnpackConf->read ("unp_ions_adc_tac", 3);
	
	r_hist_tac_min = UnpackConf->read("unp_ions_hist_tac_min", 0.);
	r_hist_tac_max = UnpackConf->read("unp_ions_hist_tac_max", 10000.);
	mTacRange = r_hist_tac_max - r_hist_tac_min;
	r_hist_tac_bins = UnpackConf->read("unp_ions_hist_tac_bins", 1000);
	
	// ----------------------//
	// Creation of Parameter //
	// ----------------------//
	folder = basefolder + "/" + mShortName;
	paraname = "Par "; paraname = paraname + mShortName + " TAC";
	fParaTac = MakeParam<TRemiTacParameter> (paraname, folder);

	
	// ------------------------//
	// Creation of histograms  //
	// ------------------------//

	folder = basefolder + "/" + mShortName + hit;
	hname = "Tof_Tac_"; hname += mShortName;
	fTof_TAC = MakeH2<TH2I> ("Tof_Tac_r", "Tof vs. TAC for the ", r_hist_tac_bins, r_hist_tac_min, r_hist_tac_max, r_hist_tac_bins, r_hist_tac_min, r_hist_tac_max, folder, "TAC value (scaled)", "Tof - offsetTAC");


}

/**
 * \brief Destructor
 */
TRemiUnpackProcTac::~TRemiUnpackProcTac()
{
}

/**
 * \brief Set the pointer to the current input object
 */
void TRemiUnpackProcTac::SetInput(TRemiExtracted *Input)
{
	fRawData = Input;
}



/**
 * \brief Calculate Time-of-flight for TAC
 * \param reference Starting time signal for the TAC
 * \param compare (optional) ToF signal obtained by another method, useful for calibration of TAC
 */
Double_t TRemiUnpackProcTac::GetTofWithTac(Double_t reference, Double_t compare)
{
	Double_t tactr= reference + fRawData->ADC[mAdcChanTac] * fParaTac->scaleTAC + fParaTac->offsetTAC; //TODO: why first multiplication and then offset? not other way around?
	fTof_TAC->Fill(tactr, compare);
	TRandom3 random(0);
	Double_t rnd = ((Float_t)random.Rndm())*(mTacRange);		
	fTof_TAC->Fill(rnd,rnd);
	if((fParaTac->replaceTof)==1) // use TAC for TOF measurement
		return (tactr);
	else
		return (compare);
}


ClassImp(TRemiUnpackProcTac);
