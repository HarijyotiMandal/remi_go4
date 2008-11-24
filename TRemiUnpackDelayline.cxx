#include "TRemiUnpackProcHexAnode.h"

/**
 * \brief Default constructor
 * 
 * Is used by objects of derived classes
 */
TRemiUnpackProcHexAnode::TRemiUnpackProcHexAnode()
{
	ShortName="";
	LongName="";
	U_label="U";
	V_label="V";
	W_label="W";
	InitDelayline();
}

/**
 * \brief Constructor to directly build a object of this class
 */
TRemiUnpackProcHexAnode::TRemiUnpackProcHexAnode(TString sname, TString lname, TString ulabel, TString vlabel, TString wlabel, Bool_t hole)
{
	ShortName=sname;
	LongName=lname;
	U_label=ulabel;
	V_label=vlabel;
	W_label=wlabel;
	InitDelayline();
}

/**
 * \brief Initialize histograms and other dependent objects related to delayline position calculation
 */
void TRemiUnpackProcHexAnode::InitDelayline()
{
	
}

/**
 * \brief Destructor
 */
TRemiUnpackProcHexAnode::~TRemiUnpackProcHexAnode()
{
}

/**
 * \brief calculate positions of current event
 */
void TRemiUnpackProcHexAnode::CalculatePosition()
{
}

/**
 * \brief Returns positions of current event
 */
TRemiXY** TRemiUnpackProcHexAnode::GetPosition()
{ return fPos; }

/**
 * \brief Returns flags of current event
 */
Bool_t* TRemiUnpackProcHexAnode::GetFlag()
{ return Flag; }

