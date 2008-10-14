#include "Te2eUnpackDelaylineHole.h"
#include "Te2eDelaylineHoleParameter.h"

#include "TGo4Analysis.h"
#include "TMath.h"
#include "Te2eXY.h"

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
	TString ParaName, CondName, CondTitle, HistoName, HistoTitle;
	Double_t Xvalues[5] = {-2, -2, 2, 2, -2};
	Double_t Yvalues[5] = {-2, 2, 2, -2 ,-2};
	
	// Make Parameter
	ParaName = "Par " + ShortName + " hole";
	fParaHole = MakeParameter<Te2eDelaylineHoleParameter> (ParaName, Folder);
	
	// Make Histograms
	fXYuv_con = vector<TH2I*> (NumHit);
	fXYuw_con = vector<TH2I*> (NumHit);
	fXYvw_con = vector<TH2I*> (NumHit);
	fXYuv_mis = vector<TH2I*> (NumHit);
	fXYuw_mis = vector<TH2I*> (NumHit);
	fXYvw_mis = vector<TH2I*> (NumHit);
	for (i=0; i<NumHit; i++)
	{
		I = i+1; //iterator for Go4 internal names
		HistoName = "xy" + U_label + V_label + "_con";
		fXYuv_con[i] = MakeH2I (HistoName, "", 500, -50, 50, 500, -50, 50, "Unpack/recoil1/abc");
		HistoName = "xy" + U_label + V_label + "_mis";
		fXYuv_mis[i] = MakeH2I (HistoName, "", 500, -50, 50, 500, -50, 50, "Unpack/recoil1/abc");
		HistoName = "xy" + U_label + W_label + "_con";
		fXYuw_con[i] = MakeH2I (HistoName, "", 500, -50, 50, 500, -50, 50, "Unpack/recoil1/abc");
		HistoName = "xy" + U_label + W_label + "_mis";
		fXYuw_mis[i] = MakeH2I (HistoName, "", 500, -50, 50, 500, -50, 50, "Unpack/recoil1/abc");
		HistoName = "xy" + V_label + W_label + "_con";
		fXYvw_con[i] = MakeH2I (HistoName, "", 500, -50, 50, 500, -50, 50, "Unpack/recoil1/abc");
		HistoName = "xy" + V_label + W_label + "_mis";
		fXYvw_mis[i] = MakeH2I (HistoName, "", 500, -50, 50, 500, -50, 50, "Unpack/recoil1/abc");
	}
	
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
 * \brief Calculates the XY position with the data from a delayline detector with hole
 * 
 * Checks if hit of a certain layer is considered "good" and then assigns the final XY values by the priorities of each layer set by the user through fParaHole
 * \todo Implement solutions for equal priorities of two or more layers
 */
