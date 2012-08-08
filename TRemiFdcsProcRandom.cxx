#include "TRemiFdcsProcRandom.h"

#include "TRemiPxyz.h"
#include "TRemiFdcsParameter.h"
#include "TRandom3.h"

#include "TString.h"

/**
 * \brief Default constructor
 */
TRemiFdcsProcRandom::TRemiFdcsProcRandom() :TRemiIncludeFunctions("Fdcs.conf")
{
// 	ConfigFile *FdcsConfig = new ConfigFile ("Fdcs.conf");
	Init(fConfigFile);
}

/**
 * \brief Constructor with a ConfigFile object being transmitted
 */
TRemiFdcsProcRandom::TRemiFdcsProcRandom(ConfigFile *fConfigFile) :TRemiIncludeFunctions("Fdcs.conf")
{
	Init(fConfigFile);
}

/**
 * \brief Destructor
 */
TRemiFdcsProcRandom::~TRemiFdcsProcRandom()
{
}

/**
 * \brief Initialise member objects
 */
void TRemiFdcsProcRandom::Init (ConfigFile *FdcsConfig)
{
	//-----------------------//
	// Load member constants //
	//-----------------------//

	mNumElec = FdcsConfig->read ("num_electrons", 1);

	TString basefolder, folder, name, title, axisname;
	Long_t j; // loop variables, have to be Long_t because TString additions will fail with Int_t
	TString picname, pictitle;

	folder = "Fdcs/Rndm";
	
	fRndmPx = std::vector<TH1F*> (mNumElec);
	fRndmPy = std::vector<TH1F*> (mNumElec);
	fRndmPz = std::vector<TH1F*> (mNumElec);
	fRndmTheta = std::vector<TH1F*> (mNumElec);
	fRndmPhi = std::vector<TH1F*> (mNumElec);
	
	fPicRndmAll = std::vector<TGo4Picture*> (mNumElec);
	
	for(j=0; j<mNumElec; j++)
	{
		//-------------------//
		// Create histograms //
		//-------------------//
	
		name = "Rndm_Px_"; name += j;
		title = "Momentum in x-direction for rndm generation ";
		fRndmPx[j] = MakeH1<TH1F> (name, title, "rndm_hist_p_bins", "rndm_hist_p_min", "rndm_hist_p_max", folder, "p_x");
		
		name = "Rndm_Py_"; name += j;
		title = "Momentum in y-direction for rndm generation ";
		fRndmPy[j] = MakeH1<TH1F> (name, title, "rndm_hist_p_bins", "rndm_hist_p_min", "rndm_hist_p_max", folder, "p_y");
		
		name = "Rndm_Pz_"; name += j;
		title = "Momentum in z-direction for rndm generation ";
		fRndmPz[j] = MakeH1<TH1F> (name, title, "rndm_hist_p_bins", "rndm_hist_p_min", "rndm_hist_p_max", folder, "p_z");
		
		name = "Rndm_Theta_"; name += j;
		title = "Theta angle for rndm generation ";
		fRndmTheta[j] = MakeH1<TH1F> (name, title, "rndm_hist_th_bins", "rndm_hist_th_min", "rndm_hist_th_max", folder, "theta");
		
		name = "Rndm_Phi_"; name += j;
		title = "Phi angle for rndm generation ";
		fRndmPhi[j] = MakeH1<TH1F> (name, title, "rndm_hist_ph_bins", "rndm_hist_ph_min", "rndm_hist_ph_max", folder, "phi");
		
		//-------------------//
		//  Create pictures  //
		//-------------------//
		
		picname = "Rndm_all_"; picname += j;
		pictitle = "Rndm components "; pictitle += j;
		fPicRndmAll[j] = MakePicture(picname, pictitle, folder, 2, 3);
		
		AddHistToPicture(fRndmPx[j], fPicRndmAll[j], 0,0);
		AddHistToPicture(fRndmPy[j], fPicRndmAll[j], 0,1);
		AddHistToPicture(fRndmPz[j], fPicRndmAll[j], 0,2);
		
		AddHistToPicture(fRndmTheta[j], fPicRndmAll[j], 1,0);
		AddHistToPicture(fRndmPhi[j], fPicRndmAll[j], 1,1);
	}
	cout << "**** TRemiFdcsProcRandom: Created Histograms" << endl;
	cout << "**** TRemiFdcsProcRandom: Created pictures" << endl;
}

/**
 * \brief Runs the analysis on an event with oriented molecule information
 * \param Mol Momentum information on a ionic fragment in the molecular frame
 * \param Pe1 First electron momentum vector
 * \param Pq Momentum transfer vector
 * \param ParaFdcs Parameter object of the Fdcs step
 * \param scale_current Current Fdcs scale factor for event
 */
void TRemiFdcsProcRandom::RandomizeEvent(std::vector<TRemiPxyz*> &Pelec)
{
	Long_t j;
	Double_t px, py, pz, absv, sigma = 0.1/2.3548;
	TRandom3 mometum(0), magnitude(0);
	
	for(j=0; j<mNumElec; j++)
	{
		absv = magnitude.Gaus(1,sigma);
		mometum.Sphere(px,py,pz,absv);
		Pelec[j]->SetXYZ(px,py,pz);
		fRndmPx[j]->Fill(Pelec[j]->X());
		fRndmPy[j]->Fill(Pelec[j]->Y());
		fRndmPz[j]->Fill(Pelec[j]->Z());
		fRndmTheta[j]->Fill(Pelec[j]->Theta());
		fRndmPhi[j]->Fill(Pelec[j]->Phi());
	}//for 'mNumElec'
}

ClassImp(TRemiFdcsProcRandom);

