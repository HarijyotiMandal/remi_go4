//---------------------------------------------------------------
//        Go4 Release Package v4.00-02 (build 40002)
//                      13-May-2008
//---------------------------------------------------------------
//   The GSI Online Offline Object Oriented (Go4) Project
//   Experiment Data Processing at EE department, GSI
//---------------------------------------------------------------
//
//Copyright (C) 2000- Gesellschaft f. Schwerionenforschung, GSI
//                    Planckstr. 1, 64291 Darmstadt, Germany
//Contact:            http://go4.gsi.de
//----------------------------------------------------------------
//This software can be used under the license agreements as stated
//in Go4License.txt file which is part of the distribution.
//----------------------------------------------------------------
#include "TRemiAnlProc.h"

#include "Riostream.h"

#include "TMath.h"
#include "TH1.h"
#include "TH2.h"
#include "TCutG.h"

#include "TGo4WinCond.h"
#include "TGo4PolyCond.h"
#include "TGo4AnalysisObjectManager.h"


#include "TRemiAnlEvent.h"
#include "TRemiRawEvent.h"
#include "TRemiParameter.h"

//***********************************************************
TRemiAnlProc::TRemiAnlProc()
  : TGo4EventProcessor("RemiProc")
{
}
//***********************************************************
// this one is used in TRemiAnlFact.cxx
TRemiAnlProc::TRemiAnlProc(const char* name)
  : TGo4EventProcessor(name)
{
  cout << "**** TRemiAnlProc: Create" << endl;

  //// init user analysis objects:

//  fParam1   = (TRemiParameter *)   GetParameter("RemiPar1");
//  fParam1->PrintParameter(0,0);

//       TGo4AnalysisObjectManager *fxOM=TGo4Analysis::Instance()->ObjectManager();

  // Creation of histograms:
//       fPe_x=(TH1D*)fxOM->MakeH1("D","electrons","Pe_x",1000,-5,5,"electron x momentum","","");
//       fPe_y=(TH1D*)fxOM->MakeH1("D","electrons","Pe_y",1000,-5,5,"electron y momentum","","");
//       fPe_z=(TH1D*)fxOM->MakeH1("D","electrons","Pe_z",1000,-5,5,"electron z momentum","","");
// 
//       fQ_x=(TH1D*)fxOM->MakeH1("D","momentum transfer","Q_x",1000,-5,5,"x momentum transfer","","");
//       fQ_y=(TH1D*)fxOM->MakeH1("D","momentum transfer","Q_y",1000,-5,5,"y momentum transfer","","");
//       fQ_z=(TH1D*)fxOM->MakeH1("D","momentum transfer","Q_z",1000,-5,5,"z momentum transfer","","");
// 
//       fR_mol=(TH1D*)fxOM->MakeH1("D","molecule","R_mol",300,1,5.5,"Internuclear distance","","");
//       fTheta_mol=(TH1D*)fxOM->MakeH1("D","molecule","theta_mol",300,0,180,"molecule polar angle","","");
//       fPhi_mol=(TH1D*)fxOM->MakeH1("D","molecule","phi_mol",300,0,360,"molecule azimuthal angle","","");
// 
//       fAlpha_qmol=(TH1D*)fxOM->MakeH1("D","misc","alpha_qmol",300,0,180,"angle between q and molecule","","");
// 
//       fQt_cqmol=(TH1D*)fxOM->MakeH1("D","condition","Qt_cqmol",300,0,5,"transverse momentum transfer with alpha_qmol cond","","");
// 
//   cout << "**** TRemiAnlProc: histograms created" << endl;



  // Creation of conditions:
//       Bool_t b_con=kFALSE;
//       if(GetAnalysisCondition("cAlpha_qmol")==0) b_con=kTRUE;
//       fConAlpha_qmol=fxOM->MakeWindowCond("","cAlpha_qmol",0,TMath::Pi(),"alpha_qmol",kFALSE);
// 
//       if(b_con)
//         {
//           fConAlpha_qmol->Enable();
//         }
}
//***********************************************************
TRemiAnlProc::~TRemiAnlProc()
{
}
//***********************************************************

//-----------------------------------------------------------
void TRemiAnlProc::RemiAnl(TRemiAnlEvent* poutevt)
{
  fInput    = dynamic_cast<TRemiRawEvent*> (GetInputEvent());
  if(fInput)
    {
	Int_t i;
	Float_t  pe_en[3], pe_x[3], pe_y[3], pe_z[3];
	Float_t q_x, q_y, q_z, pe_i;
	Float_t q_mag, Proj_en;
	//----------------------------
	//      Get input event       
	//----------------------------
	// ejected electron momentum components
	pe_x[1]=fInput->fdData[0];
	pe_y[1]=fInput->fdData[1];
	pe_z[1]=fInput->fdData[2];
	// momentum tranfer components
	q_x=fInput->fdData[3];
	q_y=fInput->fdData[4];
	q_z=fInput->fdData[5];
	q_mag = q_x*q_x + q_y*q_y + q_z*q_z;
	//----------------------------
	//        Do something        
	//----------------------------
	Proj_en = 100;
	pe_i = 0.27*sqrt(Proj_en);
	// scattered projectile momentum components
	pe_x[0] = -q_x;
	pe_y[0] = -q_y;
	pe_z[0] = pe_i - q_z;
	for(i=0;i<2;i++)
	{
		pe_en[i] = (pow(pe_x[i],2)+pow(pe_y[i],2)+pow(pe_z[i],2))*13.606;
	}
	
	//----------------------------
	//      Fill Histogramms      
	//----------------------------
	
	//----------------------------
	// Write data to output event 
	//----------------------------
	for(i=0;i<2;i++)
	{
		poutevt->fiFlage[i] = kTRUE;
		poutevt->fiFlagr[i] = kTRUE;
		poutevt->fiPxe[i] = pe_x[i];
		poutevt->fiPye[i] = pe_y[i];
		poutevt->fiPze[i] = pe_z[i];
	}

  } // if(fInput)
  else    cout << "RemiAnlProc: no input event !"<< endl;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------
