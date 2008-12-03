#include "TRemiUnpackProcHexAnode.h"

/**
 * \brief Default constructor. Not to be used!
 */
TRemiUnpackProcHexAnode::TRemiUnpackProcHexAnode()
{
}

/**
 * \brief Constructor to directly build a object of this class using configuration file
 */
TRemiUnpackProcHexAnode::TRemiUnpackProcHexAnode(ConfigFile* UnpackConf, TString particle) : TRemiUnpackProcPos(UnpackConf, particle)
{
	TString fieldname, basename="unp_", hname, htitle, folder, basefolder = "Unpack", cname, ctitle;
	
	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//
	
	basename = basename + particle + "_";
	
	fieldname = basename + "ulabel";
	mUlabel = UnpackConf->read<TString>(fieldname.Data(), "u");
	fieldname = basename + "vlabel";
	mVlabel = UnpackConf->read<TString>(fieldname.Data(), "v");
	fieldname = basename + "wlabel";
	mWlabel = UnpackConf->read<TString>(fieldname.Data(), "w");
	

}

/**
 * \brief Destructor
 */
TRemiUnpackProcHexAnode::~TRemiUnpackProcHexAnode()
{
}

/**
 * \brief calculate positions of current event
 * 
 */
void TRemiUnpackProcHexAnode::CalculatePosition()
{
}


