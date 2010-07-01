#include "TRemiUnpackProcTimesumCor.h"

/**
 * \brief Default constructor. Not to be used!
 */
TRemiUnpackProcTimesumCor::TRemiUnpackProcTimesumCor()
{
}

/**
 * \brief Principal constructor. Uses a configuration file
 */
TRemiUnpackProcTimesumCor::TRemiUnpackProcTimesumCor(ConfigFile* UnpackConf, TString particle, TString layer)
{
	TString fieldname, basename="unp_", folder, basefolder = "Unpack", paraname, hname, htitle, xtitle, ytitle;
	
	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//
	
	basename = basename + particle + "_";
	fieldname = basename + "shortname";
	TString shortname = UnpackConf->read<TString> (fieldname.Data(), TString(particle(0,3)));
	fieldname = basename + "longname";
	TString longname = UnpackConf->read<TString> (fieldname.Data(), TString(particle(0,3)));
	
	fieldname = basename + "hist_dline_min";
	Double_t hist_xy_min = UnpackConf->read (fieldname.Data(), -5000);
	fieldname = basename + "hist_dline_max";
	Double_t hist_xy_max = UnpackConf->read (fieldname.Data(), 5000);
	fieldname = basename + "hist_dline_bins";
	Int_t hist_xy_bins = UnpackConf->read (fieldname.Data(), 200);
	
	
	//-------------------//
	// Create histograms //
	//-------------------//
	
	folder = basefolder + "/" + shortname + "_check/sumcor";
	hname = "TsumProf_" + layer;
	htitle = "Timesum vs. coordinate for " + longname + " wire " + layer;
	xtitle = layer + " [mm]";
	ytitle = "Timesum " + layer + " [TDC bins]";
	fProfTsumCoord = MakeH1<TProfile>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, folder, xtitle, ytitle);
	
	hname = "TsumProfC_" + layer;
	htitle = "Timesum vs. coordinate after correction for " + longname + " wire " + layer;
	fProfTsumCoordCor = MakeH1<TProfile>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, folder, xtitle, ytitle);
	
	//-------------------//
	// Create Parameter //
	//-------------------//
	
	folder = basefolder + "/" + shortname;
	paraname = "Par timesum cor " + layer;
	fParaTimesumCor = MakeParam<TRemiTimesumCorParameter>(paraname, folder);
	
}

TRemiUnpackProcTimesumCor::~TRemiUnpackProcTimesumCor()
{
}

/**
 * \brief Correct the position coordinate such that the Timesum ist constant
 * \param coordinate Value of the current wire's coordinate
 * \param timesum Corresponding time sum value
 * \param detSize Size of the current detector in ns raw values
 */
Double_t TRemiUnpackProcTimesumCor::CorrectTimesum(Double_t coordinate, Double_t timesum, Double_t detSize) const
{
	fProfTsumCoord->Fill(coordinate, timesum);
	Double_t correction = 0.;
	Double_t power = 1.;
	Double_t rescaling = 0.;
	Double_t maxpower = 1.;
	for (Int_t i=0; i<fParaTimesumCor->order+1; i++)
	{
		correction += power * fParaTimesumCor->a[i];
		power *= coordinate;
		rescaling += maxpower * fParaTimesumCor->a[i];
		maxpower *= (detSize/2);
	}
	Double_t newcoordinate = (coordinate - correction)  * (detSize/2) / ((detSize/2) - rescaling);
	fProfTsumCoordCor->Fill(newcoordinate, timesum-correction);
	return (newcoordinate);
}


ClassImp(TRemiUnpackProcTimesumCor);
