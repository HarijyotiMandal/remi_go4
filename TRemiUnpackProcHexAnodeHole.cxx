//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This class calculates the position of a hit on a hexanode with a central hole
//----------------------------------------------------------------

#include "TRemiUnpackProcHexAnodeHole.h"
#include "TRemiHexAnodeHoleParameter.h"

#include "TGo4Analysis.h"
#include "TMath.h"
#include "TRemiXY.h"

/**
 * \brief Default constructor
 */
TRemiUnpackProcHexAnodeHole::TRemiUnpackProcHexAnodeHole ()
{
	ShortName = "";
	LongName = "";
	NumHit = 1;
	Folder = "";
	U_label = "U";
	V_label = "V";
	W_label = "W";
	Init();
}

/**
 * \brief This Constructor should be used. 
 * 
 * Short name is to be entered, optional are Folder, U_label, V_label and W_label
 */
TRemiUnpackProcHexAnodeHole::TRemiUnpackProcHexAnodeHole (TString sname, TString lname, Int_t numhit,  TString ulabel, TString vlabel, TString wlabel, TString folder)
{
	ShortName = sname;
	LongName = lname;
	NumHit = numhit;
	Folder = folder;
	U_label = ulabel;
	V_label = vlabel;
	W_label = wlabel;
	Init();
}

/**
 * \brief Destructor
 */
TRemiUnpackProcHexAnodeHole::~TRemiUnpackProcHexAnodeHole ()
{
}

/**
 * \brief Initialises Parameter center, border and offset parameters for each layer
 */

void TRemiUnpackProcHexAnodeHole::Init ()
{
	Long_t i, I;
	TString ParaName, CondName, CondTitle, HistoName, HistoTitle, ConFolder;
	Double_t Xvalues[5] = {-2, -2, 2, 2, -2};
	Double_t Yvalues[5] = {-2, 2, 2, -2 ,-2};
	
	// Make Parameter
	ParaName = "Par " + ShortName + " hole";
	fParaHole = MakeParam<TRemiHexAnodeHoleParameter> (ParaName, Folder);
	
	// Make Conditions
	fcon_uv = std::vector<TGo4PolyCond*> (NumHit);
	fcon_uw = std::vector<TGo4PolyCond*> (NumHit);
	fcon_vw = std::vector<TGo4PolyCond*> (NumHit);
	for (i=0; i<NumHit; i++)
	{
		I = i+1; //iterator for Go4 internal names
		ConFolder = Folder + "/" + I; //
		
		// Condition for UV
		CondName = "Poly_" + U_label + V_label + I;
		CondTitle = "Polygon condition for " + U_label + V_label + "-layer hit " + I;
		HistoName = "XY_" + U_label + V_label + I;
		fcon_uv[i]=MakePolyCon(CondName, CondTitle, 5, Xvalues, Yvalues, HistoName, ConFolder); 
		
		// Condition for UW
		CondName = "Poly_" + U_label + W_label + I;
		CondTitle = "Polygon condition for " + U_label + W_label + "-layer hit " + I;
		HistoName = "XY_" + U_label + W_label + I;
		fcon_uw[i]=MakePolyCon(CondName, CondTitle, 5, Xvalues, Yvalues, HistoName, ConFolder); 
		
		// Condition for VW
		CondName = "Poly_" + V_label + W_label + I;
		CondTitle = "Polygon condition for " + V_label + W_label + "-layer hit " + I;
		HistoName = "XY_" + V_label + W_label + I;
		fcon_vw[i]=MakePolyCon(CondName, CondTitle, 5, Xvalues, Yvalues, HistoName, ConFolder); 
	}
	
	// Make objects
	mXY = new TRemiXY(0, 0, kFALSE);
	
	// Initialise constants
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
 * \brief Calculates the XY position with the data from a delayline detector with hole
 * 
 * Checks if hit of a certain layer is considered "good" and then assigns the final XY values by the priorities of each layer set by the user through fParaHole
 * \todo Implement solutions for equal priorities of two or more layers
 */
TRemiXY* TRemiUnpackProcHexAnodeHole::GetXYwithHole (TRemiXY* uv, TRemiXY* uw, TRemiXY* vw, Int_t hit = 0)
{
	Bool_t which_prio;
	mXY->Disable();
	
	// first disable events that are out of "good" regions for each layer
	if (!fcon_uv[hit]->Test(uv->X(), uv->Y()))
		uv->Disable();
		
	if (!fcon_uw[hit]->Test(uw->X(), uw->Y()))
		uw->Disable();
	
	if (!fcon_vw[hit]->Test(vw->X(), vw->Y()))
		vw->Disable();
	
	if ( (uv->Enabled()) && (uw->Enabled()) && (vw->Enabled()) ) /* valid information from all layers. This is NOT allowed! */
	{}
	
	else if ( (uv->Enabled()) && (uw->Enabled()) )  /* Valid information from uv and uw layer */
	{
		which_prio = (fParaHole->Prio_uw > fParaHole->Prio_uv) ? 0 : 1;
		GetXYfromTwoLayers(uv, uw, which_prio);
	}
	
	else if ( (uv->Enabled()) && (vw->Enabled()) )  /* Valid information from uv and vw layer */
	{
		which_prio = (fParaHole->Prio_vw > fParaHole->Prio_uv) ? 0 : 1;
		GetXYfromTwoLayers(uv, vw, which_prio);
	}
	
	else if ( (uw->Enabled()) && (vw->Enabled()) )  /* Valid information from uw and vw layer */
	{
		which_prio = (fParaHole->Prio_vw > fParaHole->Prio_uw) ? 0 : 1;
		GetXYfromTwoLayers(uw, vw, which_prio);
	}
	
	else if (uv->Enabled()) /* only uv is valid */
		*mXY = *uv;
	
	else if (uw->Enabled()) /* only uw is valid */
		*mXY = *uw;
	
	else if (vw->Enabled()) /* only vw is valid */
		*mXY = *vw;
	
	return mXY;
}


/** 
 * \brief gives X and Y co-ordinated derived from two valid layer information
 */

void TRemiUnpackProcHexAnodeHole::GetXYfromTwoLayers(TRemiXY* xy1, TRemiXY* xy2, Bool_t which_prio)
{
	if (xy1->Distance(*xy2) < fParaHole->distancemax)
	{
		*mXY = *xy1 + *xy2; 
		*mXY /= 2; // Set XY in the center of the two coordinate pairs
	}
	else
		*mXY = (which_prio == 0) ? *xy1 : *xy2;
}

/**
 * \brief Produces corrected value for U-layer coordinate
 */
Float_t TRemiUnpackProcHexAnodeHole::CorrectUvalue( Float_t value )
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
Float_t TRemiUnpackProcHexAnodeHole::CorrectVvalue( Float_t value )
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
Float_t TRemiUnpackProcHexAnodeHole::CorrectWvalue( Float_t value )
{
	if ( (value > -W_border) && (value < (W_center - fParaHole->edge_remove) ) )
		return (value - W_offset);
	else if ( (value > (W_center + fParaHole->edge_remove) ) && (value < W_border) )
		return (value + W_offset);
	else
		return NAN;
}

