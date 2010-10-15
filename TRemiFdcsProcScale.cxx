#include "TRemiFdcsProcScale.h"

#include "TCutG.h"
#include "TCrown.h"
#include "TF1.h"
#include "TMath.h"

/**
 * \brief Default constructor, not to be used
 */
TRemiFdcsProcScale::TRemiFdcsProcScale() : TRemiIncludeFunctions()
{
}

/**
 * \brief Principal constructor with config file
 */
TRemiFdcsProcScale::TRemiFdcsProcScale(ConfigFile* FdcsConf)
{
	mNumComb = 7;
	
	//---------------------//
	// Set labels for cuts //
	//---------------------//
	TString comb_label[mNumComb];
	comb_label[0] = "123";
	comb_label[1] = "12";
	comb_label[2] = "13";
	comb_label[3] = "23";
	comb_label[4] = "1";
	comb_label[5] = "2";
	comb_label[6] = "3";
	
	//------------------------------//
	// Read values from Config file //
	//------------------------------//
	Double_t hist_pzr_zmin = FdcsConf->read ("fdcs_hist_pzr_zmin", -1.5); 
	Double_t hist_pzr_zmax = FdcsConf->read ("fdcs_hist_pzr_zmax", 1.5); 
	Int_t hist_pzr_zbins = FdcsConf->read ("fdcs_hist_pzr_zbins", 300); 
	Double_t hist_pzr_rmin = FdcsConf->read ("fdcs_hist_pzr_rmin", 0.); 
	Double_t hist_pzr_rmax = FdcsConf->read ("fdcs_hist_pzr_rmax", 1.5); 
	Int_t hist_pzr_rbins = FdcsConf->read ("fdcs_hist_pzr_rbins", 150); 
	
	Int_t hist_fdcs_bins = FdcsConf->read ("fdcs_hist_fdcs_bins", 36);
	Double_t hist_fdcs_min = FdcsConf->read ("fdcs_hist_fdcs_min", 0.);
	Double_t hist_fdcs_max = FdcsConf->read ("fdcs_hist_fdcs_max", 360.);
	
	mNumHorCuts = FdcsConf->read ("fdcs_scale_num_hor_cuts", 5);
	mNumRadCuts = FdcsConf->read ("fdcs_scale_num_rad_cuts", 5);
	
	//-------------------//
	// Create histograms //
	//-------------------//
	TString folder, basefolder = "Fdcs/scale";
	Long_t i,j;
	TString hname, htitle;
	
	fPzr_cut_rad = std::vector< std::vector<TH1I*> > (mNumComb);
	fPzr_cut_rad2pi = std::vector< std::vector<TH1I*> > (mNumComb);
	fPzr_cut_hor = std::vector< std::vector<TH1I*> > (mNumComb);
	fPzr_overl = std::vector< TH2I* > (mNumComb);
	fPzr_scatplane = std::vector< TH2I* > (mNumComb);
	for (j=0; j<mNumComb; j++)
	{
		folder = basefolder + "/radial/" + comb_label[j];
		fPzr_cut_rad[j] = std::vector<TH1I*> (mNumRadCuts);
		for (i=0; i<mNumRadCuts; i++)
		{
			hname = "Pzr_cut_rad_"; hname+= comb_label[j] + "_" +  i;
			htitle = "Radial cut "; htitle = htitle + i + " from Pzr_overlayed for combination " + comb_label[j];
			fPzr_cut_rad[j][i] = MakeSinusodialH1<TH1I> (hname, htitle, 180, 0, 180, folder);
		}
		
		folder = basefolder + "/radial2pi/" + comb_label[j];
		fPzr_cut_rad2pi[j] = std::vector<TH1I*> (mNumRadCuts);
		for (i=0; i<mNumRadCuts; i++)
		{
			hname = "Pzr_cut_rad2pi_"; hname+= comb_label[j] + "_" +  i;
			htitle = "Radial cut "; htitle = htitle + i + " from Pzr_overlayed for combination " + comb_label[j];
			fPzr_cut_rad2pi[j][i] = MakeH1<TH1I> (hname, htitle, 180, 0, 360, folder);
		}
		
		folder = basefolder + "/horizontal/" + comb_label[j];
		fPzr_cut_hor[j] = std::vector<TH1I*> (mNumHorCuts);
		for (i=0; i<mNumHorCuts; i++)
		{
			hname = "Pzr_cut_hor_"; hname+= comb_label[j] + "_" + i;
			htitle = "Horizontal cut "; htitle = htitle + i + " from Pzr_overlayed for combination " + comb_label[j];
			fPzr_cut_hor[j][i] = MakeH1<TH1I> (hname, htitle, hist_pzr_zbins, hist_pzr_zmin, hist_pzr_zmax, folder);
		}
		
		folder = basefolder + "/2D";
		hname = "Pzr_overl_" + comb_label[j];
		htitle = "Electron Momenta - overlayed for combination " + comb_label[j];
		fPzr_overl[j] = MakeH2<TH2I> (hname, htitle, hist_pzr_zbins, hist_pzr_zmin, hist_pzr_zmax, hist_pzr_rbins, hist_pzr_rmin, hist_pzr_rmax, folder, "Pz e2", "Pr e2");
		
		folder = basefolder + "/2Dscat";
		hname = "Pzr_scat_" + comb_label[j];
		htitle = "Electron Momenta in the scattering plane - overlayed for combination " + comb_label[j];
		fPzr_scatplane[j] = MakeH2<TH2I> (hname, htitle, hist_pzr_zbins, hist_pzr_zmin, hist_pzr_zmax, 2*hist_pzr_rbins, -hist_pzr_rmax, hist_pzr_rmax, folder, "Pz e2", "Px e2");
		
	}
	

	
	//-------------------//
	// Create Conditions //
	//-------------------//
	
	// Condition array for horizontal cuts
	Double_t prvalues[mNumHorCuts+1];
	for (i=0; i<=mNumHorCuts; i++)
		prvalues[i] = 0;
	fConarHorCut = MakeIncWinCondArray("c_HorCut", mNumHorCuts, prvalues, "", basefolder);
	
	// Condition array for radal cuts
	Double_t envalues[mNumRadCuts+1];
	for (i=0; i<=mNumRadCuts; i++)
		envalues[i] = 0;
	fConarRadCut = MakeIncWinCondArray("c_RadCut", mNumRadCuts, envalues, "", basefolder);
	
	// Poly condition array for overlaying of measurements
	Double_t xvalues[5]={-2,-2,4,4,-2};
	Double_t yvalues[5]={0,3,3,0,0};
	TCutG* cut = new TCutG ("initialcut", 5, xvalues, yvalues);
	fConarPoly = MakePolyConArray("c_polycut", 4, cut, "Pzr_overl", "Fdcs");
	
	
	//-----------------//
	// Create pictures //
	//-----------------//
	TString picname, pictitle;
	
	fPicCutHor = std::vector<TGo4Picture*> (mNumComb);
	fPicCutRad = std::vector<TGo4Picture*> (mNumComb);
	fPicCutRad2pi = std::vector<TGo4Picture*> (mNumComb);
	fPicScatPlaneSingle = std::vector<TGo4Picture*> (mNumComb);
	
	fPicOverlComb = MakePicture("Pzr_overl_comb", "Overlayed electron momenta for all combinations", basefolder, (mNumComb-1)/3+1, 3);
	
	fPicScatPlaneComb = MakePicture("Pzr_scat_comb", "Scattering planeelectron momenta for all combinations", basefolder, (mNumComb-1)/3+1, 3);
	
	// Prepare lines for the scattering plane pics
	TF1* fa1[hist_fdcs_bins+2];
	Double_t ang_inc = (hist_fdcs_max-hist_fdcs_min)/Double_t(hist_fdcs_bins);
	TString line = "fa", line_name;
	Double_t max, sloap;
	
	for(Long_t m=0;m<=hist_fdcs_bins+1;m++) // the lines for each histogram
	{
		line_name = line + m;
		max = hist_pzr_zmax;
		sloap = TMath::Tan(TMath::DegToRad()* Double_t(m)*ang_inc);
		if ( (!TMath::Finite(sloap)) || (TMath::Abs(sloap) > 1e3) )
		{
			sloap=1e3;
			max = .01;
		}
		else if (TMath::Abs(sloap) > 1.)
			max = hist_pzr_rmax/sloap;
		if(Double_t(m)*ang_inc<=90. || Double_t(m)*ang_inc>270.)
			fa1[m] = new TF1(line_name,"[0]*x",0,max);
		else fa1[m] = new TF1(line_name,"[0]*x",-max,0);
		fa1[m]->SetParameter(0, sloap);
		fa1[m]->SetLineWidth(1);
	}
	
	TCrown* arc[mNumRadCuts];
	// Prepare radial condition arcs for scattering plane plots
	for(i=mNumRadCuts-1;i>=0;i--)
	{
		arc[i] = new TCrown(0,0,fConarRadCut->At(i)->GetXLow(),fConarRadCut->At(i)->GetXUp(),0,360);
		arc[i]->SetFillStyle(3002);
		arc[i]->SetFillColor(2+i);
		arc[i]->SetLineStyle(1);
	}
	
	
	
	for (j=0; j<mNumComb; j++)
	{
		folder = basefolder + "/radial";
		picname = "Pzr_Cut_Rad_" + comb_label[j];
		pictitle = "Combined pzr_cuts - radial for combination " + comb_label[j];
		fPicCutRad[j] = MakePicture(picname, pictitle, folder, (mNumRadCuts)/3+1, 3);
		for (i=0; i<mNumRadCuts; i++)
			AddHistToPicture(fPzr_cut_rad[j][i], fPicCutRad[j], i/3, i%3);
		AddHistToPicture(fPzr_overl[j], fPicCutRad[j], i/3, i%3);
		
		folder = basefolder + "/radial2pi";
		picname = "Pzr_Cut_Rad2pi_" + comb_label[j];
		pictitle = "Combined pzr_cuts - radial for combination " + comb_label[j];
		fPicCutRad2pi[j] = MakePicture(picname, pictitle, folder, (mNumRadCuts)/3+1, 3);
		for (i=0; i<mNumRadCuts; i++)
			AddHistToPicture(fPzr_cut_rad2pi[j][i], fPicCutRad2pi[j], i/3, i%3);
		AddHistToPicture(fPzr_overl[j], fPicCutRad2pi[j], i/3, i%3);
		
		folder = basefolder + "/horizontal";
		picname = "Pzr_Cut_Hor_" + comb_label[j];
		pictitle = "Combined pzr_cuts - horizontal for combination " + comb_label[j];
		fPicCutHor[j] = MakePicture(picname, pictitle, folder, (mNumHorCuts)/3+1, 3);
		for (i=0; i<mNumHorCuts; i++)
			AddHistToPicture(fPzr_cut_hor[j][i], fPicCutHor[j], i/3, i%3);
		AddHistToPicture(fPzr_overl[j], fPicCutHor[j], i/3, i%3);
		
		AddHistToPicture(fPzr_overl[j], fPicOverlComb, j/3, j%3);
		AddHistToPicture(fPzr_scatplane[j], fPicScatPlaneComb, j/3, j%3);
		for(Int_t m=0;m<=hist_fdcs_bins+1;m++) // the lines for each histogram
		{
			TF1* temp = new TF1();
			*temp = *fa1[m];
			fPicScatPlaneComb->Pic(j/3,j%3)->AddSpecialObject(temp,"same");
		}
		
		folder = basefolder + "/scatplane";
		picname = "Pzr_scatplane_" + comb_label[j];
		pictitle = "Scattering plane cut for combination " + comb_label[j];
		fPicScatPlaneSingle[j] = MakePicture(picname, pictitle, folder, 1, 1);
		AddHistToPicture(fPzr_scatplane[j], fPicScatPlaneSingle[j], 0, 0);
		
		for(Int_t m=0;m<=hist_fdcs_bins+1;m++) // add the lines for each histogram
		{
			TF1* temp = new TF1();
			*temp = *fa1[m];
			fPicScatPlaneSingle[j]->Pic(0,0)->AddSpecialObject(temp,"same");
		}
		
		for(i=mNumRadCuts-1;i>=0;i--)
		{
			TCrown* temp = new TCrown();
			*temp = *arc[i];
			fPicScatPlaneSingle[j]->Pic(0,0)->AddSpecialObject(temp, "same");
		}
		
	}
	
	
	
}

