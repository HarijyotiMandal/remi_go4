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

#include "Te2eUnpackProc.h"

#include "Riostream.h"
#include <time.h>

#include "TH1.h"
#include "TH2.h"
#include "TCutG.h"
#include "TF2.h"
#include "TRandom3.h"
#include "TMath.h"
#include "snprintf.h"

#include "s_filhe_swap.h"
#include "s_bufhe_swap.h"

#include "TGo4MbsEvent.h"
#include "TGo4WinCond.h"
#include "TGo4PolyCond.h"
#include "TGo4CondArray.h"
#include "TGo4Picture.h"

#include "Te2eParameter.h"
#include "Te2eWaSParameter.h"
#include "Te2eSimParameter.h"
#include "Te2eUnpackEvent.h"

#include "reconstruct.h"
#include "UserFunction.h"

//***********************************************************
Te2eUnpackProc::Te2eUnpackProc() :
  TGo4EventProcessor()
 {
}
//***********************************************************
// this one is used in Te2eUnpackFact.cxx
Te2eUnpackProc::Te2eUnpackProc(const char* name) :
   TGo4EventProcessor(name)
{
  cout << "**** Te2eUnpackProc: Create" << endl;


  //// init user analysis objects:

//------------------------//
// Creation of parameters //
//------------------------//

  if(GetParameter("Par elec")==0)
    {// no auto save, create new
      
	  fParasim = new Te2eSimParameter("Par sim");
	  AddParameter(fParasim);
	  fParasim->holedim=90;
	  fParasim->holespace=100;
		
      fParamr = new Te2eWaSParameter("Par rec");
      AddParameter(fParamr);
      fParamr->scalex=2000;
      fParamr->scaley=2000;
      fParamr->shiftx=100;
      fParamr->shifty=100;
      fParamr->xo=580;
      fParamr->yo=450;
      fParamr->phi=0;
      fParamr->ADCscale[0]=1.3; 
      fParamr->ADCscale[1]=1.5; 
      fParamr->ADCscale[2]=2.3;
	  
      cout << "**** Te2eUnpackProc: Created parameter" << endl;

    }
  else // got them from autosave file, restore pointers
    {
      
      fParasim=(Te2eSimParameter *)GetParameter("Par sim");
      fParamr=(Te2eWaSParameter *)GetParameter("Par rec");
   
      cout << "**** Te2eUnpackProc: Restored parameter from autosave" << endl;
    }

    // Creation of pointer to UserFunctions
    fFunction = new UserFunction();


// -----------------------------------------------------------------//
// Creation of histograms (check if restored from auto save file):  //
// -----------------------------------------------------------------//

	// Histograms for the recoil ion
	fXYr = fFunction->MakeH2I ("XYr","position image",250,1,1000,250,1,1000, "Unpack");
	fXYr_ctr = fFunction->MakeH2I ("XYr_ctr","calculated position image",125,1,1000,125,1,1000, "Unpack");
	fXr = fFunction->MakeH1I ("Xr","recoil ion x-position",500,-500,500, "Unpack");
	fYr = fFunction->MakeH1I ("Yr","recoil ion y-position",500,-500,500, "Unpack");
	fTr = fFunction->MakeH1I ("Tr","recoil ion Time-of-Flight corrected by electron t0",8000,1,80000, "Unpack");
	fQMiss_x = fFunction->MakeH2I ("QMiss_x","x-position vs. missing charge",125,1,1000,250,1,2000, "Unpack");

	// other Histograms
	fReconstruct = fFunction->MakeH1I ("Reconstruct","Reconstruct Event Counter",2001, -1000,1000, "Unpack");
	fCounter=fFunction->MakeH1I("Counter","Occurences",500,1,500, "Unpack");
  	fCounter=fFunction->MakeH1I("Counter","Occurences",500,1,500, "Unpack");

      	cout << "**** Te2eUnpackProc: Created histograms" << endl;

//---------------------//
// Create conditions   //
//---------------------//

	// Poly condition array for overlaying of measurements
	Double_t xvalues[9]={410,391,408,476,550,560,538,477,411}; // X values for polygon points
	Double_t yvalues[9]={307,392,486,540,480,388,302,250,305}; // Y values for polygon points
	fPolyStrip= fFunction->MakePolyCond("Poly_Strip", "Polygon condition electrons", 9, xvalues, yvalues, "Unpack", "XYr");
	
	fPolyWedge= fFunction->MakePolyCond("Poly_Wedge", "Polygon condition electrons", 9, xvalues, yvalues, "Unpack", "XYr");
	
	fPolyMeander1= fFunction->MakePolyCond("Poly_Meander1", "Polygon condition electrons", 9, xvalues, yvalues, "Unpack", "XYr");
	
	fPolyMeander2= fFunction->MakePolyCond("Poly_Meander2", "Polygon condition electrons", 9, xvalues, yvalues, "Unpack", "XYr");
	
	// load detector poly condition
	gROOT->ProcessLine(".x Poly_Wedge.C(1,0,1)");
	gROOT->ProcessLine(".x Poly_Strip.C(1,0,1)");
	gROOT->ProcessLine(".x Poly_Meander1.C(1,0,1)");
	gROOT->ProcessLine(".x Poly_Meander2.C(1,0,1)");

	cout << "**** Te2eUnpackProc: Created conditions" << endl;

}
//***********************************************************
Te2eUnpackProc::~Te2eUnpackProc()
{
}
//***********************************************************

