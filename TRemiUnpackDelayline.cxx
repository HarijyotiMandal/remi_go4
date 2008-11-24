#include "TRemiUnpackDelayline.h"

/**
 * \brief Default constructor
 * 
 * Is used by objects of derived classes
 */
TRemiUnpackDelayline::TRemiUnpackDelayline()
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
TRemiUnpackDelayline::TRemiUnpackDelayline(TString sname, TString lname, TString ulabel, TString vlabel, TString wlabel, Bool_t hole)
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
void TRemiUnpackDelayline::InitDelayline()
{
	
}

/**
 * \brief Destructor
 */
TRemiUnpackDelayline::~TRemiUnpackDelayline()
{
}

/**
 * \brief calculate positions of current event
 */
void TRemiUnpackDelayline::CalculatePosition()
{
}

/**
 * \brief Returns positions of current event
 */
TRemiXY** TRemiUnpackDelayline::GetPosition()
{ return fPos; }

/**
 * \brief Returns flags of current event
 */
Bool_t* TRemiUnpackDelayline::GetFlag()
{ return Flag; }

