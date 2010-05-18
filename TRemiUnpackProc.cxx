//---------------------------------------------------------------
//        Go4 Release Package v3.00-0 (build 30000)
//                      07-Nov-2005
//---------------------------------------------------------------
//	 The GSI Online Offline Object Oriented (Go4) Project
//	 Experiment Data Processing at EE department, GSI
//---------------------------------------------------------------
//
//Copyright (C) 2000- Gesellschaft f. Schwerionenforschung, GSI
//                    Planckstr. 1, 64291 Darmstadt, Germany
//Contact:            http://go4.gsi.de
//----------------------------------------------------------------
//This software can be used under the license agreements as stated
//in Go4License.txt file which is part of the distribution.
//----------------------------------------------------------------

//   TDC channel inputs :
//   Event Trigger : good ion

//   ch 0 : e-gun pulser
//   ch 1 : e-det. DL-signal - u_left
//   ch 2 : e-det. DL-signal - u_right
//   ch 3 : e-det. DL-signal - v_left
//   ch 4 : e-det. DL-signal - v_right
//   ch 5 : e-det. DL-signal - w_left
//   ch 6 : e-det. DL-signal - w_right
//   ch 7 : e-det. MCP-signal

//   ch 8 : ion-det. MCP-signal

#include "TRemiUnpackProc.h"

#include "TRandom3.h"

#include "TRemiUnpackProcHexAnode.h"
#include "TRemiUnpackProcWaSAnode.h"
#include "TRemiUnpackProcDelayline.h"
#include "TMath.h"
#include "TRemiWaSParameter.h"


//***********************************************************
TRemiUnpackProc::TRemiUnpackProc() :
  TGo4EventProcessor()
 {
}
//***********************************************************
/**
 * \brief Principal constructor, used in TRemiUnpackFact.cxx
 */
TRemiUnpackProc::TRemiUnpackProc(const char* name) :
   TGo4EventProcessor(name)
{
	
	TGo4Log::LogfileEnable(kTRUE);
	
	cout << "**** TRemiUnpackProc: Create" << endl;
	
	// Definitions
	
	Long_t j;
	TString basefolder = "Unpack", folder, hname, htitle, cname, ctitle;

	
	//-----------------------------------//
	// Read information from config file //
	//-----------------------------------//
	
	ConfigFile *UnpackConf = new ConfigFile("Unpack.conf");
	
	mNumIon = UnpackConf->read ("num_ions", 1);
	mNumElec = UnpackConf->read ("num_electrons", 1);
	
	mDetIon = UnpackConf->read<TString> ("unp_ions_dettype", "wedgeandstrip");
	
	mUseConparOnline = UnpackConf->read ("read_conpar_online", false);
	
	TString parname_global = UnpackConf->read<std::string> ("unp_parname_global", "Par unpack global");
	TString condname_tstart = UnpackConf->read<std::string> ("unp_condname_tdc", "c_tstart");
	
	
	TString r_shortname = UnpackConf->read<TString> ("unp_ions_shortname", "r");
	TString r_longname = UnpackConf->read<std::string> ("unp_ions_longname", "Recoil ion");
	
	Double_t r_hist_xy_min = UnpackConf->read ("unp_ions_hist_xy_min", -50.);
	Double_t r_hist_xy_max = UnpackConf->read ("unp_ions_hist_xy_max", 50.);
	Int_t r_hist_xy_bins = UnpackConf->read ("unp_ions_hist_xy_bins", 100);


	
	//------------------------//
	// Creation of parameters //
	//------------------------//
	
	fParaUnpack = MakeParam<TRemiUnpackParameter>(parname_global, basefolder);
	fParaSim = MakeParam<TRemiSimParameter>("Par Sim", "Unpack");
	
	cout << "**** TRemiUnpackProc: Created parameters" << endl;

	
	//-------------------------------------//
	// Initialise objects and std::vectors //
	//-------------------------------------//
	fExtractor = new TRemiUnpackProcExtract (UnpackConf);
	fExtractedEvent = new TRemiExtracted (UnpackConf);
	
	// Ion detector object
	if (mDetIon == "hexanode")
	{
		TRemiUnpackProcHexAnode* IonHex = new TRemiUnpackProcHexAnode (UnpackConf, "ions");
		fRecoil = IonHex;
	}
	else if (mDetIon == "delayline")
	{
		TRemiUnpackProcDelayline* IonDel = new TRemiUnpackProcDelayline (UnpackConf, "ions");
		fRecoil = IonDel;
	}
	else if (mDetIon == "wedgeandstrip")
	{
		TRemiUnpackProcWaSAnode* IonWaS = new TRemiUnpackProcWaSAnode (UnpackConf, "ions");
		fRecoil = IonWaS;
	}
	
	// Recoil ion vectors
	mPos_r = std::vector<TRemiXY*> (mNumIon);
	for (j=0; j<mNumIon; j++)
		mPos_r[j] = new TRemiXY (kFALSE);
	mTof_r = std::vector<Double_t> (mNumIon);
	mCondPos_r = std::vector<Bool_t> (mNumIon);
	mCondTof_r = std::vector<Bool_t> (mNumIon);
	

	// ------------------------//
	// Creation of histograms  //
	// ------------------------//
	// Here special histograms for the unpack step can be created
	
	fDetInp = MakeH2<TH2F>("Det_Inp","Detector input histogram - Raw",r_hist_xy_bins,r_hist_xy_min,r_hist_xy_max,r_hist_xy_bins,r_hist_xy_min,r_hist_xy_max,"Unpack","X [arb. units]","Y [arb. units]");
	
	fDetPos = MakeH2<TH2F>("Det_Pos","Detector input histogram - Positions",r_hist_xy_bins,r_hist_xy_min,r_hist_xy_max,r_hist_xy_bins,r_hist_xy_min,r_hist_xy_max,"Unpack","X [arb. units]","Y [arb. units]");

	cout << "**** TRemiUnpackProc: Created histograms" << endl;
	
	// ------------------------//
	// Creation of conditions  //
	// ------------------------//
	
	// Poly condition array for detector electrodes
	Double_t xvalues[5]={-2,-2,4,4,-2};
	Double_t yvalues[5]={0,3,3,0,0};
	TCutG* cut = new TCutG ("initialcut", 5, xvalues, yvalues);

	fPolyWaSH = MakePolyConArray("Poly_WaSH", 4, cut, "DetInp", "Unpack");
	gROOT->ProcessLine(".x Poly_WaSH.C()");
	
	// The following line can be uncommented to execute the parameter and condition setting macro conpar_online.C
	if(mUseConparOnline)
	{
		gROOT->ProcessLine(".x conpar_online.C()");
		cout << "**** TRemiUnpackProc: conpar_online macro read!" << endl;
	}

} // end of constructor
//***********************************************************