/**
 * \brief Destructor
 */
TRemiFdcsProcScale::~TRemiFdcsProcScale()
{
}

/**
 * \brief Fills histograms necessary for scaling
 */
void TRemiFdcsProcScale::FillScaleHistograms(TRemiPxyz* Pe2)
{
	Int_t this_comb=-1;
	
	if ( (fConarPoly->At(1))->Test(Pe2->Z(), Pe2->Rho()) )
	{
		if ( (fConarPoly->At(2))->Test(Pe2->Z(), Pe2->Rho()) )
		{
			if ( (fConarPoly->At(3))->Test(Pe2->Z(), Pe2->Rho()) )
				this_comb = 0; // All three conditions fulfilled
			else
				this_comb = 1; // Conditions 1 and 2 fulfilled
		}
		else
		{
			if ( (fConarPoly->At(3))->Test(Pe2->Z(), Pe2->Rho()) )
				this_comb = 2; // Conditions 1 and 3 fulfilled
			else
				this_comb = 4; // Only conditions 1 fulfilled
		}
	}
	else
	{
		if ( (fConarPoly->At(2))->Test(Pe2->Z(), Pe2->Rho()) )
		{
			if ( (fConarPoly->At(3))->Test(Pe2->Z(), Pe2->Rho()) )
				this_comb = 3; // Conditions 2 and 3 fulfilled
			else
				this_comb = 5; // Only conditions 2 fulfilled
		}
		else
		{
			if ( (fConarPoly->At(3))->Test(Pe2->Z(), Pe2->Rho()) )
				this_comb = 6; // Only conditions 3 fulfilled
			else
				this_comb = -1; // No condition fulfilled
		}
	}
	
	if (this_comb != -1)
	{
		fPzr_overl[this_comb]->Fill(Pe2->Z(), Pe2->Rho());
		if (Pe2->OutOfScatPlane()<20)
			fPzr_scatplane[this_comb]->Fill(Pe2->Z(), Pe2->X());
		Int_t i;
		for (i=0; i<mNumHorCuts; i++)
		{
			if ( (fConarHorCut->At(i))->Test(Pe2->Rho()) )
				fPzr_cut_hor[this_comb][i]->Fill(Pe2->Z() );
		}
		for (i=0; i<mNumRadCuts; i++)
		{
			if ( (fConarRadCut->At(i))->Test( Pe2->Length() ) )
			{
				fPzr_cut_rad[this_comb][i]->Fill(Pe2->Theta());
				if (Pe2->OutOfScatPlane()<20)
					fPzr_cut_rad2pi[this_comb][i]->Fill(Pe2->Theta2Pi());
			}
		}
	}
}


ClassImp(TRemiFdcsProcScale);
