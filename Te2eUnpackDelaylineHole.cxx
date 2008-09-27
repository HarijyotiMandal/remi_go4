#include "Te2eUnpackDelaylineHole.h"

#include "TMath.h"
#include "TGo4Parameter.h


/**
 * \brief Default constructor
 */
Te2eUnpackDelaylineHole::Te2eUnpackDelaylineHole ()
{
	ShortName="";
	Init();
}

/**
 * \brief Constructor with optional short name
 */
Te2eUnpackDelaylineHole::Te2eUnpackDelaylineHole (TString sname)
{
	ShortName=sname;
	Init();
}

/**
 * \brief Destructor
 */
Te2eUnpackDelaylineHole::~Te2eUnpackDelaylineHole ()
{
}

/**
 * \brief Initialises Parameter center, border and offset parameters for each layer
 */

void Te2eUnpackDelaylineHole::Init ()
{
	TString Paraname="Par " + ShortName + " hole";
	if(GetParameter(Paraname)==0)
		fParaHole = new Te2eDelaylineHoleParameter (Paraname);
	else
		fParaHole = dynamic_cast<Te2eDelaylineHoleParameter*> GetParameter(Paraname);
	U_center = (fParaHole->U_hole_right + fParaHole->U_hole_left)/2;
	U_offset = (fParaHole->U_hole_right - fParaHole->U_hole_left)/2;
	U_border = fParaHole->U_width/2 - U_offset;
	V_center = (fParaHole->V_hole_right + fParaHole->V_hole_left)/2;
	V_offset = (fParaHole->V_hole_right - fParaHole->V_hole_left)/2;
	V_border = fParaHole->V_width/2 - V_offset;
	W_center = (fParaHole->W_hole_right + fParaHole->W_hole_left)/2;
	W_offset = (fParaHole->W_hole_right - fParaHole->W_hole_left)/2;
	W_border = fParaHole->W_width/2 - W_offset;
}

/**
 * \brief Produces corrected value for U-layer coordinate
 */
Float_t Te2eUnpackDelaylineHole::CorrectUvalue( Float_t value )
{
	if ( (value > -U_border) && (value < (U_center - fParaHole->edge_remove) ) )
		return (value - U_offset);
	else if ( (value > (U_center + fParaHole->edge_remove) ) && (value < U_border) )
		return (value + U_offset);
	else
		return NAN;
}

/**
 * \brief Produces corrected value for V-layer coordinate
 */
Float_t Te2eUnpackDelaylineHole::CorrectVvalue( Float_t value )
{
	if ( (value > -V_border) && (value < (V_center - fParaHole->edge_remove) ) )
		return (value - V_offset);
	else if ( (value > (V_center + fParaHole->edge_remove) ) && (value < V_border) )
		return (value + V_offset);
	else
		return NAN;
}

/**
 * \brief Produces corrected value for W-layer coordinate
 */
Float_t Te2eUnpackDelaylineHole::CorrectWvalue( Float_t value )
{
	if ( (value > -W_border) && (value < (W_center - fParaHole->edge_remove) ) )
		return (value - W_offset);
	else if ( (value > (W_center + fParaHole->edge_remove) ) && (value < W_border) )
		return (value + W_offset);
	else
		return NAN;
}