//--------------------------//
// Start of event processor //
//--------------------------//

void Te2eUnpackProc::e2eUnpack(Te2eUnpackEvent* poutevt)
{
  // virtual count variables
  Int_t hits, i, j, k, q[3], qsum, qnot;
  Float_t radius, cent_x, cent_y;
  Double_t rnd_x, rnd_y;
  // position variables
  Float_t xr, yr;

  radius=(fParasim->holedim)/2;
  
  TRandom3 random(0);

//----------------------//
//   Start Simulation   //
//----------------------//

  // create equally spaced charge discs and fill with counts
  for(i=-450;i<500;i+=(fParasim->holespace)){
	for(j=-450;j<500;j+=(fParasim->holespace)){
		// clear 'charges'
		for(k=0;k<3;k++) q[k]=0;
		qnot=0;
		for(hits=0;hits<10000;hits++){
			// random numbers for hit in each disc
			rnd_x=((Float_t)random.Rndm()-0.5)*(fParasim->holedim);
			rnd_y=((Float_t)random.Rndm()-0.5)*(fParasim->holedim);
			// each count is centered to disc position
			cent_x=500+i+rnd_x;
			cent_y=500+j+rnd_y;
			// actual creation and filling of histogram
			if(((pow(rnd_x,2)+pow(rnd_y,2))<(pow(radius,2))) &&((pow(i,2)+pow(j,2))<pow(425,2)) &&( j != 0)){ 
				fXYr->Fill(cent_x,cent_y);
				// count 'charge' in each 'electrode'
				if(fPolyStrip->Test(cent_x,cent_y)) q[0]++;
				else if(fPolyWedge->Test(cent_x,cent_y)) q[1]++;
				else if( (fPolyMeander1->Test(cent_x,cent_y)) || (fPolyMeander2->Test(cent_x,cent_y)) )	q[2]++; else qnot++;
			}
		}
		// calculate ONE position from each disc
		qsum=q[0]+q[1]+q[2];
		if((q[0] && q[1] && q[2])!=0){ // only if all signals are present
			
			for(k=0;k<3;k++){
				q[k]=(fParamr->ADCscale[k])*q[k];
			}
			xr=q[0]*(fParamr->scalex)/qsum + (fParamr->shiftx);
			yr=q[1]*(fParamr->scaley)/qsum + (fParamr->shifty);
			fXYr_ctr->Fill(xr,yr);
			fXr->Fill(xr-500+i);
			fYr->Fill(yr-500+j);
			fQMiss_x->Fill(xr,qnot);
		}
	}
  }
//	delete fFunction;
  return;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------
