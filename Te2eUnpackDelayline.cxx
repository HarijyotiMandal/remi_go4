#include "Te2eUnpackDelayline.h"

/**
 * \brief Default constructor
 * 
 * Is used by objects of derived classes
 */
Te2eUnpackDelayline::Te2eUnpackDelayline()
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
Te2eUnpackDelayline::Te2eUnpackDelayline(TString sname, TString lname, TString ulabel, TString vlabel, TString wlabel, Bool_t hole)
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
void Te2eUnpackDelayline::InitDelayline()
{
	
}

/**
 * \brief Destructor
 */
Te2eUnpackDelayline::~Te2eUnpackDelayline()
{
}

/**
 * \brief calculate positions of current event
 */
void Te2eUnpackDelayline::CalculatePosition()
{
}

/**
 * \brief Returns positions of current event
 */
Te2eXY** Te2eUnpackDelayline::GetPosition()
{ return fPos; }

/**
 * \brief Returns flags of current event
 */
Bool_t* Te2eUnpackDelayline::GetFlag()
{ return Flag; }

