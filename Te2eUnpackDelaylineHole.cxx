#include "Te2eUnpackDelaylineHole.h"
#include "Te2eDelaylineHoleParameter.h"

#include "TGo4Analysis.h"
#include "TMath.h"


/**
 * \brief Default constructor
 */
Te2eUnpackDelaylineHole::Te2eUnpackDelaylineHole ()
{
	ShortName="";
	LongName="";
	NumHit=1;
	Folder="";
	U_label="U";
	V_label="V";
	W_label="W";
	Init();
}

/**
 * \brief This Constructor should be used. 
 * 
 * Short name is to be entered, optional are Folder, U_label, V_label and W_label
 */
Te2eUnpackDelaylineHole::Te2eUnpackDelaylineHole (TString sname, TString lname, Int_t numhit,  TString ulabel, TString vlabel, TString wlabel, TString folder)
{
	ShortName=sname;
	LongName=lname;
	NumHit=numhit;
	Folder=folder;
	U_label=ulabel;
	V_label=vlabel;
	W_label=wlabel;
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
	Long_t i, I;
	TString ParaName, CondName, CondTitle, HistoName;
	Double_t Xvalues[5] = {-2, -2, 2, 2, -2};
	Double_t Yvalues[5] = {-2, 2, 2, -2 ,-2};
	
	// Make Parameter
	ParaName = "Par " + ShortName + " hole";
	fParaHole = MakeParameter<Te2eDelaylineHoleParameter> (ParaName, Folder);
	ParaName = "Par " + ShortName + " test";
	fParaTest = MakeParameter<Te2eDelaylineParameter> (ParaName, Folder);
	
	// Make Conditions
	fcon_uv = vector<TGo4PolyCond*> (NumHit);
	fcon_uw = vector<TGo4PolyCond*> (NumHit);
	fcon_vw = vector<TGo4PolyCond*> (NumHit);
	for (i=0; i<NumHit; i++)
	{
		I = i+1; //iterator for Go4 internal names
		
		// Condition for UV
		CondName = "Poly_" + U_label + V_label + I;
		CondTitle = "Polygon condition for " + U_label + V_label + "-layer hit " + I;
		HistoName = U_label + V_label + I;
		fcon_uv[i]=MakePolyCond(CondName, CondTitle, 5, Xvalues, Yvalues, HistoName, Folder); 
		
		// Condition for UW
		CondName = "Poly_" + U_label + W_label + I;
		CondTitle = "Polygon condition for " + U_label + W_label + "-layer hit " + I;
		HistoName = U_label + W_label + I;
		fcon_uw[i]=MakePolyCond(CondName, CondTitle, 5, Xvalues, Yvalues, HistoName, Folder); 
		
		// Condition for VW
		CondName = "Poly_" + V_label + W_label + I;
		CondTitle = "Polygon condition for " + V_label + W_label + "-layer hit " + I;
		HistoName = V_label + W_label + I;
		fcon_vw[i]=MakePolyCond(CondName, CondTitle, 5, Xvalues, Yvalues, HistoName, Folder); 
	}
	U_center = (fParaHole->U_HOLE_RIGHT + fParaHole->U_HOLE_LEFT)/2;
	U_offset = (fParaHole->U_HOLE_RIGHT - fParaHole->U_HOLE_LEFT)/2;
	U_border = fParaHole->U_WIDTH/2 - U_offset;
	V_center = (fParaHole->V_HOLE_RIGHT + fParaHole->V_HOLE_LEFT)/2;
	V_offset = (fParaHole->V_HOLE_RIGHT - fParaHole->V_HOLE_LEFT)/2;
	V_border = fParaHole->V_WIDTH/2 - V_offset;
	W_center = (fParaHole->W_HOLE_RIGHT + fParaHole->W_HOLE_LEFT)/2;
	W_offset = (fParaHole->W_HOLE_RIGHT - fParaHole->W_HOLE_LEFT)/2;
	W_border = fParaHole->W_WIDTH/2 - W_offset;
	cout << "**** " << __FILE__ << ": Re-calculated hole environment\n";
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

