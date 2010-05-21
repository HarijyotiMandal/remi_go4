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

#include "TEllipse.h"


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
	mNumElec = UnpackConf->read ("num_electrons", 0);
	
	mDetIon = UnpackConf->read<TString> ("unp_ions_dettype", "wedgeandstrip");
	
	mUseConparOnline = UnpackConf->read ("read_conpar_online", false);
	
	TString parname_global = UnpackConf->read<std::string> ("unp_parname_global", "Par unpack global");
	TString condname_tstart = UnpackConf->read<std::string> ("unp_condname_tdc", "c_tstart");
	
	
	TString ra_shortname = UnpackConf->read<TString> ("unp_ions_shortname", "r");
	TString ra_longname = UnpackConf->read<std::string> ("unp_ions_longname", "Recoil ion");
	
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
	TRemiUnpackProcWaSAnode* IonWaS1 = new TRemiUnpackProcWaSAnode (UnpackConf, "ions");
	fRecoil = IonWaS1;
	
	// Recoil ion vectors
	mPos_r = std::vector<TRemiXY*> (mNumIon);
	for (j=0; j<mNumIon; j++)
		mPos_r[j] = new TRemiXY (kFALSE);
	
	// ------------------------//
	// Creation of histograms  //
	// ------------------------//
	// Here special histograms for the unpack step can be created
	
	fDetInp = MakeH2<TH2F>("Det_Inp","Detector input histogram - Raw",r_hist_xy_bins,r_hist_xy_min,r_hist_xy_max,r_hist_xy_bins,r_hist_xy_min,r_hist_xy_max,"Unpack/Sim","X [mm]","Y [mm]");
	
	fDetPos = MakeH2<TH2F>("Det_Pos","Detector input histogram - Positions",r_hist_xy_bins/10,r_hist_xy_min-1.25,r_hist_xy_max-1.25,r_hist_xy_bins/10,r_hist_xy_min-1.25,r_hist_xy_max-1.25,"Unpack/Sim","X [mm]","Y [mm]");
	
	fCentPos = MakeH2<TH2F>("Cent_Pos","Calculated positions - centered",r_hist_xy_bins,r_hist_xy_min,r_hist_xy_max,r_hist_xy_bins,r_hist_xy_min,r_hist_xy_max,"Unpack/Sim","X [mm]","Y [mm]");
	
	fCentPos_X = MakeH1<TH1F>("Cent_Pos_X","Centered position - X projection",r_hist_xy_bins,r_hist_xy_min,r_hist_xy_max,"Unpack/Sim","X [mm]");
	
	fCentPos_Y = MakeH1<TH1F>("Cent_Pos_Y","Centered position - Y projection",r_hist_xy_bins,r_hist_xy_min,r_hist_xy_max,"Unpack/Sim","Y [mm]");
	
	fDev_X = MakeH2<TH2F>("Dev_X","X deviation",r_hist_xy_bins/10,r_hist_xy_min-1.25,r_hist_xy_max-1.25,r_hist_xy_bins,r_hist_xy_min,r_hist_xy_max,"Unpack/Sim","Xin [mm]","Xout [mm]");
	
	fDev_Y = MakeH2<TH2F>("Dev_Y","Y deviation",r_hist_xy_bins/10,r_hist_xy_min-1.25,r_hist_xy_max-1.25,r_hist_xy_bins,r_hist_xy_min,r_hist_xy_max,"Unpack/Sim","Yin [mm]","Yout [mm]");
	
	fChargeDist = MakeH1<TH1F>("Charge_Dist","Distribution of charges",4,0.5,4.5,"Unpack/Sim","1:Wedge, 2:Strip, 3:Meander, 4:Dead");

	cout << "**** TRemiUnpackProc: Created histograms" << endl;
	
	// ------------------------//
	// Creation of conditions  //
	// ------------------------//
	
	// Poly condition array for detector electrodes
	Double_t xvalues[5]={-2,-2,4,4,-2};
	Double_t yvalues[5]={0,3,3,0,0};
	TCutG* cut = new TCutG ("initialcut", 5, xvalues, yvalues);

	fPolyWaSH = MakePolyConArray("Poly_WaSH", 12, cut, "Det_Pos", "Unpack");
	// gROOT->ProcessLine(".x Poly_WaSH.C()");
	// The following line can be uncommented to execute the parameter and condition setting macro conpar_online.C
	if(mUseConparOnline)
	{
		gROOT->ProcessLine(".x conpar_online.C()");
		cout << "**** TRemiUnpackProc: conpar_online macro read!" << endl;
	}
	
	// ------------------------//
	//   Creation of pictures  //
	// ------------------------//
	
	Int_t dots = 80/(fParaSim->hole_space);
	Double_t radius = (fParaSim->hole_dia)/2;
	fInpPic = MakePicture("Input_Events","Input event overlay","",1,1);
	AddHistToPicture(fDetPos,fInpPic,0,0);

	for(Int_t i=0;i<=dots;i++)
	{
		for(Int_t j=0;j<=dots;j++)
		{
			circle = new TEllipse(-40+j*(fParaSim->hole_space),-40+i*(fParaSim->hole_space),radius);
			circle->SetFillStyle(0);
			TEllipse* temp = new TEllipse();
			*temp = *circle;
			fInpPic->Pic(0,0)->AddSpecialObject(temp,"same");
		}
	}
	
	cout << "**** TRemiUnpackProc: Created Pictures" << endl;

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
  

	Int_t hits, row, col, q[4];
	Int_t *charge; // charge pointer
	Double_t radius, rnd_phi, rnd_r, pos_x, pos_y;
	Double_t reduced, active_rad, active_hole;
	Double_t center_x, center_y;

	// Read input from MBS
	fInput = (TGo4MbsEvent* ) GetInputEvent();
		
	//----------------------//
	//   Start Simulation   //
	//----------------------//
	
	TRandom3 rnd(0);
	
	radius = (fParaSim->hole_dia)/2;
	reduced = 1/(fParaSim->hole_counts);
	active_rad = (fParaSim->active_dia_outer)/2;
	active_hole = (fParaSim->active_dia_hole)/2;
	
	// loop over position of simulated hits
	for(row=-40;row<=40;row+=fParaSim->hole_space)
	{
		for(col=-40;col<=40;col+=fParaSim->hole_space)
		{
			q[0]=0; q[1]=0; q[2]=0, q[3]=0; // clear charges
			// secondary electron hits
			for(hits=0;hits<fParaSim->hole_counts;hits++)
			{
				// random numbers for radius and angle
				rnd_phi = ((Double_t)rnd.Rndm())*TMath::TwoPi();
				rnd_r = TMath::Sqrt((Double_t)rnd.Rndm())*radius;
				// positions of discs
				pos_x = col + (rnd_r*TMath::Cos(rnd_phi));
				pos_y = row + (rnd_r*TMath::Sin(rnd_phi));
				// detector input histograms
				fDetInp->Fill(pos_x,pos_y);
				// fill charges according to PolyWaSH
				if( (TMath::Sqrt(pos_x*pos_x + pos_y*pos_y) < active_rad) && (TMath::Sqrt(pos_x*pos_x + pos_y*pos_y) > active_hole) )
				{
					fDetPos->Fill(col,row,reduced);
					if( (fPolyWaSH->At(0))->Test(pos_x,pos_y) || (fPolyWaSH->At(4))->Test(pos_x,pos_y) || (fPolyWaSH->At(8))->Test(pos_x,pos_y) ){ q[0]++; fChargeDist->Fill(1); }
					else if( (fPolyWaSH->At(1))->Test(pos_x,pos_y) || (fPolyWaSH->At(5))->Test(pos_x,pos_y) || (fPolyWaSH->At(6))->Test(pos_x,pos_y) || (fPolyWaSH->At(7))->Test(pos_x,pos_y) ){ q[1]++; fChargeDist->Fill(2); }
					else if( (fPolyWaSH->At(2))->Test(pos_x,pos_y) || (fPolyWaSH->At(3))->Test(pos_x,pos_y) || (fPolyWaSH->At(9))->Test(pos_x,pos_y) || (fPolyWaSH->At(10))->Test(pos_x,pos_y) || (fPolyWaSH->At(11))->Test(pos_x,pos_y) ){ q[2]++; fChargeDist->Fill(3); }
					else{ q[3]++; fChargeDist->Fill(4); }
				}
			}// hits
			charge = q; // pointer to charge array
			// extract charges to ADC object, calculate position
			// and fill standard histograms
			fExtractor->Extract(charge, fExtractedEvent);
			fRecoil->SetInput(fExtractedEvent);
			fRecoil->CalculatePosition();
			fRecoil->FillPosHistograms();
			mPos_r = fRecoil->GetPosition();
			// fill some histograms
			center_x = mPos_r[0]->X()-col; center_y = mPos_r[0]->Y()-row;
			fCentPos->Fill(center_x,center_y);
			fCentPos_X->Fill(center_x);
			fCentPos_Y->Fill(center_y);
			fDev_X->Fill(col,center_x);
			fDev_Y->Fill(row,center_y);
		}// col
	}// row
	

//	delete fFunction;
  return;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------