Te2eXY* Te2eUnpackDelaylineHole::GetXYwithHole (Te2eXY* uv, Te2eXY* uw, Te2eXY* vw, Int_t hit = 0)
{
	Te2eXY* xy = new Te2eXY (0, 0, kFALSE);
	Bool_t which_prio;
	
	// first disable events that are out of "good" regions for each layer
	if (!fcon_uv[hit]->Test(uv->X(), uv->Y()))
	{
		uv->Disable();
		fXYuv_mis[hit]->Fill(uv->X(), uv->Y());
	}
	else
		fXYuv_con[hit]->Fill(uv->X(), uv->Y());
		
	if (!fcon_uw[hit]->Test(uw->X(), uw->Y()))
	{
		uw->Disable();
		fXYuw_mis[hit]->Fill(uw->X(), uw->Y());
	}
	else
		fXYuw_con[hit]->Fill(uw->X(), uw->Y());
	
	if (!fcon_vw[hit]->Test(vw->X(), vw->Y()))
	{
		vw->Disable();
		fXYvw_mis[hit]->Fill(vw->X(), vw->Y());
	}
	else
		fXYvw_con[hit]->Fill(vw->X(), vw->Y());
	
	if ( (uv->Enabled()) && (uw->Enabled()) && (vw->Enabled()) ) /* valid information from all layers. This is NOT allowed! */
	{}
	
	else if ( (uv->Enabled()) && (uw->Enabled()) )  /* Valid information from uv and uw layer */
	{
		which_prio = (fParaHole->Prio_uw > fParaHole->Prio_uv) ? 1 : 0;
		xy = GetXYfromTwoLayers(uv, uw, which_prio);
	}
	
	else if ( (uv->Enabled()) && (vw->Enabled()) )  /* Valid information from uv and vw layer */
	{
		which_prio = (fParaHole->Prio_vw > fParaHole->Prio_uv) ? 1 : 0;
		xy = GetXYfromTwoLayers(uv, vw, which_prio);
	}
	
	else if ( (uw->Enabled()) && (vw->Enabled()) )  /* Valid information from uw and vw layer */
	{
		which_prio = (fParaHole->Prio_vw > fParaHole->Prio_uw) ? 1 : 0;
		xy = GetXYfromTwoLayers(uw, vw, which_prio);
	}
	
	else if (uv->Enabled()) /* only uv is valid */
		xy = uv;
	
	else if (uw->Enabled()) /* only uw is valid */
		xy = uw;
	
	else if (vw->Enabled()) /* only vw is valid */
		xy = vw;
	
// 	if ( (fParaHole->Prio_uv < fParaHole->Prio_uw) && (fParaHole->Prio_uv < fParaHole->Prio_vw) ) 
// 		/* uv layer has the highest priority */
// 	{
// 		if (uv->Enabled()) 
// 			xy = uv;
// 		else if (fParaHole->Prio_uw < fParaHole->Prio_vw) /* uw higher priority than vw */
// 		{
// 			if (uw->Enabled())
// 				xy = uw;
// 			else if (vw->Enabled())
// 				xy = vw;
// 		}
// 		else if (fParaHole->Prio_uw == fParaHole->Prio_vw) /* uw and vw have equal priority */
// 		{}
// 		else if (vw->Enabled()) /* vw higher priority than uw */
// 			xy = vw;
// 		else if (uw->Enabled())
// 			xy = uw;
// 	}
// 	
// 	else if ( (fParaHole->Prio_uw < fParaHole->Prio_uv) && (fParaHole->Prio_uw < fParaHole->Prio_vw) ) 
// 		/* uw layer has the highest priority */
// 	{
// 		if (uw->Enabled()) 
// 			xy = uw;
// 		else if (fParaHole->Prio_uv < fParaHole->Prio_vw) /* uv higher priority than vw */
// 		{
// 			if (uv->Enabled())
// 				xy = uv;
// 			else if (vw->Enabled())
// 				xy = vw;
// 		}
// 		else if (fParaHole->Prio_uv == fParaHole->Prio_vw) /* uv and vw have equal priority */
// 		{}
// 		else if (vw->Enabled()) /* vw higher priority than uv */
// 			xy = vw;
// 		else if (uv->Enabled())
// 			xy = uv;
// 	}
// 	
// 	else if ( (fParaHole->Prio_vw < fParaHole->Prio_uw) && (fParaHole->Prio_vw < fParaHole->Prio_uv) ) 
// 		/* vw layer has the highest priority */
// 	{
// 		if (vw->Enabled()) 
// 			xy = vw;
// 		else if (fParaHole->Prio_uv < fParaHole->Prio_uw) /* uv higher priority than uw */
// 		{
// 			if (uv->Enabled())
// 				xy = uv;
// 			else if (uw->Enabled())
// 				xy = uw;
// 		}
// 		else if (fParaHole->Prio_uv == fParaHole->Prio_uw) /* uv and uw have equal priority */
// 		{}
// 		else if (uw->Enabled()) /* uw higher priority than uv */
// 			xy = uw;
// 		else if (uv->Enabled())
// 			xy = uv;
// 	}
// 	
// 	else if ( (fParaHole->Prio_uv == fParaHole->Prio_uw) && (fParaHole->Prio_uw == fParaHole->Prio_vw) ) 
// 		/* all three layers have equal priorities */
// 	{}
// 	
// 	else if (fParaHole->Prio_uv == fParaHole->Prio_uw) /* uv and uw have highest priority */
// 	{}
// 	
// 	else if (fParaHole->Prio_uv == fParaHole->Prio_vw) /* uv and vw have highest priority */
// 	{}
// 	
// 	else if (fParaHole->Prio_uw == fParaHole->Prio_vw) /* uw and vw have highest priority */
// 	{}
// 	
	return xy;
}

/** 
 * \brief gives X and Y co-ordinated derived from two valid layer information
 */

Te2eXY* Te2eUnpackDelaylineHole::GetXYfromTwoLayers(Te2eXY* xy1, Te2eXY* xy2, Bool_t which_prio)
{
	Te2eXY* xy = new Te2eXY (kFALSE);
	if (xy1->Distance(*xy2) < fParaHole->distancemax)
	{}
	Te2eXY *test;
//	test = dynamic_cast<Te2eXY*> (&(*xy1 - *xy2));
	return xy;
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