/**
 * \brief Destructor
 */
TRemiUnpackProc::~TRemiUnpackProc()
{
	delete (fExtractedEvent);
}
//***********************************************************

//--------------------------//
// Start of event processor //
//--------------------------//

void TRemiUnpackProc::UnpackProcessor(TRemiUnpackEvent* poutevt)
{
  

	Int_t hits, row, col;
	Double_t radius, rnd_phi, rnd_r, pos_x, pos_y;
	Double_t reduced;

	// Read input from MBS
	fInput = (TGo4MbsEvent* ) GetInputEvent();
		
	//----------------------//
	//   Start Simulation   //
	//----------------------//
	
	TRandom3 rnd(0);
	
	radius = (fParaSim->hole_dia)/2;
	reduced = 1/(fParaSim->hole_counts);
	
	for(row=-40;row<40;row+=fParaSim->hole_space)
	{
		for(col=-40;col<40;col+=fParaSim->hole_space)
		{
			for(hits=0;hits<fParaSim->hole_counts;hits++)
			{
				// random numbers for radius and angle
				rnd_phi = ((Double_t)rnd.Rndm())*TMath::TwoPi();
				rnd_r = TMath::Sqrt((Double_t)rnd.Gaus())*radius;
				// positions of discs
				pos_x = col + (rnd_r*TMath::Cos(rnd_phi));
				pos_y = row + (rnd_r*TMath::Sin(rnd_phi));
				// detector input histograms
				fDetInp->Fill(pos_x,pos_y);
				fDetPos->Fill(col,row,reduced);
			}// hits
		}// col
	}// row
	
	
	
	
	//--------------------------//
	// Get information for ions //
	//--------------------------//
	
	// Position
// 	fRecoil->CalculatePosition();
// 	fRecoil->FillPosHistograms();
// 	mPos_r = fRecoil->GetPosition();
// 	mCondPos_r = fRecoil->GetCondPos();
	
	
	

//	delete fFunction;
  return;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------
