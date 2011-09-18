//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This contains a class holding ion species names
//----------------------------------------------------------------
#include "TRemiCalcProcSpecies.h"


/**
 * \brief Principal constructor using configuration file
 */
TRemiCalcProcSpecies::TRemiCalcProcSpecies(ConfigFile *fConfigFile)
{
	TString fieldname, basename = "calc_ions_";


	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//
	
//	fieldname = basename + "shortname";
//	TString ion_short = fConfigFile->read<TString> (fieldname.Data(), "i");
//	fieldname = basename + "longname";
//	TString ion_long = fConfigFile->read<std::string> (fieldname.Data(), "ion");
	
	fieldname = basename + "num_species";
	mNumIonSpecies = fConfigFile->read (fieldname.Data(), 1);


	// Create list of ion species
	
	mIonSpecies	= std::vector<TString*> (mNumIonSpecies);
	mIonSpeciesLong	= std::vector<TString*> (mNumIonSpecies);
	
	for (UShort_t i=0; i<mNumIonSpecies; i++)
	{
		fieldname.Form ("calc_ions_species_%i_shortname", i);
		mIonSpecies[i] = new TString (fConfigFile->read<std::string> (fieldname.Data(), ""));
		fieldname.Form ("calc_ions_species_%i_longname", i);
		mIonSpeciesLong[i] = new TString (fConfigFile->read<std::string> (fieldname.Data(), ""));
	}
}


/**
 * \brief Return shortname
 */
TString TRemiCalcProcSpecies::GetIonSpecies(UShort_t i)
{
	if (i < mNumIonSpecies)
	{
		return mIonSpecies[i]->Data();
	}
	else
	{
		return (TString) "Default";
	}
}


/**
 * \brief Return longname
 */
TString TRemiCalcProcSpecies::GetIonSpeciesLong(UShort_t i)
{
	if (i < mNumIonSpecies)
	{
		return mIonSpeciesLong[i]->Data();
	}
	else
	{
		return (TString) "Default";
	}
}


/**
 * \brief Return identifier by hashing shortname
 */
UInt_t TRemiCalcProcSpecies::GetIdentifier(UShort_t i)
{
	if (i < mNumIonSpecies)
	{
		return mIonSpecies[i]->Hash();
	}
	else
	{
		return 0;
	}	
}



/**
 * \brief Default constructor. Not to be used.
 */
TRemiCalcProcSpecies::TRemiCalcProcSpecies()
{
}


TRemiCalcProcSpecies::~TRemiCalcProcSpecies()
{
}


ClassImp(TRemiCalcProcSpecies);

