#include "Te2eUnpackDelaylineHole.h"

#include "TGo4Analysis.h"
#include "TMath.h"


/**
 * \brief Default constructor
 */
Te2eUnpackDelaylineHole::Te2eUnpackDelaylineHole ()
{
	ShortName="";
	Folder="";
	Init();
}

/**
 * \brief Constructor with optional short name
 */
Te2eUnpackDelaylineHole::Te2eUnpackDelaylineHole (TString sname)
{
	ShortName=sname;
	Folder="";
	Init();
}

/**
 * \brief Constructor with optional short name and optional folder name
 */
Te2eUnpackDelaylineHole::Te2eUnpackDelaylineHole (TString sname, TString folder)
{
	ShortName=sname;
	Folder=folder;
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
	if(TGo4Analysis::Instance()->GetParameter(Paraname)==0)
	{
		fParaHole = new Te2eDelaylineHoleParameter (Paraname);
		if (Folder == "")
			TGo4Analysis::Instance()->AddParameter(fParaHole);
		else
			TGo4Analysis::Instance()->AddParameter(fParaHole, Folder);
	}
	else
		fParaHole = dynamic_cast<Te2eDelaylineHoleParameter*> ( TGo4Analysis::Instance()->GetParameter(Paraname));
	U_center = (fParaHole->U_HOLE_RIGHT + fParaHole->U_HOLE_LEFT)/2;
	U_offset = (fParaHole->U_HOLE_RIGHT - fParaHole->U_HOLE_LEFT)/2;
	U_border = fParaHole->U_WIDTH/2 - U_offset;
	V_center = (fParaHole->V_HOLE_RIGHT + fParaHole->V_HOLE_LEFT)/2;
	V_offset = (fParaHole->V_HOLE_RIGHT - fParaHole->V_HOLE_LEFT)/2;
	V_border = fParaHole->V_WIDTH/2 - V_offset;
	W_center = (fParaHole->W_HOLE_RIGHT + fParaHole->W_HOLE_LEFT)/2;
	W_offset = (fParaHole->W_HOLE_RIGHT - fParaHole->W_HOLE_LEFT)/2;
	W_border = fParaHole->W_WIDTH/2 - W_offset;
	cout << __FILE__ << ": Re-calculated hole environment\n";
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

